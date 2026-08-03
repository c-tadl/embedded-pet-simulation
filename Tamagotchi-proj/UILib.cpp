#include <UILib.h>

#include <Arduino.h>
#include <InputLib.h>
#include <Pet.h>
#include <IconArrays.h>

MENU_OPTION UIManager::currentSelection = m_PET;

void UIManager::printCurrentSelection()
{
  switch (UIManager::currentSelection)
  {
    case m_PET:
      Serial.println("PET");
      break;
    case m_FEED:
      Serial.println("FEED");
      break;
    case m_SLEEP:
      Serial.println("SLEEP");
      break;
    default:
      break;
  };
}

void UIManager::updateUI()
{
  DPAD_BUTTON_DIR dpadVal = InputManager::lastPressedDPadButton;

  if (dpadVal == DOWN && UIManager::currentSelection < 2)
  {
    UIManager::currentSelection = static_cast<MENU_OPTION>(static_cast<int>(UIManager::currentSelection) + 1);
    Serial.println("Selection down!");
    printCurrentSelection();
  }

  if (dpadVal == UP && UIManager::currentSelection > 0)
  {
    UIManager::currentSelection = static_cast<MENU_OPTION>(static_cast<int>(UIManager::currentSelection) - 1);
    Serial.println("Selection up!");
    printCurrentSelection();
  }
}

void UIManager::drawStatsUI(Adafruit_ST7789 tft)
{
  const int16_t x_offset = 50;
  const int16_t y_offset = 10;
  const int16_t y_moveFactor = 40;

  const int16_t height = 25;

  // Love Bar
  drawScaledRGBBitmap(tft, heartIcon, 9, 9, x_offset - 40, y_offset, 3, false);
  tft.drawRect(x_offset - 1, y_offset - 1, 102, height + 2, ST77XX_WHITE);
  tft.fillRect(x_offset + Pet::loveMeter, y_offset, 100 - Pet::loveMeter, height, ST77XX_BLACK);
  tft.fillRect(x_offset, y_offset, Pet::loveMeter, height, ST77XX_WHITE);

  // Food Bar
  drawScaledRGBBitmap(tft, foodIcon, 9, 9, x_offset - 40, y_offset + y_moveFactor, 3, false);
  tft.drawRect(x_offset - 1, y_offset + (1 * y_moveFactor) - 1, 102, height + 2, ST77XX_WHITE);
  tft.fillRect(x_offset + Pet::foodMeter, y_offset + (1 * y_moveFactor), 100 - Pet::foodMeter, height, ST77XX_BLACK);
  tft.fillRect(x_offset, y_offset + (1 * y_moveFactor), Pet::foodMeter, height, ST77XX_WHITE);

  tft.setCursor(10, 240 / 2 - 20);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setTextWrap(false);
  tft.printf("%s", "Adopted on May 24th, 2026");
}

void UIManager::drawMenuUI(Adafruit_ST7789 tft)
{
  const int16_t x_offset = 245;
  const int16_t y_offset = 20;
  const int16_t y_moveFactor = 30;

  tft.setCursor(x_offset, y_offset);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setTextWrap(false);

  tft.println("PET");
  tft.setCursor(x_offset, y_offset + (1 * y_moveFactor));
  tft.println("FEED");
  tft.setCursor(x_offset, y_offset + (2 * y_moveFactor));
  tft.println("SLEEP");
  
  const int16_t circleRadius = 3;

  for (int i = 0; i <= 2; i++)
  {
    if (i != currentSelection)
    {
      tft.fillRect(x_offset - 22, y_offset + (i * y_moveFactor), 13, 13, ST77XX_BLACK);
    }
    else
    {
      // Draw Selection Dot (Change to heart?)
      tft.fillCircle(x_offset - 16, y_offset + 6 + (currentSelection * y_moveFactor), 6, ST77XX_WHITE);
    }
  }

  // Main Box
  tft.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT / 2, ST77XX_WHITE);
  tft.drawLine(210, 0, 210, SCREEN_HEIGHT / 2 - 1, ST77XX_WHITE);
}