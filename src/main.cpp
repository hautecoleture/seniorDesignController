#include <Arduino.h>
#include <LiquidCrystal.h>

const int rs = PC11, en = PD2, d4 = PC10, d5 = PC12, d6 = PC2, d7 = PC3;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
	lcd.begin(16, 2);
	lcd.print("Hello world!");
}

void loop() {
	lcd.setCursor(0, 1);
	lcd.print(millis() / 1000);
}

// put function definitions here: