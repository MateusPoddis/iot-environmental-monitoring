/**
 * @file ConexaoWiFi.h
 * @brief Interface do modulo de conectividade Wi-Fi.
 *
 * Responsavel por disponibilizar operacoes de
 * inicializacao, gerenciamento e consulta da conexao.
 */

#ifndef CONEXAO_WIFI_H
#define CONEXAO_WIFI_H

#include <Arduino.h>

/**
 * @brief Inicializa o modulo de conectividade.
 *
 * Configura o ESP32 como uma estacao Wi-Fi e
 * inicia a primeira tentativa de conexao.
 */
void inicializarConexaoWiFi();

/**
 * @brief Gerencia continuamente a conexao Wi-Fi.
 *
 * Verifica o estado atual da conexao e realiza
 * novas tentativas quando necessario.
 *
 * Deve ser chamada continuamente no loop principal.
 */
void gerenciarConexaoWiFi();

/**
 * @brief Verifica se existe uma conexao Wi-Fi ativa.
 *
 * @return true se o ESP32 estiver conectado;
 *         false caso contrario.
 */
bool estaWiFiConectado();

/**
 * @brief Retorna o endereco IP local do dispositivo.
 *
 * @return Endereco IP ou "Desconectado".
 */
String obterEnderecoIP();

/**
 * @brief Retorna a intensidade do sinal Wi-Fi.
 *
 * @return Intensidade do sinal em dBm ou zero
 *         quando nao houver conexao.
 */
int32_t obterIntensidadeSinalWiFi();

#endif