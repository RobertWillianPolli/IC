#define STEP_PIN 25
#define DIR_PIN  26
#define EN_PIN   27

// Configurações
int velocidade = 1000; // Pulsos por segundo
int passos = 200;      // Quantidade de passos

void setup() {

  Serial.begin(115200);

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);

  digitalWrite(STEP_PIN, LOW);

  // Habilita o driver (pode variar conforme o driver)
  digitalWrite(EN_PIN, LOW);

  Serial.println("Controle de motor de passo ESP32");
  Serial.println("Digite:");
  Serial.println("1 - Girar horario");
  Serial.println("2 - Girar anti-horario");
  Serial.println("3 - Parar");
  Serial.println("4 - Alterar velocidade");
}

void moverMotor(int quantidade, bool sentido) {

  digitalWrite(DIR_PIN, sentido);

  int intervalo = 1000000 / velocidade;

  for (int i = 0; i < quantidade; i++) {

    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(intervalo / 2);

    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(intervalo / 2);
  }
}

void loop() {

  if (Serial.available()) {

    char comando = Serial.read();

    switch (comando) {

      case '1':
        Serial.println("Sentido horario");
        moverMotor(passos, HIGH);
        break;

      case '2':
        Serial.println("Sentido anti-horario");
        moverMotor(passos, LOW);
        break;

      case '3':
        digitalWrite(EN_PIN, HIGH);
        Serial.println("Driver desabilitado");
        break;

      case '4':
        Serial.println("Digite a velocidade em passos/s:");
        while (!Serial.available());
        velocidade = Serial.parseInt();

        if (velocidade < 1) velocidade = 1;

        Serial.print("Nova velocidade: ");
        Serial.println(velocidade);

        digitalWrite(EN_PIN, LOW);
        break;
    }
  }
}
