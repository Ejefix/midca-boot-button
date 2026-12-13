#include "switch_button.h"

#include "boot_button_config.h"
#include "esp_timer.h"

SwitchButton::SwitchButton(IGpioPin *gpio_) : gpio{gpio_}
{
}

InputEvent SwitchButton::event()
{
    if (!gpio)
    {
        return InputEvent::NoEventErr;
    }

    const bool pressed = gpio->read();
    const uint32_t now = static_cast<uint32_t>(esp_timer_get_time() / 1000ULL);

    switch (state)
    {
    case State::Idle:
        if (pressed)
        {
            pressMs = now;
            longPressSent = false;
            state = State::Pressed;
        }
        return InputEvent::NoEvent;

    case State::Pressed:
        if (pressed)
        {
            const uint32_t elapsed = now - pressMs;

            // Удержание свыше порога — одно событие на нажатие.
            if (!longPressSent && elapsed >= kBootHoldMs)
            {
                longPressSent = true;
                return InputEvent::LongPress;
            }
            return InputEvent::NoEvent;
        }

        // Отпускание.
        if (longPressSent || (now - pressMs) > kBootClickMaxMs)
        {
            // Это было удержание, а не клик: серию обнуляем.
            clickCount = 0;
            state = State::Idle;
            return InputEvent::NoEvent;
        }

        // Короткий клик: начинаем или продолжаем серию.
        if (clickCount == 0 || (now - clickMs) > kBootClickWindowMs)
        {
            clickCount = 1;
        }
        else
        {
            ++clickCount;
        }
        clickMs = now;

        // Набрали максимум — отдаём сразу, серия завершена.
        if (clickCount >= kBootClickCount)
        {
            clickCount = 0;
            state = State::Idle;
            return InputEvent::FiveClicks;
        }

        state = State::WaitNextClick;
        return InputEvent::NoEvent;

    case State::WaitNextClick:
        if (pressed)
        {
            // Следующий клик пришёл в окне ожидания.
            pressMs = now;
            longPressSent = false;
            state = State::Pressed;
            return InputEvent::NoEvent;
        }

        // Окно ожидания истекло — отдаём набранное число кликов.
        if ((now - clickMs) > kBootClickWindowMs)
        {
            const uint8_t clicks = clickCount;
            clickCount = 0;
            state = State::Idle;

            switch (clicks)
            {
            case 1:
                return InputEvent::OneClick;
            case 2:
                return InputEvent::TwoClicks;
            case 3:
                return InputEvent::ThreeClicks;
            case 4:
                return InputEvent::FourClicks;
            default:
                return InputEvent::NoEvent;
            }
        }
        return InputEvent::NoEvent;
    }

    return InputEvent::NoEvent;
}


