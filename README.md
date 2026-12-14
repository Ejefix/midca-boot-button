# BUTTON — BOOT button with clicks and long press

**English** | [Русский](README.ru.md)

Part of the [MIDCA](https://midca.by/en/) project — open components of the MIDCA control system.

A standalone ESP-IDF (ESP32-S3) project with a reusable `button` component:
the BOOT button (GPIO0, active low) with debounce, 1..5 click sequences and a
long press.

## Features

- `buttonAPI::init(gpio, invert)` — configure the pin (input pull-up).
- `buttonAPI::event()` — one state-machine step; returns an `InputEvent`.
- Events: `NoEvent`, `NoEventErr`, `OneClick`..`FiveClicks`, `LongPress`.
- Debounce: 3 consecutive confirmations before the level is accepted.
- Per-component `ButtonInitResult` errors.

## Layout

```
BUTTON/
├── CMakeLists.txt                  project (ESP-IDF)
├── components/button/
│   ├── include/
│   │   ├── button.h                C++ facade (namespace buttonAPI)
│   │   ├── button_result.h         ButtonInitResult
│   │   ├── switch_button.h         InputEvent + SwitchButton
│   │   ├── gpio_pin.h              IGpioPin + EspGpioPin
│   │   └── boot_button_config.h    pins and timings
│   ├── src/
│   └── CMakeLists.txt
├── main/                           demo: prints events
└── sdkconfig.defaults
```

## API

```cpp
namespace buttonAPI
{
    constexpr int mGpioDefault = 0;   // BOOT on DevKitC-S3

    ButtonInitResult init(int gpio = mGpioDefault, bool invert = true);
    InputEvent event();
}
```

## Config (`boot_button_config.h`)

```cpp
constexpr int      mBootButtonGpio     = 0;
constexpr uint32_t mBootClickMaxMs     = 500;    // press shorter than this is a click
constexpr uint32_t mBootClickWindowMs  = 400;    // wait for the next click
constexpr uint8_t  mBootClickCount     = 5;      // max clicks in a series
constexpr uint32_t mBootHoldMs         = 15000;  // long press threshold
constexpr uint32_t mBootPollMs         = 10;     // poll period
```

## Build

```powershell
idf.py set-target esp32s3
idf.py build
idf.py -p COMx flash monitor
```

## License

MIT — see [LICENSE](LICENSE).
