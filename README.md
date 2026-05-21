# Cardputer Mac Monitor 🖥️ 📊

Turn your **M5Stack Cardputer** into a cyberpunk-style, highly advanced hardware monitor for **macOS (Apple Silicon / Intel)**. It connects seamlessly via Bluetooth Low Energy (BLE) and displays incredibly detailed, kernel-level metrics extracted directly from your Mac's core.

![Platform](https://img.shields.io/badge/Platform-macOS%20(M1/M2/M3)-blue.svg)
![Hardware](https://img.shields.io/badge/Hardware-M5Stack%20Cardputer-orange.svg)
![Language](https://img.shields.io/badge/Language-Python%20%7C%20C%2B%2B-green.svg)

## 🔥 Ultimate Geek Features

Unlike standard monitors that rely on superficial data, this project uses an asynchronous Python backend to intercept Apple's `powermetrics` output, bypassing API restrictions to deliver:

1. **Heterogeneous Core Analysis (E-Core & P-Core)**: Watch your Apple Silicon Efficiency and Performance cores dynamically scale on independent progress bars.
2. **GPU & Apple Neural Engine (ANE)**: Real-time GPU usage and power consumption, plus live tracking of your ANE (Apple Neural Engine) power when running AI/ML tasks!
3. **SoC Package Power Tracker**: Apple locked temperature sensors, so we give you the true indicator of heat: Total SoC Package Power (W).
4. **iStat-Style Memory & Disk**: See your Wired/App memory split, and track precise Data volume usage.
5. **No Images, Pure Code**: The UI on the Cardputer renders all icons (CPU pins, RAM modules, GPU dies, Battery) using 100% C++ geometric drawings for a buttery smooth 60fps experience in a sleek dark mode.

## 🚀 Installation & Usage

There are two parts to this project: the **Cardputer Firmware** and the **Mac Host Server**.

### 1. Flash the Cardputer Firmware
The easiest way is to use the pre-compiled binary:
1. Copy the `release/mac-monitor.bin` file to your Cardputer's MicroSD card.
2. Launch it using M5Launcher or MicroHydra.
3. The screen will display `Waiting BLE...` in red.

*(Alternatively, you can open `cardputer_firmware/` in PlatformIO and compile it yourself!)*

### 2. Run the Mac Host Server
The Python script needs to run on your Mac to broadcast data over BLE.

**Install Dependencies:**
```bash
cd mac_host
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

**Start the Server:**
Because reading deep `powermetrics` (like E/P Cores and SoC Power) requires kernel-level access, you **must** run the script with `sudo`:
```bash
sudo ./venv/bin/python monitor_server.py
```
*Note: Make sure your Terminal app has "Bluetooth" access in macOS Privacy Settings.*

## 🎮 Controls
Once the Cardputer connects, it will say `Mac Connected` in green.
Press **any key** on the Cardputer keyboard to cycle through the 4 hardware dashboards:
- `[1]` **CPU Dashboard**: E-Core, P-Core, CPU Power (W), and Top Processes.
- `[2]` **RAM & Network**: Wired/App RAM usage, Top RAM consumers, and live Up/Down speeds.
- `[3]` **GPU & Disk**: GPU Activity, GPU Power, ANE Power, and `/System/Volumes/Data` disk space.
- `[4]` **Sensors**: Battery percentage/charging status, and Total SoC Package Power.

## 🛠️ Built With
- **M5Cardputer** & **M5GFX**
- **Bleak** (Python BLE)
- **psutil** & **powermetrics** (macOS)
- **ArduinoJson**

## 📄 License
MIT License. Feel free to fork, modify, and build the ultimate cyberpunk setup!
