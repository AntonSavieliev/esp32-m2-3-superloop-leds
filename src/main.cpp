#include <Arduino.h>

namespace Config
{
  // Піни світлодіодів
  constexpr uint8_t LED1_PIN = 18;
  constexpr uint8_t LED2_PIN = 17;
  constexpr uint8_t LED3_PIN = 16;
  constexpr uint8_t LED4_PIN = 15;

  // Періоди блимання (мс)
  constexpr uint32_t LED1_PERIOD_MS = 200;
  constexpr uint32_t LED2_PERIOD_MS = 400;
  constexpr uint32_t LED3_PERIOD_MS = 600;
  constexpr uint32_t LED4_PERIOD_MS = 800;

} // namespace Config

enum class LedState
{
  Off,
  On
};

// Клас відповідає ТІЛЬКИ за стан та керування піном (без таймерів)
class Led
{
public:
  explicit Led(uint8_t pin, bool activeLow = false)
      : pin_(pin), activeLow_(activeLow) {}

  void init()
  {
    pinMode(pin_, OUTPUT);
    set(LedState::Off);
  }

  void set(LedState state)
  {
    state_ = state;

    digitalWrite(
        pin_,
        ((state == LedState::On) != activeLow_) ? HIGH : LOW);
  }

  void toggle()
  {
    set(state_ == LedState::Off ? LedState::On : LedState::Off);
  }

  LedState state() const
  {
    return state_;
  }

private:
  uint8_t pin_;
  bool activeLow_;
  LedState state_{LedState::Off};
};

// Окрема функція для неблокуючого оновлення одного світлодіода
void updateLed(Led &led, uint32_t &lastToggleTime,
               uint32_t periodMs, uint32_t currentTime)
{
  if ((currentTime - lastToggleTime) >= periodMs)
  {
    lastToggleTime = currentTime;
    led.toggle();
  }
}

// Об'єкти світлодіодів
Led led1(Config::LED1_PIN);
Led led2(Config::LED2_PIN);
Led led3(Config::LED3_PIN);
Led led4(Config::LED4_PIN, true);

void setup()
{
  led1.init();
  led2.init();
  led3.init();
  led4.init();
}

void loop()
{
  static uint32_t lastTime1 = 0;
  static uint32_t lastTime2 = 0;
  static uint32_t lastTime3 = 0;
  static uint32_t lastTime4 = 0;

  uint32_t currentTime = millis();

  updateLed(led1, lastTime1, Config::LED1_PERIOD_MS, currentTime);
  updateLed(led2, lastTime2, Config::LED2_PERIOD_MS, currentTime);
  updateLed(led3, lastTime3, Config::LED3_PERIOD_MS, currentTime);
  updateLed(led4, lastTime4, Config::LED4_PERIOD_MS, currentTime);
}