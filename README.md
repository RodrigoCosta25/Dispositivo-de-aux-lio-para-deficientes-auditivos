# Dispositivo-de-aux-lio-para-deficientes-auditivos

Projeto desenvolvido como Trabalho de Conclusão de Curso para obtenção do título de Especialista em Engenharia de Software. O sistema consiste em um dispositivo embarcado de baixo custo capaz de captar sons ambientais e convertê-los em alertas sensoriais (vibração e mensagens visuais) para usuários com deficiência auditiva.

## Arquitetura do Sistema

O sistema é composto por três módulos principais:

1. **Módulo Transmissor** — Capta sons do ambiente via sensor KY-038 e transmite o evento via radiofrequência (433 MHz).
2. **Módulo Receptor** — Recebe o sinal RF e retransmite via Bluetooth (HC-05) para o aplicativo móvel.
3. **Aplicativo Móvel** — Recebe os alertas via Bluetooth, notifica o usuário por vibração e mensagens visuais, e oferece funcionalidade de texto-para-fala.

## Hardware Utilizado

- 2x Arduino Uno
- 1x Sensor de Som KY-038
- 1x Módulo Transmissor RF 433 MHz
- 1x Módulo Receptor RF 433 MHz
- 1x Módulo Bluetooth HC-05
- Resistores: 1kΩ e 2kΩ (divisor de tensão para o HC-05)
- LEDs e motor de vibração para indicação visual e tátil

## Software e Bibliotecas

- **Arduino IDE** — Desenvolvimento do firmware (C/C++)
- **Biblioteca VirtualWire** — Comunicação RF 433 MHz
- **Biblioteca SoftwareSerial** — Comunicação serial com o módulo Bluetooth
- **MIT App Inventor 2** — Desenvolvimento do aplicativo móvel Android

- ## Como Reproduzir o Protótipo

### 1. Módulo Transmissor

- Conecte o sensor KY-038 ao pino digital 8 do Arduino
- Conecte o módulo transmissor RF ao pino 7
- Carregue o código `transmissor.ino` no primeiro Arduino

### 2. Módulo Receptor

- Conecte o módulo receptor RF ao pino 7 do Arduino
- Conecte o módulo Bluetooth HC-05:
  - TX do HC-05 → pino 2 do Arduino (RX)
  - RX do HC-05 → pino 3 do Arduino (TX) via divisor de tensão (resistores 2kΩ e 1kΩ)
- Carregue o código `receptor.ino` no segundo Arduino

### 3. Aplicativo Móvel

- Importe o arquivo `SpeakTronic.aia` no MIT App Inventor
- Compile e instale o APK em um dispositivo Android
- Pareie o smartphone com o módulo Bluetooth HC-05
- Abra o aplicativo e selecione o dispositivo pareado

## Protocolo de Comunicação

O sistema utiliza um protocolo simplificado de identificação por caractere:

| Código Enviado | Ação no Aplicativo |
|---|---|
| `P` | Exibe alerta "A campainha está tocando" + vibração |
| `1` | Confirmação de recebimento (debug) |

## Trabalhos Futuros

- Substituição do Bluetooth por Wi-Fi para ampliar alcance e estabilidade
- Implementação de algoritmos baseados na Transformada de Fourier para reconhecimento seletivo de sons
- Adição de criptografia e autenticação na comunicação
- Suporte a múltiplos sensores simultâneos
- Adaptação para dispositivos vestíveis (smartwatches)

## Licença

Este projeto foi desenvolvido para fins acadêmicos. O código-fonte está disponível para consulta e reprodução.
