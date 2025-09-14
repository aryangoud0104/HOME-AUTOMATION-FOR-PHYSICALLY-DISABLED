#include "Wire.h"
#include "paj7620.h"

// Define the pins for the LEDs (simulating appliances)
// You can connect relays or other drivers to these pins to control actual appliances
#define LED_PIN_1 9
#define LED_PIN_2 10

// Define I2C address for the PAJ7620 sensor
#define PAJ7620_I2C_ADDRESS 0x73

// Initialize the gesture sensor object
PAJ7620_t gestureSensor;

// Variables to hold gesture data
uint8_t gesture_data;
uint8_t gesture_state = 0;

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("PAJ7620 Gesture Sensor Home Automation");

  // Initialize the I2C bus and the gesture sensor
  Wire.begin();
  
  if (gestureSensor.begin()) {
    Serial.println("PAJ7620 sensor initialized successfully.");
  } else {
    Serial.println("PAJ7620 sensor not found. Check wiring.");
    while (1); // Halt the program if the sensor isn't found
  }

  // Set the LED pins as outputs
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);

  // Turn off both LEDs initially
  digitalWrite(LED_PIN_1, LOW);
  digitalWrite(LED_PIN_2, LOW);
  Serial.println("Home automation system ready.");
}

void loop() {
  // Read gesture data from the sensor
  gesture_data = gestureSensor.readGesture();

  // If a gesture is detected
  if (gesture_data) {
    // Print the detected gesture to the serial monitor for debugging
    Serial.print("Gesture detected: ");
    
    // Use a switch-case statement to act on different gestures
    switch (gesture_data) {
      case GES_RIGHT_FLAG:
        Serial.println("Right");
        // Toggle the state of the first LED (appliance)
        digitalWrite(LED_PIN_1, !digitalRead(LED_PIN_1));
        Serial.print("Appliance 1 is now: ");
        Serial.println(digitalRead(LED_PIN_1) ? "ON" : "OFF");
        break;
      
      case GES_LEFT_FLAG:
        Serial.println("Left");
        // Toggle the state of the second LED (appliance)
        digitalWrite(LED_PIN_2, !digitalRead(LED_PIN_2));
        Serial.print("Appliance 2 is now: ");
        Serial.println(digitalRead(LED_PIN_2) ? "ON" : "OFF");
        break;
      
      case GES_UP_FLAG:
        Serial.println("Up");
        // Turn on both LEDs
        digitalWrite(LED_PIN_1, HIGH);
        digitalWrite(LED_PIN_2, HIGH);
        Serial.println("All appliances are now ON.");
        break;
      
      case GES_DOWN_FLAG:
        Serial.println("Down");
        // Turn off both LEDs
        digitalWrite(LED_PIN_1, LOW);
        digitalWrite(LED_PIN_2, LOW);
        Serial.println("All appliances are now OFF.");
        break;

      default:
        Serial.println("Other gesture detected.");
        break;
    }
    
    // Add a small delay to prevent multiple gesture readings from a single motion
    delay(500); 
  }
}
