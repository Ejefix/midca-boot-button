#include "button_api.h"

#include "gpio_pin.h"
#include "switch_button.h"

/*
 * Мост между C++-фасадом (namespace buttonAPI) и классами EspGpioPin/SwitchButton.
 *
 * Объекты создаются в init() и удаляются при повторном init()/остановке —
 * ровно как ledAPI и espnowAPI. Наружу классы не видны.
 */

namespace
{
    EspGpioPin *gPin = nullptr;
    SwitchButton *gButton = nullptr;

    /* Освободить объекты в правильном порядке: кнопка ссылается на пин. */
    void release()
    {
        delete gButton;
        gButton = nullptr;

        delete gPin;
        gPin = nullptr;
    }
} // namespace

namespace buttonAPI
{
ButtonInitResult init(int gpio, bool invert)
{
    release(); // повторный init() пересоздаёт объекты

    gPin = new EspGpioPin{gpio, invert};

    const ButtonInitResult mode = gPin->mode(PinMode::InputPullup);
    if (mode != ButtonInitResult::Ok)
    {
        release();
        return mode;
    }

    gButton = new SwitchButton{gPin};
    return ButtonInitResult::Ok;
}

InputEvent event()
{
    return (gButton != nullptr) ? gButton->event() : InputEvent::NoEventErr;
}
} // namespace buttonAPI
