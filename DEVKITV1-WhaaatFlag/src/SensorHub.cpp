#include "SensorHub.h"

void SensorHub::setup(int _LORA_SCK, int _LORA_MISO, int _LORA_MOSI, int _LORA_CS, int _LORA_RST, int _LORA_DIO0) {

  LORA_SCK = _LORA_SCK;
  LORA_MISO = _LORA_MISO;
  LORA_CS = _LORA_CS;
  LORA_RST = _LORA_RST;
  LORA_DIO0 = _LORA_DIO0;
  
  delay(1000);

  Serial.println("=== Sensor hub ===");
  Wire.begin();

  if (!initializeLoRa()) {
    Serial.println("Failed to initialize LoRa");
  }
}

void SensorHub::createHub(char* hubName, Sensor* sensors, int numSensors) {
  if (!loraActive) {
    Serial.println("ERROR: Cannot create hub - LoRa not active!");
    return;
  }
  
  SPI.begin();
  LoRa.beginPacket();

  LoRa.print("    ");
  LoRa.print(hubName);
  LoRa.print(">CH>");
  
  for (int i = 0; i < numSensors; i++) {
    LoRa.print(sensors[i].name);
    LoRa.print(":");
    LoRa.print(sensors[i].type);

    if (i+1 == numSensors) break;
    LoRa.print(",");
  }

  LoRa.endPacket();
}

void SensorHub::pushData(char* hubName, Sensor* sensors, int numSensors) {
  if (!loraActive) {
    Serial.println("ERROR: Cannot push data - LoRa not active!");
    return;
  }

  LoRa.beginPacket();

  LoRa.print("    ");
  LoRa.print(hubName);
  LoRa.print(">PD>");
  
  for (int i = 0; i < numSensors; i++) {
    LoRa.print(sensors[i].name);
    LoRa.print(":");
    LoRa.print(sensors[i].data);
    
    if (i+1 == numSensors) break;
    LoRa.print(",");
  }

  LoRa.endPacket();
}

char* SensorHub::intToData(char* buffer, int val) {
  sprintf(buffer, "%d", val);
  return buffer;
}

char* SensorHub::floatToData(char* buffer, float val) {
  int val_int = (int) val;   // compute the integer part of the float

  float val_float = (abs(val) - abs(val_int)) * 100000;

  int val_fra = (int)val_float;

  sprintf(buffer, "%d.%05d", val_int, val_fra);
}

void SensorHub::pushLoRaMessage(char* message) {
  LoRa.beginPacket();
  LoRa.print(message);
  LoRa.endPacket();
}

bool SensorHub::initializeLoRa() {
  Serial.println("\n========== Initializing LoRa ==========");
  Serial.println("Pin Configuration:");
  Serial.print("  SCK:  GPIO "); Serial.println(LORA_SCK);
  Serial.print("  MISO: GPIO "); Serial.println(LORA_MISO);
  Serial.print("  MOSI: GPIO "); Serial.println(LORA_MOSI);
  Serial.print("  CS:   GPIO "); Serial.println(LORA_CS);
  Serial.print("  RST:  GPIO "); Serial.println(LORA_RST);
  Serial.print("  DIO0: GPIO "); Serial.println(LORA_DIO0);
  Serial.println();
  
  //Configure LoRa pins for your specific board. Example is Arduino Feather
  LoRa.setPins(8, 4, 3);
  
  Serial.println("Attempting LoRa.begin(915E6)...");
  if (!LoRa.begin(915E6)) {
    Serial.println("Starting LoRa FAILED!");
    Serial.println("\nPossible issues:");
    Serial.println("1. Check LoRa module wiring");
    Serial.println("2. Verify pin definitions match your board");
    Serial.println("3. Ensure LoRa module has power (3.3V)");
    Serial.println("4. Check antenna is connected");
    Serial.println("========================================\n");
    return false;
  }
  
  Serial.println("LoRa initialized successfully!");
  loraActive = true;

  Serial.println("========================================\n");
  return true;
}
