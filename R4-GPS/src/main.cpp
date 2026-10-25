#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <TimeLib.h>
#include <SoftwareSerial.h>

const int GPS_RX_PIN = 3;  // Arduino pin connected to GPS TX
const int GPS_TX_PIN = 4;  // Arduino pin connected to GPS RX
const int utc_offset = -5;

// Initialize the software serial port
SoftwareSerial gpsSerial(GPS_RX_PIN, GPS_TX_PIN);
TinyGPSPlus gps;

time_t prev_time = 0;

void setup() {
  // Initialize software serial for GPS communication
  gpsSerial.begin(9600);

  // Initialize the hardware serial port to communicate with the computer
  Serial.begin(115200);
}

void print_time() {
  Serial.print("Location: ");
  Serial.print(gps.location.lat(), 6);
  Serial.print(",");
  Serial.print(gps.location.lng(), 6);
  Serial.println();

  // Display GPS date information
  Serial.print("Date: ");
  Serial.print(month());
  Serial.print("/");
  Serial.print(day());
  Serial.print("/");
  Serial.print(year());
  Serial.println();

  // Display GPS time information
  Serial.print("Time: ");
  Serial.print(hour());
  Serial.print(":");
  Serial.print(minute());
  Serial.print(":");
  Serial.print(second());
  Serial.print(".");
  Serial.println();
}

void loop() {
  // Check if data is available from GPS
  if (gpsSerial.available()) {
    // Read the available data
    char gps_reading = gpsSerial.read();
    
    // Pass it to the Serial Monitor
    if (gps.encode(gps_reading)) {
      if (gps.location.isValid()) {
        setTime(gps.time.hour(), gps.time.minute(), gps.time.second(), gps.date.day(), gps.date.month(), gps.date.year());
        adjustTime(-6 * 60 * 60);
        if (now() != prev_time) {
          prev_time = now();
          print_time();
        }

        
      }
      else {
        Serial.println("Invalid Location");
      }
    }
  }
}
