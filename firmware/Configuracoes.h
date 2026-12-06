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
    // Alterar para 2 ao configurar o segundo dispositivo.
    constexpr uint8_t LABORATORIO_ID = 1;

    constexpr const char* NOME_LABORATORIO =
        LABORATORIO_ID == 1
            ? "Laboratorio 01"
            : "Laboratorio 02";

    static_assert(
        LABORATORIO_ID == 1 || LABORATORIO_ID == 2,
        "Identificacao de laboratorio invalida."
    );
    
    // =========================================
    // Configuracoes de comunicacao MQTT
    // =========================================

    constexpr char MQTT_SERVIDOR[] =
        "mqtt.thingsboard.cloud";

    constexpr uint16_t MQTT_PORTA = 8883;

    constexpr char MQTT_TOPICO_TELEMETRIA[] =
        "v1/devices/me/telemetry";

    constexpr char MQTT_TOPICO_ATRIBUTOS[] =
        "v1/devices/me/attributes";

    constexpr char MQTT_TOPICO_SOLICITACAO[] =
        "v1/devices/me/attributes/request/1";

    constexpr char MQTT_TOPICO_RESPOSTAS[] =
        "v1/devices/me/attributes/response/+";

    constexpr char MQTT_TOPICO_RESPOSTA[] =
        "v1/devices/me/attributes/response/1";

    // Intervalos de comunicacao.
    constexpr unsigned long
        INTERVALO_RECONEXAO_MQTT_MS = 10000;

    constexpr unsigned long
        INTERVALO_PUBLICACAO_MQTT_MS = 10000;

    constexpr unsigned long
        INTERVALO_SOLICITACAO_ATRIBUTOS_MS = 15000;

    // Parametros do cliente MQTT.
    constexpr uint16_t MQTT_TIMEOUT_SEGUNDOS = 5;

    constexpr uint16_t MQTT_KEEP_ALIVE_SEGUNDOS = 30;

    constexpr uint16_t MQTT_TAMANHO_BUFFER = 2048;

    // Sincronizacao do relogio para validacao TLS.
    constexpr char SERVIDOR_NTP_PRIMARIO[] =
        "pool.ntp.org";

    constexpr char SERVIDOR_NTP_SECUNDARIO[] =
        "time.google.com";

    constexpr unsigned long
        EPOCH_MINIMO_VALIDO = 1735689600UL;

    constexpr uint32_t TLS_TIMEOUT_SEGUNDOS = 15;

}

#endif
