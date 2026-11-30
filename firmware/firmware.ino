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
 * @brief Inicializa o sistema.
 * Executada uma única vez.
 */
void setup() {

    Serial.begin(Configuracoes::VELOCIDADE_SERIAL);

    inicializarSensores();

    pinMode(
        Configuracoes::PINO_LED_VENTILADOR,
        OUTPUT
    );

    digitalWrite(
        Configuracoes::PINO_LED_VENTILADOR,
        LOW
    );

    Serial.println("================================");
    Serial.println("Monitoramento Ambiental - UFLA");
    Serial.println("Sistema inicializado.");
    Serial.println("================================");
}

/**
 * @brief Coordena a execução contínua do sistema.
 *
 * Utiliza millis() em vez de delay() para evitar
 * bloquear a execução entre as coletas.
 */
void loop() {

    const unsigned long instanteAtualMs = millis();

    if (instanteAtualMs - instanteUltimaLeituraMs >=
        Configuracoes::INTERVALO_LEITURA_MS) {

        instanteUltimaLeituraMs = instanteAtualMs;

        processarLeituraAmbiental();
    }
}
