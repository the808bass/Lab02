#include "temperature_sensor.hpp"

#include <iostream>
#include <utility>

namespace incinerator
{

    TemperatureSensor::TemperatureSensor()
        : BaseSensor{ "temperature", 0.0 }   // вызов конструктора базового класса в списке инициализации
    {
        std::cout << "[TemperatureSensor] default ctor\n";
    }

    TemperatureSensor::TemperatureSensor(std::string name, double value)
        : BaseSensor{ std::move(name), value }
    {
        std::cout << "[TemperatureSensor] ctor(params): " << GetName() << "\n";
    }

    TemperatureSensor::TemperatureSensor(std::string name, double value, double warningThreshold)
        : BaseSensor{ std::move(name), value }      // сначала базовая часть...
        , m_warningThreshold{ warningThreshold }    // ...затем поля наследника
    {
        std::cout << "[TemperatureSensor] ctor(params+threshold): " << GetName() << "\n";
    }

    TemperatureSensor::TemperatureSensor(const TemperatureSensor& other)
        : BaseSensor{ other }                       // копирование базовой части
        , m_warningThreshold{ other.m_warningThreshold }
    {
        std::cout << "[TemperatureSensor] copy ctor\n";
    }

    TemperatureSensor::TemperatureSensor(TemperatureSensor&& other) noexcept
        : BaseSensor{ std::move(other) }            // перемещение базовой части
        , m_warningThreshold{ other.m_warningThreshold }
    {
        other.m_warningThreshold = 0.0;
        std::cout << "[TemperatureSensor] move ctor\n";
    }

    TemperatureSensor& TemperatureSensor::operator=(const TemperatureSensor& other)
    {
        if (this == &other)                         // самоприсваивание
        {
            return *this;
        }
        BaseSensor::operator=(other);               // присваивание базовой части
        m_warningThreshold = other.m_warningThreshold;
        return *this;
    }

    TemperatureSensor& TemperatureSensor::operator=(TemperatureSensor&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }
        BaseSensor::operator=(std::move(other));    // перемещающее присваивание базовой части
        m_warningThreshold = other.m_warningThreshold;
        other.m_warningThreshold = 0.0;
        return *this;
    }

    TemperatureSensor::~TemperatureSensor() noexcept
    {
        std::cout << "[TemperatureSensor] dtor\n";
    }

    SensorType TemperatureSensor::GetType() const
    {
        return SensorType::eTemperature;
    }

    std::string TemperatureSensor::GetUnit() const
    {
        return "°C";
    }

    double TemperatureSensor::ApplyCalibration(double rawValue) const
    {
        return GetCalibration().Apply(rawValue);
    }

    std::unique_ptr<BaseSensor> TemperatureSensor::Clone() const
    {
        // глубокая копия наследника через указатель на базовый класс
        return std::make_unique<TemperatureSensor>(*this);
    }

    std::string TemperatureSensor::Describe() const
    {
        // ДОПОЛНЯЕТ базовый метод: сначала BaseSensor::Describe(), затем своё
        return BaseSensor::Describe()
            + ", warningThreshold=" + std::to_string(m_warningThreshold)
            + (IsOverheating() ? " [OVERHEATING]" : "");
    }

    std::string TemperatureSensor::GetKind() const
    {
        // СКРЫВАЕТ BaseSensor::GetKind (не override): видна только при вызове по TemperatureSensor
        return "температурный датчик";
    }

    bool TemperatureSensor::IsAlarmActive() const
    {
        // реализация контракта IAlarmCapable
        return IsOverheating();
    }

    std::string TemperatureSensor::GetAlarmMessage() const
    {
        return GetName() + ": перегрев, температура " + std::to_string(m_value)
            + " выше порога " + std::to_string(m_warningThreshold);
    }

    double TemperatureSensor::GetWarningThreshold() const
    {
        return m_warningThreshold;
    }

    void TemperatureSensor::SetWarningThreshold(double warningThreshold)
    {
        m_warningThreshold = warningThreshold;
    }

    bool TemperatureSensor::IsOverheating() const
    {
        return m_value > m_warningThreshold;   // используем protected-поле базового класса
    }

} // namespace incinerator
