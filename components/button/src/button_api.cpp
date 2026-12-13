#include "button_api.h"

#include <cstdio>
#include <cstdlib>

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

    /*
     * Программная ошибка: API вызван до init(). Такого билда быть не должно,
     * поэтому не возвращаем «ошибку», а останавливаем прошивку.
     */
    [[noreturn]] void fatalNotInitialized(const char *function)
    {
        std::printf("[BUTTON] FATAL: %s() called before buttonAPI::init()\n", function);
        std::fflush(stdout);
        std::abort();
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
    if (gButton == nullptr)
    {
        fatalNotInitialized("buttonAPI::event");
    }

    return gButton->event();
}
} // namespace buttonAPI
