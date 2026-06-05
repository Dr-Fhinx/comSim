#include <Arduino.h> // Tells PlatformIO to load the Arduino framework

#define MQ2pin 8 // digital output pin connected to MQ2 sensor

int sensorValue;  // variable to store sensor value

void setup() {
  Serial.begin(9600); // sets the serial port to 9600
  Serial.println("MQ2 warming up"); // print message to serial monitor. Here we are using uart protocol to send data to the computer. The computer will display the data in the serial monitor. It is not visible to the user as to how data is being sent to the computer using uart protocol but it is happening in the background. The physical wires are not visible in this case. 
  delay(200); // allow the MQ2 to warm up
}

void loop() {
  sensorValue = digitalRead(MQ2pin); // read digital output pin
  Serial.print("Digital Output: ");// print message to serial monitor
  Serial.print(sensorValue); // print the sensor value to the serial monitor. The sensor value will be either 0 or 1. 0 means that the sensor is detecting smoke and 1 means that the sensor is not detecting smoke. The user will see the message "Digital Output: 0" or "Digital Output: 1" in the serial monitor. The user can use this information to determine if there is smoke in the environment or not. The user can also use this information to trigger an alarm or take other actions if smoke is detected.
  
  // Determine the status
  if (sensorValue) {
    Serial.println("  |  Smoke: -");// print message to serial monitor. The user will see the message "Digital Output: 1  |  Smoke: -" in the serial monitor. This means that the sensor is not detecting smoke and the environment is safe.
  } else {
    Serial.println("  |  Smoke: Detected!"); // print message to serial monitor. The user will see the message "Digital Output: 0  |  Smoke: Detected!" in the serial monitor. This means that the sensor is detecting smoke and the environment is not safe. The user can use this information to trigger an alarm or take other actions if smoke is detected.
  }
  
  delay(2000); // wait 2s for next reading
}