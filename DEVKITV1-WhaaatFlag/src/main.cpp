#include <Arduino.h>
#include "SensorHub.h"
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 4
#define LED_COUNT 30

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 column and 2 rows
int displayRefreshRate = 2000;

SensorHub sensorHub{};
const int numSensors = 3;
Sensor sensors[numSensors];


//DATA
char state_buffer[10] = {' '};
char doc_id_buffer[10] = {' '};
char doc_result_buffer[10] = {' '};

//GENERAL
int frame = 0;

bool rebelPinState = false;
bool govPinState = false;
bool usbPinState = false;

bool prevRebelPinState = false;
bool prevGovPinState = false;
bool prevUsbPinState = false;

int rebelPinStateCount = 0;
int govPinStateCount = 0;
int usbPinStateCount = 0;

//PINS
const int rebelButtonPin = 11;
const int govButtonPin = 10;
const int usbSwitchPin = 12;

//GAME VARS
bool deviceActive = false;
bool lockDeactivated = false;

bool rebelButtonPressed = false;
bool govButtonPressed = false;
bool usbSwitchState = false;

int state = 0;
int prevState = 0;
int stateFrame = 0; //Current frame of current state
int rebelPoints = 0;
int govPoints = 0;

int score = 0;
int battleFrame = 0;
int battleLength = 300;

int stage = 0;
int stageTriggerMillis = 0;

