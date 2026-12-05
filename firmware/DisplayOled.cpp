/**
 * @file DisplayOLED.cpp
 * @brief Implementacao do modulo de exibicao OLED.
 *
 * Responsabilidades:
 * - Inicializar o display SSD1306.
 * - Armazenar as ultimas medicoes ambientais.
 * - Exibir o estado da sinalizacao.
 * - Apresentar informacoes de conectividade.
 * - Alternar entre telas periodicamente.
 * - Sinalizar falhas de leitura.
 */

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "DisplayOLED.h"
#include "Configuracoes.h"
#include "ConfiguracaoHardware.h"
#include "Atuadores.h"
#include "ConexaoWiFi.h"
#include "ComunicacaoMQTT.h"

namespace {

    /**
     * @brief Telas disponiveis para exibicao.
     */
    enum class TelaDisplay : uint8_t {

        MONITORAMENTO,
        CONECTIVIDADE

    };

    // Instancia do display OLED.
    Adafruit_SSD1306 display(
        Hardware::LARGURA_OLED,
        Hardware::ALTURA_OLED,
        &Wire,
        Hardware::PINO_OLED_RESET
    );

    // Estado de funcionamento do display.
    bool displayInicializado = false;
    bool displayAtivo = true;

    // Controle da disponibilidade das medicoes.
    bool possuiMedicaoValida = false;
    bool falhaMedicao = false;

    // Ultimas medicoes ambientais recebidas.
    DadosAmbientais ultimosDadosAmbientais{};

    // Tela inicialmente apresentada.
    TelaDisplay telaAtual =
        TelaDisplay::MONITORAMENTO;

    // Controle dos intervalos de execucao.
    unsigned long instanteUltimaAtualizacaoMs = 0;
    unsigned long instanteUltimaAlternanciaMs = 0;

    /**
     * @brief Prepara o display para uma nova tela.
     */
    void prepararTela() {

        display.clearDisplay();

        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setTextWrap(false);

        display.setCursor(0, 0);
    }

    /**
     * @brief Desenha uma linha separadora.
     *
     * @param posicaoY Coordenada vertical da linha.
     */
    void desenharSeparador(uint8_t posicaoY) {

        display.drawFastHLine(
            0,
            posicaoY,
            Hardware::LARGURA_OLED,
            SSD1306_WHITE
        );
    }

    /**
     * @brief Exibe uma mensagem de indisponibilidade.
     */
    void exibirMedicaoIndisponivel() {

        display.setCursor(0, 22);

        if (falhaMedicao) {

            display.println("Falha nos sensores");

            display.setCursor(0, 34);
            display.println("Verifique a leitura.");

        } else {

            display.println("Aguardando dados...");

            display.setCursor(0, 34);
            display.println("Iniciando sensores.");
        }
    }

    /**
     * @brief Exibe a tela de monitoramento ambiental.
     */
    void exibirTelaMonitoramento() {

        prepararTela();

        display.println(
            Configuracoes::NOME_LABORATORIO
        );

        desenharSeparador(10);

        if (!possuiMedicaoValida) {

            exibirMedicaoIndisponivel();

            display.display();

            return;
        }

        // Exibe a temperatura.
        display.setCursor(0, 15);

        display.print("Temp: ");

        display.print(
            ultimosDadosAmbientais.temperaturaCelsius,
            1
        );

        display.println(" C");

        // Exibe a umidade.
        display.setCursor(0, 25);

        display.print("Umid: ");

        display.print(
            ultimosDadosAmbientais.umidadePercentual,
            1
        );

        display.println(" %");

        // Exibe a resposta relativa do sensor de gas.
        display.setCursor(0, 35);

        display.print("Gas: ");

        display.print(
            ultimosDadosAmbientais
                .respostaRelativaGasPercentual,
            1
        );

        display.println(" %");

        // Exibe o estado da sinalizacao ambiental.
        display.setCursor(0, 45);

        display.print("Estado: ");

        display.println(
            obterDescricaoSinalizacao(
                obterEstadoSinalizacao()
            )
        );

        // Indica a origem das medicoes de gas.
        display.setCursor(0, 56);

        if (ultimosDadosAmbientais.gasSimulado) {

            display.println("GAS SIMULADO");

        } else {

            display.println("GAS RELATIVO");
        }

        display.display();
    }

