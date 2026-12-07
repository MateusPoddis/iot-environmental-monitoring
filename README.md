# Smart Campus — Monitoramento Ambiental IoT

## Informações acadêmicas

**Instituição:** Universidade Federal de Lavras (UFLA)

**Disciplina:** Internet das Coisas

**Professor:** Hermes Pimenta de Moraes Júnior

**Tema:** Campus Inteligente (Smart Campus)

**Projeto:** Monitoramento Ambiental IoT

**Ano:** 2026

**Integrantes:** Lucca Guedes Batistela e Mateus Correa Poddis.

---

Sistema distribuído de monitoramento e sinalização ambiental desenvolvido no contexto da disciplina de Internet das Coisas da Universidade Federal de Lavras (UFLA), com aplicação voltada ao conceito de Campus Inteligente (Smart Campus).

O projeto permite monitorar a temperatura, a umidade relativa e a resposta de um sensor de gases em dois laboratórios independentes, utilizando microcontroladores ESP32, sensores ambientais, indicadores luminosos, displays OLED e uma plataforma de gerenciamento acessível pela internet.

A comunicação entre os dispositivos e a aplicação é realizada por meio do protocolo MQTT, utilizando o ThingsBoard Cloud para armazenamento de telemetria, visualização de dados históricos e configuração remota dos dispositivos.

---

## Sumário

