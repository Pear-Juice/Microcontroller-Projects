#include <Arduino.h>

const int buttonPin = 2;
const int ledPin = 13;

int buttonState = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT);
}

void loop() {
  buttonState = digitalRead(buttonPin);

  if (buttonStatte == HIGH) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPinn, LOW);
  }
}
