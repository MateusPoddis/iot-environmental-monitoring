/**
 * @file Configuracoes.h
 * @brief Configuracoes gerais do sistema IoT.
 *
 * Centraliza parametros de execucao, intervalos
 * de coleta e configuracoes dos sensores.
 */

#ifndef CONFIGURACOES_H
#define CONFIGURACOES_H

#include <Arduino.h>

#include "ConfiguracaoHardware.h"

namespace Configuracoes {

    // Pinos definidos conforme o hardware selecionado.
    constexpr uint8_t PINO_SENSOR_DHT =
        Hardware::PINO_SENSOR_DHT;

    constexpr uint8_t PINO_SENSOR_GAS =
        Hardware::PINO_SENSOR_GAS;

    constexpr uint8_t PINO_LED_VENTILADOR =
        Hardware::PINO_LED_VENTILADOR;

    // Configuracoes de execucao.
    constexpr unsigned long INTERVALO_LEITURA_MS = 5000;
    constexpr unsigned long VELOCIDADE_SERIAL = 115200;

    // Configuracoes da conversao analogico-digital.
    constexpr uint8_t RESOLUCAO_ADC_BITS = 12;
    constexpr uint16_t VALOR_MINIMO_ADC = 0;

    constexpr uint16_t VALOR_MAXIMO_ADC =
        (1UL << RESOLUCAO_ADC_BITS) - 1;

    // Quantidade de amostras utilizadas para reduzir
    // pequenas variacoes na leitura do sensor de gas.
    constexpr uint8_t QUANTIDADE_AMOSTRAS_GAS = 10;

}

#endif