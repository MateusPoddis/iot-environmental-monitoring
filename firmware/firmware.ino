/**
 * @file firmware.ino
 * @brief Firmware do sistema de monitoramento ambiental.
 *
 * Projeto: Campus Inteligente - UFLA
 * Disciplina: Internet das Coisas
 *
 * Responsabilidades:
 * - Inicializar os modulos do sistema.
 * - Coordenar as medicoes ambientais.
 * - Executar a classificacao automatica.
 * - Atualizar os indicadores luminosos.
 * - Gerenciar a conectividade Wi-Fi.
 */

#include <Arduino.h>

#include "Configuracoes.h"
#include "ConfiguracaoHardware.h"
#include "Sensores.h"
#include "Atuadores.h"
#include "ConexaoWiFi.h"
#include "ParametrosAmbientais.h"
#include "ControleAmbiental.h"

namespace {

    // Instante da ultima coleta ambiental.
    unsigned long instanteUltimaLeituraMs = 0;

}

/**
 * @brief Exibe as medicoes e o estado do sistema.
 *
 * @param dados Medicoes ambientais coletadas.
 */
void exibirDadosAmbientais(
    const DadosAmbientais& dados
) {

    Serial.println("--------------------------------");

    Serial.printf(
        "Temperatura: %.1f C\n",
        dados.temperaturaCelsius
    );

    Serial.printf(
        "Umidade: %.1f %%\n",
        dados.umidadePercentual
    );

    Serial.printf(
        "Leitura bruta de gas: %u\n",
        static_cast<unsigned int>(
            dados.leituraBrutaGas
        )
    );

    Serial.printf(
        "Resposta relativa de gas: %.1f %% (%s)\n",
        dados.respostaRelativaGasPercentual,
        dados.gasSimulado ? "simulado" : "real"
    );

    Serial.printf(
        "Estado ambiental: %s\n",
        obterDescricaoSinalizacao(
            obterEstadoSinalizacao()
        )
    );

    Serial.printf(
        "Wi-Fi: %s\n",
        estaWiFiConectado()
            ? "Conectado"
            : "Desconectado"
    );

    if (estaWiFiConectado()) {

        Serial.printf(
            "Intensidade do sinal: %ld dBm\n",
            static_cast<long>(
                obterIntensidadeSinalWiFi()
            )
        );
    }

    Serial.println("--------------------------------");
}

/**
 * @brief Executa uma nova coleta ambiental.
 *
 * Em caso de falha, atualiza a sinalizacao
 * para indicar indisponibilidade das medicoes.
 */
void processarLeituraAmbiental() {

    DadosAmbientais dadosAmbientais{};

    if (!realizarLeituraAmbiental(dadosAmbientais)) {

        definirEstadoSinalizacao(
            EstadoSinalizacao::FALHA_SENSOR
        );

        Serial.println(
            "[ERRO] Falha na leitura dos sensores."
        );

        return;
    }

    // Classifica o ambiente e atualiza os LEDs.
    processarControleAutomatico(dadosAmbientais);

    // Exibe as medicoes e o resultado da classificacao.
    exibirDadosAmbientais(dadosAmbientais);
}

/**
 * @brief Exibe as informacoes iniciais do sistema.
 */
void exibirInformacoesSistema() {

    Serial.println("================================");
    Serial.println("Monitoramento Ambiental - UFLA");

    Serial.printf(
        "Ambiente: %s\n",
        MODO_SIMULACAO ? "Simulacao" : "Fisico"
    );

    Serial.printf(
        "Placa: %s\n",
        Hardware::MODELO_PLACA
    );

    Serial.printf(
        "Sensor DHT: %s\n",
        Hardware::MODELO_SENSOR_DHT
    );

    Serial.println("Controle ambiental automatico.");
    Serial.println("Sistema inicializado.");
    Serial.println("================================");
}

/**
 * @brief Inicializa os modulos do sistema.
 */
void setup() {

    Serial.begin(
        Configuracoes::VELOCIDADE_SERIAL
    );

    inicializarSensores();
    inicializarAtuadores();
    inicializarParametrosAmbientais();

    exibirInformacoesSistema();

    inicializarConexaoWiFi();
}

/**
 * @brief Coordena a execucao continua do firmware.
 *
 * A coleta ambiental e agendada utilizando millis(),
 * permitindo a execucao independente da conectividade.
 */
void loop() {

    gerenciarConexaoWiFi();

    const unsigned long instanteAtualMs = millis();

    if (

        instanteAtualMs - instanteUltimaLeituraMs >=
            Configuracoes::INTERVALO_LEITURA_MS

    ) {

        instanteUltimaLeituraMs = instanteAtualMs;

        processarLeituraAmbiental();
    }
}
