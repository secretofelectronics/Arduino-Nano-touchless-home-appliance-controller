#define SENSOR_PIN 2     // IR proximity sensor digital output
#define LED_PIN 8        // LED pin

bool ledState = false;       // current LED ON/OFF state
bool lastSensorState = LOW;  // previous sensor reading
unsigned long lastToggleTime = 0;
const int debounceDelay = 1000; // ms to avoid multiple toggles per hand

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, ledState);
  Serial.begin(9600);
}

void loop() {
  bool sensorValue = digitalRead(SENSOR_PIN);

  // Detect RISING EDGE (LOW -> HIGH)
  if (sensorValue == LOW && lastSensorState == HIGH) {
    unsigned long currentTime = millis();

    // Debounce → allow only one toggle every 300ms
    if (currentTime - lastToggleTime > debounceDelay) {
      ledState = !ledState; // Toggle LED
      digitalWrite(LED_PIN, ledState);

      Serial.print("LED State: ");
      Serial.println(ledState ? "ON" : "OFF");

      lastToggleTime = currentTime;
    }
  }

  lastSensorState = sensorValue;
}
