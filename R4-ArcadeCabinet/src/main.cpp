#include <Arduino.h>
//#include <Adafruit_NeoPixel.h>
#include <Keyboard.h>
//#include <Mouse.h>

int leftPotPin = A0;
int leftPotVal = 0;

int rightPotPin = A1;
int rightPotVal = 0;

int leftMinVal = 350;
int leftMaxVal = 879;
int rightMinVal = 590;
int rightMaxVal = 1023;

int moveSpeed = 4;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);

  delay(3000); 
  
  leftMinVal = 1023 - analogRead(leftPotPin);
  rightMinVal = analogRead(rightPotPin);

  leftMaxVal = leftMinVal + 400;
  rightMaxVal = rightMinVal + 400;


  // Initialize the Keyboard HID emulation
  Keyboard.begin();
  //Mouse.begin();
  Serial.println("Setup complete, starting loop...");
}

void loop() {
  leftPotVal = 1023 - analogRead(leftPotPin);
  rightPotVal = analogRead(rightPotPin);
  
  int rawX = map(leftPotVal, leftMinVal, leftMaxVal, -moveSpeed, moveSpeed);
  int rawY = map(rightPotVal, rightMinVal, rightMaxVal, -moveSpeed, moveSpeed);
  
  Serial.print(rawX);
  Serial.print(",");
  Serial.println(rawY);
  Serial.print(leftPotVal);
  Serial.print(",");
  Serial.println(rightPotVal);
  
  if (rawX == 4) Keyboard.write('A');
  else if (rawX == 3) Keyboard.write('S');
  else if (rawX == 2) Keyboard.write('D');
  else if (rawX == 1) Keyboard.write('F');
  else if (rawX == 0) Keyboard.write('G');
  else if (rawX == -1) Keyboard.write('H');
  else if (rawX == -2) Keyboard.write('J');
  else if (rawX == -3) Keyboard.write('K');
  else if (rawX == -4) Keyboard.write('L');

  if (rawY == 4) Keyboard.write('Q');
  else if (rawY == 3) Keyboard.write('W');
  else if (rawY == 2) Keyboard.write('E');
  else if (rawY == 1) Keyboard.write('R');
  else if (rawY == 0) Keyboard.write('T');
  else if (rawY == -1) Keyboard.write('Y');
  else if (rawY == -2) Keyboard.write('U');
  else if (rawY == -3) Keyboard.write('I');
  else if (rawY == -4) Keyboard.write('O');
  
  delay(10); // ~100Hz refresh rate
}

