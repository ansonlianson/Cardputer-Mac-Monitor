#include <M5Cardputer.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <ArduinoJson.h>

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

bool deviceConnected = false;

// CPU/RAM/Net
float cpu_t = 0.0;
float cpu_e = 0.0;
float cpu_p = 0.0;
float cpu_w = 0.0;
float ram_p = 0.0;
float ram_app = 0.0;
float ram_wire = 0.0;
float ram_free = 0.0;
String net_up = "0K";
String net_dn = "0K";
String uptime_str = "0d 0h";
String top_c[3] = {"", "", ""};
String top_r[3] = {"", "", ""};

// GPU/Disk/Sensors
float gpu_u = -1.0;
float gpu_w = 0.0;
float ane_w = 0.0;
float disk_p = 0.0;
String disk_used = "0G";
String disk_free = "0G";
int batt_p = 0;
int batt_c = 0;
float soc_power = 0.0;

int currentPage = 0; // 0=CPU, 1=RAM, 2=GPU/Disk, 3=Sensors
bool keyHandled = false;

M5Canvas canvas(&M5Cardputer.Display);

class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
    }
    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      BLEDevice::startAdvertising();
    }
};

class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      std::string rxValue = pCharacteristic->getValue();
      if (rxValue.length() > 0) {
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, rxValue);
        if (!error) {
            cpu_t = doc["c"] | 0.0;
            cpu_e = doc["ce"] | 0.0;
            cpu_p = doc["cp"] | 0.0;
            cpu_w = doc["cw"] | 0.0;
            ram_p = doc["r"] | 0.0;
            ram_app = doc["ra"] | 0.0;
            ram_wire = doc["rw"] | 0.0;
            ram_free = doc["rf"] | 0.0;
            net_up = doc["nu"] | "0K";
            net_dn = doc["nd"] | "0K";
            gpu_u = doc["gu"] | -1.0;
            gpu_w = doc["gw"] | 0.0;
            ane_w = doc["aw"] | 0.0;
            soc_power = doc["tp"] | 0.0;
            disk_p = doc["dp"] | 0.0;
            disk_used = doc["du"] | "0G";
            disk_free = doc["df"] | "0G";
            batt_p = doc["bp"] | 0;
            batt_c = doc["bc"] | 0;
            uptime_str = doc["up"] | "0d 0h";
            
            for(int i=0; i<3; i++) {
                top_c[i] = doc["tc"][i] | "";
                top_r[i] = doc["tr"][i] | "";
            }
        }
      }
    }
};

// --- ICON DRAWING ---
void drawIconCPU(int x, int y) {
    canvas.drawRect(x, y, 16, 16, WHITE);
    canvas.fillRect(x+3, y+3, 10, 10, M5Cardputer.Display.color565(0, 150, 255));
    for(int i=0; i<3; i++) {
        canvas.drawPixel(x+4+i*3, y-1, WHITE);
        canvas.drawPixel(x+4+i*3, y+16, WHITE);
        canvas.drawPixel(x-1, y+4+i*3, WHITE);
        canvas.drawPixel(x+16, y+4+i*3, WHITE);
    }
}
void drawIconRAM(int x, int y) {
    canvas.drawRect(x, y+4, 16, 8, GREEN);
    for(int i=0; i<4; i++) canvas.fillRect(x+2+i*3, y+6, 2, 4, M5Cardputer.Display.color565(40,40,40));
}
void drawIconGPU(int x, int y) {
    canvas.drawRoundRect(x, y, 16, 16, 3, M5Cardputer.Display.color565(255, 100, 50));
    canvas.drawCircle(x+8, y+8, 4, WHITE);
}
void drawIconDisk(int x, int y) {
    canvas.drawEllipse(x+8, y+3, 6, 2, LIGHTGREY);
    canvas.drawLine(x+2, y+3, x+2, y+13, LIGHTGREY);
    canvas.drawLine(x+14, y+3, x+14, y+13, LIGHTGREY);
    canvas.drawEllipse(x+8, y+13, 6, 2, LIGHTGREY);
}
void drawIconBattery(int x, int y, int pct, bool charging) {
    canvas.drawRect(x, y+4, 28, 24, WHITE);
    canvas.fillRect(x+28, y+10, 4, 12, WHITE);
    canvas.fillRect(x+2, y+6, (24*pct)/100, 20, pct > 20 ? GREEN : RED);
    if(charging) {
        canvas.setTextColor(YELLOW);
        canvas.setTextSize(2);
        canvas.drawString("+", x+8, y+4);
        canvas.setTextSize(1);
    }
}

