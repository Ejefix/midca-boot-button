#include "button_api.h"

#include <cstdio>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/*
 * Демо компонента button: опрашивает кнопку BOOT и печатает события.
 */
extern "C" void app_main(void)
{
    if (buttonAPI::init() != ButtonInitResult::Ok)
    {
        std::printf("[BUTTON] кнопка не инициализировалась\n");
        return;
    }

    std::printf("[BUTTON] ready on core %d (gpio = %d)\n",
                static_cast<int>(xPortGetCoreID()), buttonAPI::kGpioDefault);

    for (;;)
    {
        switch (buttonAPI::event())
        {
        case InputEvent::OneClick:
            std::printf("[BUTTON] 1 клик\n");
            break;
        case InputEvent::TwoClicks:
            std::printf("[BUTTON] 2 клика\n");
            break;
        case InputEvent::ThreeClicks:
            std::printf("[BUTTON] 3 клика\n");
            break;
        case InputEvent::FourClicks:
            std::printf("[BUTTON] 4 клика\n");
            break;
        case InputEvent::FiveClicks:
            std::printf("[BUTTON] 5 кликов\n");
            break;
        case InputEvent::LongPress:
            std::printf("[BUTTON] долгое удержание\n");
            break;
        case InputEvent::NoEventErr:
            std::printf("[BUTTON] ошибка пина\n");
            break;
        case InputEvent::NoEvent:
            break;
        }

        vTaskDelay(pdMS_TO_TICKS(kBootPollMs));
    }
}
