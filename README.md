# ESP32-CAM: TinyML Image Classification – Fruits vs Veggies 🍎🍌🥔

Turn an inexpensive **ESP32-CAM** into a tiny on‑device image classifier using **Edge Impulse** (transfer learning) + Arduino.

> This repo is a from‑scratch, reusable template inspired by Marcelo Rovai's project (MJRoBot).  
> It includes working sketches to: blink, scan Wi‑Fi, stream the camera, and run inference using your **own** Edge Impulse model.

---

## Contents

```
.
├─ arduino/
│  ├─ blink/                       # LED test on GPIO 33
│  ├─ wifi_scan/                   # Scan nearby SSIDs
│  ├─ camera_web_server/           # Live stream & snapshot server
│  └─ basic_image_classification/  # ESP32‑CAM + Edge Impulse inference
├─ docs/
│  ├─ wiring-usb-ttl.md            # How to wire the FTDI/USB‑TTL
│  └─ camera-pins-ai-thinker.md    # Pin map for AI‑THINKER ESP32‑CAM
├─ edge-impulse/
│  └─ README.md                    # How to train & export your EI model
├─ libs/.gitkeep                   # Put the EI Arduino .zip here (unzipped)
├─ LICENSE                         # GPL‑3.0‑or‑later
├─ platformio.ini                  # Optional PlatformIO config
└─ README.md
```

## Hardware

- **ESP32-CAM** (AI‑Thinker module recommended)
- USB‑TTL serial adapter (FTDI/CP2102/CH340). 3.3V logic, 5V VCC.
- Optional: OV2640 camera (usually included), microSD card (optional), jumper wires.

## Quick Start (Arduino IDE)

1. **Install ESP32 core**: in *File → Preferences* add
   ```
   https://dl.espressif.com/dl/package_esp32_index.json
   ```
   Then *Tools → Board → Boards Manager…* → search **esp32** → install.

2. **Select board/port**: *Tools → Board → AI Thinker ESP32‑CAM* and the correct COM port.

3. **Test Blink**: open `arduino/blink/blink.ino` and upload (use the wiring in `docs/wiring-usb-ttl.md`).  
   LED is on **GPIO 33** (active‑LOW).

4. **Test Camera**: open `arduino/camera_web_server/camera_web_server.ino`, set your Wi‑Fi SSID/PASS, select
   `#define CAMERA_MODEL_AI_THINKER`, upload, open Serial Monitor @ **115200**, browse to the printed IP.

5. **Run TinyML**: follow `edge-impulse/README.md` to train & export your model. Unzip the Arduino library into `libs/` then open `arduino/basic_image_classification/basic_image_classification.ino`, set Wi‑Fi and upload.

### Notes

- For ESP32‑CAM the LED is active‑LOW. Use `digitalWrite(LED_BUILT_IN, LOW)` to turn it on.
- If you see `Arena allocation error`, use a **smaller MobileNet** (e.g., V1 96x96 α=0.10) and grayscale input.
- ESP‑NN optimized libraries can reduce inference time significantly on ESP chips.

## Credits

- **Marcelo Rovai (MJRoBot)** – original idea and excellent write‑up.  
- **Rui Santos** – ESP32‑CAM camera server tutorial concepts.  
- **Edge Impulse** – toolchain & Arduino inference library.

This repository is **educational** and provided *as‑is* under GPL‑3.0‑or‑later.
