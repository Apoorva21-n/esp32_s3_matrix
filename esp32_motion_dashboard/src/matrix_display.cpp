#include "matrix_display.h"

#define LED_PIN 14
#define NUM_LEDS 64
#define BRIGHTNESS 20

// 8x8 Matrix
// Usually these are zig-zag or progressive. Let's assume progressive for now or standard row-major.
// If it's a built-in matrix on a development board (like ESP32-S3-Keypad-Matrix), mapping might be needed.
// For now, assuming standard strip layout 0-63.

CRGB leds[NUM_LEDS];

// Bitmaps (8x8)
// 1 = lit, 0 = off
// Simple Arrow Definitions (pointing UP (N), RIGHT (E), DOWN (S), LEFT (W))

const uint8_t arrowN[] = {
  0,0,0,1,1,0,0,0,
  0,0,1,1,1,1,0,0,
  0,1,1,1,1,1,1,0,
  0,0,0,1,1,0,0,0,
  0,0,0,1,1,0,0,0,
  0,0,0,1,1,0,0,0,
  0,0,0,1,1,0,0,0,
  0,0,0,1,1,0,0,0
};

const uint8_t arrowE[] = {
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,1,0,0,
  0,0,0,0,1,1,0,0,
  1,1,1,1,1,1,1,0,
  1,1,1,1,1,1,1,1, // Center line
  1,1,1,1,1,1,1,0,
  0,0,0,0,1,1,0,0, 
  0,0,0,0,0,1,0,0
};
// ... I'll generate the rest dynamically or keep it simple.
// Actually, rotating coordinates is easier than storing many bitmaps.

int xy(int x, int y) {
  // Map x,y to index. 
  // Safety check
  if (x < 0) x = 0; if (x > 7) x = 7;
  if (y < 0) y = 0; if (y > 7) y = 7;
  
  // Standard Row Major:
  return y * 8 + x;
  
  // Serpentine (ZigZag) Was:
  /*
  if (y % 2 == 0) {
      return y * 8 + x;
  } else {
      return y * 8 + (7 - x);
  }
  */
}

void drawBitmap(const uint8_t* bitmap, CRGB color) {
    FastLED.clear();
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if (bitmap[y * 8 + x]) {
                leds[xy(x, y)] = color;
            }
        }
    }
}

// Function to draw an arrow rotated by angle
void drawArrow(float angle) {
    FastLED.clear();
    
    // Convert angle to nearest cardinal/ordinal direction for simplicity on 8x8
    // OR calculate a line.
    
    // Let's stick to the Prompt's request: "↑ → ↓ ← arrows for North, East, South, West"
    // We can map the heading to one of 4 or 8 directions.
    
    int dir = ((int)(angle + 45/2) % 360) / 45; // 0=N, 1=NE, 2=E...

    // Simple manual drawing for 4 main directions to ensure they look good
    CRGB color = CRGB::Green; // Default center
    
    if (angle >= 315 || angle < 45) { // North
        // Draw Up Arrow
        color = CRGB::Red; // North is often Red
        leds[xy(3,0)] = color; leds[xy(4,0)] = color;
        leds[xy(2,1)] = color; leds[xy(5,1)] = color;
        leds[xy(1,2)] = color; leds[xy(6,2)] = color;
        leds[xy(3,3)] = color; leds[xy(4,3)] = color;
        leds[xy(3,4)] = color; leds[xy(4,4)] = color;
        leds[xy(3,5)] = color; leds[xy(4,5)] = color;
        leds[xy(3,6)] = color; leds[xy(4,6)] = color;
        leds[xy(3,7)] = color; leds[xy(4,7)] = color;
    } else if (angle >= 45 && angle < 135) { // East
        color = CRGB::Green;
        leds[xy(7,3)] = color; leds[xy(7,4)] = color;
        leds[xy(6,2)] = color; leds[xy(6,5)] = color;
        leds[xy(5,1)] = color; leds[xy(5,6)] = color;
        leds[xy(4,3)] = color; leds[xy(4,4)] = color;
        leds[xy(3,3)] = color; leds[xy(3,4)] = color;
        leds[xy(2,3)] = color; leds[xy(2,4)] = color;
        leds[xy(1,3)] = color; leds[xy(1,4)] = color;
        leds[xy(0,3)] = color; leds[xy(0,4)] = color;
    } else if (angle >= 135 && angle < 225) { // South
        color = CRGB::Blue;
        leds[xy(3,7)] = color; leds[xy(4,7)] = color;
        leds[xy(2,6)] = color; leds[xy(5,6)] = color;
        leds[xy(1,5)] = color; leds[xy(6,5)] = color;
        leds[xy(3,4)] = color; leds[xy(4,4)] = color;
        leds[xy(3,3)] = color; leds[xy(4,3)] = color;
        leds[xy(3,2)] = color; leds[xy(4,2)] = color;
        leds[xy(3,1)] = color; leds[xy(4,1)] = color;
        leds[xy(3,0)] = color; leds[xy(4,0)] = color;
    } else { // West
         color = CRGB::Yellow;
        leds[xy(0,3)] = color; leds[xy(0,4)] = color;
        leds[xy(1,2)] = color; leds[xy(1,5)] = color;
        leds[xy(2,1)] = color; leds[xy(2,6)] = color;
        leds[xy(3,3)] = color; leds[xy(3,4)] = color;
        leds[xy(4,3)] = color; leds[xy(4,4)] = color;
        leds[xy(5,3)] = color; leds[xy(5,4)] = color;
        leds[xy(6,3)] = color; leds[xy(6,4)] = color;
        leds[xy(7,3)] = color; leds[xy(7,4)] = color;
    }
}

void drawShake() {
    FastLED.clear();
    // Random noise for shake
    for(int i=0; i<10; i++) {
        leds[random(NUM_LEDS)] = CRGB::White;
    }
}

void drawStill() {
    FastLED.clear();
    // Just a center dot or a square
    leds[xy(3,3)] = CRGB::Blue;
    leds[xy(4,3)] = CRGB::Blue;
    leds[xy(3,4)] = CRGB::Blue;
    leds[xy(4,4)] = CRGB::Blue;
}

void initMatrix() {
    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
    FastLED.clear();
    FastLED.show();
}

void updateMatrix(IMUData data) {
    if (data.motionState == "SHAKING") {
        drawShake();
    } else if (data.motionState == "STILL") {
        drawStill();
    } else {
        // Rotating or Moving -> Show Arrow
         drawArrow(data.heading);
    }
    FastLED.show();
}
