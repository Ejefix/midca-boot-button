#pragma once
#include <cstdint>

/*
 * ButtonInitResult — результат инициализации кнопки.
 *
 * Только то, что касается кнопки/пина, без чужих подсистем. Ok == 0.
 */
enum class ButtonInitResult : uint8_t
{
    Ok = 0,
    PinConfigFailed // не удалось настроить пин
};

/* Error text for logs. */
const char *buttonInitResultText(ButtonInitResult result);
