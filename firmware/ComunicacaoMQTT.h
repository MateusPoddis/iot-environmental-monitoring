/**
 * @file ComunicacaoMQTT.h
 * @brief Interface do modulo de comunicacao com o ThingsBoard.
 */

#ifndef COMUNICACAO_MQTT_H
#define COMUNICACAO_MQTT_H

#include "Sensores.h"

/**
 * @brief Inicializa o cliente MQTT e o transporte TLS.
 */
void inicializarComunicacaoMQTT();

/**
 * @brief Gerencia a conexao e as mensagens recebidas.
 *
 * Deve ser executada continuamente no loop principal.
 */
void gerenciarComunicacaoMQTT();

/**
 * @brief Consulta o estado da conexao MQTT.
 *
 * @return true quando conectado.
 */
bool estaMQTTConectado();

/**
 * @brief Publica as medicoes e o estado ambiental.
 *
 * @param dados Ultimas medicoes coletadas.
 * @param medicaoValida Indica a validade das medicoes.
 * @return true quando a mensagem e enviada pelo cliente.
 */
bool publicarDadosAmbientais(
    const DadosAmbientais& dados,
    bool medicaoValida
);

#endif
