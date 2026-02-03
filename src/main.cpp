#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Config ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- Pins ---
// Inputs
#define PIN_ACCEL   PA0
#define PIN_RPM     PA1
#define PIN_SW_L    PB12
#define PIN_SW_R    PB13

// Outputs
#define PIN_LED_L   PA8
#define PIN_LED_R   PA15 // PA9 is often Serial TX, using PA15

// Variables
int speedVal = 0; // 0-220 km/h
int rpmVal = 0;   // 0-8000 RPM
bool leftActive = false;
bool rightActive = false;

// Blinker Timing
unsigned long lastBlinker = 0;
bool blinkstate = false;
const int BLINK_INTERVAL = 400;

void drawGauge(int x, int y, int r, int val, int maxVal, const char* label) {
    display.drawCircle(x, y, r, SSD1306_WHITE);
    // Simple digital readout inside for speed
    display.setCursor(x - 10, y - 5);
    display.setTextSize(2);
    display.print(val);
    display.setTextSize(1);
    display.setCursor(x - 10, y + 15);
    display.print(label);
}

void drawRPMBar(int y, int rpm) {
    display.drawRect(10, y, 108, 10, SSD1306_WHITE);
    int width = map(rpm, 0, 8000, 0, 106);
    display.fillRect(11, y+1, width, 8, SSD1306_WHITE);
    display.setCursor(10, y-10);
    display.printf("RPM: %d", rpm);
}

void setup() {
    Serial.begin(115200);
    
    // Inputs (STM32 ADC is 12-bit 0-4095)
    pinMode(PIN_ACCEL, INPUT);
    pinMode(PIN_RPM, INPUT);
    pinMode(PIN_SW_L, INPUT_PULLDOWN);
    pinMode(PIN_SW_R, INPUT_PULLDOWN);

    // Outputs
    pinMode(PIN_LED_L, OUTPUT);
    pinMode(PIN_LED_R, OUTPUT);

    // Display Init
    // STM32 I2C1 is usually B6/B7
    Wire.setSDA(PB7);
    Wire.setSCL(PB6);
    Wire.begin();

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
        Serial.println("SSD1306 allocation failed");
        for(;;);
    }
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.display();
}

void loop() {
    unsigned long currentMillis = millis();

    // 1. Read Inputs
    // Analog Read (0-4095) -> Map to logic
    int rawSpeed = analogRead(PIN_ACCEL);
    speedVal = map(rawSpeed, 0, 4095, 0, 240); // 240 max speed

    int rawRPM = analogRead(PIN_RPM);
    rpmVal = map(rawRPM, 0, 4095, 0, 8000);

    // 2. Read Switches
    bool swLeft = digitalRead(PIN_SW_L);
    bool swRight = digitalRead(PIN_SW_R);

    // 3. Logic: Indicators
    if (currentMillis - lastBlinker >= BLINK_INTERVAL) {
        lastBlinker = currentMillis;
        blinkstate = !blinkstate;
    }

    if (swLeft) {
        digitalWrite(PIN_LED_L, blinkstate);
    } else {
        digitalWrite(PIN_LED_L, LOW);
    }

    if (swRight) {
        digitalWrite(PIN_LED_R, blinkstate);
    } else {
        digitalWrite(PIN_LED_R, LOW);
    }

    // 4. Draw UI
    display.clearDisplay();

    // Speedometer (Circle)
    // Centered somewhat
    drawGauge(64, 32, 28, speedVal, 240, "kmh");

    // RPM Bar (Bottom)
    // If RPM is high, flash warning?
    if (rpmVal > 7000) {
        if (blinkstate) drawRPMBar(54, rpmVal); // Blink bar at redline
    } else {
        drawRPMBar(54, rpmVal);
    }

    // Turn Signal Indicators on Screen
    if (swLeft && blinkstate) {
        display.fillTriangle(5, 32, 15, 22, 15, 42, SSD1306_WHITE);
    }
    if (swRight && blinkstate) {
        display.fillTriangle(123, 32, 113, 22, 113, 42, SSD1306_WHITE);
    }

    display.display();
    delay(50); // Frame rate limit
}
