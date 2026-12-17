# MaternaAI – AI-Powered Maternal Health Monitoring System

**Early Risk Awareness for Pregnancy Through Personalized Health Monitoring**

## 📌 Project Overview

MaternaAI is an IoT-based Smart AI Maternal Care Monitoring System designed to monitor maternal health through wearable sensors, a mobile application, and cloud-based services.

The system collects vital health parameters such as heart rate, SpO₂, ECG, skin temperature, and physical activity. It uses a personalized Health Score engine to identify unusual changes from an individual's baseline and provide early health-risk awareness, daily guidance, and timely alerts.

**Our goal is early awareness, not medical diagnosis.**

## 🎯 Objectives

- Continuously monitor maternal health parameters.
- Identify unusual changes in vital signs using personalized baselines.
- Provide a real-time Health Score and risk-level indicators.
- Generate personalized health guidance and recommendations.
- Enable secure authentication and health-profile management.
- Support early awareness through alerts and health tracking.

## 🏗️ System Architecture

The system consists of three major components:

1. **IoT Wearable Device:** Collects maternal health data using multiple sensors.
2. **Mobile Application:** Displays health parameters, Health Score, trends, and personalized guidance.
3. **Cloud Backend:** Supports authentication and future health-data synchronization.

## 🔧 Hardware Components

| Component | Function |
|---|---|
| ESP32 DevKit | Main microcontroller |
| MAX30102 | Heart rate and SpO₂ monitoring |
| AD8232 | Single-lead ECG monitoring |
| MLX90614 | Skin temperature monitoring |
| MPU6050 | Motion and activity tracking |
| 0.96" OLED | Displays live sensor readings |
| TP4056 + 18650 Battery | Battery charging and power supply |

## 💻 Technology Stack

**Mobile Application**
- Flutter
- Dart
- Material 3
- Provider State Management

**IoT & Hardware**
- ESP32
- Arduino/C++
- I²C Communication
- Bluetooth Low Energy (BLE)

**Backend & Database**
- Firebase Authentication
- Cloud Firestore (planned)
- SharedPreferences
- Versioned JSON Storage

**AI & Intelligent Features**
- Personalized Health Score Engine
- Baseline-Based Risk Monitoring
- Health Trend Analysis
- Google Gemini AI Companion (planned)

## ✨ Key Features

- **Personalized Health Score:** Evaluates health parameters against individual baselines.
- **Risk Monitoring:** Five risk bands – Learning, Stable, Monitor, Attention, and Urgent.
- **Health Trends:** Visualizes changes in vital health parameters.
- **Baby Tracker:** Tracks pregnancy development, milestones, and fetal movement.
- **Nutrition Advisor:** Provides personalized nutritional guidance.
- **Pregnancy Guide:** Offers week-by-week pregnancy information.
- **Quick Logging:** Allows users to manually record symptoms and measurements.
- **Secure Authentication:** Supports Firebase email/password authentication.
- **Visit Preparation:** Generates health summaries to support doctor consultations.

## ⚙️ Working Process

1. Wearable sensors collect maternal health parameters.
2. ESP32 processes sensor readings.
3. Health data is intended to be transmitted to the mobile application through Bluetooth Low Energy.
4. The application evaluates readings using personalized health baselines.
5. The Health Score engine identifies unusual trends and assigns risk levels.
6. The application displays health insights and recommended next steps.

**Current Development Status:** The mobile application and hardware prototype have been developed separately. Live device-to-app integration is the next major milestone.

## 🚀 Future Scope

- Live sensor-to-mobile application integration.
- AI-powered conversational maternal health assistant.
- Proactive health check-ins and personalized recommendations.
- Guardian Circle for emergency family notifications.
- Cloud-based health record synchronization.
- QR-based doctor visit summaries.
- Cuffless blood-pressure trend research.
- Postpartum health monitoring.

## 🛡️ Safety & Disclaimer

MaternaAI is designed for maternal health monitoring and early risk awareness. It is not a medical diagnostic system and does not replace professional medical advice, clinical measurements, or regular antenatal checkups.

The current prototype uses uncalibrated hobby-grade sensors, and its Health Score operates on simulated demo data. Clinical validation and regulatory review are required before making medical risk-detection claims.

## 👨‍💻 Project Information

**Project Name:** MaternaAI – An AI-Powered Maternal Health Monitoring System

**Domain:** Artificial Intelligence, Internet of Things (IoT), Healthcare Technology

**Platform:** Flutter Mobile Application + ESP32 IoT Hardware

**Institution:** Marathwada Mitra Mandal's College of Engineering (MMCOE), Pune

## 📄 License

This project is developed for academic and educational purposes. Licensing and usage permissions can be defined by the project contributors.

---

**MaternaAI – Making Maternal Healthcare Smarter, Safer, and More Personalized.**
