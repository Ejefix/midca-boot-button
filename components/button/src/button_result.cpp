#include "button_result.h"

const char *buttonInitResultText(ButtonInitResult result)
{
    switch (result)
    {
    case ButtonInitResult::Ok:
        return "Ok";
    case ButtonInitResult::PinConfigFailed:
        return "PinConfigFailed";
    default:
        return "Unknown";
    }
}
