
#define STEP_PIN 11
#define DIR_PIN  13
#define EN_PIN   12

// Configuracoes do motor
// RPM = (velocidade/6800 * 60)
unsigned long velocidade = 1000; // pulsos por segundo

// Angulo de rotação do motor
// Ang = (quantidadePulsos/6800) * 360

long quantidadePulsos = 6800; //Até 6800

// Controle de movimento
long quantidadePulsosRestantes = 0;

bool motorAtivo = false;
bool pulsoAlto = false;

unsigned long periodoPulso;
unsigned long inicioPulso;
unsigned long proximoPulso;

// Comunicacao serial
bool aguardandoVelocidade = false;
String entradaVelocidade = "";

void habilitarDriver() {
  digitalWrite(EN_PIN, LOW);
}

void desabilitarDriver() {
  digitalWrite(EN_PIN, HIGH);
}

void iniciarMotor(long quantidade, bool sentido) {

  if (quantidade <= 0) return;

  habilitarDriver();

  digitalWrite(STEP_PIN, LOW);
  pulsoAlto = false;

  digitalWrite(DIR_PIN, sentido);

  // Tempo para estabilizacao do sinal DIR
  delayMicroseconds(5);

  periodoPulso = 1000000UL / velocidade;

  quantidadePulsosRestantes = quantidade;

  proximoPulso = micros();

  motorAtivo = true;
}

void pararMotor() {

  motorAtivo = false;
  quantidadePulsosRestantes = 0;

  digitalWrite(STEP_PIN, LOW);

  pulsoAlto = false;

  desabilitarDriver();

  Serial.println("Motor parado.");
}

void atualizarMotor() {

  if (!motorAtivo) return;

  unsigned long agora = micros();

  // Geracao da borda de subida
  if (!pulsoAlto) {

    if ((long)(agora - proximoPulso) >= 0) {

      digitalWrite(STEP_PIN, HIGH);

      inicioPulso = agora;
      pulsoAlto = true;
    }
  }

  // Geracao da borda de descida
  else {

    if (agora - inicioPulso >= 5) {

      digitalWrite(STEP_PIN, LOW);

      pulsoAlto = false;

      quantidadePulsosRestantes--;

      proximoPulso += periodoPulso;

      if (quantidadePulsosRestantes <= 0) {

        motorAtivo = false;

        Serial.println("Movimento concluido.");
      }
    }
  }
}

void processarSerial() {

  while (Serial.available()) {

    char comando = Serial.read();

    if (aguardandoVelocidade) {

      if (comando >= '0' && comando <= '9') {

        entradaVelocidade += comando;
      }

      else if (comando == '\n' || comando == '\r') {

        if (entradaVelocidade.length() > 0) {

          velocidade = entradaVelocidade.toInt();

          if (velocidade < 1) velocidade = 1;
          if (velocidade > 10000) velocidade = 10000;

          periodoPulso = 1000000UL / velocidade;

          Serial.print("Nova velocidade: ");
          Serial.print(velocidade);
          Serial.println(" pulsos/s");
        }

        entradaVelocidade = "";
        aguardandoVelocidade = false;
      }
    }

    else {

      switch (comando) {

        case '1':
          Serial.println("Sentido horario");
          iniciarMotor(quantidadePulsos, HIGH);
          break;

        case '2':
          Serial.println("Sentido anti-horario");
          iniciarMotor(quantidadePulsos, LOW);
          break;

        case '3':
          pararMotor();
          break;

        case '4':
          Serial.println("Digite a velocidade em pulsos/s:");
          entradaVelocidade = "";
          aguardandoVelocidade = true;
          break;
      }
    }
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);

  digitalWrite(STEP_PIN, LOW);
  digitalWrite(DIR_PIN, LOW);

  desabilitarDriver();

  Serial.println("Arduino Uno R4 - Driver STR3");
  Serial.println("-----------------------------");
  Serial.println("1 - Girar horario");
  Serial.println("2 - Girar anti-horario");
  Serial.println("3 - Parar motor");
  Serial.println("4 - Alterar velocidade");
  
  Serial.println("-----------------------------");
}

void loop() {

  processarSerial();

  atualizarMotor();
}
