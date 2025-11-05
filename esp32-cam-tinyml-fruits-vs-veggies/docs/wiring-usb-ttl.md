# Wiring ESP32‑CAM to USB‑TTL (FTDI)

**Pins:**
- **5V** (VCC) → FTDI **5V**
- **GND** → FTDI **GND**
- **U0R / RX0** → FTDI **TX**
- **U0T / TX0** → FTDI **RX**
- **IO0** → **GND** (only for flashing; remove for normal boot)
- **RST**: briefly short **RST** to **GND** to reset after wiring

**Upload baud:** 115200

> After flashing, disconnect IO0 from GND and press RESET to run.
