#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// I2C address is usually 0x27 (try 0x3F if nothing appears on screen)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int analogPin = A0;
const float R1 = 330.0; // Reference resistor value in Ohms (330 Ohm)
const int sampleCount = 20;

// Custom Ohm (Ω) symbol for 16x2 LCD
byte ohmSymbol[8] = {
  B00000,
  B01110,
  B10001,
  B10001,
  B10001,
  B01010,
  B11011,
  B00000
};

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, ohmSymbol);

  lcd.setCursor(0, 0);
  lcd.print("  Direnc Olcer  ");
  lcd.setCursor(0, 1);
  lcd.print("   Hazirlaniyor ");
  delay(1200);
  lcd.clear();
}

void loop() {
  // Average multiple samples for a stable reading
  long total = 0;
  for (int i = 0; i < sampleCount; i++) {
    total += analogRead(analogPin);
    delay(5);
  }
  float avgRaw = total / (float)sampleCount;

  if (avgRaw >= 1018.0) {
    // Clean standby screen when no resistor is connected
    lcd.setCursor(0, 0);
    lcd.print(" Direnc Takiniz ");
    lcd.setCursor(0, 1);
    lcd.print("   Bekliyor...  ");
    Serial.println("No resistor connected");
  } else {
    // Calculate unknown resistance Rx using the voltage divider ratio
    float Rx = R1 * (avgRaw / (1023.0 - avgRaw));

    lcd.setCursor(0, 0);
    lcd.print("Direnc Degeri:  ");
    lcd.setCursor(0, 1);

    if (Rx >= 1000000.0) {
      lcd.print(Rx / 1000000.0, 2);
      lcd.print(" M");
      lcd.write(byte(0));
      lcd.print("        ");
      Serial.print(Rx / 1000000.0, 2);
      Serial.println(" MOhm");
    } else if (Rx >= 1000.0) {
      lcd.print(Rx / 1000.0, 2);
      lcd.print(" k");
      lcd.write(byte(0));
      lcd.print("        ");
      Serial.print(Rx / 1000.0, 2);
      Serial.println(" kOhm");
    } else {
      lcd.print(Rx, 1);
      lcd.print(" ");
      lcd.write(byte(0));
      lcd.print("         ");
      Serial.print(Rx, 1);
      Serial.println(" Ohm");
    }
  }

  delay(400);
}
