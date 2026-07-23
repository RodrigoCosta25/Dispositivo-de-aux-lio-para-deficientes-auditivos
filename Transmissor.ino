#include <VirtualWire.h>  // Biblioteca para comunicacao RF 433 MHz

// Declaracao de variaveis globais
String mensagem;        // Variavel para armazenar mensagens (nao utilizada no fluxo ativo)
int mic = 8;            // Pino digital conectado ao sensor de som (saida digital)
int saida5v = 4;        // Pino digital para alimentacao de 5V de componentes externos
int estadomic = 0;      // Armazena o estado atual do sensor de som (0 ou 1)

void setup() {
  Serial.begin(9600);           // Inicializa a comunicacao serial para debug (USB)
  pinMode(mic, INPUT);          // Configura o pino 8 como entrada (leitura do sensor de som)
  pinMode(saida5v, OUTPUT);      // Configura o pino 4 como saida (alimentacao)
  digitalWrite(saida5v, HIGH);  // Ativa a saida de 5V no pino 4

  // Define o pino 7 do Arduino como pino de dados do transmissor RF
  vw_set_tx_pin(7);
  vw_setup(1000);  // Configura a taxa de transmissao: 1000 bits por segundo

  Serial.println("Digite o texto e clique em ENVIAR...");  // Mensagem inicial no Monitor Serial
}

void loop() {
  char data[40];   // Buffer para armazenar os dados a serem transmitidos (ate 40 caracteres)
  int numero;      // Armazena a quantidade de caracteres lidos da Serial

  // Le o estado atual do sensor de som (HIGH = som detectado, LOW = silencio)
  estadomic = digitalRead(mic);

  // ===== BLOCO COMENTADO - implementacao anterior de teste manual =====
  // Esta secao permitia enviar mensagens digitadas manualmente no Monitor Serial
  // para testar a transmissao RF sem depender do sensor de som.
  // Foi substituida pela logica baseada na deteccao automatica do microfone.

  // Verifica se o sensor de som detectou um evento (pino em nivel alto)
  if (estadomic == HIGH) {

    // Le os dados da Serial ate encontrar o caractere de retorno (ASCII 13)
    // Armazena no buffer "data" com no maximo 40 caracteres
    numero = Serial.readBytesUntil(13, data, 40);
    data[numero] = 0;  // Adiciona o terminador de string (caractere nulo)

    // Exibe informacoes de debug no Monitor Serial
    Serial.print("Enviado : ");
    Serial.print(data);
    Serial.print(" - Caracteres : ");
    Serial.println(strlen(data));

    // Envia os dados lidos da Serial via radiofrequencia
    send(data);

    // Envia o caractere 'P' como codigo de protocolo para o modulo receptor
    // O receptor identifica 'P' e aciona o alerta no aplicativo movel
    send("P");
  }
}

// Funcao auxiliar para transmitir dados via RF
// Recebe um ponteiro para a mensagem a ser enviada
void send(char *message) {
  vw_send((uint8_t *)message, strlen(message));  // Converte e envia a mensagem via RF
  vw_wait_tx();  // Aguarda a conclusao da transmissao antes de continuar
}