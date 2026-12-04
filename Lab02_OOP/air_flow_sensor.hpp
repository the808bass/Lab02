#pragma once

#include "base_sensor.hpp"

#include <memory>
#include <string>

namespace incinerator
{

    // Наследник: датчик потока воздуха.
    class AirFlowSensor : public BaseSensor
    {
    public:
        AirFlowSensor();                                              // по умолчанию
        AirFlowSensor(std::string name, double value);                // с параметрами
        AirFlowSensor(std::string name, double value, std::string ductName); // с параметрами
        // Правило нуля: своих ресурсов нет, копирование/перемещение/деструктор — по умолчанию.
        // Базовый конструктор копирования вызывается автоматически.

        [[nodiscard]] SensorType GetType() const override;
        [[nodiscard]] std::string GetUnit() const override;
        [[nodiscard]] double ApplyCalibration(double rawValue) const override;
        [[nodiscard]] std::unique_ptr<BaseSensor> Clone() const override;

        // переопределение БЕЗ вызова метода базового класса — полностью заменяет поведение
        [[nodiscard]] std::string Describe() const override;

        // СКРЫВАЕТ (hiding) невиртуальный BaseSensor::GetKind, НЕ переопределяет.
        // Датчик потока воздуха НЕ реализует IAlarmCapable.
        [[nodiscard]] std::string GetKind() const;

        [[nodiscard]] std::string GetDuctName() const;

    private:
        std::string m_ductName{ "main-duct" };
    };

} // namespace incinerator
