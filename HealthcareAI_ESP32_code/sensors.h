#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

// ===============================
// Sensor Initialization
// ===============================

void initMAX30102();
void initMPU6050();
void initMLX90614();
void initECG();

// ===============================
// Read Sensor Values
// ===============================

void readHeartRate();
void readSpO2();
void readTemperature();
void readECG();
void readMotion();

// ===============================
// Get Current Values
// ===============================

float getHeartRate();
float getSpO2();
float getTemperature();
int getECG();

float getAccelX();
float getAccelY();
float getAccelZ();

float getGyroX();
float getGyroY();
float getGyroZ();

String getActivity();
String getHealthStatus();

// ===============================
// Battery
// ===============================

float getBatteryVoltage();
int getBatteryPercentage();

// ===============================
// Timestamp
// ===============================

String getTimeStamp();

// ===============================
// Sensor Availability
// ===============================

bool isMAX30102Connected();
bool isMPU6050Connected();
bool isMLX90614Connected();

#endif