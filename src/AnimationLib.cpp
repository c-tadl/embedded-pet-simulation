#include <AnimationLib.h>

void drawScaledRGBBitmap(Adafruit_ST7789& tft, const uint16_t* bmp, int16_t width, int16_t height, int16_t x, int16_t y, int16_t scaleFactor, bool flipHorizontal)
{
  for (int16_t r = 0; r < height; r++)
  {
    for (int16_t c = 0; c < width; c++)
    {
      int16_t xDraw = flipHorizontal ? (x + (width - 1 - c) * scaleFactor) : (x + c * scaleFactor);
      uint16_t color = bmp[(r * width) + c];
      tft.fillRect(xDraw, y + r * scaleFactor, scaleFactor, scaleFactor, color);
    }
  }
}

void incrementToNextAnimationFrame(int16_t& currentFrame)
{
  if (currentFrame == 3) 
  { 
    currentFrame = 0;
    return;
  }
  currentFrame++;
}

void updateAnimation(const uint16_t* animation[], int16_t& animationTime, int16_t& currentFrame)
{
  if (animationTime == 10)
  {
    incrementToNextAnimationFrame(currentFrame);
    animationTime = 0;
  }
  animationTime++;
}


const uint16_t* getCurrentAnimationFrame(int16_t currentFrame, const uint16_t* animation[])
{
  return animation[currentFrame];
}