#ifndef ECG_H
#define ECG_H

#include <Arduino.h>

class ECGSensor
{
private:

    int ecgValue;

    bool leadOff;

    int signalAverage;

    unsigned long lastSampleTime;

public:

    ECGSensor();

    // Initialize ECG Sensor
    void begin();

    // Read ECG Signal
    void update();

    // Get ECG Analog Value
    int getECGValue();

    // Check Lead Status
    bool isLeadOff();

    // Check ECG Signal Validity
    bool isSignalValid();

    // Get Average ECG Value
    int getAverageValue();

    // Print Debug Information
    void printDebug();

    // Reset ECG Values
    void resetValues();
};

// Global Object
extern ECGSensor ecgSensor;

#endif