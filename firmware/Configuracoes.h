/**
 * @file Configuracoes.h
 * @brief Configuracoes gerais do sistema IoT.
 *
 * Centraliza parametros de execucao, intervalos
 * de coleta, configuracoes dos sensores e
 * parametros de conectividade Wi-Fi.
 */

#ifndef CONFIGURACOES_H
#define CONFIGURACOES_H

#include <Arduino.h>

#include "ConfiguracaoHardware.h"

namespace Configuracoes {

    // =========================================
    // Configuracoes dos pinos
    // =========================================

    constexpr uint8_t PINO_SENSOR_DHT =
        Hardware::PINO_SENSOR_DHT;

    constexpr uint8_t PINO_SENSOR_GAS =
        Hardware::PINO_SENSOR_GAS;

    constexpr uint8_t PINO_LED_VENTILADOR =
        Hardware::PINO_LED_VENTILADOR;


    // =========================================
    // Configuracoes de execucao
    // =========================================

    constexpr unsigned long INTERVALO_LEITURA_MS = 5000;

    constexpr unsigned long VELOCIDADE_SERIAL = 115200;


    // =========================================
    // Configuracoes do sensor de gas
    // =========================================

    // Resolucao do conversor analogico-digital.
    constexpr uint8_t RESOLUCAO_ADC_BITS = 12;

    constexpr uint16_t VALOR_MINIMO_ADC = 0;

    constexpr uint16_t VALOR_MAXIMO_ADC =
        (1UL << RESOLUCAO_ADC_BITS) - 1;

    // Quantidade de amostras utilizadas para
    // calcular a media das leituras analogicas.
    constexpr uint8_t QUANTIDADE_AMOSTRAS_GAS = 10;


    // =========================================
    // Configuracoes de conectividade Wi-Fi
    // =========================================

    // Tempo maximo permitido para uma tentativa
    // de conexao com a rede Wi-Fi.
    constexpr unsigned long
        TEMPO_LIMITE_CONEXAO_WIFI_MS = 15000;

    // Intervalo de espera entre novas
    // tentativas de conexao.
    constexpr unsigned long
        INTERVALO_RECONEXAO_WIFI_MS = 10000;

}

#endif