// --- PAGES ---
void drawPage0() {
    drawIconCPU(5, 25);
    canvas.setTextColor(WHITE);
    canvas.drawString("CPU Active Cores", 28, 25);
    canvas.setCursor(170, 25);
    canvas.printf("%.1fW", cpu_w); // Total CPU Power

    // E-Core Bar (Blue)
    canvas.setTextColor(M5Cardputer.Display.color565(0, 150, 255));
    canvas.drawString("E-Core: " + String(cpu_e, 1) + "%", 5, 45);
    canvas.fillRect(100, 45, 135, 8, M5Cardputer.Display.color565(40, 40, 40));
    canvas.fillRect(100, 45, (135 * cpu_e) / 100.0, 8, M5Cardputer.Display.color565(0, 150, 255));

    // P-Core Bar (Pink)
    canvas.setTextColor(M5Cardputer.Display.color565(255, 0, 150));
    canvas.drawString("P-Core: " + String(cpu_p, 1) + "%", 5, 58);
    canvas.fillRect(100, 58, 135, 8, M5Cardputer.Display.color565(40, 40, 40));
    canvas.fillRect(100, 58, (135 * cpu_p) / 100.0, 8, M5Cardputer.Display.color565(255, 0, 150));

    canvas.setTextColor(LIGHTGREY);
    for(int i=0; i<3; i++) {
        canvas.drawString(top_c[i], 5, 80 + (i * 15));
    }
}

void drawPage1() {
    drawIconRAM(5, 25);
    canvas.setTextColor(WHITE);
    canvas.drawString("RAM Pressure", 28, 25);
    canvas.setCursor(190, 25);
    canvas.printf("%.1f%%", ram_p);

    float totalRam = ram_app + ram_wire + ram_free;
    if(totalRam <= 0) totalRam = 1.0;
    int wApp = (ram_app / totalRam) * 230;
    int wWire = (ram_wire / totalRam) * 230;
    
    canvas.fillRect(5, 45, 230, 8, M5Cardputer.Display.color565(40, 40, 40));
    canvas.fillRect(5, 45, wApp, 8, M5Cardputer.Display.color565(0, 150, 255)); 
    canvas.fillRect(5 + wApp, 45, wWire, 8, M5Cardputer.Display.color565(255, 0, 100)); 

    canvas.setTextColor(LIGHTGREY);
    canvas.drawString("App: " + String(ram_app, 1) + "G", 5, 60);
    canvas.drawString("Wired: " + String(ram_wire, 1) + "G", 120, 60);

    canvas.setTextColor(M5Cardputer.Display.color565(255, 100, 150));
    canvas.drawString("TOP RAM", 5, 80);
    canvas.setTextColor(LIGHTGREY);
    for(int i=0; i<3; i++) {
        canvas.drawString(top_r[i], 5, 95 + (i * 13));
    }

    canvas.setTextColor(GREEN);
    canvas.drawString("UP: " + net_up + "/s", 130, 80);
    canvas.setTextColor(CYAN);
    canvas.drawString("DN: " + net_dn + "/s", 130, 95);
    canvas.setTextColor(WHITE);
    canvas.drawString("UPTIME: " + uptime_str, 130, 115);
}

