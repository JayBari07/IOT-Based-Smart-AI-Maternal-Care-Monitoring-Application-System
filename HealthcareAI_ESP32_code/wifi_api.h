#ifndef WIFI_API_H
#define WIFI_API_H

#include <Arduino.h>

// Connect ESP32 to WiFi
void connectWiFi();

// Check WiFi Status
bool isWiFiConnected();

// Send Sensor Data to FastAPI
void sendToAPI();

// Create JSON Payload
String createAPIPayload();

// Reconnect WiFi
void reconnectWiFi();

#endif