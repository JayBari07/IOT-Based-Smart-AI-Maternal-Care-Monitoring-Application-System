# Healthcare AI
### An Intelligent Wearable IoT-Based Framework for Pregnancy Risk Prediction and Personalized Preventive Maternal Healthcare

## 📖 Project Overview

Healthcare AI is an IoT and Artificial Intelligence-based healthcare monitoring system developed to provide continuous health monitoring for pregnant women using wearable sensors. The system collects real-time physiological data from wearable devices, analyzes the data using machine learning models, predicts pregnancy risk levels, and provides personalized healthcare recommendations through a mobile application.

The project integrates ESP32-based wearable hardware, cloud technologies, machine learning, and a React Native mobile application to enable early detection of maternal health risks and improve preventive healthcare.

---

# 🎯 Objectives

- Monitor maternal health continuously using wearable sensors.
- Predict pregnancy risk using AI and Machine Learning.
- Detect abnormal physiological conditions in real time.
- Provide personalized healthcare recommendations.
- Store health records securely in Firebase.
- Display live health data on a mobile application.
- Enable remote healthcare monitoring.

---

# 🚀 Features

- Real-time Heart Rate Monitoring
- SpO₂ Monitoring
- Body Temperature Monitoring
- ECG Monitoring
- Physical Activity Detection
- Sleep Analysis
- Stress Monitoring
- Pregnancy Risk Prediction
- Firebase Cloud Storage
- BLE Communication
- Wi-Fi Communication
- FastAPI Integration
- React Native Mobile Application
- OLED Display
- Emergency Alerts
- Cloud-Based Health Monitoring

---

# 🛠 Hardware Components

- ESP32 Development Board
- MAX30102 Heart Rate & SpO₂ Sensor
- MLX90614 Infrared Temperature Sensor
- AD8232 ECG Sensor
- MPU6050 Accelerometer & Gyroscope
- OLED Display (SSD1306)
- TP4056 Charging Module
- 18650 Li-ion Battery
- Zero PCB
- Connecting Wires

---

# 💻 Software Technologies

- Arduino IDE
- Visual Studio Code
- Python
- Jupyter Notebook
- React Native (Expo)
- FastAPI
- Firebase
- Git & GitHub

---

# 🤖 Machine Learning Models

The following AI models are used for pregnancy risk prediction:

- Random Forest
- XGBoost
- Logistic Regression
- Decision Tree
- Support Vector Machine (SVM)

---

# 📊 Datasets Used

1. Maternal Health Risk Dataset
2. Sleep Health and Lifestyle Dataset
3. Human Activity Recognition Dataset
4. WESAD Dataset
5. MIMIC-IV Clinical Database

---

# 📂 Project Structure

```
HealthcareAI_ESP32/

│── HealthcareAI_ESP32.ino

│── config.h

│── sensors.h
│── sensors.cpp

│── oled.h
│── oled.cpp

│── ble.h
│── ble.cpp

│── wifi_api.h
│── wifi_api.cpp

│── firebase.h
│── firebase.cpp

│── alerts.h
│── alerts.cpp
```

---

# 📱 Mobile Application

The React Native application provides:

- User Registration
- Login Authentication
- Dashboard
- Live Sensor Monitoring
- Pregnancy Risk Prediction
- Daily Health Report
- Health Recommendations
- Emergency Notifications
- Historical Data
- User Profile

---

# 🌐 System Workflow

1. Wearable sensors collect health data.
2. ESP32 processes sensor readings.
3. OLED displays live values.
4. Data is transmitted using BLE and Wi-Fi.
5. Data is uploaded to Firebase.
6. FastAPI sends data to the Machine Learning model.
7. AI predicts pregnancy risk.
8. Prediction is returned to the mobile application.
9. Healthcare recommendations are displayed.
10. Emergency alerts are generated if abnormal conditions are detected.

---

# 📈 AI Prediction Output

Pregnancy Risk Levels

- Low Risk
- Mid Risk
- High Risk

Activity Detection

- Walking
- Standing
- Sitting
- Sleeping

Stress Detection

- Calm
- Happy
- Stressed
- Fatigued

---

# 🔔 Alert System

The system automatically generates alerts when:

- Heart Rate is abnormal.
- SpO₂ level is low.
- Body temperature is abnormal.
- ECG values are abnormal.
- Fall is detected.
- Pregnancy risk becomes high.

---

# ☁ Cloud Integration

- Firebase Authentication
- Firebase Realtime Database
- FastAPI REST API
- BLE Communication
- Wi-Fi Communication

---

# 📚 Future Scope

- Deep Learning-Based Prediction
- Fetal Heart Monitoring
- Smartwatch Integration
- Doctor Dashboard
- Telemedicine Support
- AI Chatbot
- Cloud Analytics
- Digital Twin Technology

---

# 👨‍💻 Developers

Jay Bari

Department of Artificial Intelligence and Data Science

Marathwada Mitra Mandal's College of Engineering

Pune, Maharashtra, India

---

# 👩 Faculty Guide

Mrs. D. N. Bhaturkar

Department of Artificial Intelligence and Data Science

Marathwada Mitra Mandal's College of Engineering

---

# 📄 License

This project is developed for academic and research purposes as a Final Year B.Tech Project.

---

# ⭐ Acknowledgement

We sincerely thank our faculty guide, department, and Marathwada Mitra Mandal's College of Engineering for their continuous guidance and support throughout the development of this project.

---

## Version

Healthcare AI v1.0

2026