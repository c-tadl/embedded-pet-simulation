#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define DPAD_PIN D0
#define ABUTTON_PIN D1
#define BBUTTON_PIN D2

enum DPAD_BUTTON_DIR { NONE, LEFT, RIGHT, UP, DOWN, CENTER };

DPAD_BUTTON_DIR readDPadButton();
bool isButtonDown(uint8_t pin);

struct InputManager
{
  static DPAD_BUTTON_DIR lastPressedDPadButton;
  static bool lastAButtonState;
  static bool lastBButtonState;

  static bool screenOn;

  static void handleInput(Adafruit_ST7789 tft);
};