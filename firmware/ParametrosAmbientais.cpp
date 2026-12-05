/**
 * @file ParametrosAmbientais.cpp
 * @brief Gerenciamento e validacao dos limites ambientais.
 *
 * Nesta etapa, os parametros sao mantidos em memoria.
 * A persistencia sera integrada posteriormente.
 */

#include <math.h>

#include "ParametrosAmbientais.h"

namespace {

    // Limites experimentais utilizados na demonstracao.
    constexpr LimitesAmbientais LIMITES_PADRAO = {

        20.0f, 26.0f,  // Temperatura normal.
        16.0f, 30.0f,  // Temperatura de alerta.

        40.0f, 60.0f,  // Umidade normal.
        30.0f, 70.0f,  // Umidade de alerta.

        40.0f, 70.0f   // Resposta relativa do gas.

    };

    LimitesAmbientais limitesAtuais = LIMITES_PADRAO;

    /**
     * @brief Valida a ordem e a faixa dos limites.
     */
    bool validarFaixaAmbiental(
        float minimoAlerta,
        float minimoNormal,
        float maximoNormal,
        float maximoAlerta,
        float minimoPermitido,
        float maximoPermitido
    ) {

        return
            isfinite(minimoAlerta) &&
            isfinite(minimoNormal) &&
            isfinite(maximoNormal) &&
            isfinite(maximoAlerta) &&

            minimoAlerta >= minimoPermitido &&
            maximoAlerta <= maximoPermitido &&

            minimoAlerta < minimoNormal &&
            minimoNormal < maximoNormal &&
            maximoNormal < maximoAlerta;
    }

}

void inicializarParametrosAmbientais() {

    limitesAtuais = LIMITES_PADRAO;
}

const LimitesAmbientais& obterLimitesAmbientais() {

    return limitesAtuais;
}

bool validarLimitesAmbientais(
    const LimitesAmbientais& limites
) {

    const bool temperaturaValida =
        validarFaixaAmbiental(
            limites.temperaturaMinimaAlerta,
            limites.temperaturaMinimaNormal,
            limites.temperaturaMaximaNormal,
            limites.temperaturaMaximaAlerta,
            -40.0f,
            80.0f
        );

    const bool umidadeValida =
        validarFaixaAmbiental(
            limites.umidadeMinimaAlerta,
            limites.umidadeMinimaNormal,
            limites.umidadeMaximaNormal,
            limites.umidadeMaximaAlerta,
            0.0f,
            100.0f
        );

    const bool gasValido =

        isfinite(limites.gasLimiteAtencao) &&
        isfinite(limites.gasLimiteAlerta) &&

        limites.gasLimiteAtencao >= 0.0f &&
        limites.gasLimiteAlerta <= 100.0f &&

        limites.gasLimiteAtencao <
            limites.gasLimiteAlerta;

    return temperaturaValida &&
           umidadeValida &&
           gasValido;
}

bool atualizarLimitesAmbientais(
    const LimitesAmbientais& limites
) {

    if (!validarLimitesAmbientais(limites)) {
        return false;
    }

    limitesAtuais = limites;

    return true;
}
