/**
 * @file Sensores.cpp
 * @brief Implementacao das leituras ambientais.
 *
 * Suporta o DHT22 no ambiente simulado e o DHT11
 * no hardware fisico.
 *
 * A leitura do sensor de gas e realizada por meio
 * do conversor analogico-digital do ESP32.
 */

#include <Arduino.h>
#include <DHTesp.h>

#include "Configuracoes.h"
#include "ConfiguracaoHardware.h"
#include "Sensores.h"

namespace {

    DHTesp sensorTemperaturaUmidade;

    /**
     * @brief Realiza a leitura analogica do sensor de gas.
     *
     * Calcula a media de varias amostras para reduzir
     * pequenas oscilacoes na leitura.
     *
     * @return Valor medio obtido pelo ADC.
     */
    uint16_t realizarLeituraBrutaGas() {

        uint32_t somaAmostras = 0;

        for (
            uint8_t indiceAmostra = 0;
            indiceAmostra < Configuracoes::QUANTIDADE_AMOSTRAS_GAS;
            indiceAmostra++
        ) {

            somaAmostras += analogRead(
                Configuracoes::PINO_SENSOR_GAS
            );
        }

        return somaAmostras /
            Configuracoes::QUANTIDADE_AMOSTRAS_GAS;
    }

    /**
     * @brief Normaliza a leitura analogica do sensor.
     *
     * @param leituraBruta Valor obtido pelo ADC.
     * @return Resposta relativa entre 0 e 100.
     *
     * O resultado nao corresponde a uma concentracao
     * de gases nem a um indice oficial de qualidade do ar.
     */
    float calcularRespostaRelativaGas(
        uint16_t leituraBruta
    ) {

        const float respostaPercentual =
            static_cast<float>(leituraBruta) /
            Configuracoes::VALOR_MAXIMO_ADC * 100.0f;

        return constrain(
            respostaPercentual,
            0.0f,
            100.0f
        );
    }

}

/**
 * @brief Inicializa os sensores conforme o hardware.
 */
void inicializarSensores() {

#if MODO_SIMULACAO

    sensorTemperaturaUmidade.setup(
        Configuracoes::PINO_SENSOR_DHT,
        DHTesp::DHT22
    );

#else

    sensorTemperaturaUmidade.setup(
        Configuracoes::PINO_SENSOR_DHT,
        DHTesp::DHT11
    );

#endif

    pinMode(
        Configuracoes::PINO_SENSOR_GAS,
        INPUT
    );

    analogReadResolution(
        Configuracoes::RESOLUCAO_ADC_BITS
    );
}

/**
 * @brief Coleta e valida as medicoes ambientais.
 */
bool realizarLeituraAmbiental(DadosAmbientais& dados) {

    const TempAndHumidity leituraDHT =
        sensorTemperaturaUmidade.getTempAndHumidity();

    // Verifica se o sensor DHT retornou valores validos.
    if (
        isnan(leituraDHT.temperature) ||
        isnan(leituraDHT.humidity) ||
        leituraDHT.humidity < 0 ||
        leituraDHT.humidity > 100
    ) {

        return false;
    }

    dados.temperaturaCelsius =
        leituraDHT.temperature;

    dados.umidadePercentual =
        leituraDHT.humidity;

    dados.leituraBrutaGas =
        realizarLeituraBrutaGas();

    dados.respostaRelativaGasPercentual =
        calcularRespostaRelativaGas(
            dados.leituraBrutaGas
        );

    dados.gasSimulado =
        MODO_SIMULACAO == 1;

    return true;
}