#include <LiquidCrystal_I2C.h>

#define V_PIN 35
#define I_PIN 34
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- calibration (adjust using a multimeter / known load) ----
float V_CAL = 0.20;                                  // volts per ADC count (RMS)
float I_CAL = (3.3 / 4095.0) / 0.100 * 1.5;          // ACS712-20A: 100 mV/A, divider factor 1.5
const float RATE = 7.0;                              // tariff per kWh

float energyKWh = 0;
unsigned long lastTime;

float readRMS(int pin) {
  const int N = 1000;
  static int buf[N];
  long sum = 0;
  for (int i = 0; i < N; i++) { buf[i] = analogRead(pin); sum += buf[i]; }
  float mean = sum / (float)N;                       // remove DC offset
  double sq = 0;
  for (int i = 0; i < N; i++) { float d = buf[i] - mean; sq += d * d; }
  return sqrt(sq / N);
}

void setup() {
  Serial.begin(115200);
  lcd.init(); lcd.backlight();
  lastTime = millis();
}

void loop() {
  float V = readRMS(V_PIN) * V_CAL;
  float I = readRMS(I_PIN) * I_CAL;
  if (I < 0.05) I = 0;                               // ignore noise
  float P = V * I;                                   // apparent power (W), power factor assumed 1

  unsigned long now = millis();
  energyKWh += P * ((now - lastTime) / 3600000.0) / 1000.0;
  lastTime = now;

  char l1[17], l2[17];
  snprintf(l1, 17, "V%.0f I%.2fA", V, I);
  snprintf(l2, 17, "P%.0fW %.3fkWh", P, energyKWh);
  lcd.clear(); lcd.setCursor(0, 0); lcd.print(l1);
  lcd.setCursor(0, 1); lcd.print(l2);

  Serial.printf("V=%.1f I=%.2f P=%.1f E=%.4fkWh Bill=%.2f\n", V, I, P, energyKWh, energyKWh * RATE);
  delay(1000);
}
