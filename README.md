# Vinheria Agnello — Sistema de Monitoramento Ambiental

Sistema embarcado de monitoramento de **luminosidade, temperatura e umidade** desenvolvido para a Vinheria Agnello, uma loja de vinhos tradicional. O objetivo é preservar a qualidade do vinho controlando, em tempo real, as três condições ambientais que mais afetam o produto, com leitura no display e alertas visuais e sonoros sempre que algo sai da faixa segura.

> Projeto acadêmico desenvolvido para a disciplina Edge Computing & Computer Systems (Checkpoint 02), do curso de Engenharia de Software da FIAP.

## Contexto

O vinho é um produto sensível. Três fatores do ambiente onde ele é armazenado definem se a garrafa chega perfeita ao consumidor:

- **Luminosidade:** a luz, principalmente a ultravioleta, altera os compostos do vinho. O ideal é manter o ambiente em penumbra.
- **Temperatura:** calor excessivo e variações bruscas geram aromas indesejados. A faixa de trabalho do projeto é de 10 °C a 15 °C.
- **Umidade:** umidade de menos resseca a rolha; de mais danifica rótulos e prolifera fungos. A faixa de trabalho é de 50% a 70%.

O sistema monitora essas grandezas continuamente e avisa o responsável no momento em que qualquer uma delas sai do ideal.

## Simulação

Projeto no Wokwi: https://wokwi.com/projects/464747709220553729

## Componentes

| Quantidade | Componente |
|:---:|:---|
| 1 | Arduino Uno |
| 1 | Sensor DHT22 (temperatura e umidade) |
| 1 | Módulo fotoresistor (LDR) com saída analógica |
| 1 | Display LCD 16x2 com módulo I2C |
| 1 | LED verde |
| 1 | LED amarelo |
| 1 | LED vermelho |
| 1 | Buzzer |
| 3 | Resistores de 220 Ω (um para cada LED) |
| 1 | Protoboard e jumpers |

## Ligações (pinout)

| Componente | Pino do componente | Pino do Arduino |
|:---|:---|:---:|
| Display LCD (I2C) | SDA | A4 |
| Display LCD (I2C) | SCL | A5 |
| Sensor DHT22 | DATA | D2 |
| Fotoresistor (LDR) | AO | A0 |
| LED verde | Anodo (com resistor 220 Ω) | D5 |
| Buzzer | Sinal | D6 |
| LED vermelho | Anodo (com resistor 220 Ω) | D7 |
| LED amarelo | Anodo (com resistor 220 Ω) | D8 |

O endereço I2C do display utilizado é `0x27`. Os catodos dos LEDs são ligados ao GND através dos resistores de 220 Ω.

## Imagem do circuito

![Circuito do projeto](circuito.jpeg)

## Como funciona

O sistema lê os sensores, calcula a **média de 5 leituras** e atualiza as saídas a cada **5 segundos**, evitando alarmes falsos por uma leitura isolada. O display alterna entre três telas (luminosidade, temperatura e umidade), e os LEDs e o buzzer indicam o estado atual.

### Luminosidade

| Estado | Faixa | LED | Mensagem no display | Buzzer |
|:---|:---|:---|:---|:---:|
| Escuro | até 33% | Verde* | Ambiente Escuro | desligado |
| Meia luz | 34% a 66% | Amarelo | Ambiente a meia luz | desligado |
| Muito claro | acima de 66% | Vermelho | Ambiente muito CLARO | ligado |

\* O LED verde acende apenas quando o ambiente está escuro **e** a temperatura e a umidade também estão dentro do ideal, sinalizando que está tudo certo.

### Temperatura

| Estado | Faixa | LED | Mensagem no display | Buzzer |
|:---|:---|:---|:---|:---:|
| Normal | 10 °C a 15 °C | (Verde, se tudo OK) | Temperatura OK | desligado |
| Alta | acima de 15 °C | Amarelo | Temp. Alta | ligado |
| Baixa | abaixo de 10 °C | Amarelo | Temp. Baixa | ligado |

### Umidade

| Estado | Faixa | LED | Mensagem no display | Buzzer |
|:---|:---|:---|:---|:---:|
| Normal | 50% a 70% | (Verde, se tudo OK) | Umidade OK | desligado |
| Alta | acima de 70% | Vermelho | Umidade. Alta | ligado |
| Baixa | abaixo de 50% | Vermelho | Umidade. Baixa | ligado |

### Lógica dos alertas

- **LED verde:** ambiente escuro e temperatura e umidade dentro do ideal.
- **LED amarelo:** ambiente a meia luz ou temperatura fora da faixa.
- **LED vermelho:** ambiente muito claro ou umidade fora da faixa.
- **Buzzer:** dispara sempre que houver qualquer condição crítica (muito claro, temperatura ou umidade fora da faixa).

## Bibliotecas utilizadas

- `DHT sensor library` (leitura do sensor DHT22)
- `LiquidCrystal I2C` (controle do display LCD via I2C)
- `Wire` (comunicação I2C, nativa do Arduino)

No Wokwi, as bibliotecas são adicionadas automaticamente a partir dos `#include` do código.

## Como executar

1. Abra o projeto no Wokwi pelo link acima, ou clone este repositório e abra o `sketch.ino` na IDE do Arduino.
2. Na IDE do Arduino, instale as bibliotecas `DHT sensor library` e `LiquidCrystal I2C` pelo Gerenciador de Bibliotecas.
3. Inicie a simulação. Ajuste os sliders do DHT22 (temperatura e umidade) e do fotoresistor (luz) para testar cada estado.
4. Acompanhe os valores pelo Serial Monitor (9600 baud) e pelo display.

## Decisões e dificuldades enfrentadas

- **Equilíbrio entre média de leituras e tempo de atualização:** o desafio pedia média de pelo menos 5 leituras e atualização a cada 5 segundos. Calibramos o intervalo entre leituras (`DELAY_LEITURA`) para que as 5 medições caibam dentro da janela de 5 segundos.
- **Leitura de luz invertida:** o sensor de luz retornava a leitura no sentido contrário ao esperado. Resolvemos invertendo a escala diretamente no `map()`, sem precisar refazer a fiação.
- **LED que não acendia:** um dos LEDs não respondia mesmo com o código correto. Identificamos, pelo Serial Monitor, que a lógica estava certa e isolamos o problema na fiação: o resistor estava em uma linha diferente da protoboard. Após realinhar, o LED passou a funcionar.

## Integrantes

- Victor Ulisses de Morais Silva — RM 572634
- Henrique Giusti de Souza — RM 570766
- Pietro Alexandre Guerato — RM 571232

## Vídeo

Link do vídeo explicativo: https://youtu.be/DszONQ5I9DU
