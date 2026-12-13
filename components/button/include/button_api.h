#pragma once
#include <cstdint>

#include "switch_button.h"
#include "boot_button_config.h"

/*
 * button — публичный C++-фасад компонента кнопки (BOOT, GPIO0).
 *
 * Внутри — EspGpioPin (GPIO + антидребезг) и SwitchButton (автомат кликов).
 * Потребитель инициализирует кнопку на нужном пине и опрашивает event().
 *
 * Предусловие: event() вызывается только после успешного init(). Нарушение —
 * ошибка программиста: прошивка аварийно останавливается с сообщением в логе.
 */
namespace buttonAPI
{
    /* GPIO кнопки по умолчанию (BOOT на DevKitC-S3 — GPIO0). */
    constexpr int kGpioDefault = kBootButtonGpio;

    /* Поднять кнопку на пине gpio (активный уровень низкий при invert=true). */
    ButtonInitResult init(int gpio = kGpioDefault, bool invert = true);

    /* Опросить кнопку: клики, удержание или «нет события». */
    InputEvent event();
} // namespace buttonAPI
