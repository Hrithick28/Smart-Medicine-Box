<div align="center">

# Smart Medicine Box with CNN-Based Face Authentication
### Embedded Compartment Monitoring, Laptop CNN Security, Firebase Cloud Telemetry & ESP32-CAM Edge Roadmap

[![Python](https://img.shields.io/badge/Python-3.10%2B-3776AB?style=flat-square&logo=python&logoColor=white)](https://www.python.org/)
[![TensorFlow](https://img.shields.io/badge/TensorFlow%20%2F%20TFLite-CNN%20%2B%20INT8-FF6F00?style=flat-square&logo=tensorflow&logoColor=white)](face_recognition/)
[![Arduino](https://img.shields.io/badge/Arduino-Dual%20Uno-00979D?style=flat-square&logo=arduino&logoColor=white)](firmware/arduino_compartment_monitor/)
[![ESP32](https://img.shields.io/badge/ESP32-Firebase%20RTDB-E7352C?style=flat-square&logo=espressif&logoColor=white)](firmware/esp32_firebase_cloud/)
[![OpenCV](https://img.shields.io/badge/OpenCV-Haar%20%2B%20Vision-5C3EE8?style=flat-square&logo=opencv&logoColor=white)](face_recognition/face_recognition.py)
[![Course](https://img.shields.io/badge/Course-24AIM113%20%26%2024AIM114%20%7C%20Group%2012-1E293B?style=flat-square)](docs/Smart_Medicine_Box_Presentation.pptx)

</div>

---

An intelligent medication adherence and security system combining **CNN-based facial authentication (hosted on a laptop via USB Serial)**, **three-compartment IR medication tracking**, **DHT11 storage environment monitoring**, **OLED/LED/buzzer alerts**, and **real-time Firebase cloud logging via ESP32** — with an **ESP32-CAM + INT8 TFLite microcontroller pipeline** prepared as the standalone future scope.

> [!NOTE]
> **Privacy & Security Guarantee:** Personal face images from `face_recognition/dataset/` are strictly kept private and excluded via [`.gitignore`](.gitignore). All Wi-Fi and Firebase credentials in [`esp32_firebase_cloud.ino`](firmware/esp32_firebase_cloud/esp32_firebase_cloud.ino) have been replaced with safe placeholders.

---

## System Architecture

In the active prototype, **face recognition runs on the laptop** (capturing frames via webcam, detecting faces with OpenCV Haar cascades, running a pruned CNN classifier, and smoothing confidence over a 10-frame sliding buffer) before sending authorization codes (`A`, `U`, `N`) over Serial (`9600` baud) to the Arduino subsystem, while an **ESP32** relays compartment events and DHT11 readings to **Firebase Realtime Database**.

```mermaid
flowchart LR
    A["Laptop Webcam<br/>(Pygame + OpenCV)"] --> B["Pruned CNN Classifier<br/>(64×64 Grayscale, 10-frame avg)"]
    B -- "Serial 9600 baud<br/>('A' / 'U' / 'N')" --> C["Arduino Uno 1<br/>Security & DHT11 Env"]
    D["3× IR Sensors + Push Button<br/>(Morning / Afternoon / Night)"] --> E["Arduino Uno 2<br/>Compartment & Dose Logic"]
    C --> F["OLED + Green/Red LEDs + Buzzer"]
    E --> F
    E -- "UART Serial2 (9600 baud)" --> G["ESP32 Cloud Node<br/>(NTP Timestamp)"]
    G -- "Wi-Fi HTTPS" --> H["Firebase RTDB<br/>(/MedicineBox/YYYY-MM-DD/)"]
    B -. "Future Scope:<br/>INT8 TFLite (55 KB)" .-> I["ESP32-CAM<br/>Standalone Edge Inference"]
```

---

## Key Features & Modules

| Subsystem | Implementation Highlights | Location |
|---|---|---|
| **Laptop CNN Authentication** | Pruned 2-class CNN (`Conv2D(8) → MaxPool → Conv2D(16) → MaxPool → Dense(16) → Softmax`, polynomial sparsity `30% → 80%`), Haar cascade face crop, `0.85` rolling confidence threshold, Serial `'A'` / `'U'` / `'N'` signaling | [`face_recognition/face_recognition.py`](face_recognition/face_recognition.py) |
| **Compartment & Dose Logic** | Cycles through **Morning → Afternoon → Night** slots (`3 min` demo window); enforces **correct compartment**, **push-button confirmation**, **excess medicine warning**, and **missed dose alerts** | [`firmware/arduino_compartment_monitor/arduino_compartment_monitor.ino`](firmware/arduino_compartment_monitor/arduino_compartment_monitor.ino) |
| **Environment Monitoring** | Reads **DHT11** temperature (`°C`) & humidity (`% RH`), updates live **SSD1306 OLED** display, and streams `TEMP:` / `HUM:` telemetry | [`firmware/arduino_compartment_monitor/arduino_compartment_monitor.ino`](firmware/arduino_compartment_monitor/arduino_compartment_monitor.ino) |
| **Firebase Cloud Telemetry** | ESP32 parses `Serial2` events (`TEMP:`, `HUM:`, `MORNING/AFTERNOON/NIGHT : TAKEN/MISSED`, `WRONG COMPARTMENT`, `EXCESS MEDICINE WARNING`) and logs NTP-timestamped entries to **Firebase RTDB** | [`firmware/esp32_firebase_cloud/esp32_firebase_cloud.ino`](firmware/esp32_firebase_cloud/esp32_firebase_cloud.ino) |
| **ESP32-CAM Future Scope** | Compresses Keras `.h5` → **INT8 quantized `.tflite` (~55 KB)**, provides `capture_esp32.py` MJPEG frame grabber, and `convert_to_header.py` C-array exporter (`face_model.h`) | [`face_recognition/esp32cam_future_scope/`](face_recognition/esp32cam_future_scope/) |

---

## Visual Showcase

### System Block Diagram & Dual-Arduino Schematic
| System Block Diagram | Dual-Arduino Schematic |
| :---: | :---: |
| ![System Block Diagram](assets/block_diagram.png) | ![Dual-Arduino Schematic](assets/schematic_diagram.jpg) |

### Hardware Prototype & Live Testing
| Dual-Uno Breadboard Prototype | 3-Compartment IR + OLED (`Morning`) | DHT11 OLED (`32.50°C / 41.00%`) & Auth LED |
| :---: | :---: | :---: |
| ![Hardware Prototype](assets/hardware_prototype.jpg) | ![Medicine Box Live](assets/medicine_box_live.png) | ![Environment OLED Live](assets/environment_oled_live.png) |

### Circuit Simulations
| DHT + SSD1306 OLED Simulation | 3× IR Sensors + Push Button + Alert Simulation |
| :---: | :---: |
| ![Circuit DHT OLED](assets/circuit_dht_oled.jpg) | ![Circuit IR Compartments](assets/circuit_ir_compartments.jpg) |

---

## Hardware Pinout & Specifications

### Arduino Compartment & Environment Controller (`arduino_compartment_monitor.ino`)
| Component | Pin | Function |
|---|---|---|
| IR Sensor 1 (Morning) | `D2` | Detects Morning compartment lid/access (`LOW` = triggered) |
| IR Sensor 2 (Afternoon) | `D3` | Detects Afternoon compartment lid/access (`LOW` = triggered) |
| IR Sensor 3 (Night) | `D4` | Detects Night compartment lid/access (`LOW` = triggered) |
| Dose Confirm Button | `D5` | `INPUT_PULLUP` — confirms intended dose retrieval |
| Buzzer | `D6` | Audible warning for unauthorized, wrong, excess, or missed doses |
| Green LED | `D7` | Authorized access / correct dose confirmation (`1.5 s` pulse) |
| Red LED | `D8` | Unauthorized / wrong compartment / excess / missed alert |
| DHT11 Sensor | `D9` | Ambient temperature (`0–50 °C`) & humidity (`20–90% RH`) |
| SSD1306 OLED | `A4 (SDA)`, `A5 (SCL)` | Live compartment status & temperature/humidity display |

### ESP32 Firebase Bridge (`esp32_firebase_cloud.ino`)
| Interface | Configuration | Purpose |
|---|---|---|
| `Serial2` | `9600` baud (`RX=GPIO16`, `TX=GPIO17`) | Receives telemetry strings from Arduino |
| NTP Time | `pool.ntp.org` (`GMT+5:30`, `19800 s`) | Timestamps every dose & alert (`YYYY-MM-DD` / `HH:MM:SS`) |
| Firebase RTDB | `/MedicineBox/<date>/...` | Stores `0_Environment`, `1_Alert`, `2_Morning`, `3_Afternoon`, `4_Night` |

---

## Future Scope: Standalone ESP32-CAM Edge AI

Currently, the CNN model runs on a **laptop** connected via USB Serial to Arduino. To eliminate the laptop and make the medicine box completely standalone:

1. **On-Device Edge Inference (ESP32-CAM):** Deploy the pruned, INT8-quantized `face_model.tflite` (~55 KB) directly onto an **ESP32-CAM** using `TFLite Micro` and the C header generated by [`convert_to_header.py`](face_recognition/esp32cam_future_scope/convert_to_header.py) (with [`capture_esp32.py`](face_recognition/esp32cam_future_scope/capture_esp32.py) for wireless camera dataset capture).
2. **Mobile App & Automated Reminders:** Real-time caregiver push notifications from Firebase RTDB for missed or wrong-compartment events.
3. **Motorized Locking Mechanism:** Solenoid/servo lid lock actuated directly by verified facial authentication.

<div align="center">
  <img src="assets/future_scope.png" alt="Future Scope Overview" width="820"/>
</div>

---

## Quickstart

### 1. Prepare Private Face Dataset
Populate `face_recognition/dataset/` locally (never committed to Git — see [`face_recognition/dataset/README.md`](face_recognition/dataset/README.md)):
```text
face_recognition/dataset/
├── train/
│   ├── person1/   # Authorized user images
│   └── person2/   # Unauthorized user images
└── test/
    ├── person1/
    └── person2/
```

### 2. Install Python Dependencies & Run Laptop Face Authentication
```bash
pip install -r requirements.txt
# Update COM port in face_recognition/face_recognition.py if needed (default: COM11)
python face_recognition/face_recognition.py
```

### 3. Flash Arduino & ESP32 Firmware
1. Open [`firmware/arduino_compartment_monitor/arduino_compartment_monitor.ino`](firmware/arduino_compartment_monitor/arduino_compartment_monitor.ino) in Arduino IDE (install `DHT sensor library`) and upload to Arduino Uno.
2. Open [`firmware/esp32_firebase_cloud/esp32_firebase_cloud.ino`](firmware/esp32_firebase_cloud/esp32_firebase_cloud.ino), fill in `WIFI_SSID`, `WIFI_PASSWORD`, `API_KEY`, and `DATABASE_URL` (install `Firebase_ESP_Client`), and flash to ESP32.

---

## Repository Structure

```text
.
├── README.md
├── requirements.txt
├── .gitignore                                      # Blocks private dataset/ & esppics/ photos
├── assets/                                         # Hardware photos, schematics & simulations
├── docs/
│   └── Smart_Medicine_Box_Presentation.pptx        # Group 12 project presentation
├── face_recognition/
│   ├── face_recognition.py                         # Laptop CNN training, TFLite export & live webcam auth
│   ├── pixred.py                                   # Image preprocessing utility
│   ├── dataset/
│   │   └── README.md                               # Private dataset instructions (0 images committed)
│   ├── models/
│   │   ├── face_model.h5                           # Pruned Keras CNN weights (228 KB)
│   │   └── face_model.tflite                       # INT8 quantized TFLite model (55 KB)
│   └── esp32cam_future_scope/
│       ├── capture_esp32.py                        # ESP32-CAM stream capture script
│       ├── convert_to_header.py                    # .tflite -> face_model.h C header converter
│       └── README.md
└── firmware/
    ├── arduino_compartment_monitor/
    │   └── arduino_compartment_monitor.ino         # 3-IR compartment, DHT11, OLED, LED & buzzer logic
    └── esp32_firebase_cloud/
        └── esp32_firebase_cloud.ino                # ESP32 Wi-Fi + NTP + Firebase RTDB bridge
```

---

## Project Team — Group 12 (`24AIM113` & `24AIM114`)

- **Deepak K** (`25015`)
- **Hrithick B** (`25049`)
- **Prajin K** (`25018`)
- **Shailesh R K** (`25036`)
