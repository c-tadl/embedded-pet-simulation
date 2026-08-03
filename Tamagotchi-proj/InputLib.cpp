#include <InputLib.h>

#include <UILib.h>
#include <Pet.h>

DPAD_BUTTON_DIR InputManager::lastPressedDPadButton = NONE;
bool InputManager::lastAButtonState = false;
bool InputManager::lastBButtonState = false;

bool InputManager::screenOn = true;

void InputManager::handleInput(Adafruit_ST7789 tft)
{
  DPAD_BUTTON_DIR pressedDPadButton = readDPadButton();
  if (pressedDPadButton != lastPressedDPadButton)
  {
    UIManager::updateUI();
    Serial.println(pressedDPadButton);
    lastPressedDPadButton = pressedDPadButton;
  }

  // A Button Input Handle
  if (isButtonDown(ABUTTON_PIN) == true && lastAButtonState == false)
  {
    Serial.println("A Button Pressed");

    // Perform Action (m_PET, m_FEED, m_SLEEP)
    switch (UIManager::currentSelection)
    {
      case m_PET:
        Serial.println("PETTING PET...");
        Pet::currentState = p_PET;
        if (Pet::loveMeter <= 70)
        {
          Pet::loveMeter += 30;
        }
        else
        {
          Pet::loveMeter = 100;
        }

        Pet::actionClock = 5.0f;
        break;
      case m_FEED:
        Serial.println("FEEDING PET...");
        Pet::currentState = p_FEED;
        if (Pet::foodMeter <= 70)
        {
          Pet::foodMeter += 30;
        }
        else
        {
          Pet::foodMeter = 100;
        }
        Pet::actionClock = 5.0f;
        break;
      case m_SLEEP:
        // Sleep and save device
        tft.sendCommand(0x28); // ST77XX_DISPOFF
        tft.sendCommand(0x10); // ST77XX_SLPIN
        screenOn = false;

        Pet::preferences.putUInt("petLoveMeter", 100);
        Pet::preferences.putUInt("petFoodMeter", 100);
        break;

      default:
        Serial.println("! ERROR: NO ACTION SELECTED !");
        break;
    };

    lastAButtonState = true;
  }
  else if (isButtonDown(ABUTTON_PIN) == false && lastAButtonState == true)
  {
    lastAButtonState = false;
  }

  // B Button Input Handle
  if (isButtonDown(BBUTTON_PIN) == true && lastBButtonState == false)
  {
    Serial.println("B Button Pressed");

    // Turn screen back on
    tft.sendCommand(0x11); // ST77XX_SLPOUT
    tft.sendCommand(0x29); // ST77XX_DISPON
    screenOn = true;

    lastBButtonState = true;
  }
  else if (isButtonDown(BBUTTON_PIN) == false && lastBButtonState == true)
  {
    lastBButtonState = false;
  }
}

DPAD_BUTTON_DIR readDPadButton()
{
  int val = analogRead(DPAD_PIN);

  if (val > 4000) return NONE;       
  else if (val > 3500) return RIGHT;  
  else if (val > 2500) return CENTER;  
  else if (val > 1500) return DOWN;  
  else if (val > 500) return UP;   
  else return LEFT;

  // 4095 N0, 3625 R2, 2690 C5, 1810 D4, 900 U3, 20 L1           
}

bool isButtonDown(uint8_t pin)
{
  int pinVal = analogRead(pin);
  if (pinVal != 4095) { return true; }
  
  return false;
}