/**
 * @file ConexaoWiFi.cpp
 * @brief Implementacao do gerenciamento Wi-Fi.
 *
 * Utiliza uma maquina de estados para controlar
 * tentativas de conexao e reconexao sem bloquear
 * continuamente a execucao do firmware.
 */

#include <Arduino.h>
#include <WiFi.h>

#include "ConexaoWiFi.h"
#include "Configuracoes.h"
#include "Credenciais.h"

namespace {

    /**
     * @enum EstadoConexaoWiFi
     * @brief Estados possiveis da conexao.
     */
    enum class EstadoConexaoWiFi {
        DESCONECTADO,
        CONECTANDO,
        CONECTADO,
        AGUARDANDO_RECONEXAO
    };

    EstadoConexaoWiFi estadoAtualConexao =
        EstadoConexaoWiFi::DESCONECTADO;

    // Instante de inicio da tentativa atual.
    unsigned long instanteInicioTentativaMs = 0;

    // Instante em que a espera por reconexao iniciou.
    unsigned long instanteInicioEsperaMs = 0;

    /**
     * @brief Inicia uma tentativa de conexao Wi-Fi.
     *
     * A conclusao da conexao sera verificada
     * posteriormente pela maquina de estados.
     */
    void iniciarTentativaConexao() {

        Serial.printf(
            "[WIFI] Conectando a rede: %s\n",
            Credenciais::WIFI_SSID
        );

        WiFi.begin(
            Credenciais::WIFI_SSID,
            Credenciais::WIFI_SENHA,
            Credenciais::WIFI_CANAL
        );

        instanteInicioTentativaMs = millis();

        estadoAtualConexao =
            EstadoConexaoWiFi::CONECTANDO;
    }

    /**
     * @brief Registra uma conexao bem-sucedida.
     */
    void registrarConexaoEstabelecida() {

        estadoAtualConexao =
            EstadoConexaoWiFi::CONECTADO;

        Serial.println(
            "[WIFI] Conexao estabelecida."
        );

        Serial.printf(
            "[WIFI] Endereco IP: %s\n",
            WiFi.localIP().toString().c_str()
        );

        Serial.printf(
            "[WIFI] Intensidade do sinal: %ld dBm\n",
            static_cast<long>(WiFi.RSSI())
        );
    }

    /**
     * @brief Encerra a tentativa atual e agenda
     * uma nova tentativa de conexao.
     */
    void aguardarNovaTentativa() {

        WiFi.disconnect();

        instanteInicioEsperaMs = millis();

        estadoAtualConexao =
            EstadoConexaoWiFi::AGUARDANDO_RECONEXAO;

        Serial.println(
            "[WIFI] Aguardando nova tentativa."
        );
    }

}

void inicializarConexaoWiFi() {

    // Configura o ESP32 como cliente de uma rede.
    WiFi.mode(WIFI_STA);

    // A reconexao sera gerenciada pelo nosso modulo.
    WiFi.setAutoReconnect(false);

    iniciarTentativaConexao();
}

void gerenciarConexaoWiFi() {

    const unsigned long instanteAtualMs = millis();

    switch (estadoAtualConexao) {

        case EstadoConexaoWiFi::DESCONECTADO:

            iniciarTentativaConexao();

            break;

        case EstadoConexaoWiFi::CONECTANDO:

            if (estaWiFiConectado()) {

                registrarConexaoEstabelecida();

            } else if (
                instanteAtualMs - instanteInicioTentativaMs >=
                Configuracoes::TEMPO_LIMITE_CONEXAO_WIFI_MS
            ) {

                Serial.println(
                    "[WIFI] Tempo limite de conexao atingido."
                );

                aguardarNovaTentativa();
            }

            break;

        case EstadoConexaoWiFi::CONECTADO:

            if (!estaWiFiConectado()) {

                Serial.println(
                    "[WIFI] Conexao perdida."
                );

                aguardarNovaTentativa();
            }

            break;

        case EstadoConexaoWiFi::AGUARDANDO_RECONEXAO:

            if (
                instanteAtualMs - instanteInicioEsperaMs >=
                Configuracoes::INTERVALO_RECONEXAO_WIFI_MS
            ) {

                iniciarTentativaConexao();
            }

            break;
    }
}

bool estaWiFiConectado() {

    return WiFi.status() == WL_CONNECTED;
}

String obterEnderecoIP() {

    if (!estaWiFiConectado()) {
        return "Desconectado";
    }

    return WiFi.localIP().toString();
}

int32_t obterIntensidadeSinalWiFi() {

    if (!estaWiFiConectado()) {
        return 0;
    }

    return WiFi.RSSI();
}