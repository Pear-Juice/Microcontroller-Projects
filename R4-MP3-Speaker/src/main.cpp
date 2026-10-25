#include <Arduino.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial mySerial(8, 9); // RX, TX
DFRobotDFPlayerMini player;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  
  Serial.println("Initializing DFPlayer...");

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer not responding!");
    while (true);
  }

  Serial.println("DFPlayer ready!");
  player.volume(25); // 0–30 range
  delay(1000);
  player.play(1);   // play 0001.mp3
}

void loop() {}

