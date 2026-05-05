/*
 * HC-SR04 Ultrasonic Distance Readout
 * ------------------------------------
 * Measures distance with the HC-SR04 ultrasonic ranging module.
 * Uses only built-in Arduino functions — no external library required.
 *
 * Target board: Arduino Uno (or any 5V Arduino)
 * Wiring:
 *   HC-SR04 VCC   -> Arduino 5V
 *   HC-SR04 GND   -> Arduino GND
 *   HC-SR04 TRIG  -> Arduino D9
 *   HC-SR04 ECHO  -> Arduino D10
 *
 * Open Serial Monitor at 9600 baud after upload.
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;

// Speed of sound at ~20 C is 343 m/s = 0.0343 cm/us.
// The sound travels to the object and back, so we divide by 2.
const float CM_PER_US = 0.0343f / 2.0f;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  Serial.println(F("HC-SR04 ready."));
  Serial.println(F("Distance (cm)"));
}

void loop() {
  // 1. Send a clean 10 us HIGH pulse on TRIG.
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 2. Measure how long ECHO stays HIGH.
  //    Timeout 30000 us (~5 m round trip) — well past the sensor's spec.
  //    Returns 0 on timeout (no echo received).
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    Serial.println(F("Out of range or no echo"));
  } else {
    float distanceCm = duration * CM_PER_US;
    Serial.println(distanceCm, 1);
  }

  delay(100);   // give the sensor a moment between pings
}
