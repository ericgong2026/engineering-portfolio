const int PIN_LDR = A1;
const int PIN_THERM = A2;
const float A_FILT = 0.1;   // 0..1: smaller = smoother but slower

float lightFilt = 0;
unsigned long lastLoop = 0;

float thermistorC(int raw) {
  if (raw < 1) raw = 1;                            // avoid divide by zero
  float r = 10000.0 * (1023.0 / raw - 1.0);        // thermistor ohms
  float invT = 1.0 / 298.15 + log(r / 10000.0) / 3950.0;
  return 1.0 / invT - 273.15;
}

void setup() {
  Serial.begin(115200);
  lightFilt = analogRead(PIN_LDR);
  lastLoop = millis();
}

void loop() {
  if (millis() - lastLoop < 10) return;   // 100 Hz
  lastLoop = millis();

  int light = analogRead(PIN_LDR);
  lightFilt += A_FILT * (light - lightFilt);   // low-pass filter
  float tempC = thermistorC(analogRead(PIN_THERM));

  Serial.print("light:");        Serial.print(light);
  Serial.print(",light_filt:");  Serial.print(lightFilt);
  Serial.print(",tempC_x10:");   Serial.println(tempC * 10);
}
