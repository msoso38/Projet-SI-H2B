#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "BluetoothSerial.h"

// --- Hardware Pins for CYD ---
#define XPT2046_IRQ 36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK 25
#define XPT2046_CS 33

// --- Bluetooth Setup ---
BluetoothSerial SerialBT;
uint8_t address[6] = {0x98, 0xD3, 0xC1, 0xFD, 0xA3, 0x55};
const char *pin = "1234";

// --- Objects ---
TFT_eSPI tft = TFT_eSPI();
SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touch(XPT2046_CS, XPT2046_IRQ);

// --- Relay States ---
bool relay1 = false;
bool relay2 = false;

void drawButtons() {
  tft.fillScreen(TFT_BLACK);
  
  // Relay 1 Button
  tft.fillRoundRect(20, 50, 280, 70, 10, relay1 ? TFT_GREEN : TFT_RED);
  tft.setTextColor(TFT_WHITE);
  tft.drawCentreString(relay1 ? "RELAY 1: ON" : "RELAY 1: OFF", 160, 75, 4);

  // Relay 2 Button
  tft.fillRoundRect(20, 150, 280, 70, 10, relay2 ? TFT_GREEN : TFT_RED);
  tft.drawCentreString(relay2 ? "RELAY 2: ON" : "RELAY 2: OFF", 160, 175, 4);
  
  tft.drawCentreString("H2Block Wireless Panel", 160, 10, 2);
}

void setup() {
  Serial.begin(115200);

  // Initialize Screen
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.drawCentreString("Connecting BT...", 160, 110, 4);

  // Initialize Touch
  touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touch.begin(touchscreenSPI);
  touch.setRotation(1);

  // Initialize Bluetooth
  SerialBT.setPin(pin, 4);
  SerialBT.begin("ESP32_CYD_Touch", true);
  
  if (SerialBT.connect(address)) {
    drawButtons();
  } else {
    tft.fillScreen(TFT_MAROON);
    tft.drawCentreString("BT Connect Failed!", 160, 110, 4);
  }
}

void loop() {
  if (touch.touched()) {
    TS_Point p = touch.getPoint();
    
    // Map touch coordinates to screen coordinates
    // These values may need adjustment based on your specific CYD calibration
    int x = map(p.x, 200, 3700, 0, 320);
    int y = map(p.y, 240, 3800, 0, 240);

    // Check Relay 1 (Y is between 50 and 120)
    if (x > 20 && x < 300 && y > 50 && y < 120) {
      relay1 = !relay1;
      SerialBT.print(relay1 ? "1" : "2");
      drawButtons();
      delay(300); // Debounce
    }

    // Check Relay 2 (Y is between 150 and 220)
    if (x > 20 && x < 300 && y > 150 && y < 220) {
      relay2 = !relay2;
      SerialBT.print(relay2 ? "3" : "4");
      drawButtons();
      delay(300); // Debounce
    }
  }
}