// Match breadboard as closely as possible:
//   5V -- LED long -- LED short -- resistor -- D9
// Only change vs your photo: black wire from GND move to D9
//
// Optional: button on D2 to GND starts/stops breathing

const int ledPin = 9;   // PWM pin
const int btnPin = 2;
volatile bool runBreathe = true;  // start breathing after upload

void setup() {
  pinMode(ledPin, OUTPUT);
  analogWrite(ledPin, 255);  // off for 5V->LED->R->pin wiring
  pinMode(btnPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(btnPin), isrBtn, FALLING);
  Serial.begin(9600);
  Serial.println("Group: 26");
  Serial.println("5V->LED->R->D9 breathing (button D2 toggles)");
}

void isrBtn() {
  runBreathe = !runBreathe;
}

void loop() {
  if (runBreathe) {
    // fade in (more sink -> brighter)
    for (int b = 255; b >= 0; b--) {
      analogWrite(ledPin, b);
      delay(8);
    }
    // fade out
    for (int b = 0; b <= 255; b++) {
      analogWrite(ledPin, b);
      delay(8);
    }
  } else {
    analogWrite(ledPin, 255);  // off
  }
}
