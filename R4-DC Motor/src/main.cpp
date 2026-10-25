#include <Arduino.h>

int speedM2 = 3;
int dir1M2 = 4;
int dir2M2 = 5;

void setup()
{
  Serial.begin(9600);
    pinMode(speedM2, OUTPUT);
    pinMode(dir1M2, OUTPUT);
    pinMode(dir2M2, OUTPUT);
}

void loop()
{ // Motor 1 run
    // Motor 2 run
    analogWrite(speedM2, 255);
    digitalWrite(dir1M2, HIGH);
    digitalWrite(dir2M2, LOW);

    Serial.println("Hello");
}
