#pragma once

#include "base_sensor.hpp"

#include <memory>
#include <string>

namespace incinerator
{

    // Наследник: датчик давления пара.
    // final: от класса нельзя наследоваться; метод GetUnit тоже final.
    class SteamPressureSensor final : public BaseSensor
    {
    public:
        SteamPressureSensor();                                        // по умолчанию
        SteamPressureSensor(std::string name, double value);           // с параметрами
        SteamPressureSensor(std::string name, double value, double maxPressure); // с параметрами
        // Правило нуля: своих ресурсов нет.

        [[nodiscard]] SensorType GetType() const override;
        [[nodiscard]] std::string GetUnit() const override final;      // final-метод: переопределять дальше нельзя
        [[nodiscard]] double ApplyCalibration(double rawValue) const override;
        [[nodiscard]] std::unique_ptr<BaseSensor> Clone() const override;

        // переопределение БЕЗ вызова метода базового класса
        [[nodiscard]] std::string Describe() const override;

        [[nodiscard]] double GetMaxPressure() const;
        [[nodiscard]] bool IsOverpressure() const;

    private:
        double m_maxPressure{ 10.0 }; // bar
    };

} // namespace incinerator
