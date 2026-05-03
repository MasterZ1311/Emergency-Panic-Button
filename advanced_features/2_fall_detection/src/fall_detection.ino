/*
 * FEATURE 2: AUTOMATED FALL DETECTION (ESP32)
 * 
 * Required Libraries:
 * - Adafruit_MPU6050.h
 * - Adafruit_Sensor.h
 * - Wire.h (Built-in I2C)
 */

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

// Fall Detection Thresholds (Tune these based on testing)
const float FALL_IMPACT_THRESHOLD = 20.0; // m/s^2 (Standard gravity is ~9.8)
bool fallDetected = false;

void setup() {
  Serial.begin(115200);
  
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) { delay(10); }
  }
  
  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  Serial.println("MPU6050 Initialized.");
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Calculate total acceleration vector magnitude
  float totalAccel = sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2));

  // Basic Impact Detection
  if (totalAccel > FALL_IMPACT_THRESHOLD) {
    if (!fallDetected) {
      Serial.println("\n--- IMPACT DETECTED! ---");
      Serial.print("Acceleration: "); Serial.println(totalAccel);
      fallDetected = true;
      
      // Here you would trigger the SOS function (e.g., sendSMS() or bot.sendMessage())
      // Example: triggerEmergency("Automated Fall Detected!");
      
      delay(5000); // Cooldown to prevent multiple triggers from one bounce
      fallDetected = false;
    }
  }
  
  delay(50); // Loop delay
}
