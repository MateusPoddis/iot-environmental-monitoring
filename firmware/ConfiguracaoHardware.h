/**
 * @file ConfiguracaoHardware.h
 * @brief Configuracoes especificas do hardware.
 *
 * Permite executar o mesmo firmware em diferentes
 * ambientes, mantendo independentes as configuracoes
 * dos componentes fisicos e simulados.
 */

#ifndef CONFIGURACAO_HARDWARE_H
#define CONFIGURACAO_HARDWARE_H

#include <Arduino.h>

// 1: Simulacao no Wokwi.
// 0: Hardware fisico Heltec WiFi LoRa 32 V2.
#define MODO_SIMULACAO 0

namespace Hardware {

#if MODO_SIMULACAO

    // Configuracoes do circuito virtual.
    constexpr uint8_t PINO_SENSOR_DHT = 15;
    constexpr uint8_t PINO_SENSOR_GAS = 36;
    constexpr uint8_t PINO_LED_VENTILADOR = 2;

    constexpr char MODELO_PLACA[] = "ESP32 Virtual";
    constexpr char MODELO_SENSOR_DHT[] = "DHT22";

#else

    // Configuracoes da placa Heltec WiFi LoRa 32 V2.
    constexpr uint8_t PINO_SENSOR_DHT = 13;
    constexpr uint8_t PINO_SENSOR_GAS = 36;
    constexpr uint8_t PINO_LED_VENTILADOR = 25;

    constexpr char MODELO_PLACA[] = "Heltec LoRa V2";
    constexpr char MODELO_SENSOR_DHT[] = "DHT11";

#endif

}

#endif