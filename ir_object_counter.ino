namespace {
constexpr byte SENSOR_PIN = 8;
constexpr byte INDICATOR_LED_PIN = 13;
constexpr unsigned long DEBOUNCE_INTERVAL_MS = 30;

int objectCount = 0;
int lastRawState = HIGH;
int stableState = HIGH;
unsigned long lastStateChangeMs = 0;
}  // namespace

void setup() {
  pinMode(SENSOR_PIN, INPUT_PULLUP);
  pinMode(INDICATOR_LED_PIN, OUTPUT);

  digitalWrite(INDICATOR_LED_PIN, LOW);

  Serial.begin(9600);
  Serial.println(F("Object counter ready"));
}

void loop() {
  const int rawState = digitalRead(SENSOR_PIN);

  if (rawState != lastRawState) {
    lastRawState = rawState;
    lastStateChangeMs = millis();
  }

  const bool inputHasSettled =
      (millis() - lastStateChangeMs) >= DEBOUNCE_INTERVAL_MS;

  if (inputHasSettled && rawState != stableState) {
    stableState = rawState;

    // INPUT_PULLUP means an active-low sensor signal is LOW.
    if (stableState == LOW) {
      ++objectCount;
      digitalWrite(INDICATOR_LED_PIN, HIGH);

      Serial.print(F("Count: "));
      Serial.println(objectCount);
    } else {
      digitalWrite(INDICATOR_LED_PIN, LOW);
    }
  }
}
