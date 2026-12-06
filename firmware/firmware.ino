/**
 * @file firmware.ino
 * @brief Firmware do sistema IoT de monitoramento ambiental.
 *
 * Projeto: Campus Inteligente - UFLA
 * Disciplina: Internet das Coisas
 *
 * Responsabilidades:
 * - Coordenar os modulos do sistema.
 * - Realizar medicoes periodicas.
 * - Classificar as condicoes ambientais.
 * - Atualizar os LEDs e o display OLED.
 * - Gerenciar as conexoes Wi-Fi e MQTT.
 * - Publicar telemetria ambiental.
 */

#include <Arduino.h>

#include "Configuracoes.h"
#include "ConfiguracaoHardware.h"
#include "Sensores.h"
#include "Atuadores.h"
#include "ConexaoWiFi.h"
#include "ParametrosAmbientais.h"
#include "ControleAmbiental.h"
#include "DisplayOled.h"
#include "ComunicacaoMQTT.h"

namespace {

    unsigned long instanteUltimaLeituraMs = 0;

    unsigned long instanteUltimaPublicacaoMs = 0;

    bool telemetriaPublicada = false;

    bool leituraRealizada = false;

    bool medicaoValida = false;

    DadosAmbientais ultimosDadosAmbientais{};

}

/**
 * @brief Exibe as ultimas medicoes no monitor serial.
 */
void exibirDadosAmbientais(
    const DadosAmbientais& dados
) {

    Serial.println("--------------------------------");

    Serial.printf(
        "Laboratorio: %s\n",
        Configuracoes::NOME_LABORATORIO
    );

    Serial.printf(
        "Temperatura: %.1f C\n",
        dados.temperaturaCelsius
    );

    Serial.printf(
        "Umidade: %.1f %%\n",
        dados.umidadePercentual
    );

    Serial.printf(
        "Leitura bruta de gas: %u\n",
        static_cast<unsigned int>(
            dados.leituraBrutaGas
        )
    );

    Serial.printf(
        "Resposta relativa de gas: %.1f %% (%s)\n",
        dados.respostaRelativaGasPercentual,
        dados.gasSimulado ? "simulado" : "real"
    );

    Serial.printf(
        "Estado ambiental: %s\n",
        obterDescricaoSinalizacao(
            obterEstadoSinalizacao()
        )
    );

    Serial.printf(
        "Wi-Fi: %s\n",
        estaWiFiConectado()
            ? "Conectado"
            : "Desconectado"
    );

    Serial.printf(
        "MQTT: %s\n",
        estaMQTTConectado()
            ? "Conectado"
            : "Desconectado"
    );

    Serial.println("--------------------------------");
}

/**
 * @brief Realiza uma nova coleta ambiental.
 */
void processarLeituraAmbiental() {

    DadosAmbientais dadosAmbientais{};

    leituraRealizada = true;

    if (!realizarLeituraAmbiental(dadosAmbientais)) {

        medicaoValida = false;

        definirEstadoSinalizacao(
            EstadoSinalizacao::FALHA_SENSOR
        );

        informarFalhaDisplay();

        Serial.println(
            "[ERRO] Falha na leitura dos sensores."
        );

        return;
    }

    processarControleAutomatico(dadosAmbientais);

    if (
        obterEstadoSinalizacao() ==
        EstadoSinalizacao::FALHA_SENSOR
    ) {

        medicaoValida = false;

        informarFalhaDisplay();

        return;
    }

    ultimosDadosAmbientais = dadosAmbientais;

    medicaoValida = true;

    atualizarDadosDisplay(dadosAmbientais);

    exibirDadosAmbientais(dadosAmbientais);
}

/**
 * @brief Reclassifica as medicoes apos alteracoes remotas.
 *
 * Permite atualizar os LEDs sem aguardar uma nova coleta.
 */
void atualizarClassificacaoAmbiental() {

    if (!medicaoValida) {

        return;
    }

    const EstadoSinalizacao novoEstado =
        classificarCondicaoAmbiental(
            ultimosDadosAmbientais
        );

    if (
        novoEstado != obterEstadoSinalizacao()
    ) {

        definirEstadoSinalizacao(novoEstado);

        Serial.printf(
            "[CONTROLE] Novo estado ambiental: %s\n",
            obterDescricaoSinalizacao(novoEstado)
        );

        // Antecipa a proxima publicacao.
        telemetriaPublicada = false;
    }
}

/**
 * @brief Gerencia a publicacao periodica de telemetria.
 */
void gerenciarPublicacaoTelemetria() {

    if (
        !leituraRealizada ||
        !estaMQTTConectado()
    ) {

        return;
    }

    const unsigned long instanteAtualMs = millis();

    if (
        !telemetriaPublicada ||

        instanteAtualMs -
            instanteUltimaPublicacaoMs >=

        Configuracoes::INTERVALO_PUBLICACAO_MQTT_MS
    ) {

        if (publicarDadosAmbientais(
                ultimosDadosAmbientais,
                medicaoValida
            )) {

            instanteUltimaPublicacaoMs = millis();

            telemetriaPublicada = true;

        } else {

            // Limita novas tentativas em caso de falha.
            instanteUltimaPublicacaoMs = millis();

            telemetriaPublicada = true;
        }
    }
}

/**
 * @brief Exibe as informacoes iniciais do sistema.
 */
void exibirInformacoesSistema() {

    Serial.println("================================");

    Serial.println(
        "Monitoramento Ambiental - UFLA"
    );

    Serial.printf(
        "Laboratorio: %s\n",
        Configuracoes::NOME_LABORATORIO
    );

    Serial.printf(
        "Ambiente: %s\n",
        MODO_SIMULACAO ? "Simulacao" : "Fisico"
    );

    Serial.printf(
        "Placa: %s\n",
        Hardware::MODELO_PLACA
    );

    Serial.printf(
        "Sensor DHT: %s\n",
        Hardware::MODELO_SENSOR_DHT
    );

    Serial.println("Sistema inicializado.");

    Serial.println("================================");
}

/**
 * @brief Inicializa os modulos do sistema.
 */
void setup() {

    Serial.begin(
        Configuracoes::VELOCIDADE_SERIAL
    );

    inicializarSensores();

    inicializarAtuadores();

    inicializarParametrosAmbientais();

    inicializarDisplayOLED();

    exibirInformacoesSistema();

    inicializarConexaoWiFi();

    inicializarComunicacaoMQTT();
}

/**
 * @brief Coordena a execucao continua do firmware.
 */
void loop() {

    gerenciarConexaoWiFi();

    const unsigned long instanteAtualMs = millis();

    if (
        instanteAtualMs - instanteUltimaLeituraMs >=

        Configuracoes::INTERVALO_LEITURA_MS
    ) {

        instanteUltimaLeituraMs = instanteAtualMs;

        processarLeituraAmbiental();
    }

    gerenciarComunicacaoMQTT();

    atualizarClassificacaoAmbiental();

    gerenciarDisplayOLED();

    gerenciarPublicacaoTelemetria();
}
