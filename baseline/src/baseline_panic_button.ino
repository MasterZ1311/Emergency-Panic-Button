/*
 * EMERGENCY PANIC BUTTON - BASELINE VARIATION
 * 
 * Required Libraries:
 * - SoftwareSerial.h (Built-in Arduino Library)
 */

#include <SoftwareSerial.h>

// --- Pin Definitions ---
const int BUTTON_PIN = 2;     // Digital pin for the panic button
const int BUZZER_PIN = 8;     // Digital pin for the local alarm buzzer
const int SIM_TX_PIN = 10;    // Software RX (connects to SIM800L TX)
const int SIM_RX_PIN = 11;    // Software TX (connects to SIM800L RX)

// --- Constants & Configuration ---
// IMPORTANT: Replace with the actual emergency contact number including country code
const String EMERGENCY_NUMBER = "+12345678900"; 
const String SOS_MESSAGE = "EMERGENCY! Panic Button Activated. Please send help immediately!";
const unsigned long DEBOUNCE_DELAY = 50;    // ms to filter out mechanical noise
const unsigned long COOLDOWN_TIME = 60000;  // 1 minute cooldown between SMS dispatches

// --- Global Variables ---
SoftwareSerial sim800l(SIM_TX_PIN, SIM_RX_PIN);
int buttonState = LOW;
int lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
unsigned long lastTriggerTime = 0;
bool isEmergency = false;

void setup() {
  // Initialize Hardware Serial for PC Debugging
  Serial.begin(9600); 
  
  // Initialize Software Serial for GSM Module
  sim800l.begin(9600); 
  
  pinMode(BUTTON_PIN, INPUT); // Assumes external pull-down resistor in hardware
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // Ensure buzzer is off
  
  Serial.println("System Initializing...");
  delay(3000); // Allow SIM800L time to register on the cellular network
  
  // Configure SMS to text mode
  sim800l.print("AT+CMGF=1\r");
  delay(1000);
  Serial.println("System Ready. Monitoring...");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  // Software Debouncing logic
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    // If the state has stabilized
    if (reading != buttonState) {
      buttonState = reading;
      
      // Trigger emergency protocol if button is pressed AND cooldown has passed
      if (buttonState == HIGH && !isEmergency && (millis() - lastTriggerTime > COOLDOWN_TIME)) {
        triggerEmergency();
      }
    }
  }

  lastButtonState = reading;
}

void triggerEmergency() {
  Serial.println("\n*** PANIC BUTTON TRIGGERED! ***");
  isEmergency = true;
  lastTriggerTime = millis();
  
  // 1. Activate Local Alarm Deterrent
  digitalWrite(BUZZER_PIN, HIGH);
  
  // 2. Dispatch the SMS
  sendSMS();
  
  // 3. Deactivate alarm after 10 seconds (adjust based on needs)
  delay(10000); 
  digitalWrite(BUZZER_PIN, LOW);
  
  isEmergency = false;
  Serial.println("System resetting to monitoring state.");
}

void sendSMS() {
  Serial.println("Dispatching SMS...");
  
  // Set destination number
  sim800l.print("AT+CMGS=\"");
  sim800l.print(EMERGENCY_NUMBER);
  sim800l.println("\"");
  delay(1000);
  
  // Provide the payload
  sim800l.print(SOS_MESSAGE);
  delay(100);
  
  // Send Ctrl+Z (ASCII 26) to indicate the end of the message payload
  sim800l.println((char)26);
  delay(5000); // Give the module ample time for transmission over the network
  
  Serial.println("SMS Dispatch Complete.");
}
