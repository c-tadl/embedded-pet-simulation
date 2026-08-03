#pragma once

#include <Arduino.h>
#include <AnimationLib.h>
#include <Preferences.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

enum STATE { p_IDLE, p_WALK, p_PET, p_FEED };

struct Pet
{
  static Preferences preferences;

  static uint32_t loveMeter;
  static uint32_t foodMeter;

  static float speed;
  static float xVel;
  static float xPos;
  static int16_t yPos;
  static bool flipHorizontal;
  static STATE currentState;
  static float actionClock;
  static float drainSpeed;
  static float statClock;


  static void Roam(float deltaTime);

  static void Update(float deltaTime);
  static void Draw(Adafruit_ST7789 tft);
};