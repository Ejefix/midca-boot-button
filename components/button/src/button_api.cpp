#include "button_api.h"

#include "gpio_pin.h"
#include "switch_button.h"

/*
 * Мост между C++-фасадом (namespace buttonAPI) и классами EspGpioPin/SwitchButton.
 */

namespace
{
    SwitchButton *gButton = nullptr;
} // namespace

namespace buttonAPI
{
    ButtonInitResult init(int gpio, bool invert)
    {
        if (gButton != nullptr)
        {
            return ButtonInitResult::Ok; // already initialized
        }

        static EspGpioPin pin{gpio, invert};

        const ButtonInitResult mode = pin.mode(PinMode::InputPullup);
        if (mode != ButtonInitResult::Ok)
        {
            return mode;
        }

        static SwitchButton btn{&pin};
        gButton = &btn;

        return ButtonInitResult::Ok;
    }

    InputEvent event()
    {
        return (gButton != nullptr) ? gButton->event() : InputEvent::NoEventErr;
    }
} // namespace buttonAPI
