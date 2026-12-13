#include "button.h"

#include "gpio_pin.h"
#include "switch_button.h"

/*
 * Мост между C++-фасадом (namespace button) и классами EspGpioPin/SwitchButton.
 */

namespace
{
    SwitchButton *gButton = nullptr;
} // namespace

namespace button
{
    bool init(int gpio, bool invert)
    {
        if (gButton != nullptr)
        {
            return true; // уже инициализирована
        }

        static EspGpioPin pin{gpio, invert};

        if (pin.mode(PinMode::InputPullup) != ButtonInitResult::Ok)
        {
            return false;
        }

        static SwitchButton btn{&pin};
        gButton = &btn;

        return true;
    }

    InputEvent event()
    {
        return (gButton != nullptr) ? gButton->event() : InputEvent::NoEventErr;
    }
} // namespace button
