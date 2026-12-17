#include "firebase.h"
#include "config.h"
#include "sensors.h"

#include <WiFi.h>

#include <Firebase_ESP_Client.h>

#include <addons/TokenHelper.h>

#include <addons/RTDBHelper.h>

// Firebase Objects

FirebaseData fbdo;

FirebaseAuth auth;

FirebaseConfig config;

bool signupOK = false;

//--------------------------------------
// Initialize Firebase
//--------------------------------------

void initFirebase()
{
    config.api_key = FIREBASE_API_KEY;

    config.database_url = FIREBASE_DATABASE_URL;

    if (Firebase.signUp(&config, &auth, "", ""))
    {
        Serial.println("Firebase SignUp Successful");

        signupOK = true;
    }
    else
    {
        Serial.printf("%s\n",
        config.signer.signupError.message.c_str());
    }

    Firebase.begin(&config, &auth);

    Firebase.reconnectWiFi(true);

    Serial.println("Firebase Initialized");
}

//--------------------------------------
// Upload Data
//--------------------------------------

void uploadFirebase()
{
    if (!Firebase.ready())
        return;

    String path = "/Patients/" + patientID;

    Firebase.RTDB.setFloat(
        &fbdo,
        path + "/HeartRate",
        getHeartRate());

    Firebase.RTDB.setFloat(
        &fbdo,
        path + "/SpO2",
        getSpO2());

    Firebase.RTDB.setFloat(
        &fbdo,
        path + "/Temperature",
        getTemperature());

    Firebase.RTDB.setInt(
        &fbdo,
        path + "/ECG",
        getECG());

    Firebase.RTDB.setString(
        &fbdo,
        path + "/Activity",
        getActivity());

    Firebase.RTDB.setString(
        &fbdo,
        path + "/Status",
        getHealthStatus());

    Firebase.RTDB.setInt(
        &fbdo,
        path + "/Battery",
        getBatteryPercentage());

    Firebase.RTDB.setString(
        &fbdo,
        path + "/Timestamp",
        getTimeStamp());

    Serial.println("Firebase Upload Completed");
}

//--------------------------------------
// Firebase Status
//--------------------------------------

bool isFirebaseConnected()
{
    return Firebase.ready();
}