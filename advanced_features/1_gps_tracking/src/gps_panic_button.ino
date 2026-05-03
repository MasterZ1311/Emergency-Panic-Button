/*
 * FEATURE 1: GPS TRACKING INTEGRATION (ESP32)
 * 
 * Required Libraries:
 * - TinyGPSPlus.h (Install via Library Manager - by Mikal Hart)
 * - WiFi.h, WiFiClientSecure.h, UniversalTelegramBot.h
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <TinyGPSPlus.h>

// --- Config ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
#define BOT_TOKEN "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID "YOUR_TELEGRAM_CHAT_ID"

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

// --- GPS Setup ---
TinyGPSPlus gps;
HardwareSerial GPS_Serial(2); // Use UART2 (GPIO 16=RX, GPIO 17=TX)

// --- Pin Definitions ---
const int BUTTON_PIN = 4;
int buttonState = LOW;
int lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
unsigned long lastTriggerTime = 0;

void setup() {
  Serial.begin(115200);
  GPS_Serial.begin(9600, SERIAL_8N1, 16, 17); // Initialize GPS Serial
  
  pinMode(BUTTON_PIN, INPUT); 

  WiFi.begin(ssid, password);
  secured_client.setCACert(TELEGRAM_CERTIFICATE_ROOT); 
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void loop() {
  // 1. Feed the GPS parser continuously
  while (GPS_Serial.available() > 0) {
    gps.encode(GPS_Serial.read());
  }

  // 2. Button Logic
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastButtonState) lastDebounceTime = millis();

  if ((millis() - lastDebounceTime) > 50) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == HIGH && (millis() - lastTriggerTime > 30000)) {
        triggerEmergency();
      }
    }
  }
  lastButtonState = reading;
}

void triggerEmergency() {
  lastTriggerTime = millis();
  String message = "🚨 **EMERGENCY ALERT** 🚨\n\nPanic button activated!";
  
  // Check if we have a valid GPS lock
  if (gps.location.isValid()) {
    String lat = String(gps.location.lat(), 6);
    String lon = String(gps.location.lng(), 6);
    message += "\n\n📍 **Location:**\nhttps://maps.google.com/?q=" + lat + "," + lon;
  } else {
    message += "\n\n📍 **Location:** *Acquiring satellite lock...*";
  }

  bot.sendMessage(CHAT_ID, message, "Markdown");
}
