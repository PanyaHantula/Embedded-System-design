# ESP32 + PlatformIO: Installation Guide (CYD / TFT_eSPI / XPT2046 / LVGL)

> เอกสารประกอบรายวิชา **การออกแบบระบบสมองกลฝังตัว (Embedded System Design) 03-407-105-403**
> สาขาวิศวกรรมคอมพิวเตอร์ คณะวิศวกรรมศาสตร์และเทคโนโลยี มหาวิทยาลัยเทคโนโลยีราชมงคลอีสาน นครราชสีมา
> ผู้สอน: ดร.ปัญญา หันตุลา

คู่มือนี้สรุปขั้นตอนการติดตั้ง **PlatformIO บน VS Code** สำหรับเขียนโปรแกรม ESP32 (32-bit) ตั้งแต่ติดตั้ง Extension, สร้างโปรเจกต์ ไปจนถึงติดตั้งไลบรารีสำหรับบอร์ด **ESP32 Cheap Yellow Display (CYD, ESP32-2432S028)** ซึ่งมีจอ TFT TOUCHSCREEN


## ส่วนที่ 1: ติดตั้ง PlatformIO

### ขั้นที่ 1–3: ติดตั้ง Extension PlatformIO IDE

1. เปิด VS Code แล้วคลิกไอคอน **Extensions** ที่แถบด้านซ้าย (หรือกด `Ctrl+Shift+X` / `Cmd+Shift+X`)
2. พิมพ์ค้นหา `PlatformIO` แล้วเลือก **PlatformIO IDE** (ผู้พัฒนา PlatformIO)
3. กดปุ่ม **Install** แล้วรอจนติดตั้งเสร็จ (อาจต้อง Reload VS Code)

### ขั้นที่ 4–5: เปิด PIO Home และไปที่ Platforms

4. คลิกไอคอน **PlatformIO** (รูปหัวมด) ที่แถบด้านซ้าย หน้า **PIO Home** จะเปิดขึ้นมา
5. เลือกเมนู **Platforms**

### ขั้นที่ 6–8: ติดตั้ง Platform Espressif 32

6. ไปที่แท็บ **Embedded** แล้วพิมพ์ค้นหา `ESP`
7. คลิกเลือก **Espressif 32**
8. กด **Install** (ตัวอย่างในเอกสารใช้เวอร์ชัน 6.12.0)

---

## ส่วนที่ 2: สร้างโปรเจกต์ใหม่

### ขั้นที่ 9–10: Create New Project

9. ที่แถบ PlatformIO ด้านซ้าย กด **Create New Project** หรือ
10. ที่หน้า PIO Home → Quick Access กด **+ New Project**

ในหน้าต่าง **Project Wizard** ให้กรอกข้อมูล:

| ช่อง | ค่าที่ใช้ |
|---|---|
| Name | ชื่อโปรเจกต์ เช่น `ESP32_PlatformIO_Demo` |
| Board | `DOIT ESP32 DEVKIT V1` (หรือ `Espressif ESP32 Dev Module` → `esp32dev`) |
| Framework | `Arduino` |
| Location | ใช้ค่าเริ่มต้น หรือเอาเครื่องหมายถูก *Use default location* ออกเพื่อเลือกโฟลเดอร์เอง |

กด **Finish** แล้วรอ PlatformIO สร้างโปรเจกต์ (ครั้งแรกจะใช้เวลาดาวน์โหลด toolchain สักพัก)

เมื่อเสร็จแล้วจะได้โครงสร้างโปรเจกต์ และไฟล์ `src/main.cpp` เริ่มต้น:

```cpp
#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
}

void loop() {
  // put your main code here, to run repeatedly:
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}
```

> **หมายเหตุ:** ใน PlatformIO ต้องมี `#include <Arduino.h>` ทุกครั้ง และฟังก์ชันที่เรียกใช้ก่อนนิยามต้องประกาศ prototype ไว้ด้านบน (ต่างจาก Arduino IDE)

---

## ส่วนที่ 3: ติดตั้งไลบรารีสำหรับ CYD

### ขั้นที่ 11–14: ติดตั้ง TFT_eSPI

11. ที่แถบ PlatformIO → Quick Access เลือก **Libraries**
12. (หรือเลือกเมนู **Libraries** ในหน้า PIO Home)
13. พิมพ์ค้นหา `TFT_eSPI`
14. เลือก **TFT_eSPI by Bodmer** → กด **Add to Project** → เลือกโปรเจกต์ที่สร้างไว้ (ตัวอย่างใช้เวอร์ชัน 2.5.43)

### ขั้นที่ 15: ตรวจสอบการติดตั้ง

15. ไลบรารีจะถูกดาวน์โหลดไว้ที่ `.pio/libdeps/esp32dev/TFT_eSPI`

### ขั้นที่ 16: ติดตั้ง XPT2046_Touchscreen

16. ค้นหา `xpt2046` แล้วเลือก **XPT2046_Touchscreen by Paul Stoffregen** → **Add to Project**

