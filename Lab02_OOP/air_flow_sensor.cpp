#include "air_flow_sensor.hpp"

#include <iostream>
#include <utility>

namespace incinerator
{

    AirFlowSensor::AirFlowSensor()
        : BaseSensor{ "airflow", 0.0 }   // вызов базового конструктора
    {
        std::cout << "[AirFlowSensor] default ctor\n";
    }

    AirFlowSensor::AirFlowSensor(std::string name, double value)
        : BaseSensor{ std::move(name), value }
    {
        std::cout << "[AirFlowSensor] ctor(params): " << GetName() << "\n";
    }

    AirFlowSensor::AirFlowSensor(std::string name, double value, std::string ductName)
        : BaseSensor{ std::move(name), value }
        , m_ductName{ std::move(ductName) }
    {
        std::cout << "[AirFlowSensor] ctor(params+duct): " << GetName() << "\n";
    }

    SensorType AirFlowSensor::GetType() const
    {
        return SensorType::eAirFlow;
    }

    std::string AirFlowSensor::GetUnit() const
    {
        return "m3/h";
    }

    double AirFlowSensor::ApplyCalibration(double rawValue) const
    {
        return GetCalibration().Apply(rawValue);
    }

    std::unique_ptr<BaseSensor> AirFlowSensor::Clone() const
    {
        return std::make_unique<AirFlowSensor>(*this);   // копирование по умолчанию + база
    }

    std::string AirFlowSensor::Describe() const
    {
        // ЗАМЕНЯЕТ базовый метод целиком, БЕЗ вызова BaseSensor::Describe()
        return Header() + " AirFlow " + std::to_string(m_value) + " " + GetUnit()
            + " duct=" + m_ductName;
    }

    std::string AirFlowSensor::GetKind() const
    {
        // СКРЫВАЕТ BaseSensor::GetKind (не override)
        return "датчик потока воздуха";
    }

    std::string AirFlowSensor::GetDuctName() const
    {
        return m_ductName;
    }

} // namespace incinerator
