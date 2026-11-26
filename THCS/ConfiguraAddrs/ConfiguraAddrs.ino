#include <ModbusMaster.h>

ModbusMaster sensor;

const int reles[] = {4, 5, 6, 7};

// ===== CONFIGURAÇÃO RS485 =====
#define RX_PIN 0
#define TX_PIN 1

#define BAUDRATE 4800

// Registrador do endereço do sensor THC-S
#define REG_SLAVE_ID 0x07D0

void setup() {

  Serial.begin(115200);      // Monitor Serial
  Serial1.begin(BAUDRATE);   // RS485

  sensor.begin(1, Serial1);  // endereço inicial

  Serial.println();
  Serial.println("==============================");
  Serial.println("   CONFIGURADOR THC-S RS485");
  Serial.println("==============================");
  Serial.println();

  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);

  digitalWrite(4, LOW);
  digitalWrite(5, LOW);
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
  configurarEndereco();
}

void loop() {
  // Não faz nada
}


// =====================================================
// CONFIGURAÇÃO DO ENDEREÇO
// =====================================================

void configurarEndereco() {

  int enderecoAtual;
  int novoEndereco;

  Serial.println("Digite o endereco ATUAL do sensor:");
  Serial.println("(Exemplo: 1)");
  
  while (Serial.available() == 0) {
    // espera
  }

  enderecoAtual = Serial.parseInt();

  Serial.print("Endereco atual: ");
  Serial.println(enderecoAtual);

  Serial.println();
  Serial.println("Digite o NOVO endereco:");
  Serial.println("(1 a 247)");

  while (Serial.available() == 0) {
    // espera
  }

  novoEndereco = Serial.parseInt();

  Serial.print("Novo endereco: ");
  Serial.println(novoEndereco);

  if (novoEndereco < 1 || novoEndereco > 247) {

    Serial.println();
    Serial.println("ERRO: endereco invalido.");
    Serial.println("O endereco deve estar entre 1 e 247.");

    return;
  }

  Serial.println();
  Serial.println("Tentando alterar endereco...");
  Serial.println();

  // Configura o endereço atual
  sensor.begin(enderecoAtual, Serial1);

  delay(200);

  // Escreve o novo endereço
  uint8_t resultado;

  resultado = sensor.writeSingleRegister(
                REG_SLAVE_ID,
                novoEndereco
             );

  if (resultado == sensor.ku8MBSuccess) {

    Serial.println("==============================");
    Serial.println("   ENDERECO ALTERADO!");
    Serial.println("==============================");

    Serial.print("Endereco antigo: ");
    Serial.println(enderecoAtual);

    Serial.print("Novo endereco:    ");
    Serial.println(novoEndereco);

    Serial.println();
    Serial.println("Desligue e ligue o sensor");
    Serial.println("para garantir que a configuracao");
    Serial.println("foi aplicada.");

  } 
  else {

    Serial.println("==============================");
    Serial.println("      ERRO!");
    Serial.println("==============================");

    Serial.print("Codigo Modbus: 0x");
    Serial.println(resultado, HEX);

    Serial.println();
    Serial.println("Verifique:");
    Serial.println("- Alimentacao do sensor");
    Serial.println("- A/B do RS485");
    Serial.println("- Conversor TTL/RS485");
    Serial.println("- Baud rate = 4800");
    Serial.println("- Endereco atual informado");
  }
}
