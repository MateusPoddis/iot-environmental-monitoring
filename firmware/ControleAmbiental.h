/**
 * @file ControleAmbiental.h
 * @brief Interface das regras de classificacao ambiental.
 */

#ifndef CONTROLE_AMBIENTAL_H
#define CONTROLE_AMBIENTAL_H

#include "Sensores.h"
#include "Atuadores.h"

/**
 * @brief Classifica as condicoes ambientais.
 *
 * Utiliza os limites ambientais vigentes e considera
 * a condicao de maior gravidade entre as medicoes.
 *
 * @param dados Medicoes ambientais coletadas.
 * @return Estado correspondente as condicoes medidas.
 */
EstadoSinalizacao classificarCondicaoAmbiental(
    const DadosAmbientais& dados
);

/**
 * @brief Classifica o ambiente e atualiza os LEDs.
 *
 * @param dados Medicoes ambientais coletadas.
 */
void processarControleAutomatico(
    const DadosAmbientais& dados
);

#endif
