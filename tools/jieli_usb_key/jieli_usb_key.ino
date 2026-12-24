const uint8_t PIN_DP = 2;
const uint8_t PIN_DM = 3;
const uint16_t USB_KEY = 0x16EF;

void sendKeyPacket() {
  pinMode(PIN_DP, OUTPUT);
  pinMode(PIN_DM, OUTPUT);
  digitalWrite(PIN_DP, LOW);
  digitalWrite(PIN_DM, LOW);
  delayMicroseconds(4);
  for (int bit = 15; bit >= 0; bit--) {
    digitalWrite(PIN_DP, LOW);
    digitalWrite(PIN_DM, (USB_KEY >> bit) & 1 ? HIGH : LOW);
    delayMicroseconds(8);
    digitalWrite(PIN_DP, HIGH);
    delayMicroseconds(bit != 0 ? 12 : 10);
  }
  digitalWrite(PIN_DP, LOW);
  digitalWrite(PIN_DM, LOW);
  pinMode(PIN_DP, INPUT);
  pinMode(PIN_DM, INPUT);
}

void runCalibration() {
  unsigned long t0 = millis();
  uint8_t lows = 0;
  while (millis() - t0 < 6000) {
    pinMode(PIN_DP, OUTPUT);
    digitalWrite(PIN_DP, LOW);
    delayMicroseconds(4);
    pinMode(PIN_DP, INPUT);
    for (uint8_t i = 1; i <= 9; i++) {
      delayMicroseconds(100);
      if (digitalRead(PIN_DP) == LOW) {
        lows++;
        if (lows >= 3 && (millis() - t0) >= 1000) {
          pinMode(PIN_DP, INPUT);
          pinMode(PIN_DM, INPUT);
          return;
        }
      } else {
        lows = 0;
      }
    }
  }
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(PIN_DP, INPUT);
  pinMode(PIN_DM, INPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);
  while (digitalRead(PIN_DP) == LOW) {
    sendKeyPacket();
    delayMicroseconds(140);
    if (digitalRead(PIN_DP) == HIGH) {
      delayMicroseconds(40);
      if (digitalRead(PIN_DP) == HIGH) break;
    }
  }
  digitalWrite(LED_BUILTIN, HIGH);
  runCalibration();
  while (true) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(120);
    digitalWrite(LED_BUILTIN, LOW);
    delay(120);
  }
}
