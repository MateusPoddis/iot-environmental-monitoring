/**
 * @file ComunicacaoMQTT.cpp
 * @brief Comunicacao bidirecional com o ThingsBoard.
 *
 * Responsabilidades:
 * - Conectar ao servidor MQTT utilizando TLS.
 * - Autenticar o dispositivo.
 * - Publicar telemetria ambiental.
 * - Solicitar atributos compartilhados.
 * - Receber configuracoes remotas.
 * - Validar e aplicar novos parametros.
 * - Gerenciar tentativas de reconexao.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include <string.h>

#include "ComunicacaoMQTT.h"
#include "Configuracoes.h"
#include "Credenciais.h"
#include "CertificadoTLS.h"
#include "ConexaoWiFi.h"
#include "Atuadores.h"
#include "ParametrosAmbientais.h"
#include "DisplayOLED.h"

namespace {

    // Transporte seguro e cliente MQTT.
    WiFiClientSecure clienteSeguro;
    PubSubClient clienteMQTT(clienteSeguro);

    char identificadorCliente[48] = {};

    unsigned long instanteUltimaTentativaMs = 0;
    unsigned long instanteUltimaSolicitacaoMs = 0;

    bool tentativaRealizada = false;
    bool sincronizacaoRelogioIniciada = false;
    bool atributosSincronizados = false;
    bool solicitacaoRealizada = false;

    // Indica o resultado da ultima configuracao recebida.
    const char* statusConfiguracao = "PADRAO_OU_LOCAL";

    /**
     * @brief Gera uma identificacao individual MQTT.
     */
    void gerarIdentificadorCliente() {

        snprintf(
            identificadorCliente,
            sizeof(identificadorCliente),
            "ambiental-%02u-%012llX",
            static_cast<unsigned int>(
                Configuracoes::LABORATORIO_ID
            ),
            static_cast<unsigned long long>(
                ESP.getEfuseMac()
            )
        );
    }

    /**
     * @brief Inicia a sincronizacao do horario por NTP.
     */
    void iniciarSincronizacaoRelogio() {

        configTime(
            0,
            0,
            Configuracoes::SERVIDOR_NTP_PRIMARIO,
            Configuracoes::SERVIDOR_NTP_SECUNDARIO
        );

        sincronizacaoRelogioIniciada = true;

        Serial.println(
            "[NTP] Sincronizando relogio."
        );
    }

    /**
     * @brief Verifica a disponibilidade de horario valido.
     */
    bool relogioSincronizado() {

        return time(nullptr) >=
            Configuracoes::EPOCH_MINIMO_VALIDO;
    }

    /**
     * @brief Serializa e publica um documento JSON.
     */
    bool publicarDocumentoJSON(
        const char* topico,
        const JsonDocument& documento
    ) {

        char mensagem[1536];

        const size_t tamanho =
            measureJson(documento);

        if (
            documento.overflowed() ||
            tamanho >= sizeof(mensagem)
        ) {

            Serial.println(
                "[MQTT] Documento JSON excede o buffer."
            );

            return false;
        }

        const size_t quantidadeSerializada =
            serializeJson(
                documento,
                mensagem,
                sizeof(mensagem)
            );

        if (quantidadeSerializada != tamanho) {

            return false;
        }

        return clienteMQTT.publish(
            topico,
            mensagem
        );
    }

    /**
     * @brief Publica a identificacao do dispositivo.
     */
    void publicarIdentificacaoDispositivo() {

        JsonDocument documento;

        documento["laboratorioId"] =
            Configuracoes::LABORATORIO_ID;

        documento["nomeLaboratorio"] =
            Configuracoes::NOME_LABORATORIO;

        documento["modoSimulacao"] =
            MODO_SIMULACAO == 1;

        documento["modeloPlaca"] =
            Hardware::MODELO_PLACA;

        documento["modeloSensorDHT"] =
            Hardware::MODELO_SENSOR_DHT;

        publicarDocumentoJSON(
            Configuracoes::MQTT_TOPICO_ATRIBUTOS,
            documento
        );
    }

    /**
     * @brief Publica os limites efetivamente aplicados.
     *
     * Permite diferenciar a configuracao solicitada
     * pelo usuario da configuracao ativa no ESP32.
     */
    void publicarConfiguracaoAplicada() {

        const LimitesAmbientais& limites =
            obterLimitesAmbientais();

        JsonDocument documento;

        JsonObject configuracao =
            documento["limitesAplicados"]
                .to<JsonObject>();

        configuracao["temperaturaMinimaNormal"] =
            limites.temperaturaMinimaNormal;

        configuracao["temperaturaMaximaNormal"] =
            limites.temperaturaMaximaNormal;

        configuracao["temperaturaMinimaAlerta"] =
            limites.temperaturaMinimaAlerta;

        configuracao["temperaturaMaximaAlerta"] =
            limites.temperaturaMaximaAlerta;

        configuracao["umidadeMinimaNormal"] =
            limites.umidadeMinimaNormal;

        configuracao["umidadeMaximaNormal"] =
            limites.umidadeMaximaNormal;

        configuracao["umidadeMinimaAlerta"] =
            limites.umidadeMinimaAlerta;

        configuracao["umidadeMaximaAlerta"] =
            limites.umidadeMaximaAlerta;

        configuracao["gasLimiteAtencao"] =
            limites.gasLimiteAtencao;

        configuracao["gasLimiteAlerta"] =
            limites.gasLimiteAlerta;

        documento["statusConfiguracao"] =
            statusConfiguracao;

        documento["displayAtivoAplicado"] =
            obterEstadoDisplay();

        publicarDocumentoJSON(
            Configuracoes::MQTT_TOPICO_ATRIBUTOS,
            documento
        );
    }

    /**
     * @brief Solicita as configuracoes do ThingsBoard.
     */
    void solicitarAtributosCompartilhados() {

        JsonDocument documento;

        documento["sharedKeys"] =
            "limitesAmbientais,displayAtivo";

        solicitacaoRealizada = true;

        instanteUltimaSolicitacaoMs = millis();

        if (publicarDocumentoJSON(
                Configuracoes::MQTT_TOPICO_SOLICITACAO,
                documento
            )) {

            Serial.println(
                "[MQTT] Solicitando configuracoes remotas."
            );
        }
    }

    /**
     * @brief Le um campo numerico obrigatorio.
     */
    bool lerCampoNumerico(
        JsonObjectConst objeto,
        const char* chave,
        float& destino
    ) {

        JsonVariantConst valor = objeto[chave];

        if (
            !valor.is<float>() ||
            valor.is<bool>()
        ) {

            return false;
        }

        destino = valor.as<float>();

        return true;
    }

    /**
     * @brief Converte a configuracao JSON em limites.
     *
     * Exige todos os campos para evitar configuracoes
     * parcialmente atualizadas.
     */
    bool extrairLimitesAmbientais(
        JsonObjectConst objeto,
        LimitesAmbientais& limites
    ) {

        return

            lerCampoNumerico(
                objeto,
                "temperaturaMinimaNormal",
                limites.temperaturaMinimaNormal
            ) &&

            lerCampoNumerico(
                objeto,
                "temperaturaMaximaNormal",
                limites.temperaturaMaximaNormal
            ) &&

            lerCampoNumerico(
                objeto,
                "temperaturaMinimaAlerta",
                limites.temperaturaMinimaAlerta
            ) &&

            lerCampoNumerico(
                objeto,
                "temperaturaMaximaAlerta",
                limites.temperaturaMaximaAlerta
            ) &&

            lerCampoNumerico(
                objeto,
                "umidadeMinimaNormal",
                limites.umidadeMinimaNormal
            ) &&

            lerCampoNumerico(
                objeto,
                "umidadeMaximaNormal",
                limites.umidadeMaximaNormal
            ) &&

            lerCampoNumerico(
                objeto,
                "umidadeMinimaAlerta",
                limites.umidadeMinimaAlerta
            ) &&

            lerCampoNumerico(
                objeto,
                "umidadeMaximaAlerta",
                limites.umidadeMaximaAlerta
            ) &&

            lerCampoNumerico(
                objeto,
                "gasLimiteAtencao",
                limites.gasLimiteAtencao
            ) &&

            lerCampoNumerico(
                objeto,
                "gasLimiteAlerta",
                limites.gasLimiteAlerta
            );
    }

    /**
     * @brief Valida e aplica os atributos recebidos.
     */
    void processarConfiguracaoRemota(
        JsonObjectConst atributos
    ) {

        bool configuracaoValida = true;

        bool recebeuConfiguracao = false;

        LimitesAmbientais novosLimites =
            obterLimitesAmbientais();

        JsonVariantConst limitesRecebidos =
            atributos["limitesAmbientais"];

        JsonVariantConst displayRecebido =
            atributos["displayAtivo"];

        // Valida o conjunto completo antes de aplicar.
        if (!limitesRecebidos.isNull()) {

            recebeuConfiguracao = true;

            configuracaoValida =

                limitesRecebidos.is<JsonObjectConst>() &&

                extrairLimitesAmbientais(
                    limitesRecebidos.as<JsonObjectConst>(),
                    novosLimites
                ) &&

                validarLimitesAmbientais(novosLimites);
        }

        if (!displayRecebido.isNull()) {

            recebeuConfiguracao = true;

            configuracaoValida =

                configuracaoValida &&

                displayRecebido.is<bool>();
        }

        if (!recebeuConfiguracao) {

            return;
        }

        if (!configuracaoValida) {

            statusConfiguracao = "REJEITADA";

            Serial.println(
                "[MQTT] Configuracao remota invalida."
            );

            publicarConfiguracaoAplicada();

            return;
        }

        if (!limitesRecebidos.isNull()) {

            if (!atualizarLimitesAmbientais(
                    novosLimites
                )) {

                statusConfiguracao = "ERRO_MEMORIA";

                publicarConfiguracaoAplicada();

                return;
            }
        }

        if (!displayRecebido.isNull()) {

            definirDisplayAtivo(
                displayRecebido.as<bool>()
            );
        }

        statusConfiguracao = "APLICADA";

        Serial.println(
            "[MQTT] Configuracao remota aplicada."
        );

        publicarConfiguracaoAplicada();
    }

    /**
     * @brief Trata as mensagens MQTT recebidas.
     *
     * Distingue respostas de sincronizacao inicial
     * de notificacoes de alteracao dos atributos.
     */
    void receberMensagemMQTT(
        char* topico,
        byte* conteudo,
        unsigned int tamanho
    ) {

        JsonDocument documento;

        const DeserializationError erro =
            deserializeJson(
                documento,
                conteudo,
                tamanho
            );

        if (erro) {

            Serial.printf(
                "[MQTT] JSON invalido: %s\n",
                erro.c_str()
            );

            return;
        }

        if (!documento.is<JsonObject>()) {

            return;
        }

        if (
            strcmp(
                topico,
                Configuracoes::MQTT_TOPICO_RESPOSTA
            ) == 0
        ) {

            if (documento["shared"].is<JsonObject>()) {

                processarConfiguracaoRemota(
                    documento["shared"]
                        .as<JsonObjectConst>()
                );
            }

            atributosSincronizados = true;

            Serial.println(
                "[MQTT] Sincronizacao concluida."
            );

        } else if (
            strcmp(
                topico,
                Configuracoes::MQTT_TOPICO_ATRIBUTOS
            ) == 0
        ) {

            processarConfiguracaoRemota(
                documento.as<JsonObjectConst>()
            );
        }
    }

   /**
 * @brief Estabelece uma conexao segura com o ThingsBoard.
 */
