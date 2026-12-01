/**
 * @file Sensores.h
 * @brief Interface do modulo de sensores ambientais.
 */

#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>

/**
 * @struct DadosAmbientais
 * @brief Armazena as medicoes de uma coleta ambiental.
 */
struct DadosAmbientais {

    // Temperatura em graus Celsius.
    float temperaturaCelsius;

    // Umidade relativa do ar em porcentagem.
    float umidadePercentual;

    // Leitura bruta do conversor analogico-digital.
    uint16_t leituraBrutaGas;

    // Resposta do sensor normalizada entre 0 e 100.
    // Nao representa concentracao de gases ou AQI.
    float respostaRelativaGasPercentual;

    // Identifica se a leitura de gas e simulada.
    bool gasSimulado;
};

/**
 * @brief Inicializa os sensores ambientais.
 */
void inicializarSensores();

/**
 * @brief Realiza uma nova coleta de dados ambientais.
 *
 * @param dados Estrutura que recebera as medicoes.
 * @return true quando a coleta for valida;
 *         false quando houver falha na leitura DHT.
 */
bool realizarLeituraAmbiental(DadosAmbientais& dados);

#endif