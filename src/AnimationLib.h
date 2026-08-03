#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

const int16_t frameWidth = 16;
const int16_t frameHeight = 16;
const int16_t scaleFactor = 6;

void drawScaledRGBBitmap(Adafruit_ST7789& tft, const uint16_t* bmp, int16_t width, int16_t height, int16_t x, int16_t y, int16_t scaleFactor, bool flipHorizontal);
void incrementToNextAnimationFrame(int16_t& currentFrame);
void updateAnimation(const uint16_t* animation[], int16_t& animationTime, int16_t& currentFrame);
const uint16_t* getCurrentAnimationFrame(int16_t currentFrame, const uint16_t* animation[]);