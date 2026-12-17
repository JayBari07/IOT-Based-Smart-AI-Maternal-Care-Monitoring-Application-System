#include "oled.h"
#include "config.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

//----------------------------------
// Initialize OLED
//----------------------------------

void initOLED()
{
    if (!display.begin(
            SSD1306_SWITCHCAPVCC,
            OLED_ADDRESS))
    {
        Serial.println("OLED Initialization Failed");

        while (true);
    }

    display.clearDisplay();
    display.display();

    showBootScreen();
}

//----------------------------------
// Boot Screen
//----------------------------------

void showBootScreen()
{
    display.clearDisplay();

    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(10,5);
    display.println("Healthcare");

    display.setCursor(35,25);
    display.println("AI");

    display.setTextSize(1);

    display.setCursor(15,50);
    display.println("Initializing...");

    display.display();

    delay(2500);
}

//----------------------------------
// Loading Screen
//----------------------------------

void showLoading()
{
    display.clearDisplay();

    display.setTextSize(2);

    display.setCursor(18,10);
    display.println("Loading");

    display.setTextSize(1);

    display.setCursor(25,40);
    display.println("Please Wait");

    display.display();
}

//----------------------------------
// Clear OLED
//----------------------------------

void clearOLED()
{
    display.clearDisplay();
    display.display();
}

//----------------------------------
// Main Dashboard
//----------------------------------

void displayVitals(
    float heartRate,
    float spo2,
    float temperature,
    String activity,
    int battery,
    String status)
{

    display.clearDisplay();

    display.setTextSize(1);

    display.setCursor(0,0);
    display.println("Healthcare AI");

    display.drawLine(0,10,128,10,SSD1306_WHITE);

    display.setCursor(0,14);
    display.print("HR : ");
    display.print(heartRate);
    display.println(" BPM");

    display.setCursor(0,24);
    display.print("SpO2 : ");
    display.print(spo2);
    display.println("%");

    display.setCursor(0,34);
    display.print("Temp : ");
    display.print(temperature);
    display.println(" C");

    display.setCursor(0,44);
    display.print("Act : ");
    display.println(activity);

    display.setCursor(0,54);
    display.print("Bat:");
    display.print(battery);
    display.print("%");

    display.setCursor(70,54);
    display.print(status);

    display.display();
}

//----------------------------------
// Update Display
//----------------------------------

void updateOLED()
{
    display.display();
}

//----------------------------------
// Warning Screen
//----------------------------------

void showAlert(String message)
{
    display.clearDisplay();

    display.setTextSize(2);

    display.setCursor(10,0);
    display.println("WARNING");

    display.drawLine(0,20,128,20,SSD1306_WHITE);

    display.setTextSize(1);

    display.setCursor(10,30);
    display.println(message);

    display.setCursor(5,52);
    display.println("Check Patient");

    display.display();
}

//----------------------------------
// Emergency Screen
//----------------------------------

void showEmergency(String message)
{
    display.clearDisplay();

    display.setTextSize(2);

    display.setCursor(0,0);
    display.println("EMERGENCY");

    display.drawLine(0,20,128,20,SSD1306_WHITE);

    display.setTextSize(1);

    display.setCursor(5,32);
    display.println(message);

    display.setCursor(5,52);
    display.println("Seek Medical Help");

    display.display();
}

//----------------------------------
// Connection Status
//----------------------------------

void showConnectionStatus(
    bool bleConnected,
    bool wifiConnected)
{

    display.clearDisplay();

    display.setTextSize(1);

    display.setCursor(0,0);
    display.println("Connection");

    display.drawLine(0,10,128,10,SSD1306_WHITE);

    display.setCursor(0,20);

    display.print("BLE : ");

    if(bleConnected)
        display.println("Connected");
    else
        display.println("Disconnected");

    display.setCursor(0,35);

    display.print("WiFi : ");

    if(wifiConnected)
        display.println("Connected");
    else
        display.println("Disconnected");

    display.display();
}