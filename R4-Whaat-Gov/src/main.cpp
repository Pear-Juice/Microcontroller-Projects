#include <Arduino.h>
#include <Keyboard.h>

const int switchPin = 12;

void setup() {
  pinMode(switchPin, INPUT_PULLUP);
  delay(2000);
  Keyboard.begin();
}

void loop() {
  bool value = digitalRead(switchPin);
  
  if (value)
    Keyboard.write('P');
}
