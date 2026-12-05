/**
 * @file ParametrosAmbientais.cpp
 * @brief Gerenciamento e persistencia dos limites ambientais.
 *
 * Valida os parametros recebidos, armazena os limites
 * na memoria nao volatil e recupera as configuracoes
 * durante a inicializacao do dispositivo.
 */

#include <Arduino.h>
#include <Preferences.h>
#include <math.h>

#include "ParametrosAmbientais.h"

namespace {

    // Limites experimentais iniciais.
    constexpr LimitesAmbientais LIMITES_PADRAO = {

        20.0f, 26.0f,
        16.0f, 30.0f,

        40.0f, 60.0f,
        30.0f, 70.0f,

        40.0f, 70.0f

    };

    LimitesAmbientais limitesAtuais = LIMITES_PADRAO;

    // Armazenamento nao volatil.
    Preferences armazenamento;

    constexpr char NAMESPACE_MEMORIA[] = "ambiental";
    constexpr char CHAVE_LIMITES[] = "limites_v1";

    /**
     * @brief Valida a ordem e os extremos de uma faixa.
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

    /**
     * @brief Verifica se dois conjuntos sao iguais.
     *
     * Evita gravacoes desnecessarias na memoria flash.
     */
    bool limitesIguais(
        const LimitesAmbientais& a,
        const LimitesAmbientais& b
    ) {

        return
            a.temperaturaMinimaNormal ==
                b.temperaturaMinimaNormal &&

            a.temperaturaMaximaNormal ==
                b.temperaturaMaximaNormal &&

            a.temperaturaMinimaAlerta ==
                b.temperaturaMinimaAlerta &&

            a.temperaturaMaximaAlerta ==
                b.temperaturaMaximaAlerta &&

            a.umidadeMinimaNormal ==
                b.umidadeMinimaNormal &&

            a.umidadeMaximaNormal ==
                b.umidadeMaximaNormal &&

            a.umidadeMinimaAlerta ==
                b.umidadeMinimaAlerta &&

            a.umidadeMaximaAlerta ==
                b.umidadeMaximaAlerta &&

            a.gasLimiteAtencao ==
                b.gasLimiteAtencao &&

            a.gasLimiteAlerta ==
                b.gasLimiteAlerta;
    }

    /**
     * @brief Recupera os limites armazenados.
     */
    bool carregarLimitesMemoria(
        LimitesAmbientais& limites
    ) {

        if (!armazenamento.begin(
                NAMESPACE_MEMORIA,
                true
            )) {

            return false;
        }

        bool leituraValida = false;

        if (
            armazenamento.getBytesLength(
                CHAVE_LIMITES
            ) == sizeof(LimitesAmbientais)
        ) {

            const size_t quantidadeLida =
                armazenamento.getBytes(
                    CHAVE_LIMITES,
                    &limites,
                    sizeof(LimitesAmbientais)
                );

            leituraValida =
                quantidadeLida ==
                    sizeof(LimitesAmbientais) &&

                validarLimitesAmbientais(limites);
        }

        armazenamento.end();

        return leituraValida;
    }

    /**
     * @brief Grava os limites na memoria nao volatil.
     */
    bool salvarLimitesMemoria(
        const LimitesAmbientais& limites
    ) {

        if (!armazenamento.begin(
                NAMESPACE_MEMORIA,
                false
            )) {

            return false;
        }

        const size_t quantidadeGravada =
            armazenamento.putBytes(
                CHAVE_LIMITES,
                &limites,
                sizeof(LimitesAmbientais)
            );

        armazenamento.end();

        return quantidadeGravada ==
            sizeof(LimitesAmbientais);
    }

}

void inicializarParametrosAmbientais() {

    LimitesAmbientais limitesRecuperados{};

    if (carregarLimitesMemoria(limitesRecuperados)) {

        limitesAtuais = limitesRecuperados;

        Serial.println(
            "[PARAMETROS] Limites recuperados da memoria."
        );

    } else {

        limitesAtuais = LIMITES_PADRAO;

        Serial.println(
            "[PARAMETROS] Utilizando limites padrao."
        );
    }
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

        Serial.println(
            "[PARAMETROS] Configuracao invalida."
        );

        return false;
    }

    // Nao grava novamente configuracoes identicas.
    if (limitesIguais(limitesAtuais, limites)) {

        return true;
    }

    // Mantem a configuracao anterior se a gravacao falhar.
    if (!salvarLimitesMemoria(limites)) {

        Serial.println(
            "[PARAMETROS] Falha ao salvar limites."
        );

        return false;
    }

    limitesAtuais = limites;

    Serial.println(
        "[PARAMETROS] Novos limites aplicados e salvos."
    );

    return true;
}