#include "button.h"

#include <cstdio>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/*
 * Демо компонента button: опрашивает кнопку BOOT и печатает события.
 */
extern "C" void app_main(void)
{
    if (button::init() != ButtonInitResult::Ok)
    {
        std::printf("[BTN] кнопка не инициализировалась\n");
        return;
    }

    std::printf("[BTN] кнопка BOOT готова (gpio = %d)\n", button::kGpioDefault);

    for (;;)
    {
        switch (button::event())
        {
        case InputEvent::OneClick:
            std::printf("[BTN] 1 клик\n");
            break;
        case InputEvent::TwoClicks:
            std::printf("[BTN] 2 клика\n");
            break;
        case InputEvent::ThreeClicks:
            std::printf("[BTN] 3 клика\n");
            break;
        case InputEvent::FourClicks:
            std::printf("[BTN] 4 клика\n");
            break;
        case InputEvent::FiveClicks:
            std::printf("[BTN] 5 кликов\n");
            break;
        case InputEvent::LongPress:
            std::printf("[BTN] долгое удержание\n");
            break;
        case InputEvent::NoEventErr:
            std::printf("[BTN] ошибка пина\n");
            break;
        case InputEvent::NoEvent:
            break;
        }

        vTaskDelay(pdMS_TO_TICKS(kBootPollMs));
    }
}
