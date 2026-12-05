/**
 * @file Atuadores.cpp
 * @brief Implementacao do controle dos LEDs.
 *
 * Cada LED representa um nivel de sinalizacao.
 * O modulo nao decide a classificacao ambiental,
 * apenas executa o estado solicitado.
 */

#include <Arduino.h>

#include "Atuadores.h"
#include "Configuracoes.h"

namespace {

    // Ultimo estado aplicado aos indicadores.
    EstadoSinalizacao estadoAtualSinalizacao =
        EstadoSinalizacao::DESLIGADO;

    /**
     * @brief Desliga todos os LEDs indicadores.
     */
    void desligarTodosLeds() {

        digitalWrite(
            Configuracoes::PINO_LED_VERDE,
            LOW
        );

        digitalWrite(
            Configuracoes::PINO_LED_AMARELO,
            LOW
        );

        digitalWrite(
            Configuracoes::PINO_LED_VERMELHO,
            LOW
        );
    }

}

void inicializarAtuadores() {

    pinMode(
        Configuracoes::PINO_LED_VERDE,
        OUTPUT
    );

    pinMode(
        Configuracoes::PINO_LED_AMARELO,
        OUTPUT
    );

    pinMode(
        Configuracoes::PINO_LED_VERMELHO,
        OUTPUT
    );

    definirEstadoSinalizacao(
        EstadoSinalizacao::DESLIGADO
    );
}

void definirEstadoSinalizacao(
    EstadoSinalizacao estado
) {

    // Garante que os estados nao se sobreponham.
    desligarTodosLeds();

    switch (estado) {

        case EstadoSinalizacao::NORMAL:

            digitalWrite(
                Configuracoes::PINO_LED_VERDE,
                HIGH
            );

            break;

        case EstadoSinalizacao::ATENCAO:

            digitalWrite(
                Configuracoes::PINO_LED_AMARELO,
                HIGH
            );

            break;

        case EstadoSinalizacao::ALERTA:

            digitalWrite(
                Configuracoes::PINO_LED_VERMELHO,
                HIGH
            );

            break;

        case EstadoSinalizacao::FALHA_SENSOR:

            // Amarelo e vermelho simultaneamente
            // representam falha de medicao.
            digitalWrite(
                Configuracoes::PINO_LED_AMARELO,
                HIGH
            );

            digitalWrite(
                Configuracoes::PINO_LED_VERMELHO,
                HIGH
            );

            break;

        case EstadoSinalizacao::DESLIGADO:

            break;

        default:

            estado = EstadoSinalizacao::DESLIGADO;

            break;
    }

    estadoAtualSinalizacao = estado;
}

EstadoSinalizacao obterEstadoSinalizacao() {

    return estadoAtualSinalizacao;
}

const char* obterDescricaoSinalizacao(
    EstadoSinalizacao estado
) {

    switch (estado) {

        case EstadoSinalizacao::NORMAL:
            return "NORMAL";

        case EstadoSinalizacao::ATENCAO:
            return "ATENCAO";

        case EstadoSinalizacao::ALERTA:
            return "ALERTA";

        case EstadoSinalizacao::FALHA_SENSOR:
            return "FALHA_SENSOR";

        case EstadoSinalizacao::DESLIGADO:
            return "DESLIGADO";

        default:
            return "DESCONHECIDO";
    }
}
