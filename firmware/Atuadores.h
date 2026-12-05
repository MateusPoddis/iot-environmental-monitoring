/**
 * @file Atuadores.h
 * @brief Interface do modulo de sinalizacao ambiental.
 *
 * Disponibiliza operacoes para controlar os LEDs
 * indicadores das condicoes ambientais.
 */

#ifndef ATUADORES_H
#define ATUADORES_H

#include <Arduino.h>

/**
 * @enum EstadoSinalizacao
 * @brief Estados possiveis da sinalizacao visual.
 */
enum class EstadoSinalizacao : uint8_t {

    DESLIGADO,
    NORMAL,
    ATENCAO,
    ALERTA,
    FALHA_SENSOR

};

/**
 * @brief Inicializa os LEDs indicadores.
 *
 * Todos os LEDs sao inicialmente desligados.
 */
void inicializarAtuadores();

/**
 * @brief Atualiza o estado da sinalizacao ambiental.
 *
 * @param estado Novo estado dos LEDs indicadores.
 */
void definirEstadoSinalizacao(
    EstadoSinalizacao estado
);

/**
 * @brief Consulta o estado atual da sinalizacao.
 *
 * @return Ultimo estado aplicado aos LEDs.
 */
EstadoSinalizacao obterEstadoSinalizacao();

/**
 * @brief Retorna a descricao textual de um estado.
 *
 * @param estado Estado que sera convertido.
 * @return Descricao textual correspondente.
 */
const char* obterDescricaoSinalizacao(
    EstadoSinalizacao estado
);

#endif
