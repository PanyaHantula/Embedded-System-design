#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI LCD = TFT_eSPI();

/**************************************/
void setup() {
  Serial.begin(115200);

  LCD.init();
  LCD.setRotation(3);
  LCD.fillScreen(TFT_BLACK);

  // Draw a rectangle with a red border
  LCD.drawRect(60, 60, 100, 50, TFT_WHITE);
  LCD.fillRect(60, 60, 100, 50, TFT_BLUE); // Draw a filled rectangle

  LCD.setTextColor(TFT_WHITE);
  LCD.drawString("CPE", 20, 30, 2);


}

/**************************************/
void loop() {
  
}














