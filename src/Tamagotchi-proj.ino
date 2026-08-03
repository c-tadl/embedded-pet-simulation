#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

#include <Pet.h>
#include <InputLib.h>
#include <UILib.h>

#define TFT_SCK D8
#define TFT_MOSI D10
#define TFT_CS D3
#define TFT_RST D4
#define TFT_DC D5

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// FPS Target
uint32_t lastFrameTime = 0;
const int16_t targetInterval = 16;

// Frame-rate Independence
float lastTime = 0.0f;
float currentTime = 0.0f;

void setup() 
{
  Serial.begin(151200);

  tft.init(SCREEN_HEIGHT, SCREEN_WIDTH);
  tft.setRotation(1);
  Serial.println("Initialized");

  Pet::preferences.begin("stats", false);
  // Save initial stats to flash
  // Pet::preferences.putUInt("petLoveMeter", 100);
  // Pet::preferences.putUInt("petFoodMeter", 100);

  // Retrieve data of stats on reboot from flash memory

  Pet::loveMeter = Pet::preferences.getUInt("petLoveMeter");
  Pet::foodMeter = Pet::preferences.getUInt("petFoodMeter");

  tft.fillScreen(0x5004);
  tft.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT / 2, ST77XX_BLACK);
}

void loop() 
{
  currentTime = millis();
  float deltaTime = (currentTime - lastTime) / 1000.0f;
  if (deltaTime > 0.1f) { deltaTime = 0.1f; }

  Pet::Update(deltaTime);
  InputManager::handleInput(tft);
  UIManager::drawStatsUI(tft);
  UIManager::drawMenuUI(tft);

  // lastFrameTime = millis();
  // Pet::Draw(tft);
  if (millis() - lastFrameTime >= targetInterval)
  {
    lastFrameTime = millis();
    Pet::Draw(tft);
  }

  lastTime = currentTime;
}