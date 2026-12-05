/**
 * @file ParametrosAmbientais.h
 * @brief Interface do gerenciamento dos limites ambientais.
 */

#ifndef PARAMETROS_AMBIENTAIS_H
#define PARAMETROS_AMBIENTAIS_H

/**
 * @struct LimitesAmbientais
 * @brief Parametros utilizados na classificacao ambiental.
 */
struct LimitesAmbientais {

    float temperaturaMinimaNormal;
    float temperaturaMaximaNormal;

    float temperaturaMinimaAlerta;
    float temperaturaMaximaAlerta;

    float umidadeMinimaNormal;
    float umidadeMaximaNormal;

    float umidadeMinimaAlerta;
    float umidadeMaximaAlerta;

    float gasLimiteAtencao;
    float gasLimiteAlerta;

};

/**
 * @brief Inicializa os parametros ambientais.
 */
void inicializarParametrosAmbientais();

/**
 * @brief Retorna os limites ambientais vigentes.
 */
const LimitesAmbientais& obterLimitesAmbientais();

/**
 * @brief Valida um conjunto de limites ambientais.
 *
 * @param limites Parametros que serao validados.
 * @return true quando os limites forem validos.
 */
bool validarLimitesAmbientais(
    const LimitesAmbientais& limites
);

/**
 * @brief Atualiza os limites vigentes.
 *
 * Configuracoes invalidas sao rejeitadas.
 *
 * @param limites Novos limites ambientais.
 * @return true quando a atualizacao for aceita.
 */
bool atualizarLimitesAmbientais(
    const LimitesAmbientais& limites
);

#endif
