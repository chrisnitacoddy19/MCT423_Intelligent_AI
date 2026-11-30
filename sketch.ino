/*
  PROJECT: Intelligent Smart Room Automation System
  COURSE: MCT 423
  BOARD: ESP32-S3

  INPUTS:
  1. PIR Motion Sensor
  2. LDR Light Sensor

  OUTPUTS:
  1. LED
  2. Buzzer
*/

#define PIR_PIN 4
#define LDR_PIN 5
#define LED_PIN 18
#define BUZZER_PIN 19

// Adjust this threshold after observing sensor readings.
int darkThreshold = 2000;

unsigned long previousBuzz = 0;
unsigned long previousPrint = 0;

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  analogReadResolution(12);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("INTELLIGENT SMART ROOM AUTOMATION");
  Serial.println("ESP32-S3 System Initialised");
}

void loop() {

  // Read input sensors
  int motion = digitalRead(PIR_PIN);
  int lightLevel = analogRead(LDR_PIN);

  // Determine whether the environment is dark
  bool isDark = lightLevel < darkThreshold;

  // Intelligent control decision
  if (motion == HIGH && isDark) {

    digitalWrite(LED_PIN, HIGH);

    // Produce an intermittent audible alert
    if (millis() - previousBuzz >= 1500) {
      tone(BUZZER_PIN, 2000, 200);
      previousBuzz = millis();
    }

  } else {

    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  // Display sensor readings and system status
  if (millis() - previousPrint >= 500) {

    Serial.print("Motion: ");
    Serial.print(motion);

    Serial.print(" | Light Level: ");
    Serial.print(lightLevel);

    Serial.print(" | Environment: ");
    Serial.print(isDark ? "DARK" : "BRIGHT");

    Serial.print(" | LED: ");
    Serial.println(
      (motion == HIGH && isDark) ? "ON" : "OFF"
    );

    previousPrint = millis();
  }

  delay(50);
}
