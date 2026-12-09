/******************************************/
// TFT LCD Config
#include <SPI.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define FONT_SIZE 2

/******************************************/
// Touchscreen Config
#include <XPT2046_Touchscreen.h>

// Touchscreen pins
#define XPT2046_IRQ 36   // T_IRQ
#define XPT2046_MOSI 32  // T_DIN
#define XPT2046_MISO 39  // T_OUT
#define XPT2046_CLK 25   // T_CLK
#define XPT2046_CS 33    // T_CS

XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// Touchscreen coordinates: (x, y) and pressure (z)
int x, y, z;

/******************************************/
void setup() {
  Serial.begin(115200);

  // Start the tft display
  tft.init();
  tft.setRotation(3);  // Set the TFT display rotation in landscape mode

  tft.fillScreen(TFT_WHITE);  // Clear the screen before writing to it
  tft.setTextColor(TFT_BLACK, TFT_WHITE);
  tft.drawCentreString("Hello, world!", 160, 30, FONT_SIZE);             // centerX , centerY
  tft.drawCentreString("ESP32 LVGL Display Test", 160, 120, FONT_SIZE);  // centerX , centerY

  // Start the SPI for the touchscreen and init the touchscreen
  SPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  touchscreen.begin();
  touchscreen.setRotation(2);
}

/******************************************/
void loop() {
  // Checks if Touchscreen was touched, and prints X, Y and Pressure (Z) info on the TFT display and Serial Monitor
  if (touchscreen.tirqTouched() && touchscreen.touched()) {
    // Get Touchscreen points
    TS_Point p = touchscreen.getPoint();

    // Calibrate Touchscreen points with map function to the correct width and height
    x = map(p.x, 300, 3700, 1, SCREEN_WIDTH);
    y = map(p.y, 300, 3700, 1, SCREEN_HEIGHT);
    z = p.z;

    Serial.print("X = ");
    Serial.print(x);
    Serial.print(" | Y = ");
    Serial.print(y);
    Serial.print(" | Pressure = ");
    Serial.print(z);
    Serial.println();

    // Show TouchScreen Value to TFT LCD
    // Clear TFT screen
    tft.fillScreen(TFT_WHITE);
    tft.setTextColor(TFT_BLACK, TFT_WHITE);

    int centerX = SCREEN_WIDTH / 2;
    int textY = 80;

    String tempText = "X = " + String(x);
    tft.drawCentreString(tempText, centerX, textY, FONT_SIZE);

    textY += 20;
    tempText = "Y = " + String(y);
    tft.drawCentreString(tempText, centerX, textY, FONT_SIZE);

    textY += 20;
    tempText = "Pressure = " + String(z);
    tft.drawCentreString(tempText, centerX, textY, FONT_SIZE);

    delay(100);
  }
}