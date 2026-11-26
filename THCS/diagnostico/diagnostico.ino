#define RS485 Serial1

void setup()
{
  Serial.begin(115200);
  RS485.begin(4800);

  delay(2000);

  Serial.println("THC-S TESTE RS485");
  Serial.println("Enviando comando...");

  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);

  digitalWrite(4, LOW);
  digitalWrite(5, LOW);
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
}

void loop()
{
  uint8_t comando[] = {
    0x01, 0x03, 0x00, 0x00,
    0x00, 0x03, 0x05, 0xCB
  };

  while (RS485.available())
    RS485.read();

  Serial.print("TX: ");

  for (uint8_t i = 0; i < 8; i++)
  {
    if (comando[i] < 0x10)
      Serial.print("0");

    Serial.print(comando[i], HEX);
    Serial.print(" ");
  }

  Serial.println();

  RS485.write(comando, 8);
  RS485.flush();

  unsigned long inicio = millis();

  Serial.print("RX: ");

  bool recebeu = false;

  while (millis() - inicio < 1000)
  {
    if (RS485.available())
    {
      recebeu = true;

      uint8_t b = RS485.read();

      if (b < 0x10)
        Serial.print("0");

      Serial.print(b, HEX);
      Serial.print(" ");
    }
  }

  if (!recebeu)
    Serial.print("(sem resposta)");

  Serial.println();
  Serial.println();

  delay(2000);
}
