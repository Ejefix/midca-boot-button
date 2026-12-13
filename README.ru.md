# BUTTON — кнопка BOOT с кликами и удержанием

[English](README.md) | **Русский**

Часть проекта [MIDCA](https://midca.by/) — открытые компоненты системы управления MIDCA.

Отдельный проект ESP-IDF (ESP32-S3) с переиспользуемым компонентом `button`:
кнопка BOOT (GPIO0, активный низкий) с антидребезгом, сериями кликов 1..5 и
удержанием.

## Возможности

- `buttonAPI::init(gpio, invert)` — настроить пин (вход с подтяжкой).
- `buttonAPI::event()` — один проход автомата; возвращает `InputEvent`.
- События: `NoEvent`, `NoEventErr`, `OneClick`..`FiveClicks`, `LongPress`.
- Антидребезг: 3 подряд идущих подтверждения перед приёмом уровня.
- Свои ошибки `ButtonInitResult`.

## Состав

```
BUTTON/
├── CMakeLists.txt                  проект (ESP-IDF)
├── components/button/
│   ├── include/
│   │   ├── button.h                C++-фасад (namespace buttonAPI)
│   │   ├── button_result.h         ButtonInitResult
│   │   ├── switch_button.h         InputEvent + SwitchButton
│   │   ├── gpio_pin.h              IGpioPin + EspGpioPin
│   │   └── boot_button_config.h    пины и тайминги
│   ├── src/
│   └── CMakeLists.txt
├── main/                           демо: печатает события
└── sdkconfig.defaults
```

## API

```cpp
namespace buttonAPI
{
    constexpr int kGpioDefault = 0;   // BOOT на DevKitC-S3

    ButtonInitResult init(int gpio = kGpioDefault, bool invert = true);
    InputEvent event();
}
```

## Конфиг (`boot_button_config.h`)

```cpp
constexpr int      kBootButtonGpio     = 0;
constexpr uint32_t kBootClickMaxMs     = 500;    // нажатие короче — клик
constexpr uint32_t kBootClickWindowMs  = 400;    // ожидание следующего клика
constexpr uint8_t  kBootClickCount     = 5;      // максимум кликов в серии
constexpr uint32_t kBootHoldMs         = 15000;  // порог удержания
constexpr uint32_t kBootPollMs         = 10;     // период опроса
```

## Сборка

```powershell
idf.py set-target esp32s3
idf.py build
idf.py -p COMx flash monitor
```

## Лицензия

MIT — см. [LICENSE](LICENSE).
