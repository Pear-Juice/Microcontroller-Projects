#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Pin to use to send signals to WS2812B
#define LED_PIN 4

// Number of WS2812B LEDs attached to the Arduino
#define LED_COUNT 30

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
void greenWave(uint8_t wait);


void setup() {
  strip.begin();
  strip.show();
  strip.setBrightness(150); // Set max brightness limit
}

void loop() {
  greenWave(20); // Lower numbers = faster wave speed
}

void greenWave(uint8_t wait) {
  static uint16_t offset = 0;

  for (int i = 0; i < LED_COUNT; i++) {
    // Calculate a smooth sine wave value between 0 and 255 for each LED
    // 256.0 / LED_COUNT sets one full wave cycle across the length of the strip
    float angle = (i * (360.0 / LED_COUNT)) + offset;
    float radians = angle * (3.14159 / 180.0);
    
    // Scale sine output (-1.0 to 1.0) to brightness (0 to 255)
    uint8_t brightness = (sin(radians) + 1.0) * 127.5;

    // Apply brightness strictly to the Green channel (Red = 0, Green = brightness, Blue = 0)
    strip.setPixelColor(i, strip.Color(0, brightness, 0));
  }

  strip.show();
  offset += 5; // Advance the wave position
  delay(wait);
}
