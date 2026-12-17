#ifndef FIREBASE_H
#define FIREBASE_H

#include <Arduino.h>

// Initialize Firebase
void initFirebase();

// Upload Sensor Data
void uploadFirebase();

// Check Firebase Status
bool isFirebaseConnected();

#endif