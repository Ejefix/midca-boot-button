#include "gpio_pin.h"

#include "driver/gpio.h"

EspGpioPin::EspGpioPin(int gpio_, bool invert_) : gpio{gpio_}, invert{invert_}
{
}

bool EspGpioPin::read()
{
    // Как в MCP23017Pin основной прошивки: активный уровень принимается
    // только после трёх подряд идущих подтверждений — это и есть антидребезг.
    const bool level = (gpio_get_level(static_cast<gpio_num_t>(gpio)) != 0);
    const bool logical = invert ? !level : level;

    if (logical)
    {
        ++control;
    }
    else
    {
        control = 0;
    }

    // Как в MCP23017Pin: true только после трёх подряд подтверждений.
    if (control > 2)
    {
        control = 2;
        return true;
    }
    return false;
}

void EspGpioPin::write(bool value)
{
    gpio_set_level(static_cast<gpio_num_t>(gpio), (invert ? !value : value) ? 1 : 0);
}

ButtonInitResult EspGpioPin::mode(PinMode mode_)
{
    gpio_config_t cfg{};
    cfg.pin_bit_mask = (1ULL << gpio);
    cfg.mode = (mode_ == PinMode::Output) ? GPIO_MODE_OUTPUT : GPIO_MODE_INPUT;
    cfg.pull_up_en = (mode_ == PinMode::InputPullup) ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE;
    cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
    cfg.intr_type = GPIO_INTR_DISABLE;

    if (gpio_config(&cfg) != ESP_OK)
    {
        return ButtonInitResult::PinConfigFailed;
    }
    return ButtonInitResult::Ok;
}
