/**
 * @file ControleAmbiental.cpp
 * @brief Implementacao das regras de automacao ambiental.
 */

#include <math.h>

#include "ControleAmbiental.h"
#include "ParametrosAmbientais.h"

EstadoSinalizacao classificarCondicaoAmbiental(
    const DadosAmbientais& dados
) {

    const LimitesAmbientais& limites =
        obterLimitesAmbientais();

    // Impede classificacoes com medicoes invalidas.
    if (

        !isfinite(dados.temperaturaCelsius) ||
        !isfinite(dados.umidadePercentual) ||
        !isfinite(dados.respostaRelativaGasPercentual) ||

        dados.umidadePercentual < 0.0f ||
        dados.umidadePercentual > 100.0f ||

        dados.respostaRelativaGasPercentual < 0.0f ||
        dados.respostaRelativaGasPercentual > 100.0f

    ) {

        return EstadoSinalizacao::FALHA_SENSOR;
    }

    // Verifica primeiramente as condicoes de alerta.
    const bool temperaturaEmAlerta =

        dados.temperaturaCelsius <
            limites.temperaturaMinimaAlerta ||

        dados.temperaturaCelsius >
            limites.temperaturaMaximaAlerta;

    const bool umidadeEmAlerta =

        dados.umidadePercentual <
            limites.umidadeMinimaAlerta ||

        dados.umidadePercentual >
            limites.umidadeMaximaAlerta;

    const bool gasEmAlerta =

        dados.respostaRelativaGasPercentual >=
            limites.gasLimiteAlerta;

    if (

        temperaturaEmAlerta ||
        umidadeEmAlerta ||
        gasEmAlerta

    ) {

        return EstadoSinalizacao::ALERTA;
    }

    // Verifica condicoes fora da faixa normal.
    const bool temperaturaEmAtencao =

        dados.temperaturaCelsius <
            limites.temperaturaMinimaNormal ||

        dados.temperaturaCelsius >
            limites.temperaturaMaximaNormal;

    const bool umidadeEmAtencao =

        dados.umidadePercentual <
            limites.umidadeMinimaNormal ||

        dados.umidadePercentual >
            limites.umidadeMaximaNormal;

    const bool gasEmAtencao =

        dados.respostaRelativaGasPercentual >=
            limites.gasLimiteAtencao;

    if (

        temperaturaEmAtencao ||
        umidadeEmAtencao ||
        gasEmAtencao

    ) {

        return EstadoSinalizacao::ATENCAO;
    }

    // Todas as medicoes estao na faixa normal.
    return EstadoSinalizacao::NORMAL;
}

void processarControleAutomatico(
    const DadosAmbientais& dados
) {

    const EstadoSinalizacao estadoAmbiental =
        classificarCondicaoAmbiental(dados);

    definirEstadoSinalizacao(estadoAmbiental);
}
