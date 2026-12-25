#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
const int PIN_LDR = A1;
const int PIN_THERM = A2;

float thermistorC(int raw) {
  if (raw < 1) raw = 1;
  float r = 10000.0 * (1023.0 / raw - 1.0);
  float invT = 1.0 / 298.15 + log(r / 10000.0) / 3950.0;
  return 1.0 / invT - 273.15;
}

void setup() {
  lcd.begin(16, 2);     // 16 columns, 2 rows
  lcd.print("Telemetry");
  delay(1000);
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Temp ");
  lcd.print(thermistorC(analogRead(PIN_THERM)), 1);
  lcd.print(" C   ");
  lcd.setCursor(0, 1);
  lcd.print("Light ");
  lcd.print(analogRead(PIN_LDR));
  lcd.print("    ");   // blanks erase leftover digits
  delay(200);
}
