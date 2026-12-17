#include "alerts.h"
#include "config.h"
#include "sensors.h"
#include "oled.h"

bool emergency = false;
String alertMessage = "Normal";

//--------------------------------------
// Initialize Alert Pins
//--------------------------------------

void initAlerts()
{
    pinMode(GREEN_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
    pinMode(RED_LED, OUTPUT);

    pinMode(BUZZER_PIN, OUTPUT);

    buzzerOff();
    normalIndicator();
}

//--------------------------------------
// Check Sensor Values
//--------------------------------------

void checkAlerts()
{
    emergency = false;
    alertMessage = "Normal";

    float hr = getHeartRate();
    float spo2 = getSpO2();
    float temp = getTemperature();
    int ecg = getECG();

    //----------------------------------
    // Heart Rate
    //----------------------------------

    if(hr < HR_LOW)
    {
        emergency = true;
        alertMessage = "LOW HEART RATE";
    }

    if(hr > HR_HIGH)
    {
        emergency = true;
        alertMessage = "HIGH HEART RATE";
    }

    //----------------------------------
    // SpO2
    //----------------------------------

    if(spo2 < SPO2_LOW)
    {
        emergency = true;
        alertMessage = "LOW SpO2";
    }

    //----------------------------------
    // Temperature
    //----------------------------------

    if(temp > TEMP_HIGH)
    {
        emergency = true;
        alertMessage = "HIGH TEMPERATURE";
    }

    if(temp < TEMP_LOW)
    {
        emergency = true;
        alertMessage = "LOW TEMPERATURE";
    }

    //----------------------------------
    // ECG
    //----------------------------------

    if(ecg < ECG_MIN || ecg > ECG_MAX)
    {
        emergency = true;
        alertMessage = "ABNORMAL ECG";
    }

    //----------------------------------
    // Output
    //----------------------------------

    if(emergency)
    {
        emergencyIndicator();

        buzzerOn();

        showAlert(alertMessage);

        Serial.println(alertMessage);
    }
    else
    {
        normalIndicator();

        buzzerOff();
    }
}

//--------------------------------------
// LED Functions
//--------------------------------------

void normalIndicator()
{
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
}

void warningIndicator()
{
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
}

void emergencyIndicator()
{
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
}

//--------------------------------------
// Buzzer
//--------------------------------------

void buzzerOn()
{
    digitalWrite(BUZZER_PIN, HIGH);
}

void buzzerOff()
{
    digitalWrite(BUZZER_PIN, LOW);
}

//--------------------------------------
// Status
//--------------------------------------

bool isEmergency()
{
    return emergency;
}

String getAlertMessage()
{
    return alertMessage;
}