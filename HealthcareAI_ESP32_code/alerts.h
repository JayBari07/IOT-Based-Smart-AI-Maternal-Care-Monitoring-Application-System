#ifndef ALERTS_H
#define ALERTS_H

#include <Arduino.h>

// Initialize Alert System
void initAlerts();

// Check All Sensor Values
void checkAlerts();

// Emergency Status
bool isEmergency();

// Get Current Alert Message
String getAlertMessage();

// LED Control
void normalIndicator();
void warningIndicator();
void emergencyIndicator();

// Buzzer Control
void buzzerOn();
void buzzerOff();

#endif