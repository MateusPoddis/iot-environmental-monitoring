/**
 * @file firmware.ino
 * @brief Firmware do sistema de monitoramento ambiental.
 *
 * Projeto: Campus Inteligente - UFLA
 * Disciplina: Internet das Coisas
 *
 * Responsabilidades:
 * - Inicializar os modulos do sistema.
 * - Coordenar as coletas ambientais.
 * - Processar comandos locais.
 * - Exibir as medicoes e estados dos dispositivos.
 */

#include <Arduino.h>

#include "Configuracoes.h"
#include "ConfiguracaoHardware.h"
#include "Sensores.h"
#include "Atuadores.h"
#include "ConexaoWiFi.h"

// Registra o instante da ultima coleta ambiental.
unsigned long instanteUltimaLeituraMs = 0;

/**
 * @brief Apresenta as medicoes no monitor serial.
 *
 * @param dados Medicoes ambientais coletadas.
 */
void exibirDadosAmbientais(const DadosAmbientais& dados) {

    Serial.println("--------------------------------");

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
        static_cast<unsigned int>(dados.leituraBrutaGas)
    );

    Serial.printf(
        "Resposta relativa de gas: %.1f %% (%s)\n",
        dados.respostaRelativaGasPercentual,
        dados.gasSimulado ? "simulado" : "real"
    );

    Serial.printf(
        "Ventilador: %s\n",
        obterEstadoVentilador()
            ? "Ligado"
            : "Desligado"
    );

    Serial.printf(
        "Wi-Fi: %s\n",
        estaWiFiConectado()
            ? "Conectado"
            : "Desconectado"
    );

    if (estaWiFiConectado()) {

        Serial.printf(
            "Intensidade do sinal: %ld dBm\n",
            static_cast<long>(
                obterIntensidadeSinalWiFi()
            )
        );
    }

    Serial.println("--------------------------------");
}

/**
 * @brief Executa uma coleta ambiental.
 *
 * Valida as medicoes antes de encaminha-las
 * para exibicao e processamento.
 */
void processarLeituraAmbiental() {

    DadosAmbientais dadosAmbientais{};

    if (!realizarLeituraAmbiental(dadosAmbientais)) {

        Serial.println(
            "[ERRO] Falha na leitura dos sensores."
        );

        return;
    }

    exibirDadosAmbientais(dadosAmbientais);
}

/**
 * @brief Processa comandos recebidos pelo monitor serial.
 *
 * Comandos disponiveis:
 * - '1': liga o ventilador.
 * - '0': desliga o ventilador.
 *
 * Utilizado para testes locais dos atuadores.
 */
void processarComandosSeriais() {

    while (Serial.available() > 0) {

        const char comandoRecebido = Serial.read();

        switch (comandoRecebido) {

            case '1':

                definirEstadoVentilador(true);

                Serial.println(
                    "[ATUADOR] Ventilador ligado."
                );

                break;

            case '0':

                definirEstadoVentilador(false);

                Serial.println(
                    "[ATUADOR] Ventilador desligado."
                );

                break;

            case '\n':
            case '\r':

                // Ignora caracteres de quebra de linha.
                break;

            default:

                Serial.println(
                    "[AVISO] Comando invalido."
                );

                break;
        }
    }
}

/**
 * @brief Apresenta as configuracoes do hardware.
 */
void exibirInformacoesSistema() {

    Serial.println("================================");
    Serial.println("Monitoramento Ambiental - UFLA");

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
 *
 * Executada uma unica vez durante a inicializacao
 * do microcontrolador.
 */
void setup() {

    Serial.begin(Configuracoes::VELOCIDADE_SERIAL);

    inicializarSensores();
    inicializarAtuadores();

    exibirInformacoesSistema();

    inicializarConexaoWiFi();
}

/**
 * @brief Coordena a execucao continua do sistema.
 *
 * Gerencia a conectividade, processa comandos
 * locais e realiza coletas ambientais periodicas.
 */
void loop() {

    gerenciarConexaoWiFi();

    processarComandosSeriais();

    const unsigned long instanteAtualMs = millis();

    if (
        instanteAtualMs - instanteUltimaLeituraMs >=
        Configuracoes::INTERVALO_LEITURA_MS
    ) {

        instanteUltimaLeituraMs = instanteAtualMs;

        processarLeituraAmbiental();
    }
}