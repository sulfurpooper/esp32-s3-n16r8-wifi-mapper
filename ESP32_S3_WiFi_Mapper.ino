// ============================================
// ESP32-S3 N16R8 WiFi Mapper
// GitHub: https://github.com/sulfurpooper/esp32-s3-n16r8-wifi-mapper
// Author: sulfurpooper
// ============================================
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SDA 8
#define OLED_SCL 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= LEDs =================

const int greenLED = 11;
const int blueLED = 12;
const int redLED = 13;

// ================= ENCODER =================

#define ENC_CLK 15
#define ENC_DT 16
#define ENC_KEY 17

// ================= SCREEN STATES =================

enum ScreenState {
  BROWSING,
  DETAILS,
  SCANNING
};

ScreenState screenState = BROWSING;

// ================= NETWORK STORAGE =================

const int MAX_NETWORKS = 30;

String networkNames[MAX_NETWORKS];
int networkRSSI[MAX_NETWORKS];
int networkChannels[MAX_NETWORKS];

int networkCount = 0;
int selectedNetwork = 0;

// ================= AUTO SCAN =================

bool autoScan = false;

unsigned long lastScanTime = 0;
const unsigned long SCAN_INTERVAL = 20000;

// ================= ENCODER VARIABLES =================

uint8_t previousEncoderState = 0;
int encoderPosition = 0;

const int ENCODER_STEPS_PER_CLICK = 4;

const int8_t encoderTable[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

// ================= BUTTON =================

bool lastButtonState = HIGH;
unsigned long lastButtonTime = 0;

// ================= LED CONTROL =================

void setLEDs(int rssi) {

  digitalWrite(greenLED, LOW);
  digitalWrite(blueLED, LOW);
  digitalWrite(redLED, LOW);

  if (rssi >= -55) {
    digitalWrite(greenLED, HIGH);
  }
  else if (rssi >= -70) {
    digitalWrite(blueLED, HIGH);
  }
  else {
    digitalWrite(redLED, HIGH);
  }
}

// ================= DISPLAY =================

void showScreen() {

  display.clearDisplay();
  display.setCursor(0, 0);

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  if (screenState == SCANNING) {

    display.println("WiFi Mapper");
    display.println();
    display.println("Scanning...");
  }

  else if (screenState == DETAILS) {

    if (selectedNetwork >= 0 &&
        selectedNetwork < networkCount) {

      display.println(networkNames[selectedNetwork]);
      display.println("----------------");

      display.print("RSSI: ");
      display.print(networkRSSI[selectedNetwork]);
      display.println(" dBm");

      display.print("Channel: ");
      display.println(networkChannels[selectedNetwork]);

      display.print("Signal: ");

      if (networkRSSI[selectedNetwork] >= -55) {
        display.println("STRONG");
      }
      else if (networkRSSI[selectedNetwork] >= -70) {
        display.println("MEDIUM");
      }
      else {
        display.println("WEAK");
      }

      setLEDs(networkRSSI[selectedNetwork]);
    }
  }

  else {

    if (selectedNetwork == -1) {

      display.println("AUTO SCAN");
      display.println();

      display.println(autoScan ? "Status: ON" : "Status: OFF");

      display.println();
      display.println("Press to toggle");
    }

    else if (selectedNetwork == networkCount) {

      display.println("SCAN AGAIN?");
      display.println();
      display.println("Press to scan");
    }

    else if (networkCount == 0) {

      display.println("No networks found.");
      display.println();
      display.println("Turn knob to browse");
    }

    else {

      display.println("WIFI MAPPER");
      display.println("----------------");

      display.println(networkNames[selectedNetwork]);

      display.println();

      display.print(selectedNetwork + 1);
      display.print(" / ");
      display.println(networkCount);

      display.println("Press for details");
    }
  }

  display.display();
}

// ================= WIFI SCANNING =================

void scanNetworks() {

  screenState = SCANNING;

  digitalWrite(greenLED, LOW);
  digitalWrite(blueLED, LOW);
  digitalWrite(redLED, LOW);

  showScreen();

  int found = WiFi.scanNetworks();

  networkCount = 0;

  if (found > 0) {

    for (int i = 0;
         i < found && networkCount < MAX_NETWORKS;
         i++) {

      networkNames[networkCount] = WiFi.SSID(i);
      networkRSSI[networkCount] = WiFi.RSSI(i);
      networkChannels[networkCount] = WiFi.channel(i);

      networkCount++;
    }
  }

  WiFi.scanDelete();

  selectedNetwork = 0;

  encoderPosition = 0;

  previousEncoderState =
    (digitalRead(ENC_CLK) << 1) |
    digitalRead(ENC_DT);

  lastScanTime = millis();

  screenState = BROWSING;

  showScreen();
}

// ================= ENCODER =================

void handleEncoder() {

  uint8_t currentState =
    (digitalRead(ENC_CLK) << 1) |
    digitalRead(ENC_DT);

  uint8_t index =
    (previousEncoderState << 2) | currentState;

  encoderPosition -= encoderTable[index];

  previousEncoderState = currentState;

  if (screenState != BROWSING) {
    encoderPosition = 0;
    return;
  }

  if (encoderPosition >= ENCODER_STEPS_PER_CLICK) {

    encoderPosition = 0;

    selectedNetwork++;

    if (selectedNetwork > networkCount) {
      selectedNetwork = -1;
    }

    showScreen();
  }

  else if (encoderPosition <= -ENCODER_STEPS_PER_CLICK) {

    encoderPosition = 0;

    selectedNetwork--;

    if (selectedNetwork < -1) {
      selectedNetwork = networkCount;
    }

    showScreen();
  }
}

// ================= BUTTON =================

void handleButton() {

  bool buttonState = digitalRead(ENC_KEY);

  if (buttonState == LOW &&
      lastButtonState == HIGH &&
      millis() - lastButtonTime > 200) {

    lastButtonTime = millis();

    if (screenState == DETAILS) {

      screenState = BROWSING;
      showScreen();
    }

    else if (screenState == BROWSING) {

      if (selectedNetwork == -1) {

        autoScan = !autoScan;
        lastScanTime = millis();

        showScreen();
      }

      else if (selectedNetwork == networkCount) {

        scanNetworks();
      }

      else if (selectedNetwork >= 0 &&
               selectedNetwork < networkCount) {

        screenState = DETAILS;
        showScreen();
      }
    }
  }

  lastButtonState = buttonState;
}

// ================= SETUP =================

void setup() {

  Serial.begin(115200);

  pinMode(greenLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_KEY, INPUT_PULLUP);

  previousEncoderState =
    (digitalRead(ENC_CLK) << 1) |
    digitalRead(ENC_DT);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED not found!");

    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  delay(500);

  scanNetworks();
}

// ================= MAIN LOOP =================

void loop() {

  handleEncoder();
  handleButton();

  if (autoScan &&
      screenState == BROWSING &&
      millis() - lastScanTime >= SCAN_INTERVAL) {

    scanNetworks();
  }
}