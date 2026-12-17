#ifndef OLED_H
#define OLED_H

#include <Arduino.h>

// ===============================
// OLED Functions
// ===============================

// Initialize OLED Display
void initOLED();

// Display Boot Screen
void showBootScreen();

// Update Dashboard
void updateOLED();

// Show Warning Message
void showAlert(String message);

// Show Emergency Screen
void showEmergency(String message);

// Clear Display
void clearOLED();

// Display Sensor Values
void displayVitals(
    float heartRate,
    float spo2,
    float temperature,
    String activity,
    int battery,
    String status
);

// Display Connection Status
void showConnectionStatus(
    bool bleConnected,
    bool wifiConnected
);

// Display Loading Screen
void showLoading();

#endif