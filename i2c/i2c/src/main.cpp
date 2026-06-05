// headers and libraries
#include <Arduino.h>
#include <Wire.h> // I2C library
#include <LiquidCrystal_I2C.h> // LCD library
#include <Adafruit_GFX.h> // Core graphics library
#include <Adafruit_SSD1306.h> // OLED library
#include <DHT.h> // DHT sensor library

// dht uses 1 wired protocol, so we can use any digital pin. Here we use GPIO 4.
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// 0x27 is the default I2C address for the Wokwi LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

//  here we define the OLED display parameters and create an instance of the display object. The default I2C address for the SSD1306 is 0x3C, but it can vary based on your specific module, so you may need to adjust it if your OLED doesn't initialize properly.
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // -1 means no reset pin. &wire is the I2C interface to use (default is &Wire for ESP32). It can be changed if you have multiple I2C interfaces or want to use a different one. for example, if you have a second I2C interface called Wire1, you would use &Wire1 here.

void setup() {
  Serial.begin(115200);
  
  // Initialize DHT sensor
  dht.begin();
  
  // Initialize the LCD
  lcd.init(); // Initialize the LCD
  lcd.backlight(); // Turn on the backlight
  lcd.print("Starting up..."); // Display a startup message
  
  // Initialize the OLED (Address 0x3C)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Check if the OLED display initializes successfully. SSD1306_SWITCHCAPVCC  is a common setting for the display's power source. If initialization fails, it will return false.
    Serial.println("SSD1306 allocation failed"); // If initialization fails, print an error message to the serial monitor
    for(;;); // Halt if OLED fails
  }
  display.clearDisplay(); // Clear the buffer
  display.setTextColor(WHITE); // Set text color to white (for monochrome displays)
  display.display(); // Update the display with the cleared buffer
  
  delay(1000); // Wait a moment before starting the main loop
} 

void loop() {
  // Read temperature and humidity
  float h = dht.readHumidity(); // Read humidity
  float t = dht.readTemperature(); // Read temperature in Celsius. If you want Fahrenheit, use dht.readTemperature(true);

  // Check if reads failed
  if (isnan(h) || isnan(t)) { // If either reading is NaN (not a number), it means the sensor read failed
    Serial.println("Failed to read from DHT sensor!");   // Print an error message to the serial monitor
    return; // Exit the loop early if the sensor read failed
  }

  lcd.clear(); // Clear the LCD before displaying new data
  lcd.setCursor(0, 0); // Set cursor to the first column of the first row
  lcd.print("Temp: "); lcd.print(t); lcd.print(" C"); // Display temperature on the LCD
  lcd.setCursor(0, 1); // Set cursor to the first column of the second row
  lcd.print("Hum:  "); lcd.print(h); lcd.print(" %"); // Display humidity on the LCD


  display.clearDisplay(); // Clear the OLED display buffer before drawing new content
  

  display.setTextSize(1);// Set text size to 1 for the header
  display.setCursor(0, 0);// Set cursor to the top-left corner of the display
  display.print("Environment Data:");// Print a header on the OLED display
  

  display.setTextSize(2);// Set text size to 2 for the main data
  display.setCursor(0, 20); // Set cursor to the beginning of the second line (adjust y-coordinate as needed for spacing)
  display.print(t); display.print(" C");// Print temperature with units on the OLED display
  

  display.setCursor(0, 45);// Set cursor to the beginning of the third line (adjust y-coordinate as needed for spacing)
  display.print(h); display.print(" %");// Print humidity with units on the OLED display
  
  display.display();// Update the OLED display with the new content from the buffer

  // Wait 2 seconds between readings (DHT22 requirement)
  delay(2000);
}