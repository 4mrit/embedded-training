#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

const float TANK_CAPICITY_IN_LTR = 2.0; 
const int WATER_SENSOR_SIGNAL_PIN = A0;
const int NO_OF_READINGS_WATER_SENSOR = 100;

LiquidCrystal_I2C lcd(0x27, 16, 2); 

void refreshDisplay();
void drawWideTank(int);
int waterLevelValue = 0;
unsigned long lastUpdate = 0;

byte tL[8], tM[8], tR[8], bL[8], bM[8], bR[8];
byte droplet[8] = {B00100,B00100,B01010,B01010,B10001,B10001,B10001,B01110};
byte wave[8]    = {B00000,B00000,B01010,B10101,B10101,B01010,B00000,B00000};

void setup() {
  Serial.begin(9600);
  pinMode(WATER_SENSOR_SIGNAL_PIN, INPUT);
  lcd.init();
  lcd.backlight();
  lcd.createChar(6, droplet);
  lcd.createChar(7, wave);
  lcd.setCursor(5, 0); 
  lcd.print("WATER");
}

void loop() {
  if (millis() - lastUpdate > 150) {
    lastUpdate = millis();
    
    long totalRaw = 0;
    for (int i = 0 ; i < NO_OF_READINGS_WATER_SENSOR; i++) {
      totalRaw += analogRead(WATER_SENSOR_SIGNAL_PIN);
    }
    int averageRaw = totalRaw / NO_OF_READINGS_WATER_SENSOR;

    waterLevelValue = map(averageRaw, 0, 1023, 0, 255); 
    waterLevelValue = constrain(waterLevelValue, 0, 255);

    float percent = (waterLevelValue / 255.0) * 100.0;

    Serial.print("Raw: "); Serial.print(averageRaw);
    Serial.print(" | Level: "); Serial.print(waterLevelValue);
    Serial.print(" | "); Serial.print(percent); Serial.println("%");

    refreshDisplay();
  }
}

void refreshDisplay() {
  int percent = map(waterLevelValue, 0, 255, 0, 100);
  int waterHeight = map(waterLevelValue, 0, 255, 0, 14);
  
  float liters = (waterLevelValue / 255.0) * TANK_CAPICITY_IN_LTR;
  
  drawWideTank(waterHeight);

  lcd.setCursor(0, 0); lcd.write(0); lcd.write(1); lcd.write(2);
  lcd.setCursor(0, 1); lcd.write(3); lcd.write(4); lcd.write(5);

  lcd.setCursor(12, 0);
  if (percent < 100) lcd.print(" ");
  if (percent < 10) lcd.print(" ");
  lcd.print(percent); lcd.print("%");

  lcd.setCursor(4, 1);
  lcd.write(6); lcd.print(" ");
  for(int i=0; i<2; i++) lcd.write(7); 
  lcd.print(" ");

  if (liters < 10.0) lcd.print(" ");
  lcd.print(liters, 2);
  lcd.print("L");
}

void drawWideTank(int h) {
  int bFill = constrain(h, 0, 7);
  int tFill = constrain(h - 7, 0, 7);
  for (int i = 0; i < 8; i++) {
    if (i == 7) { 
      bL[i] = B11111; bM[i] = B11111; bR[i] = B11111;
    } else {
      bool hasWater = (6 - i) < bFill && (6 - i) >= 0;
      bL[i] = hasWater ? B11011 : B11000;
      bM[i] = hasWater ? B11111 : B00000;
      bR[i] = hasWater ? B11011 : B00011;
    }
    bool hasWaterT = (7 - i) < tFill;
    tL[i] = hasWaterT ? B11011 : B11000;
    tM[i] = hasWaterT ? B11111 : B00000;
    tR[i] = hasWaterT ? B11011 : B00011;
  }
  lcd.createChar(0, tL); lcd.createChar(1, tM); lcd.createChar(2, tR);
  lcd.createChar(3, bL); lcd.createChar(4, bM); lcd.createChar(5, bR);
}
