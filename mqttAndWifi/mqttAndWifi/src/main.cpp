// headers and libraries
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Sensor settings: These pins take data from the DHT22 sensor. Make sure to connect the sensor's data pin to GPIO 15 of the ESP32.
#define DHTPIN 15 // GPIO pin connected to the DHT22 data pin
#define DHTTYPE DHT22 // DHT 22 (AM2302) sensor type

// OLED settings: Setting up OLED.
#define SCREEN_WIDTH 128// OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET -1 // Reset pin is not used, set to -1

// Network settings: These are the credentials for the Wi-Fi network and the MQTT broker.
const char* ssid = "Wokwi-GUEST"; // Wi-Fi network name
const char* password = ""; // Wi-Fi network password (empty for open networks)
const char* mqtt_server = "broker.hivemq.com"; // Public MQTT broker address

WiFiClient espClient; // Wi-Fi client used for MQTT communication
PubSubClient client(espClient); // MQTT client that uses the Wi-Fi client for network communication
DHT dht(DHTPIN, DHTTYPE); // DHT sensor object initialized with the specified pin and type
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); // OLED display object initialized with specified width, height, I2C interface, and reset pin

unsigned long lastMsg = 0; // Variable to keep track of the last time a message was published

void setup_wifi() { // Function to connect to Wi-Fi network
  WiFi.begin(ssid, password); // Start connecting to the Wi-Fi network with the provided SSID and password
  while (WiFi.status() != WL_CONNECTED) { // Wait until the connection is established
    delay(500);// Wait for 500 milliseconds before checking the connection status again
  }
}

// Triggers when a message is received from the broker
void callback(char* topic, byte* payload, unsigned int length) {// MQTT callback function that is called when a message is received on a subscribed topic
  String message; // a variable to store the received message as a String
  for (unsigned int i = 0; i < length; i++) {// Loop through the payload bytes and append them to the message string
    message += (char)payload[i];// Convert each byte to a character and concatenate it to the message string
  }

  // Render the received message on the OLED
  display.clearDisplay(); // Clear the OLED display before showing the new message
  display.setCursor(0, 0);// Set the cursor to the top-left corner of the display
  display.println("Msg Received!");// Print a header indicating that a message has been received
  display.println("-------------");// Print a separator line for better readability
  display.println(message);// Print the received message on the OLED display
  display.display();// Update the OLED display to show the new content
}

void reconnect() { // Function to reconnect to the MQTT broker if the connection is lost
  while (!client.connected()) { // Loop until the client is connected to the MQTT broker
    // Generate random client ID to avoid collisions
    String clientId = "Wokwi-ESP32-"; // Create a base client ID string
    clientId += String(random(0xffff), HEX); // Append a random hexadecimal number to the client ID to ensure uniqueness
    
    if (client.connect(clientId.c_str())) { // Attempt to connect to the MQTT broker with the generated client ID
      client.subscribe("wokwi/demo/display"); // Subscribe to the topic "wokwi/demo/display" to receive messages published to this topic
    } else { // If the connection attempt fails, print the error state and wait before retrying
      delay(5000);// Wait for 5 seconds before trying to reconnect again
    }
  }
}

void setup() { // Initialize Serial for debugging and monitoring purposes
  Serial.begin(115200); // Start the serial communication at a baud rate of 115200 bits per second

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Initialize the OLED display with the specified I2C address (0x3C) and voltage configuration (SSD1306_SWITCHCAPVCC)
    Serial.println(F("SSD1306 allocation failed")); // Print an error message to the serial monitor if the OLED initialization fails
    for(;;); // Enter an infinite loop to halt the program if the OLED cannot be initialized
  }
  display.clearDisplay(); //  Clear the OLED display to ensure it starts with a blank screen
  display.setTextSize(1);// Set the text size to 1 (smallest size) for displaying messages on the OLED
  display.setTextColor(WHITE);// Set the text color to white for better visibility on the OLED display
  display.setCursor(0, 0);// Set the cursor to the top-left corner of the display to start printing messages from there
  display.println("Booting...");// Print a booting message on the OLED display to indicate that the device is starting up
  display.display();// Update the OLED display to show the booting message

  // Initialize Sensor & Network
  dht.begin();// Initialize the DHT sensor to start reading temperature and humidity data
  setup_wifi();// Call the function to connect to the Wi-Fi network using the provided credentials
  client.setServer(mqtt_server, 1883);// Set the MQTT broker server address and port (1883 is the default MQTT port)
  client.setCallback(callback);// Set the MQTT callback function that will be called when a message is received on a subscribed topic

  display.clearDisplay();// Clear the OLED display to prepare for showing the next message
  display.setCursor(0,0);// Set the cursor to the top-left corner of the display to start printing messages from there
  display.println("WiFi & MQTT Ready");// Print a message indicating that the Wi-Fi connection and MQTT setup are complete
  display.println("Waiting for msg...");// Print a message indicating that the device is waiting for incoming MQTT messages
  display.display();// Update the OLED display to show the status messages indicating that the device is ready and waiting for messages
}

void loop() {// Main loop that runs continuously after setup is complete
  if (!client.connected()) {// Check if the MQTT client is connected to the broker
    reconnect();// If the client is not connected, call the reconnect function to establish a connection to the MQTT broker
  }
  client.loop();// Call the loop function of the MQTT client to process incoming messages and maintain the connection to the broker

  // Publish sensor data every 5 seconds
  unsigned long now = millis();// Get the current time in milliseconds since the program started
  if (now - lastMsg > 5000) {// Check if 5 seconds have passed since the last message was published
    lastMsg = now;// Update the last message time to the current time
    float t = dht.readTemperature();// Read the temperature from the DHT sensor and store it in variable t
    float h = dht.readHumidity();// Read the humidity from the DHT sensor and store it in variable h

    if (!isnan(t) && !isnan(h)) { // Check if the temperature and humidity readings are valid (not NaN)
      String payload = "Temp: " + String(t) + "C, Hum: " + String(h) + "%";// Create a payload string that includes the temperature and humidity readings formatted as "Temp: XX.XC, Hum: XX.X%"
      client.publish("wokwi/demo/sensor", payload.c_str());// Publish the payload string to the MQTT topic "wokwi/demo/sensor" so that it can be received by any subscribers to this topic
    }
  }
}