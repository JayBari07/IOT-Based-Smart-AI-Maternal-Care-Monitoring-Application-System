#include "wifi_api.h"
#include "config.h"
#include "sensors.h"

#include <WiFi.h>
#include <HTTPClient.h>

bool wifiConnected = false;

//------------------------------------
// Connect WiFi
//------------------------------------

void connectWiFi()
{
    Serial.println();
    Serial.print("Connecting to WiFi...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int retry = 0;

    while (WiFi.status() != WL_CONNECTED && retry < 20)
    {
        delay(500);
        Serial.print(".");
        retry++;
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        wifiConnected = true;

        Serial.println();
        Serial.println("WiFi Connected");

        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
    }
    else
    {
        wifiConnected = false;

        Serial.println();
        Serial.println("WiFi Connection Failed");
    }
}

//------------------------------------
// Reconnect WiFi
//------------------------------------

void reconnectWiFi()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        wifiConnected = false;

        Serial.println("Reconnecting WiFi...");

        WiFi.disconnect();

        delay(1000);

        connectWiFi();
    }
}

//------------------------------------
// WiFi Status
//------------------------------------

bool isWiFiConnected()
{
    return wifiConnected;
}

//------------------------------------
// Create JSON Payload
//------------------------------------

String createAPIPayload()
{
    String json = "{";

    json += "\"patientID\":\"";
    json += patientID;
    json += "\",";

    json += "\"heartRate\":";
    json += String(getHeartRate(),1);
    json += ",";

    json += "\"spo2\":";
    json += String(getSpO2(),1);
    json += ",";

    json += "\"temperature\":";
    json += String(getTemperature(),1);
    json += ",";

    json += "\"ecg\":";
    json += String(getECG());
    json += ",";

    json += "\"activity\":\"";
    json += getActivity();
    json += "\",";

    json += "\"battery\":";
    json += String(getBatteryPercentage());
    json += ",";

    json += "\"status\":\"";
    json += getHealthStatus();
    json += "\"";

    json += "}";

    return json;
}

//------------------------------------
// Send Data to FastAPI
//------------------------------------

void sendToAPI()
{
    reconnectWiFi();

    if (WiFi.status() != WL_CONNECTED)
        return;

    HTTPClient http;

    http.begin(API_URL);

    http.addHeader("Content-Type", "application/json");

    String payload = createAPIPayload();

    Serial.println("Sending Data...");
    Serial.println(payload);

    int responseCode = http.POST(payload);

    if (responseCode > 0)
    {
        String response = http.getString();

        Serial.print("HTTP Code: ");
        Serial.println(responseCode);

        Serial.print("Response: ");
        Serial.println(response);
    }
    else
    {
        Serial.print("HTTP Error: ");
        Serial.println(responseCode);
    }

    http.end();
}