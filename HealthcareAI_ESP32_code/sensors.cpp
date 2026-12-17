#include "sensors.h"
#include "config.h"
#include"heartRate.h"
#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <MAX30105.h>

Adafruit_MLX90614 mlx = Adafruit_MLX90614();
Adafruit_MPU6050 mpu;
MAX30105 particleSensor;

//----------------------------------
// Global Variables
//----------------------------------

float heartRate = 0.0;
float spo2 = 0.0;
float bodyTemp = 0.0;

int ecgValue = 0;

float accelX = 0;
float accelY = 0;
float accelZ = 0;

float gyroX = 0;
float gyroY = 0;
float gyroZ = 0;

String activity = "Unknown";
String healthStatus = "Normal";

//----------------------------------
// Initialize MAX30102
//----------------------------------

void initMAX30102()
{
    if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD))
    {
        Serial.println("MAX30102 Not Found");
        return;
    }

    particleSensor.setup();
    particleSensor.setPulseAmplitudeRed(0x0A);
    particleSensor.setPulseAmplitudeIR(0x0A);

    Serial.println("MAX30102 Initialized");
}

//----------------------------------
// Initialize MLX90614
//----------------------------------

void initMLX90614()
{
    if (!mlx.begin())
    {
        Serial.println("MLX90614 Not Found");
        return;
    }

    Serial.println("MLX90614 Initialized");
}

//----------------------------------
// Initialize MPU6050
//----------------------------------

void initMPU6050()
{
    if (!mpu.begin())
    {
        Serial.println("MPU6050 Not Found");
        return;
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

    mpu.setGyroRange(MPU6050_RANGE_500_DEG);

    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    Serial.println("MPU6050 Initialized");
}

//----------------------------------
// Initialize ECG
//----------------------------------

void initECG()
{
    pinMode(ECG_PIN, INPUT);

    pinMode(ECG_LO_PLUS, INPUT);

    pinMode(ECG_LO_MINUS, INPUT);

    Serial.println("ECG Initialized");
}

//----------------------------------
// Temperature Reading
//----------------------------------

void readTemperature()
{
    bodyTemp = mlx.readObjectTempC();

    if(bodyTemp > TEMP_HIGH)
    {
        healthStatus = "High Temperature";
    }
}

//----------------------------------
// ECG Reading
//----------------------------------

void readECG()
{
    if ((digitalRead(ECG_LO_PLUS) == 1) ||
        (digitalRead(ECG_LO_MINUS) == 1))
    {
        ecgValue = 0;
    }
    else
    {
        ecgValue = analogRead(ECG_PIN);
    }
}

//----------------------------------
// Getter Functions
//----------------------------------

float getTemperature()
{
    return bodyTemp;
}

int getECG()
{
    return ecgValue;
}

String getHealthStatus()
{
    return healthStatus;
}
#include "heartRate.h"

//----------------------------------
// Variables for Heart Rate
//----------------------------------

byte rates[4];
byte rateSpot = 0;

long lastBeat = 0;

float beatsPerMinute = 0;
int beatAvg = 0;

//----------------------------------
// Read Heart Rate & SpO2
//----------------------------------

void readHeartRate()
{
    long irValue = particleSensor.getIR();

    // Finger not detected
    if (irValue < 50000)
    {
        heartRate = 0;
        spo2 = 0;
        healthStatus = "Place Finger";
        return;
    }

    // Beat detected
    if (checkForBeat(irValue))
    {
        long delta = millis() - lastBeat;
        lastBeat = millis();

        beatsPerMinute = 60 / (delta / 1000.0);

        if (beatsPerMinute < 220 && beatsPerMinute > 30)
        {
            rates[rateSpot++] = (byte)beatsPerMinute;
            rateSpot %= 4;

            beatAvg = 0;

            for (byte i = 0; i < 4; i++)
            {
                beatAvg += rates[i];
            }

            beatAvg /= 4;
        }
    }

    heartRate = beatAvg;

    //----------------------------------
    // Approximate SpO2
    //----------------------------------

    long redValue = particleSensor.getRed();

    if (redValue > 0)
    {
        float ratio = (float)redValue / (float)irValue;

        spo2 = 110 - (25 * ratio);

        if (spo2 > 100)
            spo2 = 100;

        if (spo2 < 0)
            spo2 = 0;
    }

    //----------------------------------
    // Health Status
    //----------------------------------

    if (heartRate < HR_LOW)
    {
        healthStatus = "Low Heart Rate";
    }
    else if (heartRate > HR_HIGH)
    {
        healthStatus = "High Heart Rate";
    }
    else if (spo2 < SPO2_LOW)
    {
        healthStatus = "Low SpO2";
    }
    else
    {
        healthStatus = "Normal";
    }
}

//----------------------------------
// Empty Function
//----------------------------------

void readSpO2()
{
    // SpO2 calculated in readHeartRate()
}

//----------------------------------
// Getter Functions
//----------------------------------

float getHeartRate()
{
    return heartRate;
}

float getSpO2()
{
    return spo2;
}

//----------------------------------
// Sensor Status
//----------------------------------

bool isMAX30102Connected()
{
    return particleSensor.begin(Wire, I2C_SPEED_STANDARD);
}
//----------------------------------
// Read MPU6050 Motion Data
//----------------------------------

void readMotion()
{
    sensors_event_t a, g, temp;

    mpu.getEvent(&a, &g, &temp);

    accelX = a.acceleration.x;
    accelY = a.acceleration.y;
    accelZ = a.acceleration.z;

    gyroX = g.gyro.x;
    gyroY = g.gyro.y;
    gyroZ = g.gyro.z;

    // Total acceleration
    float totalAccel = sqrt(
        accelX * accelX +
        accelY * accelY +
        accelZ * accelZ);

    //----------------------------------
    // Activity Detection
    //----------------------------------

    if (totalAccel < 9.5)
    {
        activity = "Sleeping";
    }
    else if (totalAccel >= 9.5 && totalAccel < 10.8)
    {
        activity = "Sitting";
    }
    else if (totalAccel >= 10.8 && totalAccel < 13.5)
    {
        activity = "Walking";
    }
    else
    {
        activity = "Running";
    }
}

//----------------------------------
// Accelerometer Getters
//----------------------------------

float getAccelX()
{
    return accelX;
}

float getAccelY()
{
    return accelY;
}

float getAccelZ()
{
    return accelZ;
}

//----------------------------------
// Gyroscope Getters
//----------------------------------

float getGyroX()
{
    return gyroX;
}

float getGyroY()
{
    return gyroY;
}

float getGyroZ()
{
    return gyroZ;
}

//----------------------------------
// Activity Getter
//----------------------------------

String getActivity()
{
    return activity;
}

//----------------------------------
// Battery Voltage
//----------------------------------

float getBatteryVoltage()
{
    int adc = analogRead(BATTERY_PIN);

    float voltage =
        ((float)adc / 4095.0) * 2.0 * 3.3;

    return voltage;
}

//----------------------------------
// Battery Percentage
//----------------------------------

int getBatteryPercentage()
{
    float voltage = getBatteryVoltage();

    int percent = map(
        voltage * 100,
        330,
        420,
        0,
        100);

    percent = constrain(percent, 0, 100);

    return percent;
}

//----------------------------------
// Timestamp
//----------------------------------

String getTimeStamp()
{
    return String(millis() / 1000);
}

//----------------------------------
// Sensor Status
//----------------------------------

bool isMPU6050Connected()
{
    return mpu.begin();
}

bool isMLX90614Connected()
{
    return mlx.begin();
}