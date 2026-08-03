#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <AnimationLib.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

enum MENU_OPTION { m_PET, m_FEED, m_SLEEP };

struct UIManager
{
  static MENU_OPTION currentSelection;

  static void printCurrentSelection();
  static void updateUI();
  static void drawStatsUI(Adafruit_ST7789 tft);
  static void drawMenuUI(Adafruit_ST7789 tft); 
};