#include "Arduino.h"
#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>


#ifndef SensorHub_h
#define SensorHub_h

enum SensorDataType {BOOL, INTEGER, FLOAT, STRING};

struct Sensor {
  char* name;
  SensorDataType type;
  char* data;
};

class SensorHub
{
  public:
    void setup(int _LORA_SCK = SCK, int _LORA_MISO = MISO, int _LORA_MOSI = MOSI, int _LORA_CS = 12, int _LORA_RST = 13, int _LORA_DIO0 = 11);
    void createHub(char* hubName, Sensor* sensors, int numSensors);
    void pushData(char* hubName, Sensor* sensors, int numSensors);
    char* intToData(char* buffer, int i);
    char* floatToData(char* buffer, float f);

  private:
    //Setup vars
    int LORA_SCK;
    int LORA_MISO;
    int LORA_MOSI;
    int LORA_CS;
    int LORA_RST;
    int LORA_DIO0;



    bool loraActive = false;

    void pushLoRaMessage(char* message);

    bool initializeLoRa();
};

#endif
