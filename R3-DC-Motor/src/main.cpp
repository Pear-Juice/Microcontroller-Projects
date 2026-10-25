#include <Arduino.h>

int pinSwitch = 2;

void setup()
{
  Serial.begin(9600);
  pinMode(pinSwitch, OUTPUT);
}

void loop()
{ // Motor 1 run
    // Motor 2 run
    digitalWrite(pinSwitch, HIGH);
    delay(1000);
    digitalWrite(pinSwitch, LOW);
    delay(1000);
}
