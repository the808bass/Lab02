#include "steam_pressure_sensor.hpp"

#include <iostream>
#include <utility>

namespace incinerator
{

    SteamPressureSensor::SteamPressureSensor()
        : BaseSensor{ "steam-pressure", 0.0 }   // вызов базового конструктора
    {
        std::cout << "[SteamPressureSensor] default ctor\n";
    }

    SteamPressureSensor::SteamPressureSensor(std::string name, double value)
        : BaseSensor{ std::move(name), value }
    {
        std::cout << "[SteamPressureSensor] ctor(params): " << GetName() << "\n";
    }

    SteamPressureSensor::SteamPressureSensor(std::string name, double value, double maxPressure)
        : BaseSensor{ std::move(name), value }   // сначала база...
        , m_maxPressure{ maxPressure }           // ...затем поля наследника
    {
        std::cout << "[SteamPressureSensor] ctor(params+maxPressure): " << GetName() << "\n";
    }

    SensorType SteamPressureSensor::GetType() const
    {
        return SensorType::eSteamPressure;
    }

    std::string SteamPressureSensor::GetUnit() const
    {
        return "bar";
    }

    double SteamPressureSensor::ApplyCalibration(double rawValue) const
    {
        return GetCalibration().Apply(rawValue);
    }

    std::unique_ptr<BaseSensor> SteamPressureSensor::Clone() const
    {
        return std::make_unique<SteamPressureSensor>(*this);
    }

    std::string SteamPressureSensor::Describe() const
    {
        // ЗАМЕНЯЕТ базовый метод целиком, БЕЗ вызова BaseSensor::Describe()
        return "SteamPressure " + GetName() + " " + std::to_string(m_value) + " " + GetUnit()
            + (IsOverpressure() ? " [OVERPRESSURE]" : "");
    }

    std::string SteamPressureSensor::GetKind() const
    {
        // СКРЫВАЕТ BaseSensor::GetKind (не override)
        return "датчик давления пара";
    }

    bool SteamPressureSensor::IsAlarmActive() const
    {
        // реализация контракта IAlarmCapable
        return IsOverpressure();
    }

    std::string SteamPressureSensor::GetAlarmMessage() const
    {
        return GetName() + ": переполнение, давление " + std::to_string(m_value)
            + " выше допустимого " + std::to_string(m_maxPressure);
    }

    double SteamPressureSensor::GetMaxPressure() const
    {
        return m_maxPressure;
    }

    bool SteamPressureSensor::IsOverpressure() const
    {
        return m_value > m_maxPressure;   // protected-поле базового класса
    }

} // namespace incinerator
