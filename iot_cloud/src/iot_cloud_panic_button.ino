/*
 * EMERGENCY PANIC BUTTON - IOT / CLOUD VARIATION
 * 
 * Required Libraries:
 * - WiFi.h (Built-in ESP32 core)
 * - WiFiClientSecure.h (Built-in ESP32 core)
 * - UniversalTelegramBot.h (Install via Library Manager - by Brian Lough)
 * - ArduinoJson.h (Install via Library Manager - by Benoit Blanchon)
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

// --- Wi-Fi Credentials ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Telegram Bot Setup ---
// 1. Chat with BotFather on Telegram to create a bot and get the Token
// 2. Chat with IDBot to find out your personal Chat ID
#define BOT_TOKEN "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID "YOUR_TELEGRAM_CHAT_ID"

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

// --- Pin Definitions ---
const int BUTTON_PIN = 4; // GPIO 4 for input
const int BUZZER_PIN = 5; // GPIO 5 for local alarm

// --- State Variables ---
int buttonState = LOW;
int lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
const unsigned long DEBOUNCE_DELAY = 50;
const unsigned long COOLDOWN_TIME = 30000; // 30 sec cooldown to prevent spamming the API
unsigned long lastTriggerTime = 0;

void setup() {
  Serial.begin(115200);
  
  pinMode(BUTTON_PIN, INPUT); // Assumes external pull-down resistor
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize Wi-Fi
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(ssid, password);
  
  // Set Telegram certificate root for secure SSL API connection
  secured_client.setCACert(TELEGRAM_CERTIFICATE_ROOT); 
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWi-Fi Connected.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  
  // Optional: Send a boot-up confirmation message
  // bot.sendMessage(CHAT_ID, "🟢 Panic Button System Online", "");
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  // Software Debouncing logic
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    if (reading != buttonState) {
      buttonState = reading;
      
      // Trigger emergency if HIGH and cooldown has passed
      if (buttonState == HIGH && (millis() - lastTriggerTime > COOLDOWN_TIME)) {
        triggerEmergency();
      }
    }
  }
  
  lastButtonState = reading;
}

void triggerEmergency() {
  Serial.println("\n🚨 EMERGENCY TRIGGERED! 🚨");
  lastTriggerTime = millis();
  
  // 1. Activate Local Alarm Deterrent
  digitalWrite(BUZZER_PIN, HIGH);
  
  // 2. Dispatch Telegram Alert
  Serial.println("Dispatching Telegram Alert...");
  String message = "🚨 **EMERGENCY ALERT** 🚨\n\nThe Panic Button has been activated.\nImmediate assistance is required!";
  
  // Send message specifying Markdown formatting
  if (bot.sendMessage(CHAT_ID, message, "Markdown")) {
    Serial.println("Telegram Alert Sent Successfully.");
  } else {
    Serial.println("Error: Failed to send Telegram Alert.");
  }
  
  // 3. Deactivate alarm after 5 seconds
  delay(5000);
  digitalWrite(BUZZER_PIN, LOW);
  
  Serial.println("System returning to standby mode.");
}
