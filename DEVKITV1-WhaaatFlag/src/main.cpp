#include <Arduino.h>
#include "SensorHub.h"
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 column and 2 rows
int displayRefreshRate = 2000;

SensorHub sensorHub{};
const int numSensors = 2;
Sensor sensors[numSensors];

char state_buffer[10] = {' '};
char stage_buffer[10] = {' '};

void createCTFHub();

//GENERAL
int frame = 0;

bool powerPinState = false;
bool prevPowerPinState = false;

bool lockPinState = false;
bool prevLockPinState = false;

bool pointPinState = false;
bool prevPointPinState = false;

int powerPinStateCount = 0;
int lockPinStateCount = 0;
int pointPinStateCount = 0;

//PINS
const int lockPin = 12;
const int powerPin = 13;
const int pointPin = 9;

//GAME VARS
bool deviceActive;
bool lockDeactivated;
bool pointButtonPressed;
bool prevPointButtonPressed;
bool pointButtonPressedMillis;
int state = 0;
int points = 0;

int stage = 0;
int stageTriggerMillis = 0;

void setLCDStr(char* str, int row = 0, int col = 0, bool clear = true) {
  if (clear) lcd.clear();

  lcd.setCursor(col,row); //Defining positon to write from first column,first row .
  lcd.print(str);
}

void setLCDInt(int val, int row = 0, int col = 0, bool clear = true) {
  if (clear) lcd.clear();

  lcd.setCursor(col,row); //Defining positon to write from first column,first row .
  lcd.print(val);
}


void setup() {
  Serial.begin(9600);
  pinMode(powerPin, INPUT_PULLUP);
  pinMode(lockPin, INPUT_PULLUP);
  pinMode(pointPin, INPUT_PULLUP);

  delay(1500);

  Serial.println("Setup Sensor Hub");
  sensorHub.setup();

  Serial.println("");
  Serial.println("Setup CTF");
  createCTFHub();

  lcd.init(); // initialize the lcd
  lcd.backlight();
  setLCDStr("Err..", 0, 0);
}

void createCTFHub() {
  sensors[0] = {"Status", SensorDataType::INTEGER};
  sensors[1] = {"Stage", SensorDataType::INTEGER};

  sensorHub.createHub("CTF", sensors, numSensors);
}

void sendData() {
  if (frame % 100000 == 0) {
    sensorHub.intToData(state_buffer, state);
    sensors[0].data = state_buffer;

    sensorHub.intToData(stage_buffer, stage);
    sensors[1].data = stage_buffer;

    sensorHub.pushData("CTF", sensors, numSensors);
    //Serial.println("Send data");
  }
}

void processSensors() {
  prevPointButtonPressed = pointButtonPressed;

  prevPowerPinState = powerPinState;
  prevLockPinState = lockPinState;
  prevPointPinState = pointPinState;

  powerPinState = digitalRead(powerPin);
  lockPinState = !digitalRead(lockPin);
  pointPinState = !digitalRead(pointPin);
  
  Serial.print(powerPinState);
  Serial.print(", ");
  Serial.print(lockPinState);
  Serial.print(", ");
  Serial.print(pointPinState);
  Serial.print(", ");
  Serial.println(pointButtonPressed);

  if (powerPinState == prevPowerPinState) {
    powerPinStateCount ++;
  } else {
    powerPinStateCount = 0;
  }

  if (lockPinState == prevLockPinState) {
    lockPinStateCount ++;
  } else {
    lockPinStateCount = 0;
  }

  if (pointPinState == prevPointPinState) {
    pointPinStateCount ++;
  } else {
    pointPinStateCount = 0;
  }

  if (powerPinStateCount >= 10) {
    deviceActive = powerPinState;
  }

  if (lockPinStateCount >= 10) {
    lockDeactivated = lockPinState;
  }
  
  if (pointPinStateCount >= 3) {
    if (pointPinState && !pointButtonPressed && millis() - pointButtonPressedMillis > 10) {
      pointButtonPressed = true;
      pointButtonPressedMillis = millis();
    }

    if (!pointPinState) {
      pointButtonPressed = false;
    }
  }
}

void updateState() {
  if (frame % 10000 == 0) {
    if (deviceActive && !lockDeactivated) {
      state = 1;
    }
    else if (deviceActive && lockDeactivated) {
      state = 2;
    }
    else {
      state = 0;
    }
  } 
}

void processPoints() {
  if (!deviceActive || !lockDeactivated) return;

  if (pointButtonPressed && !prevPointButtonPressed) {
    points ++;

    Serial.print("Points: ");
    Serial.println(points);

    if (points == 10) {
      stage += 1;
      state = 3;
      stageTriggerMillis = millis();
    }
  }
}

void processStage() {
  if (millis() - stageTriggerMillis > 2000) {
    if (stage < 4) {
      state = 0;
      points = 0;
      Serial.print("Next Stage: ");
      Serial.println(stage);
    } else {
      state = 4;
    }
  }
}

void updateDisplay() {
  if (frame % 10000 == 0) {
    if (state == 0) {
      setLCDStr("No transmitter", 0, 0);
    } else if (state == 1) {
      setLCDStr("Access code...", 0, 0);
    } else if (state == 2) {
      setLCDStr("Device active!", 0, 0);
      setLCDStr("Points: ",1, 0, false);
      setLCDInt(points, 1,9, false);
      setLCDStr("/10", 1,11, false);
    } else if (state == 3) {
      setLCDStr("Uploading...");
    } else if (state == 4) {
      setLCDStr("Upload finised!");
    }
  }
}

void loop() {
  frame ++;
  
  if (state == 0 || state == 1 || state == 2) {
    processSensors();
    updateState();
    processPoints();
  }
  else if (state == 3) {
    processStage();
  }

  updateDisplay();
  sendData();
  
  //Serial.print(digitalRead(12));
  //Serial.print(", ");
  //Serial.println(digitalRead(10));
  //setLCDStr("Hello World!", 0, 0);
}


