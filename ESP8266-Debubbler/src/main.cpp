#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

//HARDWARE

LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 column and 2 rows

int displayRefreshRate = 100;

const int pinPump = D7;

const int pinDialLeft = D4; // Connected to CLK on KY-040
const int pinDialRight = D3; // Connected to DT on KY-040
const int pinDialButton = D5; // Connected to SW on KY-040

int dialChangeDirMillis = 0;
int dialLeftPrev = 0;            // Stores the previous state of CLK pin
int dialLeft = 0;                // Stores the current state of CLK pin
int dialRight = 0;                // Stores the current state of DT pin
int dialRightPrev = 0;            // Stores the previous state of DT pin
int dialDir = 0;             // Flag to indicate direction (true = Right)
int dialState = 0;
int prevDialButton = 0; //Stores the previous state of SW pin
int dialButton = 0; // Stores the current state of SW pin
int onDialButton = 0;

//SOFTWAREE

int prevState = 0;
int state = 0;
int frame = 0;

//SELECTION

int drinkCount = 4;
char *drinks[] = {"Sprite", "Dr Pepper", "Coca Cola", "Custom"};
int drinkSizesCount = 5;
char *drinkSizes[] = {"7.5oz/222ml", "12oz/355ml", "16oz/473ml", "20oz/591ml", "Custom"};
int drinkFlatnessCount = 5;
char *drinkFlatnesses[] = {"25%", "50%", "75%", "100%", "Custom"};

int drinkSpicinessCount = 4;
int drinkSpicinesses[] = {6,4,10};
int drinkOuncesCount = 4;
float drinkOunces[] = {7.5, 12, 16, 20};
float drinkFlatnessesInts[] = {2.5, 5, 7.5, 10};
int drinkTimeCount = 4;
int drinkTime[] = {10, 20, 30, 40};

//USER SETTINGS

int drinkSelection = 0;
int drinkSpicinessSelection = 0;
int drinkSizeSelection = 0;
int drinkFlatnessSelection = 0;
int calculatedTimeLength = 0;

//RUNNING

int beginMillis = 0;
int endMillis = 0;
int minutesLeft = 0;
int secondsLeft = 0;

void readDial() {
  dialLeft = digitalRead(pinDialLeft); // Read the current state of CLK pin
  dialRight = digitalRead(pinDialRight); // Read the current state of DT pin

  int dialTurned = 0;
  
  if (millis() - dialChangeDirMillis > 50) {
    if (dialLeftPrev != dialLeft && dialRight != dialLeft) {
      dialDir = -1;
      dialState -= 1;
      dialChangeDirMillis = millis();
    }
    else if (dialRightPrev != dialRight && dialLeft != dialRight) {
      dialDir = 1;
      dialState += 1;
      dialChangeDirMillis = millis();
    }
  }
  
  // Serial.print(dialLeft);
  // Serial.print(",");
  // Serial.print(dialRight);
  // Serial.print(",");
  // Serial.print(dialTurned);
  // Serial.print(",");
  // Serial.print(dialDir);
  // Serial.print(",");
  // Serial.println(dialState);

  dialLeftPrev = dialLeft;
  dialRightPrev = dialRight;

  dialButton = digitalRead(pinDialButton);

  onDialButton = prevDialButton == 1 && dialButton == 0;

  prevDialButton = dialButton;

  delay(1);
}

void setPump(int level) {
  analogWrite(pinPump, map(level,0,10,0,255));
}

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

void drinkMenu() {
  if (dialState < 0) dialState = drinkCount-1;
  int index = dialState % drinkCount;

  if (frame % displayRefreshRate == 0) {
    setLCDStr("Drink:", 0, 0);
    setLCDStr(drinks[index], 1, 0, false);
  }
  
  if (onDialButton) {
    if (index == 3) {
      dialState = 4;
      state = 1;
      return;
    }
    
    drinkSelection = index;
    drinkSpicinessSelection = drinkSpicinesses[index];
    state = 2;
  }
}

void drinkSpicinessMenu() {
  if (dialState < 0) dialState = drinkCount-1;
  int index = dialState % 10 + 1;

  if (frame % displayRefreshRate == 0) {
    setLCDStr("Spiciness:", 0, 0);
    setLCDInt(index, 1, 0, false);
  }

  if (onDialButton) {
    drinkSpicinessSelection = index;
    dialState = 0;
    state = 2;
  }
}

