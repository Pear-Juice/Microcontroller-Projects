#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

const int mp3PinRX = 8;
const int mp3PinTX = 9;
const int microphonePin = A0;
const int buttonPin = 2;
const int led_pin = 6;
const int led_count = 17;

int state = 0;

int buttonState = 0;
int prevButtonState = 0;


int micDelta = 0;
int micCalibratedValue = 0;

int micCalibration = 0;
double micCalibrationCount = 0;
int calibrationStart = 0;
int calibrationLength = 5000;

int popThreshold = 100; //default 2
int timeSincePop = 0;


Adafruit_NeoPixel strip(led_count, led_pin, NEO_GRB + NEO_KHZ800);
SoftwareSerial mp3Serial(mp3PinRX, mp3PinTX); // RX, TX
DFRobotDFPlayerMini mp3Player;

bool led_on = false;

void setup() {
  Serial.begin(9600);
  mp3Serial.begin(9600);
  pinMode(buttonPin, INPUT);

  strip.begin();           // Initialize NeoPixel object
  strip.setBrightness(255); // Set BRIGHTNESS to about 4% (max = 255)

  if (!mp3Player.begin(mp3Serial)) {
    Serial.println("DFPlayer not responding!");
    while (true);
  }

  Serial.println("DFPlayer ready!");
  mp3Player.volume(25); // 0–30 range
}

int readMicrophone() {
  int low = 1024;
  int high = 0;

  for (int i = 0; i < 10000; i++) {
    int value = analogRead(microphonePin);
    low = min(low, value);
    high = max(high, value);
  }

  return high - low;
}

void setStripColor(int r, int g, int b) {
  for(int i=0; i < led_count; i++) {

    strip.setPixelColor(i, r, g, b);
    strip.show();   // Send the updated pixel colors to the hardware.
  }

}

void playStartSound() {
  mp3Player.play(1);
}

void playEndSound() {
  mp3Player.play(3);
}

void playHauntSound() {
  mp3Player.play(3);
}

void playJukeboxSound() {
  mp3Player.play(4);
}

void setStripOff() {
  strip.clear();
  strip.show();
}

void runLED() {
  //strip.clear(); // Set all pixel colors to 'off'

  // The first NeoPixel in a strand is #0, second is 1, all the way up
  // to the count of pixels minus one.
  for(int i=0; i < led_count; i++) {

    strip.setPixelColor(i, 255, 96, 194);
    strip.show();   // Send the updated pixel colors to the hardware.
  }
}


void stateCalibrate() {
  Serial.println(String(micDelta));

  micCalibration += micDelta;

  micCalibrationCount ++;

  if (millis() - calibrationStart >= calibrationLength) {
    micCalibration /= micCalibrationCount;
    Serial.println("Calibration Finished: Avg," + String(micCalibration));
    setStripColor(255,255,255);
    delay(200);
    setStripOff();

    timeSincePop = 0;
    state = 2;
  }

  Serial.println(String(state));
}

void statePoppingStart() {
  int popVolume = micCalibratedValue - popThreshold;
  if (popVolume >= 0) {
    if (timeSincePop > 20) {
      state = 3;
    }
  }
  
  Serial.println(String(state) + ", " + String(micCalibratedValue) + " " + String(popVolume) + ", " + String(timeSincePop));
}

int shortPopCount = 0;
void statePopping() {
  int popVolume = micCalibratedValue - popThreshold;
  if (popVolume >= 0) {
    if (timeSincePop < 3) {
      if (shortPopCount > 5) {
        shortPopCount = 0;
        state = 4;
      }
      
      shortPopCount ++;
    }

    if (timeSincePop > 10) {
      shortPopCount = 0;
    }
    timeSincePop = 0;
  }

  Serial.println(String(state) + ", " + String(micCalibratedValue) + " " + String(popVolume) + ", " + String(timeSincePop));

 

  //if (led_on) {
  //  runLED();
  //} else {
  //  strip.clear();
  //  strip.show();
  //}
}

void statePopEnding() {
  int popVolume = micCalibratedValue - popThreshold;
  if (popVolume >= 0) {
    timeSincePop = 0;
  }

  Serial.println(String(state) + ", " + String(micCalibratedValue) + " " + String(popVolume) + ", " + String(timeSincePop));

  if (timeSincePop > 13) {
    state = 5;
  }
}

void stateFinished() {
  Serial.println("DONE!");
  setStripColor(255,200,0);
  playEndSound();
  delay(10000);
  setStripOff();
  state = 0;
}


void loop() {
  timeSincePop ++;
  buttonState = digitalRead(buttonPin);

  if (prevButtonState == 0 && buttonState == 1 && state == 0) {
    playStartSound();
    setStripColor(255,255,255);
    delay(200);
    setStripOff();
    delay(200);
    

    calibrationStart = millis();
    Serial.println("Start Calibration");
    state = 1;
  }

  micDelta = readMicrophone();
  micCalibratedValue = micDelta - micCalibration;
  
  if (state == 1) {
    stateCalibrate();
  } else if (state == 2) {
    statePoppingStart();
  } else if (state == 3) {
    statePopping();
  } else if (state == 4) {
    statePopEnding();
  } else if (state == 5) {
    stateFinished();
  }


  prevButtonState = buttonState;
}