void conectarAoServidorMQTT() {

    Serial.printf(
        "[MQTT] Conectando ao servidor: %s:%u\n",
        Configuracoes::MQTT_SERVIDOR,
        Configuracoes::MQTT_PORTA
    );

    const time_t horarioAtual = time(nullptr);

    Serial.printf(
        "[NTP] Horario UTC: %s",
        ctime(&horarioAtual)
    );

    const bool conectado =
        clienteMQTT.connect(
            identificadorCliente,
            Credenciais::THINGSBOARD_TOKEN,
            ""
        );

    instanteUltimaTentativaMs = millis();
    tentativaRealizada = true;

    if (!conectado) {

        Serial.printf(
            "[MQTT] Falha na conexao. Codigo: %d\n",
            clienteMQTT.state()
        );

        char mensagemErroTLS[256] = {};

        const int codigoErroTLS =
            clienteSeguro.lastError(
                mensagemErroTLS,
                sizeof(mensagemErroTLS)
            );

        Serial.printf(
            "[TLS] Codigo do erro: %d\n",
            codigoErroTLS
        );

        Serial.printf(
            "[TLS] Descricao: %s\n",
            mensagemErroTLS
        );

        return;
    }

    Serial.println(
        "[MQTT] Conexao segura estabelecida."
    );

    const bool inscricaoAtributos =
        clienteMQTT.subscribe(
            Configuracoes::MQTT_TOPICO_ATRIBUTOS,
            1
        );

    const bool inscricaoRespostas =
        clienteMQTT.subscribe(
            Configuracoes::MQTT_TOPICO_RESPOSTAS,
            1
        );

    if (
        !inscricaoAtributos ||
        !inscricaoRespostas
    ) {

        Serial.println(
            "[MQTT] Falha ao solicitar inscricoes."
        );

        clienteMQTT.disconnect();
        clienteSeguro.stop();

        return;
    }

    atributosSincronizados = false;
    solicitacaoRealizada = false;

    publicarIdentificacaoDispositivo();
    publicarConfiguracaoAplicada();
    solicitarAtributosCompartilhados();
}

