#include "Arduino.h"

#ifndef CONFIG_H
#define CONFIG_H

// ===============================
// Project Information
// ===============================

#define DEVICE_NAME "HealthcareAI_ESP32"
#define BLE_DEVICE_NAME "Healthcare AI"

// ===============================
// Wi-Fi Credentials
// ===============================



// ===============================
// FastAPI Server
// ===============================

extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;
extern const char* API_URL;

// Example:
// http://192.168.1.100:8000/predict

// ===============================
// Firebase
// ===============================

#define FIREBASE_API_KEY "YOUR_FIREBASE_API_KEY"

#define FIREBASE_PROJECT_ID "YOUR_PROJECT_ID"

#define FIREBASE_DATABASE_URL \
"https://YOUR_PROJECT.firebaseio.com/"

// ===============================
// Patient Information
// ===============================

extern String patientID;
extern String patientName;

// ===============================
// I2C Pins
// ===============================

#define SDA_PIN 21
#define SCL_PIN 22

// ===============================
// OLED Display
// ===============================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_ADDRESS 0x3C

// ===============================
// MAX30102
// ===============================

#define MAX30102_ADDRESS 0x57

// ===============================
// MLX90614
// ===============================

#define MLX90614_ADDRESS 0x5A

// ===============================
// MPU6050
// ===============================

#define MPU6050_ADDRESS 0x68

// ===============================
// AD8232 ECG Pins
// ===============================

#define ECG_PIN 34

#define ECG_LO_PLUS 26

#define ECG_LO_MINUS 27

// ===============================
// Battery Monitoring
// ===============================

#define BATTERY_PIN 35

// ===============================
// LEDs
// ===============================

#define GREEN_LED 18

#define YELLOW_LED 19

#define RED_LED 23

// ===============================
// Buzzer
// ===============================

#define BUZZER_PIN 25

// ===============================
// Sensor Reading Interval
// ===============================

#define SENSOR_DELAY 1000

// ===============================
// Threshold Values
// ===============================

// Heart Rate

#define HR_LOW 60

#define HR_HIGH 100

// SpO2

#define SPO2_LOW 95

// Temperature

#define TEMP_HIGH 37.8

#define TEMP_LOW 35.5

// ECG

#define ECG_MIN 300

#define ECG_MAX 700

// ===============================
// JSON Keys
// ===============================

#define KEY_HEART_RATE "heartRate"

#define KEY_SPO2 "spo2"

#define KEY_TEMPERATURE "temperature"

#define KEY_ECG "ecg"

#define KEY_ACTIVITY "activity"

#define KEY_STATUS "status"

#define KEY_TIMESTAMP "timestamp"

#endif