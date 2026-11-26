
#define PINO_INTERRUPCAO 4

// Variável compartilhada entre ISR e loop
volatile bool interrupcao_detectada = false;

// Função de tratamento da interrupção (ISR)
void IRAM_ATTR trataInterrupcao() {
  interrupcao_detectada = true;
}

void setup() {

  Serial.begin(115200);

  // Configura GPIO como entrada com resistor pull-down
  pinMode(PINO_INTERRUPCAO, INPUT_PULLDOWN);

  // Configura interrupção externa
  attachInterrupt(
    digitalPinToInterrupt(PINO_INTERRUPCAO),
    trataInterrupcao,
    RISING
  );

  Serial.println("Interrupcao externa configurada!");

}

void loop() {

  if (interrupcao_detectada) {

    // Desabilita temporariamente o acesso concorrente
    noInterrupts();
    //Faz algo quando ocorre a interrupção
    interrupcao_detectada = false;
    interrupts();

    Serial.println("Interrupcao detectada!");

  }

}
