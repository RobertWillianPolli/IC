
#include <esp_task_wdt.h>
#include <esp_system.h>

// Tempo limite do Watchdog (segundos)
#define WDT_TIMEOUT 3

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("Inicializando ESP32-S3...");

  // Configuração do Watchdog
  esp_task_wdt_config_t wdt_config = {
    .timeout_ms = WDT_TIMEOUT * 1000,
    .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,
    .trigger_panic = true
  };

  // Inicializa o Watchdog
  esp_task_wdt_init(&wdt_config);

  // Adiciona a tarefa atual ao Watchdog
  esp_task_wdt_add(NULL);

  Serial.println("Watchdog ativado!");

  esp_reset_reason_t motivo = esp_reset_reason();

  Serial.print("Motivo do reset: ");

  switch (motivo) {

      case ESP_RST_POWERON:
          Serial.println("Inicializacao por alimentacao");
          break;

      case ESP_RST_SW:
          Serial.println("Reset por software");
          break;

      case ESP_RST_PANIC:
          Serial.println("Falha de execucao (PANIC)");
          break;

      case ESP_RST_INT_WDT:
          Serial.println("Interrupt Watchdog");
          break;

      case ESP_RST_TASK_WDT:
          Serial.println("Task Watchdog");
          break;

      case ESP_RST_WDT:
          Serial.println("Outro Watchdog");
          break;

      case ESP_RST_BROWNOUT:
          Serial.println("Queda de tensao");
          break;

      case ESP_RST_DEEPSLEEP:
          Serial.println("Retorno do Deep Sleep");
          break;

      default:
          Serial.println("Outro motivo");
          break;
  }
  
}

void loop() {

  Serial.println("Sistema funcionando normalmente.");

  // Alimenta o Watchdog
  esp_task_wdt_reset();

  delay(1000);
}
