#include <Adafruit_GFX.h>       // Core graphics library
#include <Adafruit_ST7789.h>    // ST7789 driver
#include <SPI.h>

// ────────────────────────────────────────────────
// Your working pins
// ────────────────────────────────────────────────
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  4
#define LIGHT_GRAY 0xC618   // RGB565 light gray
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// ────────────────────────────────────────────────
// Display & Eye parameters (320×240 landscape)
// ────────────────────────────────────────────────
#define SCREEN_W  320
#define SCREEN_H  240

const int eyeLeftX   = 90;
const int eyeRightX  = 230;
const int eyeY       = 120;
const int eyeR       = 45;
const int pupilR     = 18;

float pupilOffsetX = 0;
float pupilOffsetY = 0;
int   blinkState   = 0;          // 0=open, 1=closing, 2=closed, 3=opening
unsigned long lastBlink = 0;
unsigned long lastAnim  = 0;

enum Emotion { IDLE, THINKING, HAPPY, SURPRISED };
Emotion current = IDLE;

String cmd = "";

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);   // UART2 RX=16 TX=17

  Serial.println("MediBoT Eyes - Adafruit ST7789");

  tft.init(240, 320);           // Portrait native
  tft.setRotation(1);           // Landscape 320×240

  tft.fillScreen(ST77XX_BLACK);
  drawEyes();
}

void loop() {
  if (Serial2.available()) {
    cmd = Serial2.readStringUntil('\n');
    cmd.trim();

    if      (cmd == "IDLE")        current = IDLE;
    else if (cmd == "THINKING")    current = THINKING;
    else if (cmd == "HAPPY")       current = HAPPY;
    else if (cmd == "SURPRISED")   current = SURPRISED;
    else if (cmd.startsWith("VITALS:")) {
      showVitals(cmd.substring(7));
      delay(7000);
      current = IDLE;
    }

    drawEyes();
  }

  if (millis() - lastAnim >= 40) {
    animateEyes();
    lastAnim = millis();
  }
}

void drawEyes() {
  tft.fillScreen(ST77XX_BLACK);

  // Eye whites
  tft.fillCircle(eyeLeftX, eyeY, eyeR, ST77XX_WHITE);
  tft.fillCircle(eyeRightX, eyeY, eyeR, ST77XX_WHITE);

  // Pupils
  int pxL = eyeLeftX  + (int)pupilOffsetX;
  int pyL = eyeY      + (int)pupilOffsetY;
  int pxR = eyeRightX + (int)pupilOffsetX;
  int pyR = eyeY      + (int)pupilOffsetY;

  tft.fillCircle(pxL, pyL, pupilR, ST77XX_BLACK);
  tft.fillCircle(pxR, pyR, pupilR, ST77XX_BLACK);

  // Shine – using custom light gray
  tft.fillCircle(pxL - 7, pyL - 7, 9, LIGHT_GRAY);
  tft.fillCircle(pxR - 7, pyR - 7, 9, LIGHT_GRAY);

  // Emotion overlays
  if (current == HAPPY) {
    tft.drawLine(eyeLeftX - 30, eyeY + eyeR + 10, eyeLeftX - 15, eyeY + eyeR + 20, ST77XX_MAGENTA);
    tft.drawLine(eyeLeftX - 15, eyeY + eyeR + 20, eyeLeftX + 15, eyeY + eyeR + 20, ST77XX_MAGENTA);
    tft.drawLine(eyeLeftX + 15, eyeY + eyeR + 20, eyeLeftX + 30, eyeY + eyeR + 10, ST77XX_MAGENTA);

    tft.drawLine(eyeRightX - 30, eyeY + eyeR + 10, eyeRightX - 15, eyeY + eyeR + 20, ST77XX_MAGENTA);
    tft.drawLine(eyeRightX - 15, eyeY + eyeR + 20, eyeRightX + 15, eyeY + eyeR + 20, ST77XX_MAGENTA);
    tft.drawLine(eyeRightX + 15, eyeY + eyeR + 20, eyeRightX + 30, eyeY + eyeR + 10, ST77XX_MAGENTA);

    pupilOffsetY = -12;
  }
  else if (current == SURPRISED) {
    tft.fillCircle(pxL, pyL, pupilR + 6, ST77XX_BLACK);
    tft.fillCircle(pxR, pyR, pupilR + 6, ST77XX_BLACK);
    tft.drawLine(eyeLeftX - 40, eyeY - eyeR - 18, eyeLeftX + 40, eyeY - eyeR - 28, ST77XX_YELLOW);
    tft.drawLine(eyeRightX - 40, eyeY - eyeR - 18, eyeRightX + 40, eyeY - eyeR - 28, ST77XX_YELLOW);
    pupilOffsetY = -15;
  }

  if (blinkState > 0) {
    int lidHeight = blinkState * 12;
    tft.fillRect(eyeLeftX - eyeR, eyeY - eyeR, eyeR * 2, lidHeight, ST77XX_BLACK);
    tft.fillRect(eyeRightX - eyeR, eyeY - eyeR, eyeR * 2, lidHeight, ST77XX_BLACK);
  }
}
void animateEyes() {
  bool needsRedraw = false;

  if (current == IDLE) {
    pupilOffsetX = random(-8, 9);
    pupilOffsetY = random(-6, 7);

    if (millis() - lastBlink > 3000UL + random(4000)) {
      blinkAnim();
      lastBlink = millis();
      needsRedraw = true;
    }
  }
  else if (current == THINKING) {
    pupilOffsetX = sin(millis() * 0.002) * 14;
    pupilOffsetY = 0;
    needsRedraw = true;
  }

  if (needsRedraw) drawEyes();
}

void blinkAnim() {
  for (blinkState = 1; blinkState <= 4; blinkState++) {
    drawEyes();
    delay(50);
  }
  delay(120);
  for (blinkState = 3; blinkState >= 0; blinkState--) {
    drawEyes();
    delay(50);
  }
  blinkState = 0;
}

void showVitals(String text) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(3);
  tft.setCursor(50, 30);
  tft.print("Vitals");

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(40, 80);
  tft.print(text);
}