# ESP32-CAM Standalone Edge Inference (Future Scope)

In the current hardware prototype, **CNN face recognition runs on the laptop** (`../face_recognition.py` using Pygame + OpenCV Haar Cascade + TensorFlow/Keras) and transmits authorization flags (`'A'` = Authorized, `'U'` = Unauthorized, `'N'` = No face) to the Arduino over USB Serial (`9600` baud).

For **standalone, laptop-free deployment**, this folder contains the prototype tooling to migrate the face recognition pipeline onto an **ESP32-CAM**:

| File | Purpose |
|---|---|
| `capture_esp32.py` | Connects to an ESP32-CAM MJPEG stream (`http://<ESP32_IP>:81/stream`) via OpenCV to capture training/testing frames (`SPACE` to save, `Q` to quit). |
| `convert_to_header.py` | Converts the pruned & INT8-quantized `../models/face_model.tflite` (~55 KB) into a C byte array header (`face_model.h`) for TensorFlow Lite for Microcontrollers (`TFLite Micro`) on ESP32-CAM. |

## Generating `face_model.h`
```bash
python convert_to_header.py
```
This outputs `face_model.h` containing `const unsigned char face_model_tflite[]` and `face_model_tflite_len` ready to include in an ESP32-CAM Arduino sketch.
