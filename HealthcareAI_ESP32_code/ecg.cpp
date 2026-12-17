#include "ecg.h"
#include "config.h"

ECGSensor ecgSensor;

//--------------------------------------
// Constructor
//--------------------------------------

ECGSensor::ECGSensor()
{
    ecgValue = 0;
    leadOff = false;
    signalAverage = 0;
    lastSampleTime = 0;
}

//--------------------------------------
// Initialize ECG Sensor
//--------------------------------------

void ECGSensor::begin()
{
    pinMode(ECG_PIN, INPUT);

    pinMode(ECG_LO_PLUS, INPUT);

    pinMode(ECG_LO_MINUS, INPUT);

    Serial.println("AD8232 ECG Initialized");
}

//--------------------------------------
// Read ECG Signal
//--------------------------------------

void ECGSensor::update()
{
    //----------------------------------
    // Lead-Off Detection
    //----------------------------------

    if (digitalRead(ECG_LO_PLUS) == HIGH ||
        digitalRead(ECG_LO_MINUS) == HIGH)
    {
        leadOff = true;
        ecgValue = 0;
        return;
    }

    leadOff = false;

    //----------------------------------
    // Read Analog ECG Value
    //----------------------------------

    ecgValue = analogRead(ECG_PIN);

    //----------------------------------
    // Simple Moving Average Filter
    //----------------------------------

    static int buffer[10];
    static int index = 0;
    long sum = 0;

    buffer[index] = ecgValue;

    index++;

    if(index >= 10)
        index = 0;

    for(int i = 0; i < 10; i++)
    {
        sum += buffer[i];
    }

    signalAverage = sum / 10;

    lastSampleTime = millis();
}

//--------------------------------------
// ECG Value
//--------------------------------------

int ECGSensor::getECGValue()
{
    return ecgValue;
}

//--------------------------------------
// Average ECG
//--------------------------------------

int ECGSensor::getAverageValue()
{
    return signalAverage;
}

//--------------------------------------
// Lead-Off Status
//--------------------------------------

bool ECGSensor::isLeadOff()
{
    return leadOff;
}

//--------------------------------------
// ECG Signal Validation
//--------------------------------------

bool ECGSensor::isSignalValid()
{
    if (leadOff)
        return false;

    if (signalAverage < ECG_MIN)
        return false;

    if (signalAverage > ECG_MAX)
        return false;

    return true;
}

//--------------------------------------
// Print Debug Information
//--------------------------------------

void ECGSensor::printDebug()
{
    Serial.println("--------------------------------");

    Serial.println("ECG Debug");

    Serial.print("Lead Status : ");

    if (leadOff)
        Serial.println("OFF");
    else
        Serial.println("CONNECTED");

    Serial.print("ECG Value : ");
    Serial.println(ecgValue);

    Serial.print("Average ECG : ");
    Serial.println(signalAverage);

    Serial.print("Signal Status : ");

    if (isSignalValid())
        Serial.println("VALID");
    else
        Serial.println("INVALID");

    Serial.print("Last Sample Time : ");
    Serial.print(lastSampleTime);
    Serial.println(" ms");

    Serial.println("--------------------------------");
}

//--------------------------------------
// Reset ECG Values
//--------------------------------------

void ECGSensor::resetValues()
{
    ecgValue = 0;

    signalAverage = 0;

    leadOff = false;

    lastSampleTime = 0;
}