void drawPage2() {
    drawIconGPU(5, 25);
    canvas.setTextColor(WHITE);
    canvas.drawString("GPU & ANE (Neural)", 28, 25);
    
    canvas.setCursor(170, 25);
    if(gpu_u >= 0) {
        canvas.printf("%.1f%%", gpu_u);
        canvas.fillRect(5, 45, 230, 8, M5Cardputer.Display.color565(40, 40, 40));
        canvas.fillRect(5, 45, (230 * gpu_u) / 100.0, 8, M5Cardputer.Display.color565(255, 100, 50));
    } else {
        canvas.print("N/A");
        canvas.fillRect(5, 45, 230, 8, M5Cardputer.Display.color565(40, 40, 40));
    }

    canvas.setTextColor(LIGHTGREY);
    canvas.drawString("GPU Power: " + String(gpu_w, 1) + " W", 5, 60);
    canvas.setTextColor(M5Cardputer.Display.color565(255, 0, 255));
    canvas.drawString("ANE Power: " + String(ane_w, 1) + " W", 120, 60);

    drawIconDisk(5, 85);
    canvas.setTextColor(WHITE);
    canvas.drawString("Data Disk (/Data)", 28, 85);
    canvas.setCursor(190, 85);
    canvas.printf("%.1f%%", disk_p);
    
    canvas.fillRect(5, 105, 230, 8, M5Cardputer.Display.color565(40, 40, 40));
    canvas.fillRect(5, 105, (230 * disk_p) / 100.0, 8, M5Cardputer.Display.color565(200, 200, 200));

    canvas.setTextColor(LIGHTGREY);
    canvas.drawString("Used: " + disk_used, 5, 120);
    canvas.drawString("Free: " + disk_free, 120, 120);
}

void drawPage3() {
    drawIconBattery(5, 30, batt_p, batt_c == 1);
    
    canvas.setTextSize(2);
    canvas.setTextColor(WHITE);
    canvas.drawString(String(batt_p) + "%", 50, 35);
    canvas.setTextSize(1);
    
    if(batt_c == 1) canvas.drawString("Power Adapter", 110, 35);
    else canvas.drawString("Battery Discharging", 110, 35);

    canvas.setTextColor(M5Cardputer.Display.color565(255, 150, 0));
    canvas.drawString("SoC Package Power (CPU+GPU+NPU)", 5, 75);
    
    canvas.setTextSize(2);
    if(soc_power > 0) {
        canvas.setTextColor(soc_power > 15.0 ? RED : GREEN);
        canvas.drawString(String(soc_power, 1) + " W", 5, 95);
    } else {
        canvas.setTextColor(LIGHTGREY);
        canvas.drawString("N/A", 5, 95);
    }
    canvas.setTextSize(1);
}

void drawDashboard() {
    canvas.fillScreen(M5Cardputer.Display.color565(25, 25, 35));
    
    canvas.fillRect(0, 0, 240, 20, M5Cardputer.Display.color565(45, 45, 65));
    
    if (deviceConnected) {
        canvas.setTextColor(GREEN);
        canvas.drawString("Mac Connected", 5, 5);
    } else {
        canvas.setTextColor(RED);
        canvas.drawString("Waiting BLE...", 5, 5);
    }
    
    canvas.setTextColor(WHITE);
    String pStr = "";
    for(int i=0; i<4; i++) {
        if(i == currentPage) pStr += "[" + String(i+1) + "] ";
        else pStr += " " + String(i+1) + "  ";
    }
    canvas.drawString(pStr, 140, 5);
    
    if (currentPage == 0) drawPage0();
    else if (currentPage == 1) drawPage1();
    else if (currentPage == 2) drawPage2();
    else if (currentPage == 3) drawPage3();

    canvas.pushSprite(0, 0);
}

void setup() {
    auto cfg = M5.config();
    M5Cardputer.begin(cfg, true);
    M5Cardputer.Display.setRotation(1);
    
    canvas.createSprite(240, 135);
    
    BLEDevice::init("Cardputer-Mac");
    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);

    BLECharacteristic *pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_WRITE
                                       );

    pCharacteristic->setCallbacks(new MyCallbacks());

    pService->start();
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();
}

void loop() {
    M5Cardputer.update();
    
    if (M5Cardputer.Keyboard.isPressed()) {
        if (!keyHandled) {
            currentPage = (currentPage + 1) % 4;
            keyHandled = true;
        }
    } else {
        keyHandled = false;
    }
    
    drawDashboard();
    delay(50);
}
