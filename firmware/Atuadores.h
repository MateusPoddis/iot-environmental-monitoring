/**
 * @file Atuadores.h
 * @brief Interface do módulo de controle de atuadores.
 *
 * Disponibiliza funções para inicialização,
 * acionamento e consulta do estado dos dispositivos.
 */

#ifndef ATUADORES_H
#define ATUADORES_H

/**
 * @brief Inicializa os atuadores do sistema.
 *
 * Todos os dispositivos são inicializados
 * no estado desligado.
 */
void inicializarAtuadores();

/**
 * @brief Define o estado de funcionamento do ventilador.
 *
 * @param ligado true para ligar;
 *               false para desligar.
 */
void definirEstadoVentilador(bool ligado);

/**
 * @brief Consulta o estado atual do ventilador.
 *
 * @return true se estiver ligado;
 *         false se estiver desligado.
 */
bool obterEstadoVentilador();

#endif