/**
 * @file sketch.ino
 * @brief Firmware do sistema de monitoramento ambiental.
 *
 * Projeto: Campus Inteligente - UFLA
 * Disciplina: Internet das Coisas
 *
 * Responsabilidades:
 * - Inicializar os componentes do sistema.
 * - Coordenar as coletas de dados ambientais.
 * - Encaminhar as medições para processamento.
 */

#include <Arduino.h>

#include "Configuracoes.h"
#include "Sensores.h"
#include "Atuadores.h"

unsigned long instanteUltimaLeituraMs = 0;

/**
 * @brief Apresenta as medições no monitor serial.
 *
 * @param dados Medições ambientais coletadas.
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
        "CO2: %d ppm (%s)\n",
        dados.concentracaoCo2Ppm,
        dados.co2Simulado ? "simulado" : "real"
    );

    Serial.printf(
        "Ventilador: %s\n",
        obterEstadoVentilador() ? "Ligado" : "Desligado"
    );

    Serial.println("--------------------------------");
}

/**
 * @brief Executa uma coleta e valida seu resultado.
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
 * @brief Processa comandos locais para testar o ventilador.
 *
 * Comandos disponíveis:
 * - '1': liga o ventilador.
 * - '0': desliga o ventilador.
 *
 * Esta função será utilizada durante os testes
 * anteriores à integração com o MQTT.
 */
void processarComandosSeriais() {

    while (Serial.available() > 0) {

        const char comandoRecebido = Serial.read();

        switch (comandoRecebido) {

            case '1':
                definirEstadoVentilador(true);
                Serial.println("[ATUADOR] Ventilador ligado.");
                break;

            case '0':
                definirEstadoVentilador(false);
                Serial.println("[ATUADOR] Ventilador desligado.");
                break;

            case '\n':
            case '\r':
                // Ignora caracteres de quebra de linha.
                break;

            default:
                Serial.println("[AVISO] Comando invalido.");
                break;
        }
    }
}

/**
 * @brief Inicializa os módulos e componentes do sistema.
 *
 * Executada uma única vez durante a inicialização
 * do microcontrolador.
 */
void setup() {

    Serial.begin(Configuracoes::VELOCIDADE_SERIAL);

    inicializarSensores();
    inicializarAtuadores();

    Serial.println("================================");
    Serial.println("Monitoramento Ambiental - UFLA");
    Serial.println("Sistema inicializado.");
    Serial.println("================================");
}

/**
 * @brief Coordena a execução contínua do sistema.
 *
 * Processa comandos e realiza coletas periódicas
 * sem bloquear o fluxo principal com delay().
 */
void loop() {

    processarComandosSeriais();

    const unsigned long instanteAtualMs = millis();

    if (instanteAtualMs - instanteUltimaLeituraMs >=
        Configuracoes::INTERVALO_LEITURA_MS) {

        instanteUltimaLeituraMs = instanteAtualMs;

        processarLeituraAmbiental();
    }
}