/**
 * @brief Inicializa a comunicacao MQTT sobre TLS.
 */
void inicializarComunicacaoMQTT() {

    gerarIdentificadorCliente();

    // Configura a validacao do certificado do servidor.
    clienteSeguro.setCACert(
        CertificadoTLS::CERTIFICADO_RAIZ
    );

    clienteSeguro.setHandshakeTimeout(
        Configuracoes::TLS_TIMEOUT_SEGUNDOS
    );

    clienteMQTT.setServer(
        Configuracoes::MQTT_SERVIDOR,
        Configuracoes::MQTT_PORTA
    );

    clienteMQTT.setKeepAlive(
        Configuracoes::MQTT_KEEP_ALIVE_SEGUNDOS
    );

    clienteMQTT.setSocketTimeout(
        Configuracoes::MQTT_TIMEOUT_SEGUNDOS
    );

    if (!clienteMQTT.setBufferSize(
            Configuracoes::MQTT_TAMANHO_BUFFER
        )) {

        Serial.println(
            "[MQTT] Falha ao configurar buffer."
        );
    }

    clienteMQTT.setCallback(
        receberMensagemMQTT
    );

    Serial.println(
        "[MQTT] Modulo seguro inicializado."
    );
}


/**
 * @brief Gerencia a conexao segura e as mensagens MQTT.
 */
