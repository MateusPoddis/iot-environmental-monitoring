/**
 * @file Sensores.h
 * @brief Interface do módulo de sensores ambientais.
 */

#ifndef SENSORES_H
#define SENSORES_H

/**
 * @struct DadosAmbientais
 * @brief Armazena as medições de uma coleta ambiental.
 */
struct DadosAmbientais {
    float temperaturaCelsius;
    float umidadePercentual;
    int concentracaoCo2Ppm;
    bool co2Simulado;
};

/**
 * @brief Inicializa os sensores ambientais.
 */
void inicializarSensores();

/**
 * @brief Realiza uma nova coleta de dados ambientais.
 *
 * @param dados Estrutura que receberá as medições.
 * @return true quando a leitura for válida;
 *         false quando houver falha.
 */
bool realizarLeituraAmbiental(DadosAmbientais& dados);

#endif
