/***************************************************
 * Healthcare AI
 * ESP32 Main Program
 *
 * Jay Bari
 * AI & DS
 ***************************************************/

#include "config.h"
#include "sensors.h"
#include "oled.h"
#include "ble.h"
#include "wifi_api.h"
#include "firebase.h"
#include "alerts.h"
#include "Wire.h"
#include "Arduino.h"

const char* WIFI_SSID = "OnePlus";
const char* WIFI_PASSWORD = "123456789";
const char* API_URL = "http://your-api-url";

String patientID = "PATIENT001";
String patientName = "Demo User";

void setup()
{

    

    
    Serial.begin(115200);

    delay(1000);

    Wire.begin(SDA_PIN, SCL_PIN);

    Serial.println("--------------------------------");
    Serial.println("Healthcare AI Starting...");
    Serial.println("--------------------------------");

    // Initialize OLED

    initOLED();

    showLoading();

    // Initialize Sensors

    initMAX30102();

    initMLX90614();

    initMPU6050();

    initECG();

    //------------------------------
    // Initialize Alerts
    //------------------------------

    initAlerts();

    //------------------------------
    // WiFi
    //------------------------------

    connectWiFi();

    //------------------------------
    // BLE
    //------------------------------

    initBLE();

    //------------------------------
    // Firebase
    //------------------------------

    initFirebase();

    Serial.println("System Ready");
}

void loop()
{

    //------------------------------
    // Read Sensors
    //------------------------------

    readHeartRate();

    readSpO2();

    readTemperature();

    readECG();

    readMotion();

    //------------------------------
    // OLED Dashboard
    //------------------------------

    displayVitals(

        getHeartRate(),

        getSpO2(),

        getTemperature(),

        getActivity(),

        getBatteryPercentage(),

        getHealthStatus()

    );

    //------------------------------
    // Check Alerts
    //------------------------------

    checkAlerts();

    //------------------------------
    // BLE
    //------------------------------

    sendBLE();

    //------------------------------
    // FastAPI
    //------------------------------

    sendToAPI();

    //------------------------------
    // Firebase
    //------------------------------

    uploadFirebase();

    //------------------------------
    // Debug Monitor
    //------------------------------

    Serial.println("--------------------------------");

    Serial.print("Heart Rate : ");
    Serial.println(getHeartRate());

    Serial.print("SpO2 : ");
    Serial.println(getSpO2());

    Serial.print("Temperature : ");
    Serial.println(getTemperature());

    Serial.print("ECG : ");
    Serial.println(getECG());

    Serial.print("Activity : ");
    Serial.println(getActivity());

    Serial.print("Battery : ");
    Serial.print(getBatteryPercentage());
    Serial.println("%");

    Serial.print("Status : ");
    Serial.println(getHealthStatus());

    if(isEmergency())
    {
        Serial.print("ALERT : ");

        Serial.println(getAlertMessage());
    }

    Serial.println("--------------------------------");

    delay(SENSOR_DELAY);
}