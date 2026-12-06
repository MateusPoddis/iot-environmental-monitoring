# Smart Campus — Monitoramento Ambiental IoT

Sistema distribuído de monitoramento e sinalização ambiental para dois laboratórios universitários, desenvolvido no contexto da disciplina de Internet das Coisas da Universidade Federal de Lavras (UFLA).

![ESP32](https://img.shields.io/badge/ESP32-Heltec%20V2-blue) ![C++](https://img.shields.io/badge/firmware-C%2B%2B-blue) ![MQTT](https://img.shields.io/badge/protocolo-MQTT-purple) ![Status](https://img.shields.io/badge/status-em%20validação-orange)

> **Estado do projeto:** sensores, LEDs, classificação ambiental, OLED e Wi-Fi validados no Wokwi. A integração MQTT está implementada, mas a comunicação ponta a ponta, os comandos remotos, a persistência, o dashboard e a montagem física ainda precisam de validação.

## Sumário

- [Objetivo](#objetivo)
- [Funcionalidades](#funcionalidades)
- [Arquitetura](#arquitetura)
- [Hardware e montagem](#hardware-e-montagem)
- [Organização do repositório](#organização-do-repositório)
- [Instalação e configuração](#instalação-e-configuração)
- [Classificação ambiental](#classificação-ambiental)
- [Integração com o ThingsBoard](#integração-com-o-thingsboard)
- [Dashboard](#dashboard)
- [Testes e diagnóstico](#testes-e-diagnóstico)
- [Segurança e limitações](#segurança-e-limitações)
- [Referências](#referências)

## Objetivo

Monitorar a temperatura, a umidade relativa e a resposta de um sensor de gases em dois ambientes independentes de um campus inteligente. O sistema permite consultar as medições localmente ou pela internet e configurar remotamente os limites que determinam a sinalização luminosa de cada laboratório.

O processamento local permite que os indicadores continuem operando quando a conexão com a internet estiver indisponível, utilizando os últimos limites válidos. A comunicação bidirecional com o ThingsBoard permite personalizar as regras de cada ambiente sem regravar o firmware.

## Funcionalidades

- Coleta periódica de temperatura e umidade com DHT11 (físico) ou DHT22 (simulado).
- Leitura analógica do MQ-135 (físico) ou potenciômetro (simulado).
- Classificação automática: normal, atenção, alerta ou falha de leitura.
- Sinalização por LEDs verde, amarelo e vermelho.
- Exibição local das medições e da conectividade em OLED SSD1306.
- Conexão Wi-Fi e tentativas automáticas de reconexão.
- Publicação MQTT de telemetria e estados do dispositivo.
- Recebimento de limites ambientais independentes por laboratório.
- Validação e persistência dos limites usando a memória não volátil do ESP32.
- Controle remoto da ativação do OLED.
- Dashboard centralizado e histórico de medições (planejados, ainda não validados).

O projeto não utiliza ventoinhas, relés ou comunicação LoRa. Os LEDs são os atuadores do sistema.

## Arquitetura

```mermaid
flowchart TD
    U[Usuário] <-->|Visualização e configuração| TB[ThingsBoard Cloud]
    TB <-->|MQTT: telemetria e atributos| L1[ESP32 Laboratório 01]
    TB <-->|MQTT: telemetria e atributos| L2[ESP32 Laboratório 02]
    S1[DHT11 e MQ-135] --> L1
    S2[DHT11 e MQ-135] --> L2
    L1 --> A1[LEDs e OLED]
    L2 --> A2[LEDs e OLED]
    L1 <-->|Limites| N1[Memória NVS]
    L2 <-->|Limites| N2[Memória NVS]
```

Cada ESP32 executa o mesmo fluxo de processamento, mas utiliza uma identidade e um token individual. O servidor mantém os dados e configurações separados por dispositivo. A classificação ambiental é executada no microcontrolador, não depende de uma regra em nuvem.

### Fluxo de funcionamento

1. Inicializar sensores, LEDs, parâmetros persistidos e OLED.
2. Iniciar a conexão Wi-Fi e gerenciar a conexão MQTT.
3. Coletar as medições a cada 5 segundos.
4. Validar os dados e determinar a condição de maior gravidade.
5. Atualizar os indicadores locais.
6. Publicar telemetria aproximadamente a cada 10 segundos, quando conectado.
7. Receber alterações dos atributos compartilhados, validar e armazenar limites aceitos.
8. Reclassificar a última medição válida após uma alteração remota.

## Hardware e montagem

### Materiais

| Componente | Por laboratório | Total |
|---|---:|---:|
| Heltec WiFi LoRa 32 V2 (ESP32 com OLED) | 1 | 2 |
| DHT11 | 1 | 2 |
| Módulo MQ-135 Flying Fish | 1 | 2 |
| LED verde | 1 | 2 |
| LED amarelo | 1 | 2 |
| LED vermelho | 1 | 2 |
| Resistor 330 Ω (470 Ω como alternativa) | 3 | 6 |
| Resistor 10 kΩ para divisor de tensão | 2 | 4 |
| Resistor 10 kΩ para pull-up do DHT11, se necessário | 1 | até 2 |
| Protoboard | 1 | 2 |
| Cabo USB de dados | 1 | 2 |
| Jumpers | conforme necessidade | conforme necessidade |

Resistores de 1 kΩ e 27 Ω disponíveis não são necessários na montagem proposta. Recomenda-se multímetro para verificar alimentação, resistências e tensão de saída do módulo MQ-135.

### Pinagem prevista no firmware

| Componente | GPIO | Observações |
|---|---:|---|
| DHT11/DHT22 — DATA | 13 | Alimentação de 3,3 V e GND |
| MQ-135 AO / potenciômetro SIG | 36 (VP) | Entrada ADC1; divisor obrigatório para MQ-135 alimentado em 5 V |
| LED verde | 17 | Resistor individual de 330 Ω |
| LED amarelo | 22 | Resistor individual de 330 Ω |
| LED vermelho | 23 | Resistor individual de 330 Ω |
| OLED SDA | 4 | I2C |
| OLED SCL | 15 | I2C |
| OLED RESET | 16 | Apenas hardware físico; -1 no Wokwi |

OLED: 128 × 64 pixels, endereço I2C previsto `0x3C`. A pinagem física precisa ser conferida na revisão exata da placa antes da montagem. O rádio LoRa não é utilizado.

### LEDs

Cada LED deve ter um resistor em série próprio. Ligue o ânodo ao GPIO por meio do resistor e o cátodo ao GND.

```text
GPIO 17 ----[330 Ω]---->|---- GND   Verde
GPIO 22 ----[330 Ω]---->|---- GND   Amarelo
GPIO 23 ----[330 Ω]---->|---- GND   Vermelho
```

### DHT11

Alimente o sensor em 3,3 V, conecte DATA ao GPIO 13 e compartilhe o GND. Se o sensor não possuir pull-up integrado, utilize 10 kΩ entre DATA e 3,3 V. Confira o pinout do componente: sensores avulsos e módulos podem apresentar disposições diferentes.

### MQ-135 — proteção da entrada analógica

O módulo normalmente requer alimentação de 5 V para o aquecedor. Sua saída analógica pode exceder a tensão suportada pelo GPIO do ESP32. Não conecte AO nem DO diretamente ao ESP32 quando o módulo estiver alimentado em 5 V.

```text
MQ-135 AO ----[10 kΩ]----+---- GPIO 36
                        |
                     [10 kΩ]
                        |
                       GND
```

Com resistores iguais, a tensão na entrada será aproximadamente metade da tensão de AO (5 V → 2,5 V idealmente). Conecte os GNDs em comum. Verifique a tensão com multímetro antes de conectar ao GPIO. Confira se a alimentação USB/5 V suporta o consumo do módulo e se o sensor está estabilizado. Não utilize a saída digital DO neste projeto.

A leitura é uma resposta relativa da escala ADC, não uma concentração em ppm nem um índice oficial de qualidade do ar. A montagem e a calibração física permanecem pendentes.

### Simulação no Wokwi

A simulação utiliza ESP32 DevKit V1, DHT22, potenciômetro, três LEDs com resistores e OLED SSD1306 externo. O potenciômetro é alimentado em 3,3 V e seu sinal vai ao GPIO 36. Ele permite reproduzir diferentes níveis de resposta analógica sem depender do aquecedor e da calibração do sensor físico.

## Organização do repositório

Estrutura de referência baseada nos módulos desenvolvidos (confira os arquivos efetivamente presentes no seu clone):

```text
iot-environmental-monitoring/
├── firmware/
│   ├── firmware.ino
│   ├── ConfiguracaoHardware.h
│   ├── Configuracoes.h
│   ├── Credenciais.h.example
│   ├── CertificadoTLS.h
│   ├── Sensores.h / Sensores.cpp
│   ├── Atuadores.h / Atuadores.cpp
│   ├── ControleAmbiental.h / ControleAmbiental.cpp
│   ├── ParametrosAmbientais.h / ParametrosAmbientais.cpp
│   ├── DisplayOLED.h / DisplayOLED.cpp
│   ├── ConexaoWiFi.h / ConexaoWiFi.cpp
│   └── ComunicacaoMQTT.h / ComunicacaoMQTT.cpp
├── simulacao/
│   ├── diagram.json
│   └── libraries.txt
├── dashboard/            # Exportações do ThingsBoard, quando disponíveis
├── docs/                 # Diagramas, documentação e evidências
├── .gitignore
└── README.md
```

O arquivo privado `firmware/Credenciais.h` deve ser criado localmente. O Wokwi utiliza `sketch.ino` como arquivo principal, correspondente a `firmware.ino`. Não mantenha duas funções `setup()` e `loop()` na mesma compilação.

| Módulo | Responsabilidade |
|---|---|
| ConfiguracaoHardware | Pinagem e seleção de hardware |
| Configuracoes | Identidade do laboratório, intervalos e parâmetros de comunicação |
| Sensores | Coleta e normalização das medições |
| Atuadores | Acionamento dos LEDs |
| ControleAmbiental | Regras de classificação |
| ParametrosAmbientais | Validação, atualização e persistência dos limites |
| DisplayOLED | Exibição local e alternância de telas |
| ConexaoWiFi | Gerenciamento da rede |
| ComunicacaoMQTT | Telemetria, atributos e comunicação com a nuvem |
| firmware.ino | Coordenação dos módulos |

## Instalação e configuração

### Dependências

- Arduino IDE ou ambiente VS Code configurado para compilar e gravar sketches Arduino ESP32.
- Arduino Core para ESP32 (Espressif Systems).
- Conta no ThingsBoard Cloud.
- Wokwi (para simulação).

Bibliotecas externas (`libraries.txt`):

```text
DHT sensor library for ESPx
PubSubClient
ArduinoJson
Adafruit SSD1306
Adafruit GFX Library
```

Utilize ArduinoJson 7, pois o firmware utiliza `JsonDocument`. Instale também dependências transitivas solicitadas pelo gerenciador de bibliotecas, como Adafruit BusIO. `WiFi`, `WiFiClientSecure`, `Wire`, `Preferences` e `time.h` são fornecidos pelo ambiente ESP32.

### Configuração dos dispositivos

1. Abra [ThingsBoard Cloud](https://thingsboard.cloud/).
2. Acesse Devices e cadastre `Laboratorio-01` e `Laboratorio-02`, com perfil `default`.
3. Abra cada dispositivo, consulte suas credenciais e obtenha o Access Token individual.
4. Copie `Credenciais.h.example` para `Credenciais.h` na pasta do firmware.
5. Preencha as credenciais Wi-Fi físicas e os tokens localmente.
6. Em `Configuracoes.h`, ajuste `LABORATORIO_ID` para `1` ou `2`.

Exemplo de comando no PowerShell, a partir da raiz do repositório:

```powershell
Copy-Item firmware/Credenciais.h.example firmware/Credenciais.h
```

Não sobrescreva um arquivo de credenciais já preenchido. Não inclua senhas ou tokens em arquivos versionados.

### Versão física (VS Code)

Em `ConfiguracaoHardware.h`:

```cpp
#define MODO_SIMULACAO 0
```

Em `Configuracoes.h`:

```cpp
constexpr uint8_t LABORATORIO_ID = 1; // 2 para o segundo ESP32
constexpr char MQTT_SERVIDOR[] = "mqtt.thingsboard.cloud";
constexpr uint16_t MQTT_PORTA = 8883;
```

A versão física utiliza `WiFiClientSecure`, sincronização NTP e validação da CA do servidor. Baixe o certificado PEM oficial na opção Check connectivity → MQTTs do ThingsBoard e inclua seu conteúdo integral em `CertificadoTLS.h`, dentro da constante `CertificadoTLS::CERTIFICADO_RAIZ`. Preserve os delimitadores PEM de cada certificado, sem duplicá-los. O mesmo certificado público pode ser utilizado nos dois laboratórios.

Selecione a placa Heltec WiFi LoRa 32 V2 ou a configuração ESP32 compatível com sua revisão e a porta serial correta. Compile o sketch e grave a placa. Abra o monitor serial a 115200 baud. Antes de gravar a segunda placa, selecione `LABORATORIO_ID = 2` e confira a credencial correspondente.

### Versão de testes (Wokwi)

Crie ou abra o projeto ESP32 DevKit V1, copie o sketch e os módulos necessários e carregue `diagram.json` e `libraries.txt`.

- `MODO_SIMULACAO = 1`.
- Rede `Wokwi-GUEST`, senha vazia, canal 6.
- DHT22 e potenciômetro simulam as medições.
- Na adaptação temporária, utilize `WiFiClient` e porta `1883`, sem inicializar TLS ou exigir NTP para conectar.
- Use somente dispositivos/credenciais descartáveis de teste e dados fictícios; revogue os tokens após o teste. Não utilize tokens definitivos na porta sem criptografia.

**Não sobrescreva o módulo MQTT físico com a versão temporária do Wokwi.** As regras ambientais e os demais módulos permanecem compartilhados. A conexão MQTT sem TLS ainda precisa ser testada. Se as credenciais de teste forem vinculadas aos dispositivos de entrega, substitua-as antes da implantação.

## Classificação ambiental

Os limites iniciais são experimentais e podem ser substituídos pelos atributos compartilhados de cada dispositivo.

| Medição | Normal (verde) | Atenção (amarelo) | Alerta (vermelho) |
|---|---|---|---|
| Temperatura | 20–26 °C | 16–<20 °C ou >26–30 °C | <16 °C ou >30 °C |
| Umidade | 40–60% | 30–<40% ou >60–70% | <30% ou >70% |
| Resposta relativa de gás | <40% | 40–<70% | ≥70% |

A condição mais grave prevalece. Uma medição em alerta é suficiente para acender o LED vermelho, mesmo que as demais estejam normais.

| Estado interno | Verde | Amarelo | Vermelho |
|---|---|---|---|
| `DESLIGADO` | Não | Não | Não |
| `NORMAL` | Sim | Não | Não |
| `ATENCAO` | Não | Sim | Não |
| `ALERTA` | Não | Não | Sim |
| `FALHA_SENSOR` | Não | Sim | Sim |

O estado de falha sinaliza leituras inválidas detectadas pelo firmware; não detecta necessariamente toda falha elétrica do MQ-135.

### Normalização da leitura de gás

O ADC utiliza resolução nominal de 12 bits (0 a 4095). A resposta relativa é calculada como:

$$R = 100 \times \frac{\text{leitura ADC}}{4095}$$

Por exemplo, uma leitura de 1201 corresponde a aproximadamente 29,3%. Esse percentual representa a escala da leitura digital, não a porcentagem de gás no ar. A presença do divisor de tensão e as características do ADC influenciam o alcance da leitura física.

### Validação e persistência

Para temperatura e umidade, deve valer a relação estrita:

```text
mínimo de alerta < mínimo normal < máximo normal < máximo de alerta
```

Temperatura: limites entre -40 e 80 °C (faixa de validação do software, não capacidade garantida do DHT11). Umidade: entre 0 e 100%. Gás: `0 <= limite de atenção < limite de alerta <= 100`.

Os limites aceitos são gravados usando `Preferences` (namespace `ambiental`, chave `limites_v1`). Configurações iguais não exigem nova gravação. Em caso de falha na validação ou na gravação, os limites anteriores são mantidos. Na inicialização, o firmware tenta recuperar a configuração local antes de utilizar os padrões.

## Integração com o ThingsBoard

### Comunicação MQTT

| Operação | Tópico |
|---|---|
| Publicar telemetria | `v1/devices/me/telemetry` |
| Publicar atributos do cliente | `v1/devices/me/attributes` |
| Receber alterações de atributos compartilhados | `v1/devices/me/attributes` |
| Solicitar atributos | `v1/devices/me/attributes/request/1` |
| Receber respostas | `v1/devices/me/attributes/response/+` |

Autenticação: Access Token como usuário MQTT, sem senha adicional. O identificador do cliente é composto pelo ID do laboratório e pelo identificador do ESP32. A publicação usa QoS 0; o firmware solicita inscrições com QoS 1.

### Exemplo de telemetria

```json
{
  "laboratorioId": 1,
  "medicaoValida": true,
  "temperaturaCelsius": 25.0,
  "umidadePercentual": 55.0,
  "leituraBrutaGas": 1201,
  "respostaRelativaGasPercentual": 29.3,
  "gasSimulado": true,
  "estadoAmbiental": "NORMAL",
  "ledVerdeLigado": true,
  "ledAmareloLigado": false,
  "ledVermelhoLigado": false,
  "intensidadeSinalWiFi": -80,
  "displayAtivo": true,
  "modoSimulacao": true,
  "atributosSincronizados": true,
  "statusConfiguracao": "APLICADA"
}
```

Exemplo ilustrativo, não evidência de transmissão bem-sucedida. Quando `medicaoValida` é `false`, os valores ambientais são omitidos; a plataforma pode continuar exibindo os últimos valores conhecidos, portanto o dashboard deve indicar a falha e a idade da medição.

### Configuração remota dos limites

Para testar antes de construir o dashboard:

1. Acesse Devices → Laboratorio-01 → Attributes → Shared attributes.
2. Adicione a chave `limitesAmbientais`, tipo JSON.
3. Insira o objeto completo abaixo e salve.

```json
{
  "temperaturaMinimaNormal": 20,
  "temperaturaMaximaNormal": 26,
  "temperaturaMinimaAlerta": 16,
  "temperaturaMaximaAlerta": 30,
  "umidadeMinimaNormal": 40,
  "umidadeMaximaNormal": 60,
  "umidadeMinimaAlerta": 30,
  "umidadeMaximaAlerta": 70,
  "gasLimiteAtencao": 40,
  "gasLimiteAlerta": 70
}
```

Repita no Laboratorio-02 com seus próprios valores. Envie os dez campos juntos para preservar a consistência da configuração. Com temperatura de 25 °C e os outros valores normais, reduzir `temperaturaMaximaNormal` para 24 deve mudar o LED de verde para amarelo apenas no dispositivo configurado.

O firmware solicita `limitesAmbientais,displayAtivo` ao conectar e inscreve-se nas alterações. Em Client attributes, consulte `limitesAplicados`, `statusConfiguracao` e `displayAtivoAplicado` para verificar o que foi efetivamente aceito. O atributo solicitado pelo usuário pode permanecer armazenado mesmo após ser rejeitado pelo dispositivo.

### Controle remoto do OLED

Crie um Shared attribute `displayAtivo` do tipo Boolean. `false` desliga a exibição e `true` ativa novamente. As leituras e os LEDs continuam funcionando. O estado do OLED não é persistido localmente pelo código atual; deve ser recuperado na sincronização com o servidor.

O OLED apresenta duas telas: medições/classificação e conectividade (Wi-Fi, IP, RSSI, MQTT). Atualização a cada segundo, alternância a cada cinco segundos.

## Dashboard

**Planejado; ainda não concluído.** A interface deverá apresentar os dois laboratórios separadamente, incluindo:

- Medições atuais de temperatura, umidade e resposta relativa do gás.
- Gráficos históricos e horário da última atualização.
- Estado ambiental, LEDs e validade da medição.
- Estado da comunicação e modo físico/simulado.
- Formulário para editar os dez limites e publicar o objeto JSON completo nos Shared attributes do laboratório selecionado.
- Controle booleano do OLED e confirmação dos atributos efetivamente aplicados.

Crie um dashboard no ThingsBoard com aliases independentes para `Laboratorio-01` e `Laboratorio-02`. Vincule cada widget ao dispositivo correto e às chaves da telemetria. Para os limites, utilize um widget/formulário de edição de atributos compartilhados compatível com JSON. Exporte o dashboard para a pasta `dashboard/` quando estiver pronto. Não confunda um atributo de cliente com um atributo compartilhado editável pelo operador.

## Testes e diagnóstico

### Casos de teste da classificação

| Temperatura | Umidade | Gás relativo | Resultado esperado |
|---:|---:|---:|---|
| 25 °C | 55% | 29,3% | Verde |
| 28 °C | 55% | 29,3% | Amarelo |
| 35 °C | 55% | 29,3% | Vermelho |
| 25 °C | 65% | 29,3% | Amarelo |
| 25 °C | 80% | 29,3% | Vermelho |
| 25 °C | 55% | 50% | Amarelo |
| 25 °C | 55% | 85% | Vermelho |
| 25 °C | 55% | 20% | Verde |

Altere o DHT22 e o potenciômetro durante a simulação. Observe os LEDs, OLED e monitor serial após uma nova coleta.

### Situação em 05/12/2026

- [x] Compilação e leitura dos sensores simulados.
- [x] Classificação ambiental e acionamento dos três LEDs no Wokwi (confirmados durante os testes do projeto).
- [x] OLED funcionando no Wokwi.
- [x] Wi-Fi e sincronização de horário no Wokwi.
- [x] Conectividade TCP com o servidor confirmada no Windows e no Wokwi (porta 8883).
- [x] Dois dispositivos cadastrados no ThingsBoard.
- [ ] Negociação TLS e autenticação MQTT validadas.
- [ ] Teste MQTT temporário na porta 1883 no Wokwi.
- [ ] Telemetria visível em Latest telemetry.
- [ ] Alteração remota de limites e rejeição de configurações inválidas.
- [ ] Controle remoto do OLED.
- [ ] Persistência após reinicialização e reconexão após perda de rede.
- [ ] Operação simultânea dos dois laboratórios.
- [ ] Dashboard final.
- [ ] Montagem e testes físicos completos.

### Problema observado na simulação

O TLS inicialmente apresentou erro de formatação PEM (`-4396`); após a correção da formatação, passou a apresentar interrupção de conexão (`-80`, `0x0050`). A falha persistiu inclusive em um teste isolado de handshake sem validação da CA e sem transmissão de credenciais. O TCP na porta 8883 funcionou, mas isso não comprova que TLS ou MQTT funcionem.

A origem exata da interrupção ainda não foi determinada. A versão física mantém TLS; a versão temporária do Wokwi utiliza MQTT sem TLS para tentar desbloquear a validação funcional. Não utilize `setInsecure()` no cliente definitivo.

### Diagnóstico rápido

```powershell
Test-NetConnection mqtt.thingsboard.cloud -Port 8883
Test-NetConnection mqtt.thingsboard.cloud -Port 1883
```

| Código PubSubClient | Significado |
|---:|---|
| -4 | Timeout MQTT |
| -3 | Conexão perdida |
| -2 | Falha ao estabelecer conexão de transporte |
| -1 | Desconectado |
| 1 | Protocolo rejeitado |
| 2 | Identificador rejeitado |
| 3 | Servidor indisponível |
| 4 | Credenciais rejeitadas |
| 5 | Não autorizado |

Para problemas TLS, verifique horário, hostname, CA, conectividade e `lastError()`. Para ausência de telemetria, confira token, dispositivo selecionado, porta e logs. Para atributos, confira o escopo Shared attributes, o tipo JSON e os nomes exatos das chaves.

## Segurança e limitações

- Não versione `Credenciais.h`, tokens reais ou senhas. O `.gitignore` deve incluir `Credenciais.h`; verifique também se o arquivo não foi rastreado anteriormente.
- Utilize um token individual por dispositivo. Embora o modelo atual selecione entre dois tokens, na implantação final mantenha somente o token correspondente a cada placa, quando possível.
- Não compartilhe projetos Wokwi contendo credenciais reais. A porta 1883 não fornece confidencialidade nem autenticação criptográfica do servidor; utilize-a apenas com credenciais descartáveis e dados de teste.
- A versão física exige TLS, CA confiável e horário válido.
- O MQ-135 não constitui instrumento certificado de segurança, detecção de incêndio ou medição de concentração de gases. Os limites são experimentais.
- Não há armazenamento de histórico de telemetria durante desconexões. QoS 0 não garante entrega.
- As tentativas de conexão MQTT/TLS são síncronas e podem atrasar temporariamente a coleta, o OLED e a sinalização.
- A persistência dos limites e o funcionamento offline após reinicialização ainda precisam ser verificados no hardware físico.
- O sistema não substitui equipamentos de proteção ou monitoramento ambiental profissional.

## Referências

- [ThingsBoard Cloud — conexão MQTT](https://thingsboard.io/docs/paas/reference/mqtt-api/getting-connected/)
- [ThingsBoard Cloud — API de atributos MQTT](https://thingsboard.io/docs/paas/reference/mqtt-api/attributes/)
- [Wokwi — conectividade Wi-Fi ESP32](https://docs.wokwi.com/guides/esp32-wifi)
- [Heltec — WiFi LoRa 32 V2](https://heltec.org/project/wifi-lora-32v2)
- [Espressif — Preferences](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/preferences.html)
- [PubSubClient](https://pubsubclient.knolleary.net/)
- [ArduinoJson](https://arduinojson.org/)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)

---

**Projeto acadêmico — Universidade Federal de Lavras (UFLA)**  
Disciplina: Internet das Coisas · Campus Inteligente  
Docente: Prof. Hermes Pimenta de Moraes Júnior

Desenvolvido em dupla. Identificação dos integrantes e licença do repositório podem ser acrescentadas após definição pelo grupo.
