// ===============================
// Projeto: Monitor TMP36 + MQ-135
// Autor: Vinicius Rodrigues (adaptado)
// ===============================

#define LED_VERDE 7
#define LED_VERMELHO 8

const int PIN_TMP36 = A0;   // TMP36
const int PIN_MQ135 = A4;   // MQ-135

// Limiares para temperatura (ajuste conforme ambiente)
const float TEMP_ALTA = 36.0;
const float TEMP_BAIXA = 19.0;

// Limiares para MQ-135 (ajuste conforme calibração)
const int CO2_ALTO = 600;
const int CO2_MODERADO = 300;

void setup() {
  Serial.begin(9600);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  Serial.println("Sistema TMP36 + MQ-135 Iniciado");
  Serial.println("Aguarde alguns minutos para estabilizar o MQ-135...");
  Serial.println("------------------------------------------------");
}

void loop() {

  // ----- TMP36 -----
  int leituraTemp = analogRead(PIN_TMP36);
  float voltsTemp = (leituraTemp / 1024.0) * 5000; // em mV
  float temperatura = (voltsTemp - 500) * 0.1;     // em °C

  // ----- MQ-135 -----
  int leituraGas = analogRead(PIN_MQ135);
  float tensaoGas = (leituraGas / 1024.0) * 5.0;   // em volts

  // ----- Lógica de LEDs -----
  if (leituraGas > CO2_ALTO || temperatura > TEMP_ALTA || temperatura < TEMP_BAIXA) {
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_VERMELHO, HIGH);
  } else {
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_VERMELHO, LOW);
  }

  // ----- Serial Monitor -----
  Serial.print("Temperatura: ");
  Serial.print(temperatura, 1);
  Serial.print(" °C");

  Serial.print("   |   MQ-135: ");
  Serial.print(leituraGas);
  Serial.print(" (");
  Serial.print(tensaoGas, 2);
  Serial.print(" V)");

  if (leituraGas > CO2_ALTO) {
    Serial.println("   |   Nível de CO2: ALTO ⚠️");
  } else if (leituraGas >= CO2_MODERADO) {
    Serial.println("   |   Nível de CO2: MODERADO");
  } else {
    Serial.println("   |   Nível de CO2: BAIXO");
  }

  Serial.println("------------------------------------------------");
  delay(2000);
}
