#include <Pet.h>

#include <PetAnimations.h>
#include <BubbleAnimations.h>

// Stats
Preferences Pet::preferences;

uint32_t Pet::loveMeter = 100;
uint32_t Pet::foodMeter = 100;

float Pet::speed = 10;
float Pet::xVel = 1;
float Pet::xPos = (SCREEN_WIDTH / 2) - ((frameWidth * scaleFactor) / 2);
int16_t Pet::yPos = SCREEN_HEIGHT - frameHeight * scaleFactor;
bool Pet::flipHorizontal = false;
STATE Pet::currentState = p_IDLE;
float Pet::actionClock = 3.0f;
float Pet::drainSpeed = 1800.0f;
float Pet::statClock = drainSpeed;

// 1 second = 2 real seconds

void Pet::Roam(float deltaTime)
{
  if (xPos - speed < 0) 
  { 
    xVel = 1; 
    flipHorizontal = true;
  }
  else if (xPos + speed + frameWidth * scaleFactor > SCREEN_WIDTH) 
  { 
    xVel = -1; 
    flipHorizontal = false;
  }

  xPos += xVel * speed * deltaTime;
}

void Pet::Update(float deltaTime)
{
  // Switch idle and walk while not performing separate action
  if (currentState != p_PET && currentState != p_FEED)
  {
    if (actionClock <= 0.0f && currentState == p_IDLE)
    {
      currentState = p_WALK;
      actionClock = 10.0f;
    }
    else if (actionClock <= 0.0f && currentState == p_WALK)
    {
      currentState = p_IDLE;
      actionClock = 3.0f;
    }
  }

  switch (currentState)
  {
    case p_IDLE:
      xVel = 0;
      break;
    case p_WALK:
      if (flipHorizontal == true)
      {
        xVel = 1;
      }
      else
      {
        xVel = -1;
      }
      Roam(deltaTime);
      break;
    case p_PET:
      if (actionClock <= 0.0f)
      {
        currentState = p_IDLE;
        actionClock = 2.0f;
      }
      break;
    case p_FEED:
      if (actionClock <= 0.0f)
      {
        currentState = p_IDLE;
        actionClock = 2.0f;
      }
      break;
    default:
      Serial.println("! NO ACTION HAPPENING ! ");
      break;
  };

  // deplete love and food
  if (statClock <= 0.0f)
  {
    if (loveMeter >= 5)
    {
      loveMeter -= 5;
      Serial.println("Depleting Love");
    }

    if (foodMeter >= 10)
    {
      foodMeter -= 10;
    }

    statClock = drainSpeed;
  }



  statClock -= deltaTime;
  actionClock -= deltaTime;
  //Serial.println(statClock);
  //Serial.println(actionClock);
}

// Toggle Animations
void Pet::Draw(Adafruit_ST7789 tft)
{
  switch (currentState)
  {
    case p_IDLE:
      drawScaledRGBBitmap(tft, getCurrentAnimationFrame(idle_currentFrame, idleAnimation), frameWidth, frameHeight, xPos, yPos, scaleFactor, flipHorizontal);
      updateAnimation(idleAnimation, animationTime, idle_currentFrame);

      // Clear old Bubbles
      tft.fillRect(xPos - 36, yPos, 16 * 2, 16 * 2, 0x5004);
      tft.fillRect(xPos + 100, yPos, 16 * 2, 16 * 2, 0x5004);
      break;
    case p_WALK:
      drawScaledRGBBitmap(tft, getCurrentAnimationFrame(walk_currentFrame, walkAnimation), frameWidth, frameHeight, xPos, yPos, scaleFactor, flipHorizontal);
      updateAnimation(walkAnimation, animationTime, walk_currentFrame);
      break;
    case p_PET:
      drawScaledRGBBitmap(tft, getCurrentAnimationFrame(pet_currentFrame, petAnimation), frameWidth, frameHeight, xPos, yPos, scaleFactor, flipHorizontal);
      updateAnimation(petAnimation, animationTime, pet_currentFrame);

      if (flipHorizontal == false)
      {
        drawScaledRGBBitmap(tft, getCurrentAnimationFrame(loveBubble_currentFrame, loveBubbleAnimation), frameWidth, frameHeight, xPos - 36, yPos, 2, !flipHorizontal);
        updateAnimation(loveBubbleAnimation, bubbleAnimationTime, loveBubble_currentFrame);
      }
      else
      {
        drawScaledRGBBitmap(tft, getCurrentAnimationFrame(loveBubble_currentFrame, loveBubbleAnimation), frameWidth, frameHeight, xPos + 100, yPos, 2, !flipHorizontal);
        updateAnimation(loveBubbleAnimation, bubbleAnimationTime, loveBubble_currentFrame);
      }
      break;
    case p_FEED:
      drawScaledRGBBitmap(tft, getCurrentAnimationFrame(feed_currentFrame, feedAnimation), frameWidth, frameHeight, xPos, yPos, scaleFactor, flipHorizontal);
      updateAnimation(feedAnimation, animationTime, feed_currentFrame);

      if (flipHorizontal == false)
      {
        drawScaledRGBBitmap(tft, getCurrentAnimationFrame(foodBubble_currentFrame, foodBubbleAnimation), frameWidth, frameHeight, xPos - 36, yPos, 2, !flipHorizontal);
        updateAnimation(foodBubbleAnimation, bubbleAnimationTime, foodBubble_currentFrame);
      }
      else
      {
        drawScaledRGBBitmap(tft, getCurrentAnimationFrame(foodBubble_currentFrame, foodBubbleAnimation), frameWidth, frameHeight, xPos + 100, yPos, 2, !flipHorizontal);
        updateAnimation(foodBubbleAnimation, bubbleAnimationTime, foodBubble_currentFrame);
      }
      break;
    default:
      Serial.println("! NO ANIMATION SELECTED ! ");
      break;
  };
}