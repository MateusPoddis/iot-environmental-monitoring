/**
 * @file Configuracoes.h
 * @brief Configurações gerais do sistema IoT.
 *
 * Centraliza os pinos, intervalos de leitura e
 * parâmetros utilizados pelo firmware.
 */

#ifndef CONFIGURACOES_H
#define CONFIGURACOES_H

#include <Arduino.h>

namespace Configuracoes {

    // Pinos utilizados pelos componentes.
    constexpr uint8_t PINO_SENSOR_DHT = 15;
    constexpr uint8_t PINO_LED_VENTILADOR = 2;

    // Configurações de execução.
    constexpr unsigned long INTERVALO_LEITURA_MS = 5000;
    constexpr unsigned long VELOCIDADE_SERIAL = 115200;

    // Faixas ilustrativas para simulação de CO2.
    constexpr int CO2_MINIMO_SIMULADO_PPM = 400;
    constexpr int CO2_MAXIMO_SIMULADO_PPM = 1500;

}

#endif