void drinkSizeMenu() {
  if (dialState < 0) dialState = drinkSizesCount -1;
  int index = dialState % drinkSizesCount;

  if (frame % displayRefreshRate == 0) {
    setLCDStr("Size:", 0, 0);
    setLCDStr(drinkSizes[index], 1, 0, false);
  }
  
  if (onDialButton) {
    if (index == 4) {
      dialState = 11;
      state = 3;
      return;
    }

    drinkSizeSelection = drinkOunces[index];
    state = 4;
  }
}

void drinkCustomSizeMenu() {
  if (dialState < 0) dialState = 99-1;
  int index = dialState % 99 + 1;

  if (frame % displayRefreshRate == 0) {
    setLCDStr("Size:", 0, 0);
    setLCDInt(index, 1, 0, false);
  }
  
  if (onDialButton) {
    drinkSizeSelection = index;
    dialState = 0;
    state = 4;
  }
}

void startRun() {
  calculatedTimeLength = (drinkSpicinessSelection * 12) * (drinkSizeSelection / 12.0) * (drinkFlatnessSelection/10.0);
  
  setPump(10);
  beginMillis = millis();
  dialState = 0;
  state = 6;
}

void endRun() {
  setPump(0);
  endMillis = millis();
  dialState = 0;
  state = 7;
}

void drinkFlatnessMenu() {
  if (dialState < 0) dialState = drinkFlatnessCount-1;
  int index = dialState % drinkFlatnessCount;

  if (frame % displayRefreshRate == 0) {
    setLCDStr("Flatness:", 0, 0);
    setLCDStr(drinkFlatnesses[index], 1, 0, false);
  }

  if (onDialButton) {
    if (index == 4) {
      dialState = 4;
      state = 5;
      return;
    }
    
    drinkFlatnessSelection = drinkFlatnessesInts[index];
    startRun();
  }
}

void drinkCustomFlatnessMenu() {
  if (dialState < 0) dialState = 10-1;
  int index = dialState % 10 + 1;

  if (frame % displayRefreshRate == 0) {
    setLCDStr("How flat would you like it?", 0, 0, false);
    setLCDInt(index, 1,0);
  }
  
  if (onDialButton) {
    drinkFlatnessSelection = index;
    startRun();
  }
}

void drinkRun() {
  int timeLeft = calculatedTimeLength - ((millis() - beginMillis) / 1000);
  
  Serial.print(drinkSpicinessSelection);
  Serial.print(", ");
  Serial.print(drinkSizeSelection);
  Serial.print(", ");
  Serial.print(drinkFlatnessSelection);
  Serial.print(", ");
  Serial.println(calculatedTimeLength);

  if (frame % displayRefreshRate == 0) {
    setLCDStr(drinks[drinkSelection]);
    setLCDStr("       ", 0, 7, false);
    setLCDInt(drinkSizeSelection, 0, 8, false);
    setLCDStr("oz", 0, 10, false);
    
    if (drinkFlatnessSelection*10 < 10) {
      setLCDInt(drinkFlatnessSelection * 10, 0, 14, false);
    } else if (drinkFlatnessSelection*10 < 100) {
      setLCDInt(drinkFlatnessSelection * 10, 0, 13, false);
    } else {
      setLCDStr(" ", 0, 11, false);
      setLCDInt(drinkFlatnessSelection * 10, 0, 12, false);
    }

    setLCDStr("%", 0,15, false);

    setLCDInt(timeLeft, 1, 10, false);
  }

  if (timeLeft <= 0) {
    endRun();
  }

  if (onDialButton) {
    endRun();
  }
}

void drinkFinished() {
  setLCDStr("Finished");
  if (millis() - endMillis > 3000) {
    state = 0;
    dialState = 0;
  }
}

void setup() {
  pinMode(pinDialLeft, INPUT_PULLUP);
  pinMode(pinDialRight, INPUT_PULLUP);
  pinMode(pinDialButton, INPUT_PULLUP);

  Serial.begin(9600);

  lcd.init(); // initialize the lcd
  lcd.backlight();
  
  pinMode(pinPump, OUTPUT);
}

void loop() {
  readDial();


  frame ++;
  if (prevState != state) {
    frame = 0;
  }

  if (state == 0) {
    drinkMenu();
  } else if (state == 1) {
    drinkSpicinessMenu();
  } else if (state == 2) {
    drinkSizeMenu();
  } else if (state == 3) {
    drinkCustomSizeMenu();
  } else if (state == 4) {
    drinkFlatnessMenu();
  } else if (state == 5) {
    drinkCustomFlatnessMenu();
  } else if (state == 6) {
    drinkRun();
  } else if (state == 7) {
    drinkFinished();
  }

  prevState = state;
}
