/**
 * @file DisplayOLED.h
 * @brief Interface do modulo de exibicao local.
 *
 * Responsavel por apresentar as medicoes ambientais,
 * o estado da sinalizacao e a conectividade do sistema.
 */

#ifndef DISPLAY_OLED_H
#define DISPLAY_OLED_H

#include "Sensores.h"

/**
 * @brief Inicializa o display OLED.
 *
 * Configura a comunicacao I2C e prepara o display
 * para apresentar as informacoes do sistema.
 *
 * @return true quando a inicializacao for bem-sucedida.
 */
bool inicializarDisplayOLED();

/**
 * @brief Atualiza os dados ambientais armazenados.
 *
 * @param dados Ultimas medicoes ambientais coletadas.
 */
void atualizarDadosDisplay(
    const DadosAmbientais& dados
);

/**
 * @brief Informa ao display uma falha de medicao.
 *
 * Impede a exibicao de medicoes antigas como atuais.
 */
void informarFalhaDisplay();

/**
 * @brief Gerencia a atualizacao e alternancia das telas.
 *
 * Deve ser executada continuamente no loop principal.
 */
void gerenciarDisplayOLED();

/**
 * @brief Ativa ou desativa a exibicao do display.
 *
 * @param ativo Estado desejado do display.
 */
void definirDisplayAtivo(bool ativo);

/**
 * @brief Consulta o estado de ativacao do display.
 *
 * @return true quando o display estiver disponivel
 *         e ativo.
 */
bool obterEstadoDisplay();

#endif
