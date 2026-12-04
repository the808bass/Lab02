#pragma once

#include <iostream>
#include <string>

namespace incinerator
{

    // ИНТЕРФЕЙС (имя по маске I*): отдельный контракт, не свойство всех датчиков.
    // В C++ интерфейс — абстрактный класс только из чисто виртуальных методов
    // + виртуальный деструктор; ПОЛЕЙ НЕТ.
    // Умение сигнализировать об аварии есть не у каждого датчика, поэтому в BaseSensor ему не место.
    class IAlarmCapable
    {
    public:
        virtual ~IAlarmCapable() noexcept = default;   // виртуальный деструктор, noexcept

        [[nodiscard]] virtual bool IsAlarmActive() const = 0;          // условие тревоги
        [[nodiscard]] virtual std::string GetAlarmMessage() const = 0; // текст тревоги
    };

    // Код, который работает ЧЕРЕЗ ИНТЕРФЕЙС и не знает конкретных классов.
    // Функция ничего не знает о датчиках температуры/давления — только о контракте IAlarmCapable.
    // Появится новый класс с тревогой — функция заработает с ним без изменений.
    inline void ReportAlarm(const IAlarmCapable& source)
    {
        if (source.IsAlarmActive())
        {
            std::cout << "  ТРЕВОГА: " << source.GetAlarmMessage() << "\n";
        }
        else
        {
            std::cout << "  норма: тревоги нет\n";
        }
    }

} // namespace incinerator
