#include "ble.h"
#include "config.h"
#include "sensors.h"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// BLE UUIDs
#define SERVICE_UUID        "12345678-1234-1234-1234-123456789001"
#define CHARACTERISTIC_UUID "12345678-1234-1234-1234-123456789002"

BLEServer *pServer = NULL;
BLECharacteristic *pCharacteristic = NULL;

bool deviceConnected = false;

//----------------------------------
// BLE Callback
//----------------------------------

class MyServerCallbacks : public BLEServerCallbacks
{
    void onConnect(BLEServer *pServer)
    {
        deviceConnected = true;
        Serial.println("Mobile Connected");
    }

    void onDisconnect(BLEServer *pServer)
    {
        deviceConnected = false;
        Serial.println("Mobile Disconnected");
        BLEDevice::startAdvertising();
    }
};

//----------------------------------
// Initialize BLE
//----------------------------------

void initBLE()
{
    BLEDevice::init(BLE_DEVICE_NAME);

    pServer = BLEDevice::createServer();

    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService =
        pServer->createService(SERVICE_UUID);

    pCharacteristic =
        pService->createCharacteristic(
            CHARACTERISTIC_UUID,
            BLECharacteristic::PROPERTY_NOTIFY |
            BLECharacteristic::PROPERTY_READ
        );

    pCharacteristic->addDescriptor(new BLE2902());

    pService->start();

    BLEAdvertising *pAdvertising =
        BLEDevice::getAdvertising();

    pAdvertising->start();

    Serial.println("BLE Started");
}

//----------------------------------
// Create JSON
//----------------------------------

String createJSON()
{
    String json = "{";

    json += "\"heartRate\":";
    json += String(getHeartRate(),1);

    json += ",\"spo2\":";
    json += String(getSpO2(),1);

    json += ",\"temperature\":";
    json += String(getTemperature(),1);

    json += ",\"ecg\":";
    json += String(getECG());

    json += ",\"activity\":\"";
    json += getActivity();
    json += "\"";

    json += ",\"status\":\"";
    json += getHealthStatus();
    json += "\"";

    json += ",\"battery\":";
    json += String(getBatteryPercentage());

    json += "}";

    return json;
}

//----------------------------------
// Send BLE Data
//----------------------------------

void sendBLE()
{
    if(!deviceConnected)
        return;

    String data = createJSON();

    pCharacteristic->setValue(data.c_str());

    pCharacteristic->notify();

    Serial.println("BLE Data Sent");

    Serial.println(data);
}

//----------------------------------
// Notify Client
//----------------------------------

void notifyClient()
{
    sendBLE();
}

//----------------------------------
// BLE Status
//----------------------------------

bool isBLEConnected()
{
    return deviceConnected;
}