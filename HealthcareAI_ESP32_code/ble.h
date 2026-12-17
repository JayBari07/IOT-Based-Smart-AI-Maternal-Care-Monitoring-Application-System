#ifndef BLE_H
#define BLE_H

#include <Arduino.h>

// Initialize BLE
void initBLE();

// Send Data to Mobile App
void sendBLE();

// Check Connection Status
bool isBLEConnected();

// Create JSON Packet
String createJSON();

// Notify Mobile App
void notifyClient();

#endif