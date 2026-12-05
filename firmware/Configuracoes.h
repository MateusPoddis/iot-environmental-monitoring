/**
 * @file Configuracoes.h
 * @brief Configuracoes gerais do sistema IoT.
 *
 * Centraliza parametros de execucao, leitura
 * dos sensores e conectividade.
 */

#ifndef CONFIGURACOES_H
#define CONFIGURACOES_H

#include <Arduino.h>

#include "ConfiguracaoHardware.h"

namespace Configuracoes {

    // =========================================
    // Pinos dos sensores
    // =========================================

    constexpr uint8_t PINO_SENSOR_DHT =
        Hardware::PINO_SENSOR_DHT;

    constexpr uint8_t PINO_SENSOR_GAS =
        Hardware::PINO_SENSOR_GAS;

    // =========================================
    // Pinos dos atuadores
    // =========================================

    constexpr uint8_t PINO_LED_VERDE =
        Hardware::PINO_LED_VERDE;

    constexpr uint8_t PINO_LED_AMARELO =
        Hardware::PINO_LED_AMARELO;

    constexpr uint8_t PINO_LED_VERMELHO =
        Hardware::PINO_LED_VERMELHO;

    // =========================================
    // Configuracoes de execucao
    // =========================================

    constexpr unsigned long
        INTERVALO_LEITURA_MS = 5000;

    constexpr unsigned long
        VELOCIDADE_SERIAL = 115200;

    // =========================================
    // Configuracoes do sensor de gas
    // =========================================

    constexpr uint8_t RESOLUCAO_ADC_BITS = 12;

    constexpr uint16_t VALOR_MINIMO_ADC = 0;

    constexpr uint16_t VALOR_MAXIMO_ADC =
        (1UL << RESOLUCAO_ADC_BITS) - 1;

    constexpr uint8_t QUANTIDADE_AMOSTRAS_GAS = 10;

    // =========================================
    // Configuracoes Wi-Fi
    // =========================================

    constexpr unsigned long
        TEMPO_LIMITE_CONEXAO_WIFI_MS = 15000;

    constexpr unsigned long
        INTERVALO_RECONEXAO_WIFI_MS = 10000;
    
    // =========================================
    // Configuracoes do display OLED
    // =========================================

    // Intervalo entre atualizacoes do display.
    constexpr unsigned long
        INTERVALO_ATUALIZACAO_DISPLAY_MS = 1000;

    // Intervalo entre alternancias de telas.
    constexpr unsigned long
        INTERVALO_ALTERNANCIA_DISPLAY_MS = 5000;

    // Identificacao do laboratorio monitorado.
    constexpr char NOME_LABORATORIO[] =
        "Laboratorio 01";

}

#endif
