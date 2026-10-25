#include <Arduino.h>

const int microphonePin = A0;
const int buttonPin = 2;

int state = 0;

int buttonState = 0;
int prevButtonState = 0;

int micDelta = 0;

int micCalibration = 0;
double micCalibrationCount = 0;
int calibrationStart = 0;
int calibrationLength = 5000;

void setup() {
  Serial.begin(9600);
  pinMode(buttonPin, INPUT);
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

void stateOne() {
  Serial.println(String(micDelta));

  micCalibration += micDelta;

  micCalibrationCount ++;

  if (millis() - calibrationStart >= calibrationLength) {
    state = 2;
    micCalibration /= micCalibrationCount;
    Serial.println("Calibration Finished: Avg," + String(micCalibration));
  }
}

void stateTwo() {
  int calibratedMic = micDelta - micCalibration;
  Serial.println(String(micDelta) + ", " + String(calibratedMic));
}


void loop() {

  buttonState = digitalRead(buttonPin);
  micDelta = readMicrophone();

  if (prevButtonState == 0 && buttonState == 1 && state == 0) {
    calibrationStart = millis();
    Serial.println("Start Calibration");
    state = 1;
  }
  
  if (state == 1) {
    stateOne();
  } else if (state == 2) {
    stateTwo();
  }

  prevButtonState = buttonState;
}