void gerenciarComunicacaoMQTT() {

    if (!estaWiFiConectado()) {

        if (clienteMQTT.connected()) {

            clienteMQTT.disconnect();
        }

        clienteSeguro.stop();

        tentativaRealizada = false;
        sincronizacaoRelogioIniciada = false;
        atributosSincronizados = false;

        return;
    }

    // Sincroniza o relogio para validar o certificado.
    if (!sincronizacaoRelogioIniciada) {

        iniciarSincronizacaoRelogio();
    }

    if (!relogioSincronizado()) {

        return;
    }

    const unsigned long instanteAtualMs = millis();

    if (clienteMQTT.connected()) {

        clienteMQTT.loop();

        if (
            clienteMQTT.connected() &&
            !atributosSincronizados &&

            (
                !solicitacaoRealizada ||

                instanteAtualMs -
                    instanteUltimaSolicitacaoMs >=

                Configuracoes::
                    INTERVALO_SOLICITACAO_ATRIBUTOS_MS
            )
        ) {

            solicitarAtributosCompartilhados();
        }

        return;
    }

    if (
        !tentativaRealizada ||

        instanteAtualMs -
            instanteUltimaTentativaMs >=

        Configuracoes::INTERVALO_RECONEXAO_MQTT_MS
    ) {

        conectarAoServidorMQTT();
    }
}

bool estaMQTTConectado() {

    return estaWiFiConectado() &&
        clienteMQTT.connected();
}

bool publicarDadosAmbientais(
    const DadosAmbientais& dados,
    bool medicaoValida
) {

    if (!estaMQTTConectado()) {

        return false;
    }

    JsonDocument documento;

    documento["laboratorioId"] =
        Configuracoes::LABORATORIO_ID;

    documento["medicaoValida"] =
        medicaoValida;

    // Nao envia medicoes antigas ou invalidas.
    if (medicaoValida) {

        documento["temperaturaCelsius"] =
            dados.temperaturaCelsius;

        documento["umidadePercentual"] =
            dados.umidadePercentual;

        documento["leituraBrutaGas"] =
            dados.leituraBrutaGas;

        documento["respostaRelativaGasPercentual"] =
            dados.respostaRelativaGasPercentual;

        documento["gasSimulado"] =
            dados.gasSimulado;
    }

    const EstadoSinalizacao estado =
        obterEstadoSinalizacao();

    documento["estadoAmbiental"] =
        obterDescricaoSinalizacao(estado);

    documento["ledVerdeLigado"] =
        estado == EstadoSinalizacao::NORMAL;

    documento["ledAmareloLigado"] =

        estado == EstadoSinalizacao::ATENCAO ||

        estado == EstadoSinalizacao::FALHA_SENSOR;

    documento["ledVermelhoLigado"] =

        estado == EstadoSinalizacao::ALERTA ||

        estado == EstadoSinalizacao::FALHA_SENSOR;

    documento["intensidadeSinalWiFi"] =
        obterIntensidadeSinalWiFi();

    documento["displayAtivo"] =
        obterEstadoDisplay();

    documento["modoSimulacao"] =
        MODO_SIMULACAO == 1;

    documento["atributosSincronizados"] =
        atributosSincronizados;

    documento["statusConfiguracao"] =
        statusConfiguracao;

    const bool publicado =
        publicarDocumentoJSON(
            Configuracoes::MQTT_TOPICO_TELEMETRIA,
            documento
        );

    if (publicado) {

        Serial.println(
            "[MQTT] Telemetria enviada."
        );

        serializeJson(documento, Serial);

        Serial.println();

    } else {

        Serial.println(
            "[MQTT] Falha no envio da telemetria."
        );
    }

    return publicado;
}