# Cardputer Mac Monitor 🖥️ 📊

*[Read in English](#english) | [中文说明](#chinese)*

---

<a id="english"></a>
## English

Turn your **M5Stack Cardputer** into a cyberpunk-style, highly advanced hardware monitor for **macOS (Apple Silicon / Intel)**. It connects seamlessly via Bluetooth Low Energy (BLE) and displays incredibly detailed, kernel-level metrics extracted directly from your Mac's core.

![Platform](https://img.shields.io/badge/Platform-macOS%20(M1/M2/M3)-blue.svg)
![Hardware](https://img.shields.io/badge/Hardware-M5Stack%20Cardputer-orange.svg)
![Language](https://img.shields.io/badge/Language-Python%20%7C%20C%2B%2B-green.svg)

### 🔥 Ultimate Geek Features
Unlike standard monitors, this project uses an asynchronous Python backend to intercept Apple's `powermetrics` output, bypassing API restrictions to deliver:
1. **Heterogeneous Core Analysis (E-Core & P-Core)**: Watch your Apple Silicon Efficiency and Performance cores dynamically scale on independent progress bars.
2. **GPU & Apple Neural Engine (ANE)**: Real-time GPU usage and power consumption, plus live tracking of your ANE (Apple Neural Engine) power when running AI/ML tasks!
3. **SoC Package Power Tracker**: Apple locked temperature sensors, so we give you the true indicator of heat: Total SoC Package Power (W).
4. **iStat-Style Memory & Disk**: See your Wired/App memory split, and track precise Data volume usage.
5. **No Images, Pure Code**: The UI renders all icons using 100% C++ geometric drawings for a buttery smooth 60fps experience in a sleek dark mode.

### 🚀 Installation & Usage
1. **Flash the Cardputer Firmware**: Download the `mac-monitor.bin` from the **[GitHub Releases](../../releases)** page and copy it to your Cardputer's MicroSD card. Launch it via M5Launcher or MicroHydra.
2. **Run the Mac Host Server**:
   ```bash
   cd mac_host
   python3 -m venv venv
   source venv/bin/activate
   pip install -r requirements.txt
   sudo ./venv/bin/python monitor_server.py
   ```
   *Note: Sudo is required to read deep kernel metrics like SoC Power and E/P core states.*

### 🎮 Controls
Press **any key** on the Cardputer keyboard to cycle through the 4 hardware dashboards:
- `[1]` **CPU Dashboard**: E-Core, P-Core, CPU Power (W), and Top Processes.
- `[2]` **RAM & Network**: Wired/App RAM usage, Top RAM consumers, and live speeds.
- `[3]` **GPU & Disk**: GPU Activity, GPU Power, ANE Power, and Disk space.
- `[4]` **Sensors**: Battery status and Total SoC Package Power.

---

<a id="chinese"></a>
## 中文说明

将你的 **M5Stack Cardputer** 变成一个赛博朋克风格、面向 **macOS (Apple Silicon / Intel)** 的极客级硬件监视器。它通过低功耗蓝牙 (BLE) 无缝连接，并展示直接从 Mac 内核提取的极限底层数据。

### 🔥 终极极客特性
与普通的硬件监控不同，本项目使用异步 Python 后端直接拦截并解析苹果的 `powermetrics` 输出，突破系统 API 的限制：
1. **异构核心独立监控 (E-Core & P-Core)**：你可以直观地看到能效核和性能核在各自独立的进度条上动态跳动。
2. **GPU 与神经网络引擎 (ANE)**：除了实时的 GPU 占用和功耗，还可以实时监控跑本地 AI 大模型时苹果神经网络引擎 (ANE) 的惊人发力！
3. **SoC 芯片整机功耗追踪**：苹果封锁了温度传感器接口，所以我们提取了最真实的芯片发热指标：SoC Package Power (整机总功耗瓦数)。
4. **iStat 级别的内存与磁盘分析**：展示精确的 App/Wired 内存划分，并直接读取 `/System/Volumes/Data` 用户数据盘的真实容量。
5. **纯代码手绘，告别贴图**：Cardputer 上的 UI 图标全部使用 C++ 底层几何图形纯手工绘制渲染，带来 60fps 般丝滑的刷新体验和纯正的暗黑风格。

### 🚀 安装与运行
1. **烧录 Cardputer 固件**：请前往本仓库的 **[Releases](../../releases)** 页面下载 `mac-monitor.bin` 固件，拷入 SD 卡并通过 M5Launcher 启动。
2. **运行 Mac 端后台服务**：
   ```bash
   cd mac_host
   python3 -m venv venv
   source venv/bin/activate
   pip install -r requirements.txt
   sudo ./venv/bin/python monitor_server.py
   ```
   *(注意：必须使用 `sudo` 运行才能获取到苹果底层的 E/P Core 核心调度及功耗数据)*

### 🎮 操作方式
在 Cardputer 键盘上按下 **任意键**，即可在 4 大硬件仪表盘中循环切换：
- `[1]` **CPU 视图**：能效核、性能核占比、CPU 独立功耗 (W) 及高占用进程。
- `[2]` **内存网络视图**：App 与 Wired 内存分布、网络上下行极速刷新。
- `[3]` **GPU 磁盘视图**：GPU 活跃度、GPU 功耗、ANE 神经引擎功耗与数据盘剩余空间。
- `[4]` **传感器视图**：电池电量状态与硕大的 SoC 芯片整机功耗指示器。

## 📄 License (开源协议)
MIT License. 欢迎 Fork 和提交 PR！