- [Objetivos](#objetivos)
- [Funcionalidades](#funcionalidades)
- [Tecnologias utilizadas](#tecnologias-utilizadas)
- [Arquitetura do sistema](#arquitetura-do-sistema)
- [Componentes de hardware](#componentes-de-hardware)
- [Montagem e conexões](#montagem-e-conexões)
- [Organização do repositório](#organização-do-repositório)
- [Arquitetura do firmware](#arquitetura-do-firmware)
- [Funcionamento do sistema](#funcionamento-do-sistema)
- [Classificação ambiental](#classificação-ambiental)
- [Persistência dos parâmetros](#persistência-dos-parâmetros)
- [Display OLED](#display-oled)
- [Comunicação MQTT](#comunicação-mqtt)
- [Integração com o ThingsBoard](#integração-com-o-thingsboard)
- [Dashboard](#dashboard)
- [Instalação e configuração](#instalação-e-configuração)
- [Simulação no Wokwi](#simulação-no-wokwi)
- [Testes realizados](#testes-realizados)
- [Diagnóstico de problemas](#diagnóstico-de-problemas)
- [Segurança](#segurança)
- [Limitações](#limitações)
- [Trabalhos futuros](#trabalhos-futuros)
- [Referências](#referências)

---

## Objetivos

### Objetivo geral

Desenvolver um sistema de Internet das Coisas para monitoramento ambiental de laboratórios universitários, permitindo a coleta, transmissão, visualização e análise de informações ambientais, além da configuração remota dos parâmetros responsáveis pela classificação das condições de cada ambiente.

### Objetivos específicos

- Monitorar a temperatura e a umidade relativa do ambiente.
- Monitorar a resposta relativa de um sensor de gases.
- Classificar automaticamente as condições ambientais.
- Representar as condições ambientais por meio de LEDs indicadores.
- Exibir informações localmente em um display OLED.
- Transmitir informações utilizando o protocolo MQTT.
- Armazenar medições em uma plataforma acessível pela internet.
- Disponibilizar gráficos históricos para análise das medições.
- Permitir a configuração remota dos limites ambientais.
- Permitir o acionamento remoto do display OLED.
- Manter os limites ambientais armazenados na memória não volátil.
- Possibilitar o monitoramento independente de múltiplos laboratórios.
- Manter o processamento ambiental local mesmo quando a conexão com a internet estiver indisponível.

---

## Funcionalidades

### Monitoramento ambiental

- Medição periódica da temperatura.
- Medição da umidade relativa do ar.
- Leitura analógica do sensor de gases.
- Normalização da leitura analógica em uma escala percentual.
- Identificação de medições inválidas.

### Sinalização local

- LED verde: condição normal.
- LED amarelo: condição de atenção.
- LED vermelho: condição de alerta.
- LEDs amarelo e vermelho: falha na leitura dos sensores.
- Atualização automática dos indicadores após alterações nas medições ou nos limites ambientais.

### Exibição local

- Apresentação das medições no display OLED.
- Exibição do estado ambiental.
- Exibição das informações de conectividade.
- Alternância automática entre telas.
- Ativação e desativação remota do display.

### Comunicação

- Conexão Wi-Fi.
- Reconexão automática à rede.
- Comunicação bidirecional utilizando MQTT.
- Publicação periódica de telemetria.
- Recebimento de atributos compartilhados.
- Sincronização automática das configurações remotas.
- Comunicação TLS prevista para o hardware físico.

### Gerenciamento remoto

- Dashboard centralizado para dois laboratórios.
- Indicadores das medições ambientais.
- Representação visual dos LEDs físicos.
- Gráficos históricos comparativos.
- Controle remoto do OLED.
- Formulário personalizado para configuração dos limites.
- Validação dos parâmetros antes do envio.
- Restauração dos limites padrão.
- Configurações independentes para cada laboratório.

---

## Tecnologias utilizadas

| Tecnologia | Aplicação |
|---|---|
| ESP32 | Microcontrolador responsável pelo processamento local |
| Heltec WiFi LoRa 32 V2 | Plataforma física do projeto |
| C++ | Desenvolvimento do firmware |
| Arduino Framework | Programação dos microcontroladores |
| VS Code | Ambiente de desenvolvimento |
| MQTT | Protocolo de comunicação |
| TLS | Segurança da comunicação física |
| Wi-Fi | Conectividade com a internet |
| JSON | Representação dos dados e configurações |
| ThingsBoard Cloud | Plataforma IoT e armazenamento de dados |
| HTML | Estrutura do formulário personalizado |
| CSS | Estilização da interface |
| JavaScript | Validação e gerenciamento das configurações |
| Wokwi | Simulação do circuito e do firmware |
| Preferences / NVS | Persistência local dos parâmetros |
| Git | Controle de versão |
| GitHub | Hospedagem do código-fonte |

---

## Arquitetura do sistema

O sistema possui uma arquitetura distribuída, composta por dois dispositivos independentes responsáveis pelo monitoramento ambiental dos laboratórios.

Cada dispositivo realiza localmente a leitura dos sensores, a classificação ambiental e o acionamento dos indicadores. As informações são transmitidas ao ThingsBoard Cloud, permitindo o monitoramento e a configuração remota.

```mermaid
flowchart TD

    U[Usuário] <-->|Interface web| TB[ThingsBoard Cloud]

    TB <-->|MQTT| L1[ESP32 - Laboratório 01]
    TB <-->|MQTT| L2[ESP32 - Laboratório 02]

    S1[DHT11] --> L1
    G1[MQ-135] --> L1

    S2[DHT11] --> L2
    G2[MQ-135] --> L2

    L1 --> A1[LEDs indicadores]
    L1 --> O1[Display OLED]

    L2 --> A2[LEDs indicadores]
    L2 --> O2[Display OLED]

    L1 <-->|Parâmetros ambientais| N1[Memória NVS]
    L2 <-->|Parâmetros ambientais| N2[Memória NVS]
```

### Camadas da arquitetura

| Camada | Responsabilidade |
|---|---|
| Percepção | Coleta das informações pelos sensores |
| Processamento | Validação e classificação ambiental |
| Atuação | Acionamento dos LEDs e do display |
| Comunicação | Transmissão e recebimento de informações |
| Armazenamento | Persistência local e histórico em nuvem |
| Aplicação | Monitoramento e configuração pelo dashboard |

### Independência dos dispositivos

Os dois laboratórios utilizam a mesma implementação do firmware, diferenciando-se principalmente por:

- Identificador do laboratório.
- Nome do dispositivo.
- Token de autenticação MQTT.
- Configurações ambientais compartilhadas.
- Medições coletadas pelos sensores.

Cada dispositivo possui seus próprios parâmetros ambientais, permitindo que condições semelhantes sejam classificadas de maneira diferente conforme as necessidades de cada laboratório.

A classificação ambiental não depende de processamento realizado pelo ThingsBoard. As decisões são tomadas diretamente pelo ESP32.

---

## Componentes de hardware

### Componentes físicos

| Componente | Por laboratório | Total |
|---|---:|---:|
| Heltec WiFi LoRa 32 V2 | 1 | 2 |
| Sensor DHT11 | 1 | 2 |
| Módulo MQ-135 Flying Fish | 1 | 2 |
| LED verde | 1 | 2 |
| LED amarelo | 1 | 2 |
| LED vermelho | 1 | 2 |
| Resistor de 330 Ω | 3 | 6 |
| Resistor de 10 kΩ para divisor de tensão | 2 | 4 |
| Resistor de 10 kΩ para pull-up do DHT11, se necessário | 1 | Até 2 |
| Protoboard | 1 | 2 |
| Cabo USB de dados | 1 | 2 |
| Jumpers | Conforme necessário | Conforme necessário |

Os displays OLED utilizados no hardware físico estão integrados às placas Heltec.

Resistores de 470 Ω também podem ser utilizados como alternativa aos resistores de 330 Ω dos LEDs.

### Componentes utilizados na simulação

| Componente físico | Componente simulado |
|---|---|
| Heltec WiFi LoRa 32 V2 | ESP32 DevKit V1 |
| DHT11 | DHT22 |
| MQ-135 | Potenciômetro |
| OLED integrado | OLED SSD1306 externo |
| LED verde | LED verde |
| LED amarelo | LED amarelo |
| LED vermelho | LED vermelho |

A utilização do potenciômetro permite simular diferentes níveis de resposta analógica do sensor de gases.

---

## Montagem e conexões

### Pinagem prevista

A configuração dos pinos está centralizada no arquivo `ConfiguracaoHardware.h`.

| Componente | GPIO | Observação |
|---|---:|---|
| DHT11 / DHT22 | 13 | Comunicação digital |
| MQ-135 / Potenciômetro | 36 | Entrada analógica ADC1 |
| LED verde | 17 | Saída digital |
| LED amarelo | 22 | Saída digital |
| LED vermelho | 23 | Saída digital |
| OLED SDA | 4 | Comunicação I2C |
| OLED SCL | 15 | Comunicação I2C |
| OLED RESET | 16 | Hardware físico |
| OLED RESET | -1 | Simulação |


### Conexão dos LEDs

Cada LED deve possuir um resistor individual em série.

```text
GPIO 17 ----[330 Ω]---- LED Verde ----- GND

GPIO 22 ----[330 Ω]---- LED Amarelo --- GND

GPIO 23 ----[330 Ω]---- LED Vermelho -- GND
```

O resistor limita a corrente elétrica que atravessa o LED.

### Conexão do DHT11

| Pino do sensor | Conexão |
|---|---|
| VCC | 3,3 V |
| DATA | GPIO 13 |
| GND | GND |

Quando necessário, deve ser utilizado um resistor de pull-up de 10 kΩ entre o pino DATA e a alimentação de 3,3 V.

A disposição física dos pinos deve ser conferida de acordo com o modelo do sensor ou módulo utilizado.

### Conexão do MQ-135

| Pino do módulo | Conexão |
|---|---|
| VCC | Alimentação de 5 V adequada ao módulo |
| GND | GND comum |
| AO | GPIO 36 por meio de divisor de tensão |
| DO | Não utilizado |

O MQ-135 possui um elemento de aquecimento e pode apresentar uma tensão de saída analógica superior à suportada pelo ESP32.

Por esse motivo, deve ser utilizado um divisor de tensão antes da conexão com o GPIO.

```text
MQ-135 AO
    |
  [10 kΩ]
    |
    +---------- GPIO 36
    |
  [10 kΩ]
    |
   GND
```

A tensão de saída do divisor é calculada por:

$$
V_{out} = V_{in} \times \frac{R_2}{R_1 + R_2}
$$

Considerando dois resistores de 10 kΩ:

$$
V_{out} = \frac{V_{in}}{2}
$$

Para uma tensão de entrada de 5 V, a saída ideal do divisor será de aproximadamente 2,5 V.

> A tensão deverá ser conferida com um multímetro antes da conexão ao ESP32. Não conecte diretamente uma saída de 5 V aos GPIOs. A alimentação também deverá suportar o consumo do aquecedor do MQ-135.

### Display OLED

| Característica | Valor |
|---|---|
| Controlador | SSD1306 |
| Resolução | 128 × 64 pixels |
| Interface | I2C |
| Endereço | 0x3C |
| SDA | GPIO 4 |
| SCL | GPIO 15 |
| RESET físico | GPIO 16 |

O display integrado da Heltec será utilizado no ambiente físico.

---

## Organização do repositório

A organização do repositório é:

```text
iot-environmental-monitoring/
│
├── firmware/
│   ├── firmware.ino
│   ├── ConfiguracaoHardware.h
│   ├── Configuracoes.h
│   ├── Credenciais.h.exemple
│   ├── CertificadoTLS.h
│   │
│   ├── Sensores.h
│   ├── Sensores.cpp
│   │
│   ├── Atuadores.h
│   ├── Atuadores.cpp
│   │
│   ├── ParametrosAmbientais.h
│   ├── ParametrosAmbientais.cpp
│   │
│   ├── ControleAmbiental.h
│   ├── ControleAmbiental.cpp
│   │
│   ├── DisplayOled.h
│   ├── DisplayOled.cpp
│   │
│   ├── ConexaoWiFi.h
│   ├── ConexaoWiFi.cpp
│   │
│   ├── ComunicacaoMQTT.h
│   └── ComunicacaoMQTT.cpp
│
├── simulacao/
│   ├── diagram.json
│   └── libraries.txt
│
├── dashboard/
│   └── smart_campus_dashboard.json
│
├── docs/
│
├── .gitignore
└── README.md
```

O arquivo `Credenciais.h` deve ser criado localmente a partir do modelo disponibilizado e não deve ser versionado.

O arquivo `dashboard/smart_campus_dashboard.json` contém a exportação do dashboard e está incluído no repositório.

---

## Arquitetura do firmware

O firmware foi desenvolvido utilizando uma arquitetura modular, buscando separar responsabilidades e facilitar a manutenção, a reutilização e a evolução do código.

| Módulo | Responsabilidade |
|---|---|
| `firmware.ino` | Inicialização e coordenação do sistema |
| `ConfiguracaoHardware` | Pinagem e seleção do hardware |
| `Configuracoes` | Identificação e parâmetros gerais |
| `Credenciais` | Credenciais Wi-Fi e MQTT |
| `CertificadoTLS` | Certificado utilizado na comunicação segura |
| `Sensores` | Coleta e tratamento das medições |
| `Atuadores` | Controle dos LEDs indicadores |
| `ParametrosAmbientais` | Validação e persistência dos limites |
| `ControleAmbiental` | Classificação das condições ambientais |
| `DisplayOLED` | Exibição local das informações |
| `ConexaoWiFi` | Gerenciamento da conectividade Wi-Fi |
| `ComunicacaoMQTT` | Comunicação com o ThingsBoard |

### Padrões de desenvolvimento

Foram adotadas as seguintes práticas:

- Separação de responsabilidades.
- Modularização do firmware.
- Utilização de arquivos de cabeçalho e implementação.
- Identificadores descritivos em português.
- Documentação das funções utilizando Doxygen.
- Centralização das configurações.
- Utilização de constantes para parâmetros do sistema.
- Validação dos dados recebidos.
- Tratamento de falhas de comunicação.
- Controle periódico das operações utilizando `millis()`.
- Persistência dos parâmetros ambientais.
- Controle de versão utilizando Git.

---

## Funcionamento do sistema

O sistema executa continuamente as atividades de monitoramento, classificação ambiental, atualização dos atuadores e comunicação com a plataforma IoT.

```mermaid
flowchart TD

    A[Inicialização] --> B[Carregar parâmetros ambientais]

    B --> C[Inicializar sensores, LEDs e OLED]

    C --> D[Gerenciar Wi-Fi e MQTT]

    D --> E[Realizar leitura dos sensores]

    E --> F{Medição válida?}

    F -->|Sim| G[Classificar condição ambiental]

    F -->|Não| H[Indicar falha no sensor]

    G --> I[Atualizar LEDs e OLED]

    H --> I

    I --> J{MQTT conectado?}

    J -->|Sim| K[Publicar telemetria quando necessário]

    J -->|Não| L[Manter processamento local]

    K --> M[Processar configurações remotas]

    L --> N[Gerenciar reconexão]

    M --> D

    N --> D
```

### Intervalos de execução

| Operação | Intervalo |
|---|---:|
| Leitura dos sensores | 5 segundos |
| Publicação periódica da telemetria | 10 segundos |
| Tentativa de reconexão Wi-Fi | 10 segundos |
| Tentativa de reconexão MQTT | 10 segundos |
| Solicitação de atributos pendentes | 15 segundos |
| Atualização do OLED | 1 segundo |
| Alternância das telas do OLED | 5 segundos |
| Tempo limite de conexão Wi-Fi | 15 segundos |

Alterações no estado ambiental também podem antecipar a publicação da telemetria.

---

## Classificação ambiental

O sistema realiza a classificação automática das condições ambientais com base nos limites definidos pelo usuário.

### Estados ambientais

| Estado | Indicador | Descrição |
|---|---|---|
| NORMAL | 🟢 Verde | Todas as medições estão dentro dos limites normais |
| ATENCAO | 🟡 Amarelo | Pelo menos uma medição exige atenção |
| ALERTA | 🔴 Vermelho | Pelo menos uma medição ultrapassa os limites de alerta |
| FALHA_SENSOR | 🟡 🔴 | Foi identificada uma falha nas medições |
| DESLIGADO | LEDs apagados | Sinalização desativada ou inicial |

### Limites ambientais padrão

| Parâmetro | Valor padrão |
|---|---:|
| Temperatura mínima normal | 20 °C |
| Temperatura máxima normal | 26 °C |
| Temperatura mínima de alerta | 16 °C |
| Temperatura máxima de alerta | 30 °C |
| Umidade mínima normal | 40% |
| Umidade máxima normal | 60% |
| Umidade mínima de alerta | 30% |
| Umidade máxima de alerta | 70% |
| Limite de atenção do gás | 40% |
| Limite de alerta do gás | 70% |

Os valores apresentados são parâmetros experimentais do projeto e podem ser modificados remotamente.

Não representam limites regulamentares ou critérios certificados de segurança ambiental.

### Classificação da temperatura

Considerando os limites padrão:

| Temperatura | Classificação |
|---|---|
| Abaixo de 16 °C | Alerta |
| De 16 °C até abaixo de 20 °C | Atenção |
| De 20 °C até 26 °C | Normal |
| Acima de 26 °C até 30 °C | Atenção |
| Acima de 30 °C | Alerta |

### Classificação da umidade

| Umidade relativa | Classificação |
|---|---|
| Abaixo de 30% | Alerta |
| De 30% até abaixo de 40% | Atenção |
| De 40% até 60% | Normal |
| Acima de 60% até 70% | Atenção |
| Acima de 70% | Alerta |

### Classificação da resposta relativa do gás

| Resposta relativa | Classificação |
|---|---|
| Abaixo de 40% | Normal |
| De 40% até abaixo de 70% | Atenção |
| A partir de 70% | Alerta |

### Prioridade da classificação

A classificação final considera a condição de maior gravidade entre todas as medições.

```mermaid
flowchart TD

    A[Receber medições] --> B{Medições válidas?}

    B -->|Não| C[FALHA_SENSOR]

    B -->|Sim| D{Existe condição de alerta?}

    D -->|Sim| E[ALERTA]

    D -->|Não| F{Existe condição de atenção?}

    F -->|Sim| G[ATENCAO]

    F -->|Não| H[NORMAL]
```

Por exemplo, mesmo que a temperatura e a umidade estejam dentro dos valores normais, uma resposta relativa do gás acima do limite de alerta fará com que o LED vermelho seja acionado.

### Normalização da leitura analógica

O conversor analógico-digital do ESP32 é utilizado com resolução de 12 bits.

Portanto, a leitura digital pode assumir valores entre 0 e 4095.

A resposta relativa é calculada por:

$$
R = \frac{ADC}{4095} \times 100
$$

Em que:

- R representa a resposta relativa percentual.
- ADC representa o valor da leitura analógica.

Para uma leitura de 1201:

$$
R = \frac{1201}{4095} \times 100
$$

$$
R \approx 29,3\%
$$

Esse percentual representa a resposta relativa à escala do conversor analógico-digital.

Não representa concentração de gases em ppm, percentual de gases presentes no ambiente ou um índice oficial de qualidade do ar.

---

## Persistência dos parâmetros

Os parâmetros ambientais são armazenados utilizando a biblioteca `Preferences` do ESP32, que utiliza a memória não volátil NVS (Non-Volatile Storage).

### Configuração do armazenamento

| Parâmetro | Valor |
|---|---|
| Biblioteca | Preferences |
| Namespace | ambiental |
| Chave | limites_v1 |
| Dados armazenados | Estrutura LimitesAmbientais |

### Fluxo de atualização

```mermaid
flowchart TD

    A[Receber novos limites] --> B{Configuração válida?}

    B -->|Não| C[Rejeitar configuração]

    B -->|Sim| D{Limites foram alterados?}

    D -->|Não| E[Manter configuração atual]

    D -->|Sim| F[Gravar na memória NVS]

    F --> G{Gravação bem-sucedida?}

    G -->|Sim| H[Aplicar novos limites]

    G -->|Não| I[Manter últimos limites válidos]

    H --> J[Reclassificar condição ambiental]
```

### Benefícios da persistência

- Preservação dos parâmetros ambientais.
- Redução de gravações desnecessárias na memória.
- Recuperação das configurações após reinicialização.
- Independência do processamento local em relação à nuvem.
- Manutenção dos últimos limites válidos durante falhas de comunicação.

A gravação dos novos limites foi confirmada durante os testes no Wokwi. A recuperação após reinicialização e perda de conectividade ainda deverá ser validada especificamente.

---

## Display OLED

O display OLED permite consultar informações ambientais e de conectividade diretamente no dispositivo.

### Tela de monitoramento

```text
+----------------------+
| LABORATORIO 01       |
|                      |
| TEMP: 25.0 C         |
| UMID: 55.0 %         |
| GAS:  29.3 %         |
|                      |
| ESTADO: NORMAL       |
+----------------------+
```

### Tela de conectividade

```text
+----------------------+
| CONECTIVIDADE        |
|                      |
| WIFI: CONECTADO      |
| MQTT: CONECTADO      |
| IP: 10.10.0.2        |
| RSSI: -72 dBm        |
|                      |
+----------------------+
```

As representações acima são ilustrativas.

### Controle remoto

O usuário pode ativar ou desativar o display diretamente pelo dashboard.

Quando o OLED está desligado:

- Os sensores continuam realizando medições.
- Os LEDs continuam funcionando.
- A classificação ambiental permanece ativa.
- A comunicação MQTT continua funcionando.
- A telemetria continua sendo publicada.

O controle modifica apenas a apresentação das informações no display.

---

## Comunicação MQTT

A comunicação entre o ESP32 e o ThingsBoard é realizada utilizando o protocolo MQTT (Message Queuing Telemetry Transport).

O MQTT é um protocolo leve de mensagens baseado no modelo de publicação e assinatura, adequado para aplicações de Internet das Coisas.

### Configurações de comunicação

| Parâmetro | Valor |
|---|---|
| Servidor | mqtt.thingsboard.cloud |
| Porta MQTT | 1883 |
| Porta MQTT com TLS | 8883 |
| Autenticação | Access Token |
| Keep Alive | 30 segundos |
| Socket Timeout MQTT | 5 segundos |
| Timeout do handshake TLS | 30 segundos |
| Buffer MQTT | 2048 bytes |

### Separação entre os ambientes

| Configuração | Hardware físico | Wokwi |
|---|---|---|
| Porta | 8883 | 1883 |
| TLS | Sim | Não |
| Cliente de rede | WiFiClientSecure | WiFiClient |
| Certificado CA | Necessário | Não utilizado |
| Sincronização NTP | Necessária para TLS | Não necessária |
| Credenciais | Individuais e definitivas | Temporárias |
| Estado | Implementado, aguardando validação | Validado |

A utilização de MQTT sem TLS no Wokwi foi adotada temporariamente devido a problemas observados durante a negociação TLS no ambiente simulado.

A versão definitiva do firmware mantém a utilização de comunicação criptografada e validação do certificado do servidor.

### Tópicos MQTT

| Tópico | Operação |
|---|---|
| `v1/devices/me/telemetry` | Publicação de telemetria |
| `v1/devices/me/attributes` | Publicação de atributos do cliente |
| `v1/devices/me/attributes` | Recebimento de atributos compartilhados |
| `v1/devices/me/attributes/request/1` | Solicitação de configurações |
| `v1/devices/me/attributes/response/+` | Recebimento de respostas |

A publicação de mensagens utiliza QoS 0, enquanto as inscrições nos tópicos de atributos solicitam QoS 1.

### Fluxo de comunicação

```mermaid
sequenceDiagram

    participant E as ESP32
    participant T as ThingsBoard
    participant U as Usuário

    E->>T: Autenticação MQTT

    E->>T: Inscrição nos tópicos de atributos

    E->>T: Solicitação dos parâmetros ambientais

    T-->>E: Atributos compartilhados

    E->>E: Validar e aplicar configurações

    E->>T: Publicar configuração aplicada

    loop Monitoramento periódico

        E->>E: Ler sensores

        E->>E: Classificar ambiente

        E->>T: Publicar telemetria

        T-->>U: Atualizar dashboard

    end

    U->>T: Alterar limites ambientais

    T-->>E: Enviar atributos compartilhados

    E->>E: Validar e persistir parâmetros

    E->>E: Atualizar sinalização

    E->>T: Confirmar configuração aplicada

    E->>T: Publicar novo estado ambiental
```

---

## Integração com o ThingsBoard

O ThingsBoard Cloud é utilizado como plataforma central de gerenciamento dos dispositivos, armazenamento de telemetria e disponibilização do dashboard.

### Dispositivos cadastrados

| Dispositivo | Identificador |
|---|---:|
| Laboratorio-01 | 1 |
| Laboratorio-02 | 2 |

Cada dispositivo possui um Access Token individual para autenticação MQTT.

### Telemetria publicada

| Chave | Tipo | Descrição |
|---|---|---|
| `laboratorioId` | Inteiro | Identificador do laboratório |
| `medicaoValida` | Booleano | Validade das medições |
| `temperaturaCelsius` | Float | Temperatura em graus Celsius |
| `umidadePercentual` | Float | Umidade relativa |
| `leituraBrutaGas` | Inteiro | Leitura analógica do gás |
| `respostaRelativaGasPercentual` | Float | Resposta relativa do gás |
| `gasSimulado` | Booleano | Indica utilização de sensor simulado |
| `estadoAmbiental` | String | Classificação ambiental |
| `ledVerdeLigado` | Booleano | Estado do LED verde |
| `ledAmareloLigado` | Booleano | Estado do LED amarelo |
| `ledVermelhoLigado` | Booleano | Estado do LED vermelho |
| `intensidadeSinalWiFi` | Inteiro | Intensidade do sinal Wi-Fi |
| `displayAtivo` | Booleano | Estado do OLED |
| `modoSimulacao` | Booleano | Identifica o ambiente de execução |
| `atributosSincronizados` | Booleano | Estado da sincronização |
| `statusConfiguracao` | String | Resultado da configuração |

### Exemplo de telemetria

Exemplo baseado nos dados transmitidos durante os testes no Wokwi:

```json
{
    "laboratorioId": 1,
    "medicaoValida": true,
    "temperaturaCelsius": 25,
    "umidadePercentual": 55,
    "leituraBrutaGas": 1201,
    "respostaRelativaGasPercentual": 29.32845,
    "gasSimulado": true,
    "estadoAmbiental": "ATENCAO",
    "ledVerdeLigado": false,
    "ledAmareloLigado": true,
    "ledVermelhoLigado": false,
    "intensidadeSinalWiFi": -72,
    "displayAtivo": true,
    "modoSimulacao": true,
    "atributosSincronizados": true,
    "statusConfiguracao": "APLICADA"
}
```

Quando uma medição é considerada inválida, os campos referentes às medições ambientais são omitidos da publicação.

O ThingsBoard poderá manter os últimos valores válidos armazenados.

### Atributos compartilhados

Os atributos compartilhados permitem enviar configurações da plataforma para os dispositivos.

| Atributo | Tipo | Finalidade |
|---|---|---|
| `limitesAmbientais` | JSON | Configuração dos limites ambientais |
| `displayAtivo` | Booleano | Controle do display OLED |

### Configuração dos limites ambientais

O atributo `limitesAmbientais` possui a seguinte estrutura:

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

Os dez parâmetros devem ser enviados conjuntamente para preservar a consistência das configurações ambientais.

### Atributos do cliente

Os atributos do cliente são publicados pelo ESP32 para disponibilizar informações sobre sua identificação e as configurações efetivamente aplicadas.

| Atributo | Finalidade |
|---|---|
| `laboratorioId` | Identificação do laboratório |
| `nomeLaboratorio` | Nome do laboratório |
| `modoSimulacao` | Ambiente de execução |
| `modeloPlaca` | Modelo do microcontrolador |
| `modeloSensorDHT` | Modelo do sensor |
| `limitesAplicados` | Limites aceitos pelo dispositivo |
| `statusConfiguracao` | Resultado da última configuração |
| `displayAtivoAplicado` | Estado aplicado ao OLED |

### Status das configurações

| Status | Significado |
|---|---|
| PADRAO_OU_LOCAL | Utilização dos limites padrão ou armazenados |
| APLICADA | Configuração recebida e aplicada |
| REJEITADA | Configuração inválida |
| ERRO_MEMORIA | Falha ao persistir a configuração |

O atributo compartilhado representa a configuração solicitada pelo usuário.

O atributo `limitesAplicados` representa a configuração efetivamente aceita pelo microcontrolador.

Essa distinção permite identificar situações em que uma configuração armazenada na plataforma não foi aceita pelo dispositivo.

---

## Dashboard

### Acesso público

[Abrir o dashboard público de monitoramento ambiental](https://thingsboard.cloud/dashboard/2c76b8a0-f0de-11f1-b8ac-4bd49425d19e?publicId=5f49a2d0-f113-11f1-936b-8d8435d4f409)

O link permite acessar o painel disponibilizado para a apresentação. As medições em tempo real dependem dos dispositivos ou da simulação estarem conectados; sem novas publicações, o painel pode mostrar os últimos valores armazenados. O acesso às configurações e aos comandos depende das permissões da sessão do ThingsBoard.

A exportação está em [`dashboard/smart_campus_dashboard.json`](dashboard/smart_campus_dashboard.json). Ao importar em outra conta, cadastre os dispositivos e ajuste os Entity Aliases para apontar aos dispositivos dessa conta. A exportação do painel não inclui o histórico de telemetria armazenado no ThingsBoard.

O dashboard foi desenvolvido utilizando o ThingsBoard Cloud para disponibilizar uma interface centralizada de monitoramento e configuração dos dois laboratórios.

A interface foi organizada de maneira a facilitar a identificação dos ambientes, a interpretação das medições e a configuração remota dos dispositivos.

### Organização do dashboard

O dashboard está dividido em três áreas principais:

1. Monitoramento ambiental dos laboratórios.
2. Histórico comparativo das medições.
3. Configurações remotas dos dispositivos.

### Monitoramento ambiental

Cada laboratório possui três indicadores numéricos:

- Temperatura.
- Umidade relativa.
- Resposta relativa do gás.

Os indicadores utilizam widgets do tipo `Value card`.

Foram utilizadas cores distintas para facilitar a identificação das medições:

| Medição | Cor |
|---|---|
| Temperatura | Laranja |
| Umidade | Azul |
| Resposta do gás | Verde-petróleo |

Também são apresentados três LEDs virtuais que representam o estado dos LEDs físicos conectados ao ESP32.

### Sinalização dos LEDs

Os indicadores utilizam widgets do tipo `Led indicator`, associados às chaves de telemetria:

- `ledVerdeLigado`
- `ledAmareloLigado`
- `ledVermelhoLigado`

A interface permite identificar visualmente as condições normal, atenção e alerta.

Não foi incluído um indicador textual adicional de classificação, pois os próprios LEDs possuem títulos que identificam cada condição.

### Gráficos históricos

O dashboard possui três gráficos:

- Histórico de temperatura.
- Histórico de umidade.
- Histórico da resposta relativa do gás.

Cada gráfico possui duas fontes de dados independentes, permitindo a comparação entre os laboratórios.

| Laboratório | Cor da série |
|---|---|
| Laboratório 01 | Laranja |
| Laboratório 02 | Azul |

Os gráficos permitem consultar as medições armazenadas ao longo do tempo, analisar tendências e observar alterações nas condições ambientais.

A janela temporal pode ser modificada pelo usuário.

### Controle remoto do OLED

O controle do display foi implementado utilizando o widget `Single Switch`.

O widget consulta e atualiza o atributo compartilhado `displayAtivo`.

| Ação | Operação |
|---|---|
| Initial state | Consultar atributo compartilhado |
| Turn On | Definir displayAtivo como true |
| Turn Off | Definir displayAtivo como false |

O controle não utiliza chamadas RPC.

As alterações são transmitidas ao ESP32 por meio dos atributos compartilhados e processadas pelo módulo de comunicação MQTT.

### Formulário de configuração ambiental

Foi desenvolvido um formulário personalizado para permitir a configuração remota dos limites ambientais sem necessidade de edição manual de objetos JSON.

O formulário é aberto por meio do widget `Action Button`, utilizando uma ação personalizada com template HTML.

Foram utilizadas as tecnologias:

- HTML para estruturação.
- CSS para estilização.
- JavaScript para processamento e validação.
- Componentes Angular Material disponibilizados pelo ThingsBoard.
- Serviço customDialog para abertura da janela.
- Serviço attributeService para leitura e atualização dos atributos.

O formulário é dividido em três grupos.

#### Temperatura

- Temperatura mínima normal.
- Temperatura máxima normal.
- Temperatura mínima de alerta.
- Temperatura máxima de alerta.

#### Umidade

- Umidade mínima normal.
- Umidade máxima normal.
- Umidade mínima de alerta.
- Umidade máxima de alerta.

#### Resposta relativa do gás

- Limite de atenção.
- Limite de alerta.

### Operações do formulário

| Operação | Descrição |
|---|---|
| Carregar | Consulta os parâmetros cadastrados no ThingsBoard |
| Editar | Permite modificar os limites individualmente |
| Validar | Verifica a consistência dos valores |
| Salvar | Atualiza o atributo compartilhado |
| Restaurar padrões | Recupera os valores padrão no formulário |
| Cancelar | Fecha a janela sem enviar alterações pendentes |

A restauração dos valores padrão somente é enviada ao dispositivo quando o usuário confirma a operação utilizando o botão Salvar.

### Validação dos parâmetros

A validação é realizada tanto no dashboard quanto no firmware.

Para temperatura e umidade:

```text
Mínimo de alerta
        <
Mínimo normal
        <
Máximo normal
        <
Máximo de alerta
```

Para o sensor de gás:

```text
0 <= Limite de atenção < Limite de alerta <= 100
```

Também são verificadas as faixas numéricas aceitas:

| Parâmetro | Faixa de validação |
|---|---|
| Temperatura | -40 °C a 80 °C |
| Umidade | 0% a 100% |
| Resposta relativa do gás | 0% a 100% |

A faixa de temperatura corresponde à validação geral do software e não à faixa de operação garantida do DHT11.

A validação no firmware permanece necessária mesmo quando os dados já foram validados pelo dashboard.

### Fluxo de configuração remota

```mermaid
flowchart TD

    A[Usuário abre formulário] --> B[Consultar atributos compartilhados]

    B --> C[Apresentar configurações atuais]

    C --> D[Usuário modifica os valores]

    D --> E{Configuração válida?}

    E -->|Não| F[Exibir mensagem de erro]

    F --> D

    E -->|Sim| G[Salvar atributo no ThingsBoard]

    G --> H[Enviar configuração via MQTT]

    H --> I[ESP32 valida novamente]

    I --> J{Configuração aceita?}

    J -->|Sim| K[Persistir e aplicar limites]

    J -->|Não| L[Preservar limites anteriores]

    K --> M[Atualizar LEDs e telemetria]

    L --> M
```

### Entity Aliases

| Alias | Dispositivo |
|---|---|
| Laboratorio-01 | Laboratorio-01 |
| Laboratorio-02 | Laboratorio-02 |

Os aliases permitem associar os widgets aos dispositivos correspondentes.

O código do formulário utiliza o identificador da entidade associado ao widget, permitindo sua reutilização nos dois laboratórios sem necessidade de alterar o HTML, CSS ou JavaScript.

### Exportação do dashboard

O dashboard deverá ser exportado em formato JSON pelo ThingsBoard e armazenado em:

```text
dashboard/smart_campus_dashboard.json
```

Para importar o dashboard em outra conta ou instalação do ThingsBoard, poderá ser necessário recriar os dispositivos e atualizar os Entity Aliases.

---

## Instalação e configuração

### Pré-requisitos

- Arduino IDE ou VS Code configurado para desenvolvimento ESP32.
- Arduino Framework para ESP32.
- Cabo USB de dados.
- Conta no ThingsBoard Cloud.
- Acesso a uma rede Wi-Fi de 2,4 GHz.
- Conta no Wokwi para execução da simulação.

### Bibliotecas necessárias

```text
DHT sensor library for ESPx
PubSubClient
ArduinoJson
Adafruit SSD1306
Adafruit GFX Library
```

O código utiliza a versão 7 da biblioteca ArduinoJson.

Dependências adicionais, como Adafruit BusIO, deverão ser instaladas caso sejam solicitadas pelo gerenciador de bibliotecas.

As bibliotecas abaixo são disponibilizadas pelo ambiente ESP32:

```cpp
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <Preferences.h>
#include <time.h>
```

### Configuração do ambiente

O arquivo `ConfiguracaoHardware.h` permite selecionar o ambiente de execução.

Para utilização do hardware físico:

```cpp
#define MODO_SIMULACAO 0
```

Para utilização do Wokwi:

```cpp
#define MODO_SIMULACAO 1
```

### Configuração do laboratório

No arquivo `Configuracoes.h`, configure:

```cpp
constexpr uint8_t LABORATORIO_ID = 1;
```

Para o segundo laboratório:

```cpp
constexpr uint8_t LABORATORIO_ID = 2;
```

Cada dispositivo deverá utilizar o token de autenticação correspondente ao laboratório selecionado.

### Configuração das credenciais

Crie o arquivo:

```text
firmware/Credenciais.h
```

Utilize o arquivo `Credenciais.h.exemple` como referência.

Configure:

```cpp
constexpr char WIFI_SSID[] =
    "NOME_DA_REDE";

constexpr char WIFI_SENHA[] =
    "SENHA_DA_REDE";

constexpr int WIFI_CANAL = 0;
```

Preencha também o token MQTT do dispositivo de acordo com a estrutura de credenciais utilizada pelo firmware.

### Configuração TLS

No hardware físico, utilize:

```cpp
constexpr uint16_t MQTT_PORTA = 8883;
```

O certificado CA utilizado para validar o servidor deve estar disponível no arquivo `CertificadoTLS.h`.

O ESP32 realiza a sincronização do relógio por NTP antes de iniciar a conexão segura.

### Cadastro dos dispositivos no ThingsBoard

1. Acesse https://thingsboard.cloud/.
2. Entre na seção Devices.
3. Cadastre o dispositivo Laboratorio-01.
4. Cadastre o dispositivo Laboratorio-02.
5. Consulte as credenciais de cada dispositivo.
6. Configure o Access Token correspondente em cada ESP32.
7. Configure os atributos compartilhados iniciais.
8. Importe ou configure o dashboard.
9. Verifique os Entity Aliases.
10. Execute o firmware e confira a telemetria recebida.

---

## Simulação no Wokwi

> **Atenção à versão entregue:** os arquivos de `firmware/` estão configurados para o hardware físico (`MODO_SIMULACAO 0`) e usam `WiFiClientSecure` na porta 8883. Alterar somente `MODO_SIMULACAO` não seleciona MQTT sem TLS automaticamente. Os testes de integração descritos abaixo foram feitos com uma cópia adaptada para o Wokwi, usando `WiFiClient` e porta 1883.

Para montar o projeto no Wokwi, copie os módulos de `firmware/` para o projeto, use `firmware.ino` como `sketch.ino`, adicione `simulacao/diagram.json` e `simulacao/libraries.txt`, crie `Credenciais.h` a partir do modelo e selecione `MODO_SIMULACAO 1`. Para reproduzir o transporte sem TLS dos testes, adapte também o cliente de rede e a porta conforme descrito abaixo; o caminho TLS inclui sincronização de relógio e configuração do certificado em `ComunicacaoMQTT.cpp`.

A simulação foi utilizada para desenvolver e validar o comportamento do sistema antes da montagem física.

Foram utilizados componentes virtuais equivalentes aos componentes físicos disponíveis.

### Configuração da rede virtual

```cpp
constexpr char WIFI_SSID[] =
    "Wokwi-GUEST";

constexpr char WIFI_SENHA[] =
    "";

constexpr int WIFI_CANAL = 6;
```

### Configuração MQTT

A versão temporária utilizada no Wokwi possui:

```cpp
constexpr char MQTT_SERVIDOR[] =
    "mqtt.thingsboard.cloud";

constexpr uint16_t MQTT_PORTA = 1883;
```

O cliente utilizado é:

```cpp
WiFiClient clienteRede;

PubSubClient clienteMQTT(clienteRede);
```

A versão física permanece utilizando:

```cpp
WiFiClientSecure clienteSeguro;

PubSubClient clienteMQTT(clienteSeguro);
```

### Arquivos específicos da simulação

Os seguintes arquivos possuem adaptações para o ambiente Wokwi:

- `ConfiguracaoHardware.h`
- `Configuracoes.h`
- `Credenciais.h`
- `ComunicacaoMQTT.cpp`

O arquivo principal é denominado `sketch.ino` no ambiente Wokwi.

Os demais módulos mantêm a mesma lógica de monitoramento, classificação, atuação e configuração ambiental.

### Justificativa da utilização de sensores simulados

O DHT22 foi utilizado para representar as medições de temperatura e umidade durante os testes.

O potenciômetro foi utilizado para representar a resposta analógica do MQ-135, permitindo simular diferentes condições ambientais de maneira controlada.

A utilização desses componentes possibilitou validar:

- Coleta das medições.
- Normalização dos dados.
- Classificação ambiental.
- Acionamento dos LEDs.
- Exibição no OLED.
- Comunicação com o ThingsBoard.
- Configuração remota dos parâmetros.
- Atualização do dashboard.

---

## Testes realizados

### Testes de classificação ambiental

Considerando os limites padrão:

| Temperatura | Umidade | Gás relativo | Resultado esperado |
|---:|---:|---:|---|
| 25 °C | 55% | 29,3% | Normal |
| 28 °C | 55% | 29,3% | Atenção |
| 35 °C | 55% | 29,3% | Alerta |
| 25 °C | 65% | 29,3% | Atenção |
| 25 °C | 80% | 29,3% | Alerta |
| 25 °C | 55% | 50% | Atenção |
| 25 °C | 55% | 85% | Alerta |

A classificação e o acionamento dos três LEDs foram validados durante a simulação.

### Teste da comunicação MQTT

A conexão com o ThingsBoard foi estabelecida utilizando MQTT na porta 1883.

O monitor serial apresentou:

```text
[MQTT] Conectando ao servidor: mqtt.thingsboard.cloud:1883
[MQTT] Conexao estabelecida.
[MQTT] Solicitando configuracoes remotas.
[MQTT] Telemetria enviada.
[MQTT] Sincronizacao concluida.
```

O recebimento das informações também foi confirmado no dashboard.

### Teste de configuração remota

Durante o teste, foram utilizadas as seguintes condições:

| Medição | Valor |
|---|---:|
| Temperatura | 25 °C |
| Umidade | 55% |
| Resposta relativa do gás | 29,3% |

Inicialmente, a temperatura máxima normal estava configurada como 26 °C, resultando em uma condição normal.

Posteriormente, o limite foi alterado remotamente para 24 °C.

O sistema passou automaticamente para a condição de atenção, sem alteração nas medições dos sensores.

```text
[PARAMETROS] Novos limites aplicados e salvos.
[MQTT] Configuracao remota aplicada.
[CONTROLE] Novo estado ambiental: ATENCAO
[MQTT] Telemetria enviada.
```

O teste confirmou o funcionamento da comunicação bidirecional, da persistência dos novos parâmetros e da atualização automática dos atuadores.

### Teste de configuração inválida

Foi enviada uma configuração com temperatura máxima normal de 35 °C e temperatura máxima de alerta de 30 °C.

Como os valores violavam as regras de consistência, a configuração foi rejeitada.

```text
[MQTT] Configuracao remota invalida.
```

Os limites anteriormente válidos foram preservados.

### Teste do controle remoto do OLED

O display foi ativado e desativado remotamente pelo dashboard.

O dispositivo respondeu às alterações do atributo compartilhado `displayAtivo`, mantendo as demais funcionalidades em execução.

### Teste dos gráficos históricos

Os valores de temperatura, umidade e resposta relativa do gás foram transmitidos ao ThingsBoard.

A alteração das medições durante a simulação permitiu verificar sua representação nos gráficos históricos.

### Teste do formulário personalizado

O formulário desenvolvido para o dashboard foi utilizado para:

- Consultar os parâmetros ambientais cadastrados.
- Alterar os limites ambientais.
- Salvar configurações válidas.
- Rejeitar configurações inválidas.
- Restaurar os limites padrão.
- Verificar a atualização dos LEDs após a alteração dos parâmetros.

Os testes realizados no Laboratório 01 foram concluídos com sucesso.

### Situação dos testes

Atualizado em 05/12/2026.

#### Firmware

- [x] Compilação no Wokwi.
- [x] Leitura de temperatura.
- [x] Leitura de umidade.
- [x] Leitura analógica do gás simulado.
- [x] Normalização da resposta analógica.
- [x] Classificação ambiental.
- [x] Acionamento do LED verde.
- [x] Acionamento do LED amarelo.
- [x] Acionamento do LED vermelho.
- [x] Exibição das informações no OLED.
- [x] Conexão Wi-Fi.
- [x] Comunicação MQTT sem TLS.
- [x] Publicação de telemetria.
- [x] Sincronização de atributos compartilhados.
- [x] Recebimento das configurações remotas.
- [x] Rejeição de configurações inválidas.
- [x] Gravação dos parâmetros ambientais.
- [x] Controle remoto do OLED.
- [ ] Recuperação dos parâmetros após reinicialização.
- [ ] Validação específica da reconexão automática.
- [ ] Validação do funcionamento durante perda de internet.

#### Dashboard

- [x] Organização dos dois laboratórios.
- [x] Indicadores de temperatura.
- [x] Indicadores de umidade.
- [x] Indicadores da resposta relativa do gás.
- [x] Representação dos LEDs.
- [x] Gráficos históricos comparativos.
- [x] Visualização dos dados do Laboratório 01.
- [x] Controle remoto do OLED.
- [x] Formulário personalizado.
- [x] Carregamento das configurações atuais.
- [x] Validação dos limites ambientais.
- [x] Atualização remota das configurações.
- [x] Restauração dos valores padrão.
- [x] Finalização da interface.
- [x] Exportação do dashboard incluída no repositório.

#### Hardware físico

- [ ] Conferência da pinagem da Heltec.
- [ ] Validação da alimentação dos componentes.
- [ ] Validação do divisor de tensão do MQ-135.
- [ ] Compilação e gravação do firmware físico.
- [ ] Teste de comunicação MQTT com TLS.
- [ ] Montagem do Laboratório 01.
- [ ] Montagem do Laboratório 02.
- [ ] Teste simultâneo dos dois laboratórios.
- [ ] Validação final do sistema físico.

---

## Diagnóstico de problemas

### Problemas observados durante a negociação TLS

Durante a integração inicial no Wokwi, foram observados erros na negociação TLS com o servidor MQTT.

Inicialmente, foi identificado um problema na formatação do certificado PEM:

```text
[TLS] Codigo do erro: -4396
```

Após a correção do certificado, foi identificado um erro de interrupção da conexão:

```text
[TLS] Codigo do erro: -80
[TLS] Descricao: UNKNOWN ERROR CODE (0050)
```

Foram realizados testes adicionais de conectividade TCP e negociação TLS.

O teste TCP foi concluído com sucesso, enquanto a negociação TLS continuou apresentando falhas, inclusive em um teste isolado sem validação do certificado.

A origem exata da interrupção não foi determinada.

Como alternativa temporária para validação funcional, foi utilizada a comunicação MQTT na porta 1883, que permitiu estabelecer a conexão e concluir os testes de integração com o ThingsBoard.

### Teste de conectividade

No Windows, é possível utilizar o PowerShell:

```powershell
Test-NetConnection mqtt.thingsboard.cloud -Port 1883

Test-NetConnection mqtt.thingsboard.cloud -Port 8883
```

Um teste TCP bem-sucedido não garante que a negociação TLS ou a autenticação MQTT também serão concluídas.

### Códigos de retorno MQTT

| Código | Significado |
|---:|---|
| -4 | Tempo limite da conexão |
| -3 | Conexão perdida |
| -2 | Falha ao estabelecer conexão |
| -1 | Desconectado |
| 0 | Conectado |
| 1 | Versão do protocolo rejeitada |
| 2 | Identificador de cliente rejeitado |
| 3 | Servidor indisponível |
| 4 | Credenciais inválidas |
| 5 | Dispositivo não autorizado |

### Telemetria não apresentada no dashboard

Verifique:

- Conexão Wi-Fi.
- Estado da conexão MQTT.
- Token do dispositivo.
- Identificador do laboratório.
- Entity Alias do widget.
- Nome exato da chave de telemetria.
- Horário da última atualização.
- Intervalo temporal selecionado nos gráficos.

### Configurações remotas não aplicadas

Verifique:

- Se o dispositivo está conectado.
- Se o atributo pertence ao escopo Shared attributes.
- Se o atributo `limitesAmbientais` possui tipo JSON.
- Se os dez campos foram enviados corretamente.
- Se os valores respeitam as regras de validação.
- Se o atributo `statusConfiguracao` indica APLICADA.
- Se `limitesAplicados` corresponde aos valores solicitados.

---

## Segurança

A segurança das credenciais e da comunicação é considerada no desenvolvimento do sistema.

### Credenciais

O arquivo `Credenciais.h` não deve ser incluído no repositório.

O arquivo `.gitignore` deve impedir seu versionamento.

Exemplo:

```gitignore
Credenciais.h
**/Credenciais.h

.pio/
.vscode/
build/

*.bin
*.elf
*.map
```

Caso um arquivo de credenciais já tenha sido versionado, apenas adicioná-lo ao `.gitignore` não remove o conteúdo do histórico do Git.

Credenciais expostas devem ser substituídas.

### Comunicação segura

A versão física do firmware foi desenvolvida para utilizar:

- MQTT sobre TLS.
- Validação do certificado CA.
- Sincronização do relógio por NTP.
- Tokens individuais para autenticação.

A comunicação sem TLS foi utilizada exclusivamente como alternativa temporária durante os testes no Wokwi.

Tokens descartáveis devem ser utilizados nesse ambiente e substituídos antes da implantação definitiva.

### Validação das configurações

A validação dos parâmetros é realizada em duas etapas:

1. Validação no formulário do dashboard.
2. Validação no firmware do ESP32.

Essa abordagem evita que configurações inconsistentes sejam aplicadas ao dispositivo, mesmo que os atributos sejam modificados diretamente pela plataforma.

### Controle de acesso

O gerenciamento dos dispositivos e das configurações é realizado por meio da sessão autenticada do ThingsBoard.

O formulário personalizado utiliza os serviços internos da plataforma e não depende da exposição dos tokens dos dispositivos no código JavaScript.

---

## Limitações

Apesar das funcionalidades implementadas, o projeto apresenta algumas limitações.

- O MQ-135 não foi calibrado para determinar concentrações absolutas de gases.
- A resposta percentual representa a escala relativa do ADC.
- Os limites ambientais são experimentais.
- O sistema não substitui equipamentos certificados de monitoramento ambiental.
- Não existe armazenamento local do histórico de telemetria durante desconexões.
- Mensagens publicadas com QoS 0 não possuem garantia de entrega.
- A versão simulada utiliza MQTT sem criptografia.
- A comunicação TLS no hardware físico ainda precisa ser validada.
- As tentativas de conexão podem provocar atrasos temporários no processamento local.
- O estado do OLED é recuperado pela configuração remota, não sendo persistido localmente pelo módulo atual.
- O dashboard pode apresentar a última medição armazenada mesmo quando o dispositivo está desconectado.
- O dashboard não possui um indicador dedicado de conectividade Online/Offline.
- A operação simultânea dos dois laboratórios ainda precisa ser validada.
- A persistência após reinicialização ainda necessita de testes específicos.

---

## Trabalhos futuros

Como possibilidades de evolução do sistema, destacam-se:

- Calibração experimental do sensor de gases.
- Utilização de sensores ambientais de maior precisão.
- Inclusão de indicadores explícitos de conectividade.
- Notificações automáticas em condições de alerta.
- Envio de alertas por e-mail.
- Armazenamento temporário de telemetria durante desconexões.
- Implementação de estratégias adicionais de garantia de entrega.
- Ampliação do sistema para outras salas e laboratórios.
- Utilização de redes LoRa para ambientes com cobertura Wi-Fi limitada.
- Integração com sistemas de ventilação e climatização.
- Análise estatística das medições ambientais.
- Desenvolvimento de mecanismos adicionais de segurança e gerenciamento dos dispositivos.

Essas possibilidades não fazem parte do escopo atual do projeto.

---

## Referências

- [Espressif — ESP32 Arduino Core](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [Espressif — Preferences](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/preferences.html)
- [Heltec — WiFi LoRa 32 V2](https://heltec.org/project/wifi-lora-32v2)
- [ThingsBoard Cloud](https://thingsboard.cloud/)
- [ThingsBoard — Documentação](https://thingsboard.io/docs/)
- [ThingsBoard — MQTT API](https://thingsboard.io/docs/paas/reference/mqtt-api/)
- [ThingsBoard — Attributes](https://thingsboard.io/docs/paas/user-guide/attributes/)
- [ThingsBoard — Dashboards](https://thingsboard.io/docs/paas/user-guide/dashboards/)
- [Wokwi — ESP32 Wi-Fi](https://docs.wokwi.com/guides/esp32-wifi)
- [MQTT Protocol](https://mqtt.org/)
- [PubSubClient](https://pubsubclient.knolleary.net/)
- [ArduinoJson](https://arduinojson.org/)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)

---

Projeto desenvolvido para fins acadêmicos, com aplicação dos conceitos de Internet das Coisas, sistemas embarcados, comunicação em rede, computação em nuvem e monitoramento ambiental.

**Universidade Federal de Lavras — UFLA | 2026**
