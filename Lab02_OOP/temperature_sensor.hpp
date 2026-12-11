#pragma once

#include "base_sensor.hpp"

#include <memory>
#include <string>

namespace incinerator
{

    // Наследник: температурный датчик.
    class TemperatureSensor : public BaseSensor
    {
    public:
        TemperatureSensor();                                                       // по умолчанию
        TemperatureSensor(std::string name, double value);                          // с параметрами
        TemperatureSensor(std::string name, double value, double warningThreshold); // с параметрами
        TemperatureSensor(const TemperatureSensor& other);                         // копирования
        TemperatureSensor(TemperatureSensor&& other) noexcept;                     // перемещения
        TemperatureSensor& operator=(const TemperatureSensor& other);              // копированием
        TemperatureSensor& operator=(TemperatureSensor&& other) noexcept;          // перемещением
        ~TemperatureSensor() override;                                             // override деструктора

        // производный конструктор вызывает базовый в списке инициализации (: BaseSensor(...))
        // реализация чисто виртуальных методов:
        [[nodiscard]] SensorType GetType() const override;
        [[nodiscard]] std::string GetUnit() const override;
        [[nodiscard]] double ApplyCalibration(double rawValue) const override;
        [[nodiscard]] std::unique_ptr<BaseSensor> Clone() const override;

        // переопределение ВМЕСТЕ с вызовом метода базового класса BaseSensor::Describe()
        [[nodiscard]] std::string Describe() const override;

        [[nodiscard]] double GetWarningThreshold() const;
        void SetWarningThreshold(double warningThreshold);
        [[nodiscard]] bool IsOverheating() const;

    private:
        double m_warningThreshold{ 100.0 }; // °C
    };

} // namespace incinerator
