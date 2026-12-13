#pragma once
#include <cstdint>

#include "button_result.h"

/*
 * PinMode — РежимПина.
 *
 * Назначение: режимы, в которые можно перевести цифровой пин.
 */
enum class PinMode : uint8_t
{
    Input,       // вход без подтяжки
    InputPullup, // вход с подтяжкой к питанию
    Output       // выход
};

/*
 * IGpioPin — Интерфейс-GPIO-Пина.
 *
 * Назначение: общий абстрактный интерфейс цифрового пина, через который
 * код верхнего уровня работает с пином, не зная, чем тот управляется
 * физически (встроенный GPIO микроконтроллера, расширитель портов и т.п.).
 *
 * Обязанности:
 *  - задавать режим работы пина;
 *  - сообщать состояние пина при чтении;
 *  - принимать значение для записи в пин;
 *  - обеспечивать единую точку полиморфной замены реализации пина.
 */
class IGpioPin
{
public:
    IGpioPin() = default;
    virtual ~IGpioPin() = default;

    // read — прочитать логическое состояние пина (true — активное).
    virtual bool read() = 0;

    // write — выставить логический уровень на пине.
    virtual void write(bool value) = 0;

    // mode — настроить режим пина.
    virtual ButtonInitResult mode(PinMode mode) = 0;
};

/*
 * EspGpioPin — Пин-На-Встроенном-GPIO.
 *
 * Назначение: конкретная реализация IGpioPin для вывода самого ESP32-S3.
 *
 * Обязанности:
 *  - хранить номер GPIO и признак инверсии;
 *  - настраивать пин через драйвер GPIO ESP-IDF;
 *  - фильтровать дребезг так же, как MCP23017-пин в основной прошивке:
 *    три подряд идущих чтения должны подтвердить активный уровень;
 *  - отдавать уровень с учётом инверсии (кнопка BOOT активна низким уровнем).
 */
class EspGpioPin : public IGpioPin
{
public:
    /*
     * EspGpioPin — конструктор.
     * invert == true — активный уровень низкий (кнопка BOOT к GND):
     * тогда read() вернёт true, когда на пине низкий уровень.
     */
    explicit EspGpioPin(int gpio, bool invert = false);

    bool read() override;
    void write(bool value) override;
    ButtonInitResult mode(PinMode mode) override;

private:
    int gpio;    // номер вывода
    bool invert; // инвертировать логический уровень
    int control{}; // счётчик подтверждений активного уровня (антидребезг)
};
