/**
 * @file ConfiguracaoHardware.h
 * @brief Configuracoes especificas do hardware.
 *
 * Centraliza a pinagem e as caracteristicas dos
 * componentes fisicos e simulados.
 */

#ifndef CONFIGURACAO_HARDWARE_H
#define CONFIGURACAO_HARDWARE_H

#include <Arduino.h>

// 1: Simulacao no Wokwi.
// 0: Hardware fisico Heltec WiFi LoRa 32 V2.
#define MODO_SIMULACAO 0

namespace Hardware {

    // Pinos dos sensores ambientais.
    constexpr uint8_t PINO_SENSOR_DHT = 13;
    constexpr uint8_t PINO_SENSOR_GAS = 36;

    // Pinos dos LEDs de sinalizacao ambiental.
    constexpr uint8_t PINO_LED_VERDE = 17;
    constexpr uint8_t PINO_LED_AMARELO = 22;
    constexpr uint8_t PINO_LED_VERMELHO = 23;

    // Configuracoes do display OLED.
    constexpr uint8_t PINO_OLED_SDA = 4;
    constexpr uint8_t PINO_OLED_SCL = 15;

    constexpr uint8_t ENDERECO_OLED = 0x3C;
    constexpr uint8_t LARGURA_OLED = 128;
    constexpr uint8_t ALTURA_OLED = 64;

#if MODO_SIMULACAO

    // O display virtual nao possui pino de reset.
    constexpr int8_t PINO_OLED_RESET = -1;

    constexpr char MODELO_PLACA[] =
        "ESP32 Virtual";

    constexpr char MODELO_SENSOR_DHT[] =
        "DHT22";

#else

    // Reset do display integrado da Heltec V2.
    constexpr int8_t PINO_OLED_RESET = 16;

    constexpr char MODELO_PLACA[] =
        "Heltec LoRa V2";

    constexpr char MODELO_SENSOR_DHT[] =
        "DHT11";

#endif

}

#endif
