#include <VirtualWire.h>      // Biblioteca para comunicação RF 433 MHz
#include <SoftwareSerial.h>   // Biblioteca para criar portas seriais em pinos digitais

// Configuração da comunicação Bluetooth nos pinos 2 (RX) e 3 (TX)
// HC-05 TX  -> Arduino pino 2 (RX) - leitura direta
// HC-05 RX  -> Arduino pino 3 (TX) - via divisor de tensao (5V para 3,3V)
SoftwareSerial BTserial(2, 3);

// Variaveis de texto para mensagens e leitura serial
String frase = "A Campainha está tocando";  // Mensagem padrao (uso em versao anterior)
String c;                                    // Buffer para leitura da Serial

// Buffers para recepcao de mensagens RF (escopo global)
byte message[VW_MAX_MESSAGE_LEN];    // Armazena os dados recebidos via RF
byte msgLength = VW_MAX_MESSAGE_LEN;  // Armazena o tamanho da mensagem recebida

// Pinagem do LCD (bloco referente a display - nao implementado nesta versao):
// pin 8  - Serial clock out (SCLK)
// pin 9  - Serial data out (DIN)
// pin 10 - Data/Command select (D/C)
// pin 11 - LCD chip select (CS/CE)
// pin 12 - LCD reset (RST)

void setup() {
  Serial.begin(9600);       // Inicializa a comunicacao serial para debug (USB)
  BTserial.begin(9600);     // Inicializa a comunicacao serial com o modulo Bluetooth HC-05

  vw_set_rx_pin(7);   // Define o pino 7 como entrada de dados do receptor RF
  vw_setup(1000);      // Configura a taxa de transmissao: 1000 bits por segundo
  vw_rx_start();       // Ativa o receptor RF para aguardar mensagens

  delay(2000);  // Aguarda 2 segundos para estabilizacao do sistema
}

void loop() {
  int i = 0;  // Variavel auxiliar (nao utilizada no fluxo principal)

  // Declaracao local dos buffers de recepcao RF
  uint8_t message[VW_MAX_MESSAGE_LEN];
  uint8_t msgLength = VW_MAX_MESSAGE_LEN;

  // ===== RECEPCAO DE MENSAGENS RF =====
  // Verifica se ha uma mensagem disponivel no receptor (funcao nao-bloqueante)
  if (vw_get_message(message, &msgLength)) {
    Serial.print("Recebido: ");  // Exibe identificacao no Monitor Serial

    // Percorre cada byte da mensagem recebida
    for (int i = 0; i < msgLength; i++) {
      Serial.write(message[i]);  // Exibe o byte recebido no Monitor Serial

      // Verifica se o byte recebido corresponde ao caractere 'P'
      // 'P' e o codigo de protocolo que identifica o evento sonoro detectado
      if (message[i] == 'P') {
        BTserial.println("1");     // Envia o codigo "1" via Bluetooth para o aplicativo
        Serial.println("1");       // Ecoa o envio no Monitor Serial para debug
      }
    }
    Serial.println();  // Quebra de linha no Monitor Serial
  }

  // ===== LEITURA DA SERIAL (modo de teste manual) =====
  // Permite enviar mensagens manualmente via Monitor Serial para testar o app
  if (Serial.available() > 0) {
    c = Serial.readString();  // Le a string enviada pelo Monitor Serial
    delay(100);                // Pausa para evitar perda de dados na leitura

    // Bloco comentado: implementacao anterior de leitura caractere por caractere
    // com armazenamento em matriz, comparacao com a variavel "frase" e envio condicional
    // Substituida pela abordagem simplificada atual

    if (c != " ") {
      BTserial.println(c);  // Encaminha o texto digitado para o modulo Bluetooth
    }
  }
}