int documentIndex = 0;
const int numDocuments = 12;
int documentIDs[12] = {15764, 65345, 84768, 25478, 92837, 33374, 92213, 54368, 27374, 23748, 47823, 19283};
int documentStatus[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

void createCTFHub();
void setLCDStr(char* str, int row = 0, int col = 0, bool clear = true);
void setLCDInt(int val, int row = 0, int col = 0, bool clear = true);
void updateDisplay();

void setState(int s) {
  prevState = state;
  state = s;
  stateFrame = 0;
}

void setup() {
  Serial.begin(9600);
  pinMode(rebelButtonPin, INPUT_PULLUP);
  pinMode(govButtonPin, INPUT_PULLUP);
  pinMode(usbSwitchPin, INPUT_PULLUP);

  

  delay(1500);

  strip.begin();
  strip.show();
  strip.setBrightness(150);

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
  sensors[1] = {"Index", SensorDataType::INTEGER};
  sensors[2] = {"Result", SensorDataType::INTEGER};

  sensorHub.createHub("CTF", sensors, numSensors);
}

void sendData() {
  if (frame % 100 == 0) {
    sensorHub.intToData(state_buffer, state);
    sensors[0].data = state_buffer;

    sensorHub.intToData(doc_id_buffer, documentIndex);
    sensors[1].data = doc_id_buffer;
    
    sensorHub.intToData(doc_result_buffer, documentStatus[documentIndex]);
    sensors[2].data = doc_result_buffer;

    sensorHub.pushData("CTF", sensors, numSensors);
    //Serial.println("Send data");
  }
}

void processSensors() {
  rebelPinState = !digitalRead(rebelButtonPin);
  govPinState = !digitalRead(govButtonPin);
  usbPinState = digitalRead(usbSwitchPin);
  
  if (rebelPinState && !prevRebelPinState) {
    rebelButtonPressed = true;
  } else {
    rebelButtonPressed = false;
  }

  if (govPinState && !prevGovPinState) {
    govButtonPressed = true;
  } else {
    govButtonPressed = false;
  }

  usbSwitchState = usbPinState;

  prevRebelPinState = rebelPinState;
  prevGovPinState = govPinState;
  prevUsbPinState = usbPinState;
}

void updateState() {
  if (state >= 1 && state <= 99 && (rebelButtonPressed || govButtonPressed)) {
    setState(100);
  }

  if (frame % 50 == 0) {
    if (state == 0 && usbSwitchState) {
      setState(1);
    }

    if (state < 100 && !usbSwitchState) {
      setState(0);
    }

    if (state == 0) {
      rebelPoints = 0;
      govPoints = 0;
      score = 0;
      battleFrame = 0;
      stateFrame = 0;
      Serial.println("State 0");
    }
    
    if (state == 300 && !usbSwitchState) {
      setState(0);
      

      if (documentIndex < numDocuments) {
        documentIndex += 1;
      } else {
        documentIndex = 0;
      }
    }

    if (state == 1 && stateFrame == 4) setState(2);
    if (state == 2 && stateFrame == 4) setState(3);
    if (state == 3 && stateFrame == 4) setState(4);
    if (state == 4 && stateFrame == 4) setState(5);
    if (state == 5 && stateFrame == 4) setState(6);
    if (state == 6 && stateFrame == 4) setState(7);
    if (state == 7 && stateFrame == 4) setState(8);
    if (state == 8 && stateFrame == 2) setState(9);
    if (state == 9 && stateFrame == 2) setState(10);
    if (state == 10 && stateFrame == 2) setState(11);
    if (state == 11 && stateFrame == 4) setState(100);
    

    if (state == 200 && stateFrame == 4) setState(201);
    if (state == 201 && stateFrame == 4) setState(202);
    if (state == 202 && stateFrame == 4) setState(300);
    
    if (state == 210 && stateFrame == 4) setState(211);
    if (state == 211 && stateFrame == 4) setState(212);
    if (state == 212 && stateFrame == 15) setState(300);

    if (state == 100) {
      Serial.println(battleFrame);
      battleFrame += 1;

      if (battleFrame >= battleLength*2) {
        Serial.println("Battle Finished!");
        Serial.print("Uploading doc...");
        Serial.println(documentIDs[documentIndex]);
        
        int result = 0;
        if (score >= 0) result = 1;
        if (score < 0) result = 2;

        documentStatus[documentIndex] = result;

        if (result == 1) {
          Serial.println("Document upload successful");
          setState(200);
        }
        if (result == 2) {
          Serial.println("Document upload failed");
          setState(210);
        }

        
      }
    }
    
    updateDisplay();
    stateFrame += 1;
    prevState = state;
  }
}

void processPoints() {
  if (!usbSwitchState) return;

  if (rebelButtonPressed) {
    rebelPoints ++;
  }

  if (govButtonPressed) {
    govPoints ++;
  }

  score = rebelPoints - govPoints;
  Serial.print(battleFrame);
  Serial.print(") Doc: ");
  Serial.print(documentIDs[documentIndex]);
  Serial.print(" ");
  Serial.print("R: ");
  Serial.print(rebelPoints);
  Serial.print(" G: ");
  Serial.print(govPoints);
  Serial.print(" T: ");
  Serial.println(score);
}

void updateDisplay() {
  if (frame % 10 == 0) {
    Serial.println(stateFrame);
    if (stateFrame == 0) {
      if (state == 0) {
        setLCDStr("Insert USB", 0, 0);
      } else if (state == 1) {
        setLCDStr("File Detected", 0, 0);
      } else if (state == 2) {
        setLCDStr("Upload the file", 0, 0);
        setLCDStr("by pressing the", 1, 0, false);
      } else if (state == 3) {
        setLCDStr("RESIST button as", 0, 0);
        setLCDStr("many times as ", 1, 0, false);
      } else if (state == 4) {
        setLCDStr("possible in 5", 0, 0);
        setLCDStr("minutes.", 1, 0, false);
      } else if (state == 5) {
        setLCDStr("Prevent upload", 0, 0);
        setLCDStr("by pressing", 1, 0, false);
      } else if (state == 6) {
        setLCDStr("UPHOLD more", 0, 0);
        setLCDStr("times", 1, 0, false);
      } else if (state == 7) {
        setLCDStr("Time starts in", 0, 0);
      } else if (state == 8) {
        setLCDInt(3, 0, 0);
      } else if (state == 9) {
        setLCDInt(2, 0, 0);
      } else if (state == 10) {
        setLCDInt(1, 0, 0);
      } else if (state == 11) {
        setLCDStr("GO!", 0, 0);
      }

      if (state == 200) {
        setLCDStr("Upload Complete!", 0, 0);
        setLCDStr("Rebels WIN", 1, 0, false);
      } else if (state == 201) {
        setLCDStr("Rebels remove",0 ,0);
        setLCDStr("and retrieve", 1, 0, false);
      } else if (state == 202) {
        setLCDStr("next file from", 0, 0);
        setLCDStr("Government (B2)", 1, 0, false);
      } 

      if (state == 210) {
        setLCDStr("Upload Blocked!", 0, 0);
        setLCDStr("Gov WINS", 1, 0, false);
      } else if (state == 211) {
        setLCDStr("Government can", 0, 0);
        setLCDStr("remove USB", 1, 0, false);
      } else if (state == 212) {
        setLCDStr("Return to Base", 0, 0);
        setLCDStr("B2 Hallway", 1, 0, false);
      }

    }
    
    if (state == 100) {
      setLCDStr("Time: ", 0, 0);
      setLCDInt(300 - (battleFrame/2), 0, 7, false);
      setLCDStr("GV:", 1, 0, false);
      setLCDInt(govPoints, 1,3, false);

      setLCDStr("RB:", 1, 9, false);
      setLCDInt(rebelPoints, 1,12, false);
    } 

    
  }
}

void loop() {
  frame ++;
  
  sendData();

  if (state == 0) {
    processSensors();
    updateState();
  }
  else if (state >= 1 && state <= 99) {
    processSensors();
    updateState();
  }
  else if (state >= 100 && state <= 199) {
    processSensors();
    processPoints();
    updateState();
    updateDisplay();
  }
  else if (state >= 200 && state <= 299) {
    updateState();
    updateDisplay();
  }
  else if (state == 300) {
    processSensors();
    updateState();
    updateDisplay();
  }

  //sendData();
  
  //Serial.print(digitalRead(12));
  //Serial.print(", ");
  //Serial.println(if (state == 4) {
  //setLCDStr("Hello World!", 0, 0);
  delay(10);
}

void setLCDStr(char* str, int row, int col, bool clear) {
  if (clear) lcd.clear();

  lcd.setCursor(col,row); //Defining positon to write from first column,first row .
  lcd.print(str);
}

void setLCDInt(int val, int row, int col, bool clear) {
  if (clear) lcd.clear();

  lcd.setCursor(col,row); //Defining positon to write from first column,first row .
  lcd.print(val);
}
