#pragma once

#include "base_sensor.hpp"
#include "i_alarm_capable.hpp"

#include <memory>
#include <string>

namespace incinerator
{

    // Наследник: температурный датчик.
    // МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ: абстрактный класс BaseSensor (ЛР 4) + интерфейс IAlarmCapable (ЛР 5).
    // Один базовый класс с состоянием + сколько угодно интерфейсов без полей (правило против «ромба»).
    class TemperatureSensor : public BaseSensor, public IAlarmCapable
    {
    public:
        TemperatureSensor();                                                       // по умолчанию
        TemperatureSensor(std::string name, double value);                          // с параметрами
        TemperatureSensor(std::string name, double value, double warningThreshold); // с параметрами
        TemperatureSensor(const TemperatureSensor& other);                         // копирования
        TemperatureSensor(TemperatureSensor&& other) noexcept;                     // перемещения
        TemperatureSensor& operator=(const TemperatureSensor& other);              // копированием
        TemperatureSensor& operator=(TemperatureSensor&& other) noexcept;          // перемещением
        ~TemperatureSensor() noexcept override;                                    // override деструктора, noexcept

        // производный конструктор вызывает базовый в списке инициализации (: BaseSensor(...))
        // реализация чисто виртуальных методов:
        [[nodiscard]] SensorType GetType() const override;
        [[nodiscard]] std::string GetUnit() const override;
        [[nodiscard]] double ApplyCalibration(double rawValue) const override;
        [[nodiscard]] std::unique_ptr<BaseSensor> Clone() const override;

        // переопределение ВМЕСТЕ с вызовом метода базового класса BaseSensor::Describe()
        [[nodiscard]] std::string Describe() const override;

        // СКРЫВАЕТ (hiding) невиртуальный BaseSensor::GetKind, НЕ переопределяет;
        // через BaseSensor& вызовется BaseSensor::GetKind (раннее связывание).
        [[nodiscard]] std::string GetKind() const;

        // ---- реализация интерфейса IAlarmCapable ----
        [[nodiscard]] bool IsAlarmActive() const override;          // температура выше порога предупреждения
        [[nodiscard]] std::string GetAlarmMessage() const override;

        [[nodiscard]] double GetWarningThreshold() const;
        void SetWarningThreshold(double warningThreshold);
        [[nodiscard]] bool IsOverheating() const;

    private:
        double m_warningThreshold{ 100.0 }; // °C
    };

} // namespace incinerator
