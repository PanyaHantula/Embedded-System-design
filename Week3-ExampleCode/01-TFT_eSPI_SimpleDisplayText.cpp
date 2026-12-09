/******************************************/
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define FONT_SIZE 2

void setup() {
  Serial.begin(115200);

  // Start the tft display
  tft.init();
  tft.setRotation(3);   // Set the TFT display rotation in landscape mode

  // Clear the screen before writing to it
  tft.fillScreen(TFT_WHITE);
  tft.setTextColor(TFT_BLACK, TFT_WHITE);

  tft.drawString("Hello, world!", 60, 30, FONT_SIZE);     // centerX , centerY
}

/******************************************/
void loop() {
  
}