    /**
     * @brief Exibe as informacoes de conectividade.
     */
    void exibirTelaConectividade() {

        prepararTela();

        display.println("CONECTIVIDADE");

        desenharSeparador(10);

        const bool wifiConectado =
            estaWiFiConectado();

        display.setCursor(0, 15);

        display.print("WiFi: ");

        display.println(
            wifiConectado
                ? "Conectado"
                : "Desconectado"
        );

        display.setCursor(0, 25);

        display.print("IP: ");

        if (wifiConectado) {

            display.println(
                WiFi.localIP().toString()
            );

        } else {

            display.println("--");
        }

        display.setCursor(0, 35);

        display.print("RSSI: ");

        if (wifiConectado) {

            display.print(
                obterIntensidadeSinalWiFi()
            );

            display.println(" dBm");

        } else {

            display.println("--");
        }

        display.setCursor(0, 45);

        display.print("MQTT: ");

        display.println(
            estaMQTTConectado()
                ? "Conectado"
                : "Desconectado"
        );

        display.setCursor(0, 56);

        display.print("Coleta: ");

        display.print(
            Configuracoes::INTERVALO_LEITURA_MS
                / 1000
        );

        display.println(" s");

        display.display();
    }

    /**
     * @brief Alterna entre as telas disponiveis.
     */
    void alternarTela() {

        if (
            telaAtual ==
            TelaDisplay::MONITORAMENTO
        ) {

            telaAtual =
                TelaDisplay::CONECTIVIDADE;

        } else {

            telaAtual =
                TelaDisplay::MONITORAMENTO;
        }
    }

    /**
     * @brief Atualiza o conteudo da tela atual.
     */
    void renderizarTelaAtual() {

        if (
            telaAtual ==
            TelaDisplay::MONITORAMENTO
        ) {

            exibirTelaMonitoramento();

        } else {

            exibirTelaConectividade();
        }
    }

}

bool inicializarDisplayOLED() {

    // Inicializa o barramento I2C nos pinos definidos.
    if (!Wire.begin(
            Hardware::PINO_OLED_SDA,
            Hardware::PINO_OLED_SCL
        )) {

        Serial.println(
            "[OLED] Falha na inicializacao I2C."
        );

        return false;
    }

    // O ultimo argumento false impede que a biblioteca
    // reinicialize o I2C utilizando os pinos padrao.
    if (!display.begin(
            SSD1306_SWITCHCAPVCC,
            Hardware::ENDERECO_OLED,
            true,
            false
        )) {

        Serial.println(
            "[OLED] Falha na inicializacao."
        );

        return false;
    }

    // Verifica se existe um dispositivo no endereco I2C.
    Wire.beginTransmission(
        Hardware::ENDERECO_OLED
    );

    if (Wire.endTransmission() != 0) {

        Serial.println(
            "[OLED] Display nao encontrado no I2C."
        );

        return false;
    }

    displayInicializado = true;
    displayAtivo = true;

    instanteUltimaAlternanciaMs = millis();
    instanteUltimaAtualizacaoMs = millis();

    // Exibe uma mensagem inicial.
    prepararTela();

    display.println("SMART CAMPUS");
    display.println("UFLA");

    desenharSeparador(20);

    display.setCursor(0, 28);

    display.println(
        Configuracoes::NOME_LABORATORIO
    );

    display.setCursor(0, 44);
    display.println("Inicializando...");

    display.display();

    Serial.println(
        "[OLED] Display inicializado."
    );

    return true;
}

void atualizarDadosDisplay(
    const DadosAmbientais& dados
) {

    ultimosDadosAmbientais = dados;

    possuiMedicaoValida = true;
    falhaMedicao = false;
}

void informarFalhaDisplay() {

    possuiMedicaoValida = false;
    falhaMedicao = true;

    telaAtual = TelaDisplay::MONITORAMENTO;

    instanteUltimaAlternanciaMs = millis();

    if (displayInicializado && displayAtivo) {

        renderizarTelaAtual();

        instanteUltimaAtualizacaoMs = millis();
    }
}

void gerenciarDisplayOLED() {

    if (!displayInicializado || !displayAtivo) {

        return;
    }

    const unsigned long instanteAtualMs = millis();

    // Alterna as telas no intervalo configurado.
    if (
        !falhaMedicao &&
        instanteAtualMs -
            instanteUltimaAlternanciaMs >=
        Configuracoes::INTERVALO_ALTERNANCIA_DISPLAY_MS
    ) {

        alternarTela();

        instanteUltimaAlternanciaMs =
            instanteAtualMs;
    }

    // Atualiza periodicamente o conteudo apresentado.
    if (
        instanteAtualMs -
            instanteUltimaAtualizacaoMs >=
        Configuracoes::INTERVALO_ATUALIZACAO_DISPLAY_MS
    ) {

        renderizarTelaAtual();

        instanteUltimaAtualizacaoMs =
            instanteAtualMs;
    }
}

void definirDisplayAtivo(bool ativo) {

    if (!displayInicializado) {

        return;
    }

    displayAtivo = ativo;

    if (displayAtivo) {

        display.ssd1306_command(
            SSD1306_DISPLAYON
        );

        telaAtual =
            TelaDisplay::MONITORAMENTO;

        instanteUltimaAlternanciaMs = millis();

        renderizarTelaAtual();

    } else {

        display.ssd1306_command(
            SSD1306_DISPLAYOFF
        );
    }
}

bool obterEstadoDisplay() {

    return displayInicializado &&
           displayAtivo;
}