### ตรวจสอบ `platformio.ini`

หลังเพิ่มไลบรารี ไฟล์ `platformio.ini` จะมี `lib_deps` เพิ่มเข้ามา และให้เพิ่ม `monitor_speed`:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
    bodmer/TFT_eSPI@^2.5.43
    paulstoffregen/XPT2046_Touchscreen@0.0.0-alpha+sha.26b691b2c8
```

---

## ส่วนที่ 4: ตั้งค่า User_Setup.h

แก้ไขไฟล์ `.pio/libdeps/esp32dev/TFT_eSPI/User_Setup.h` ให้ตรงกับฮาร์ดแวร์ของ CYD

### 4.1 เลือก Driver (บรรทัด ~44–48)

```cpp
//#define ILI9341_DRIVER     // Generic driver for common displays
#define ILI9341_2_DRIVER     // Alternative ILI9341 driver
//#define ST7735_DRIVER
//#define ILI9163_DRIVER
```

> เปิดได้เพียง **driver เดียว** ที่เหลือต้อง comment ไว้

### 4.2 ขนาดจอ (บรรทัด ~83–92)

```cpp
#define TFT_WIDTH  240
#define TFT_HEIGHT 320
```

### 4.3 Backlight (บรรทัด ~131–132)

```cpp
#define TFT_BL   21            // LED back-light control pin
#define TFT_BACKLIGHT_ON HIGH  // Level to turn ON back-light
```

### 4.4 ขา SPI ของจอ (บรรทัด ~206–212)

```cpp
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15  // Chip select control pin
#define TFT_DC    2  // Data Command control pin
#define TFT_RST  -1  // Set TFT_RST to -1 if display RESET is connected to ESP32 board RST
```

### 4.5 ฟอนต์ (บรรทัด ~304–315)

```cpp
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT
```

### 4.6 ความถี่ SPI และพอร์ต (บรรทัด ~353–371)

```cpp
#define SPI_FREQUENCY        55000000
#define SPI_READ_FREQUENCY   20000000
#define SPI_TOUCH_FREQUENCY   2500000  // XPT2046 ต้องการ SPI clock ต่ำ (2.5 MHz)

#define USE_HSPI_PORT                  // จอใช้ HSPI
```


## ส่วนที่ 5: ติดตั้ง LVGL และไฟล์ Config

### ขั้นที่ 17: ติดตั้ง LVGL

17. ที่หน้า Libraries ค้นหา `lvgl` → เลือก **lvgl by LVGL** → **Add to Project**

### เตรียมไฟล์ Config

นำไฟล์จากโฟลเดอร์ประกอบการสอน (**ESP32_LVGL › Manual and Config**) ไปวางในโปรเจกต์ดังนี้:

| ไฟล์ | วางที่ |
|---|---|
| `User_Setup.h` | `.pio/libdeps/esp32dev/TFT_eSPI/User_Setup.h` (แทนที่ไฟล์เดิม) |
| `lv_conf.h` | `.pio/libdeps/esp32dev/lv_conf.h` (ระดับเดียวกับโฟลเดอร์ไลบรารี `lvgl`) |
| `main.cpp` | `src/main.cpp` (แทนที่ไฟล์เดิม) |

> **สำคัญ:** เวอร์ชันของไลบรารี `lvgl` ต้องตรงกับเวอร์ชันของ `lv_conf.h` ที่ใช้ แนะนำให้ระบุเวอร์ชันใน `lib_deps` ให้ชัดเจน

---

## ส่วนที่ 6: ตัวอย่างโปรแกรม

**Display Text, Create Buttons and Slider** — ใช้โค้ดตามไฟล์ `main.cpp` จากโฟลเดอร์ประกอบการสอน ส่วนต้นของโค้ด:

```cpp
#include <lvgl.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

// Touchscreen pins
#define XPT2046_IRQ  36   // T_IRQ
#define XPT2046_MOSI 32   // T_DIN
#define XPT2046_MISO 39   // T_OUT
#define XPT2046_CLK  25   // T_CLK
#define XPT2046_CS   33   // T_CS

XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 320

// Touchscreen coordinates: (x, y) and pressure (z)
int x, y, z;

#define DRAW_BUF_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];
// ...
```


## โครงสร้างโปรเจกต์

```
ESP32_PlatformIO_Demo/
├── .pio/                    # build output + ไลบรารีที่ดาวน์โหลด (ไม่ต้อง commit)
│   ├── build/
│   └── libdeps/esp32dev/
│       ├── TFT_eSPI/        # ← แก้ User_Setup.h ที่นี่
│       ├── XPT2046_Touchscreen/
│       ├── lvgl/
│       └── lv_conf.h        # ← วาง lv_conf.h ที่นี่
├── .vscode/
├── include/
├── lib/
├── src/
│   └── main.cpp
├── test/
├── .gitignore
└── platformio.ini
```

---

