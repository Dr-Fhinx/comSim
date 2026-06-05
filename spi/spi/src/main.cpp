// header files and libraries.
#include <Arduino.h>
#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"

// setting up d/c and cs pins for the display
#define TFT_DC 2
#define TFT_CS 4

// create an instance of the display
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC);

// setup function runs once at startup
void setup() {
  // initialize serial communication for debugging. Necessary to save time. can be removed.
  Serial.begin(115200);
  Serial.println("Wokwi ESP32 SPI Demo Starting...");
  // initialize the display
  tft.begin();
  // set up the display properties and print some text
  tft.setCursor(20, 120);
  tft.setTextColor(ILI9341_RED);
  tft.setTextSize(2);
  tft.println("WelcomeTo-chipComm");

  tft.setCursor(36, 150);
  tft.setTextColor(ILI9341_GREEN);
  tft.setTextSize(2);
  tft.println("stay chill!!");
}

// loop function runs repeatedly after setup. not used in this demo but necessary for Arduino framework because it expects a loop function to run the program.
void loop() {
  delay(10);
}
