#pragma once
#include <cstdint>

#include "gpio_pin.h"

/*
 * InputEvent — СобытиеВхода.
 *
 * Назначение: события, которые кнопка выдаёт по последовательности нажатий.
 */
enum class InputEvent : uint8_t
{
    NoEvent = 0, // ничего не произошло
    NoEventErr,  // пин не задан (nullptr)
    OneClick,    // один клик
    TwoClicks,   // два клика
    ThreeClicks, // три клика
    FourClicks,  // четыре клика
    FiveClicks,  // пять кликов
    LongPress    // удержание свыше mBootHoldMs
};

/*
 * SwitchButton — КнопкаПереключателя.
 *
 * Назначение: входное устройство «кнопка» — тактовая кнопка на GPIO-пине.
 *
 * Обязанности:
 *  - опрашивать пин и вести автомат состояний кнопки;
 *  - распознавать одиночный клик, 2, 3, 4 и 5 кликов (ожидание следующего
 *    клика — mBootClickWindowMs);
 *  - распознавать удержание свыше mBootHoldMs;
 *  - отдавать события через event(); ничего не печатать, задач не создавать
 *    и светодиодом не управлять.
 */
class SwitchButton
{
public:
    SwitchButton() = delete;
    explicit SwitchButton(IGpioPin *gpio);

    /*
     * event — Событие.
     * Что делает: читает пин и прогоняет автомат состояний.
     * Вызывается снаружи с нужным темпом опроса.
     * Результат: NoEvent в промежуточных состояниях; OneClick…FiveClicks
     * когда серия кликов завершена; LongPress при удержании свыше mBootHoldMs;
     * NoEventErr если пин не задан.
     */
    InputEvent event();

private:
    enum class State : uint8_t
    {
        Idle,          // кнопка отпущена, серии нет
        Pressed,       // кнопка нажата, идёт отсчёт удержания
        WaitNextClick  // клик отпущен, ждём следующий в окне mBootClickWindowMs
    };

    IGpioPin *gpio;           // пин входа; nullptr — событий не будет
    State state{State::Idle};
    uint32_t pressMs{0};      // мс от старта esp_timer, момент нажатия
    uint32_t clickMs{0};      // мс от старта esp_timer, момент последнего клика
    uint8_t clickCount{0};    // кликов в текущей серии
    bool longPressSent{false}; // событие LongPress по текущему нажатию уже отдано

};
