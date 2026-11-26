// =====================================================
// VARREDURA DE ENDEREÇO MODBUS - THC-S
// Arduino UNO R4 Minima
// RS485: Serial1
// Baud: 4800 8N1
// =====================================================

#define BAUDRATE 4800

void setup() {

  Serial.begin(115200);
  Serial1.begin(BAUDRATE);

  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("   SCANNER DE ENDERECO THC-S");
  Serial.println("================================");
  Serial.println();
  Serial.println("Procurando sensores...");
  Serial.println();

  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);

  digitalWrite(4, LOW);
  digitalWrite(5, LOW);
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);

  int encontrados = 0;

  while (!Serial) {
    delay(10);
  }

  // Varre enderecos 1 ate 247
  for (uint8_t endereco = 1; endereco <= 247; endereco++) {

    Serial.print("Testando endereco ");
    Serial.print(endereco);
    Serial.print("... ");

    if (testarSensor(endereco)) {

      Serial.println("ENCONTRADO!");

      encontrados++;

    } else {

      Serial.println("sem resposta");
    }

    delay(50);
  }

  Serial.println();
  Serial.println("================================");

  if (encontrados == 0) {
    Serial.println("Nenhum sensor encontrado.");
  } 
  else {
    Serial.print("Sensores encontrados: ");
    Serial.println(encontrados);
  }

  Serial.println("================================");
}

void loop() {
}


// =====================================================
// TESTA UM ENDERECO
// =====================================================

bool testarSensor(uint8_t endereco) {

  // Limpa qualquer dado antigo no buffer
  while (Serial1.available()) {
    Serial1.read();
  }

  // ---------------------------------------------------
  // Comando:
  //
  // ENDERECO
  // 03
  // 0000
  // 0003
  // CRC
  //
  // Le 3 registradores a partir de 0x0000
  // ---------------------------------------------------

  uint8_t frame[6];

  frame[0] = endereco;
  frame[1] = 0x03;
  frame[2] = 0x00;
  frame[3] = 0x00;
  frame[4] = 0x00;
  frame[5] = 0x03;

  uint16_t crc = modbusCRC(frame, 6);

  // Envia comando
  Serial1.write(frame, 6);
  Serial1.write(crc & 0xFF);
  Serial1.write(crc >> 8);

  Serial1.flush();

  // ---------------------------------------------------
  // Aguarda resposta
  // ---------------------------------------------------

  unsigned long inicio = millis();

  uint8_t resposta[20];
  uint8_t quantidade = 0;

  while (millis() - inicio < 150) {

    if (Serial1.available()) {

      if (quantidade < sizeof(resposta)) {
        resposta[quantidade++] = Serial1.read();
      }
    }
  }

  // Uma resposta válida para esse comando deve ter
  // 11 bytes:
  //
  // 01 03 06 XX XX XX XX XX XX CRC CRC
  //

  if (quantidade != 11) {
    return false;
  }

  // Verifica endereço
  if (resposta[0] != endereco) {
    return false;
  }

  // Verifica função
  if (resposta[1] != 0x03) {
    return false;
  }

  // Verifica quantidade de bytes
  if (resposta[2] != 0x06) {
    return false;
  }

  // ---------------------------------------------------
  // Verifica CRC
  // ---------------------------------------------------

  uint16_t crcRecebido =
      resposta[9] |
      ((uint16_t)resposta[10] << 8);

  uint16_t crcCalculado =
      modbusCRC(resposta, 9);

  if (crcRecebido != crcCalculado) {
    return false;
  }

  // Sensor respondeu corretamente
  return true;
}


// =====================================================
// CRC MODBUS RTU
// =====================================================

uint16_t modbusCRC(uint8_t *data, uint8_t length) {

  uint16_t crc = 0xFFFF;

  for (uint8_t i = 0; i < length; i++) {

    crc ^= data[i];

    for (uint8_t j = 0; j < 8; j++) {

      if (crc & 0x0001) {
        crc = (crc >> 1) ^ 0xA001;
      }
      else {
        crc >>= 1;
      }
    }
  }

  return crc;
}
