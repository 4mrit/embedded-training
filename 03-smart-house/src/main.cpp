#include <Arduino.h>

const int FIRE_PIN = A3;   // Digital Flame Sensor
const int GAS_PIN = A1;    // MQ Gas Sensor
const int RAIN_PIN = A2;   // Rain Sensor

const int LED_FIRE_PIN = 3;    // RED
const int LED_RAIN_PIN = 4;    // BLUE
const int LED_GAS_PIN = 5;     // GREEN
const int BUZZER_PIN = 9;
const int BUZZER_FREQ = 2000;

// --- THRESHOLDS ---
const int GAS_THRESHOLD = 400;  // Adjust based on Serial Monitor
const int FIRE_THRESHOLD = 400;  // Adjust based on Serial Monitor
const int RAIN_THRESHOLD = 500; // Adjust based on sensitivity


// --- TIMING VARIABLES ---
unsigned long prevMillis = 0;
const int BLINK_INTERVAL = 200; // Fast blink (ms)
bool ledState = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(FIRE_PIN, INPUT);
  pinMode(GAS_PIN, INPUT);
  pinMode(RAIN_PIN, INPUT);
  
  pinMode(LED_FIRE_PIN, OUTPUT);
  pinMode(LED_RAIN_PIN, OUTPUT);
  pinMode(LED_GAS_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("Smart Home System Initializing...");
}

void loop() {
  // 1. Read Sensors
  int fireVal = analogRead(FIRE_PIN); // Flame sensors usually output LOW when fire is detected
  int gasVal = analogRead(GAS_PIN);
  int rainVal = analogRead(RAIN_PIN);

  Serial.print("Raw Value: Gas - ");
  Serial.print(gasVal);
  Serial.print(" , Rain - ");
  Serial.print(rainVal);
  Serial.print(" , Fire - ");
  Serial.println( fireVal);

  // 2. Logic Check
  bool gasDanger = (gasVal > GAS_THRESHOLD);
  bool rainDetected = (rainVal < RAIN_THRESHOLD); // Rain sensors go LOW when wet
  bool isFire = (fireVal < FIRE_THRESHOLD);

  // 3. Blink Timer
  if (millis() - prevMillis >= BLINK_INTERVAL) {
    prevMillis = millis();
    ledState = !ledState; // Toggle state for blinking
  }

  // --- FIRE HANDLING (RED) ---
  if (isFire) {
    digitalWrite(LED_FIRE_PIN, ledState);
    tone(BUZZER_PIN, BUZZER_FREQ); // High pitch alarm
    Serial.println("!!! FIRE DETECTED !!!");
  } else {
    digitalWrite(LED_FIRE_PIN, LOW);
  }

  // --- GAS HANDLING (GREEN) ---
  if (gasDanger) {
    digitalWrite(LED_GAS_PIN, ledState);
    if (!isFire) tone(BUZZER_PIN, 1000); // Medium pitch alarm
    Serial.print("GAS DANGER: "); Serial.println(gasVal);
  } else {
    digitalWrite(LED_GAS_PIN, LOW);
  }

  // --- RAIN HANDLING (BLUE) ---
  if (rainDetected) {
    digitalWrite(LED_RAIN_PIN, ledState);
  } else {
    digitalWrite(LED_RAIN_PIN, LOW);
  }

  // Stop buzzer if no danger
  if (!isFire && !gasDanger) {
    noTone(BUZZER_PIN);
  }
}
