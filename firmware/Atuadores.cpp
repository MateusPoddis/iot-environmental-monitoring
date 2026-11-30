/**
 * @file Atuadores.cpp
 * @brief Implementação do controle de atuadores.
 *
 * Nesta versão, um LED representa o funcionamento
 * do ventilador do ambiente monitorado.
 */

#include <Arduino.h>

#include "Atuadores.h"
#include "Configuracoes.h"

namespace {

    // Armazena o último estado comandado do ventilador.
    bool ventiladorLigado = false;

}

void inicializarAtuadores() {

    pinMode(
        Configuracoes::PINO_LED_VENTILADOR,
        OUTPUT
    );

    definirEstadoVentilador(false);
}

void definirEstadoVentilador(bool ligado) {

    ventiladorLigado = ligado;

    digitalWrite(
        Configuracoes::PINO_LED_VENTILADOR,
        ligado ? HIGH : LOW
    );
}

bool obterEstadoVentilador() {

    return ventiladorLigado;
}