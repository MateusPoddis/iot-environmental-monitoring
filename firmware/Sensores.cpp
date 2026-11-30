/**
 * @file Sensores.cpp
 * @brief Implementação das leituras ambientais.
 *
 * Nesta versão, temperatura e umidade são obtidas
 * pelo DHT22. A concentração de CO2 é simulada
 * até a definição do sensor físico.
 */

#include <Arduino.h>
#include <DHTesp.h>

#include "Configuracoes.h"
#include "Sensores.h"

namespace {

    DHTesp sensorTemperaturaUmidade;

    /**
     * @brief Gera uma concentração fictícia de CO2.
     *
     * Exclusivo para testes de desenvolvimento.
     * Não representa uma medição real.
     *
     * @return Concentração simulada em ppm.
     */
    int simularConcentracaoCo2() {
        return random(
            Configuracoes::CO2_MINIMO_SIMULADO_PPM,
            Configuracoes::CO2_MAXIMO_SIMULADO_PPM + 1
        );
    }

}

void inicializarSensores() {
    sensorTemperaturaUmidade.setup(
        Configuracoes::PINO_SENSOR_DHT,
        DHTesp::DHT22
    );
}

bool realizarLeituraAmbiental(DadosAmbientais& dados) {

    TempAndHumidity leitura =
        sensorTemperaturaUmidade.getTempAndHumidity();

    // Impede o processamento de leituras inválidas.
    if (isnan(leitura.temperature) ||
        isnan(leitura.humidity) ||
        leitura.humidity < 0 ||
        leitura.humidity > 100) {

        return false;
    }

    dados.temperaturaCelsius = leitura.temperature;
    dados.umidadePercentual = leitura.humidity;
    dados.concentracaoCo2Ppm = simularConcentracaoCo2();
    dados.co2Simulado = true;

    return true;
}
