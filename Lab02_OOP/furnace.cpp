#include "furnace.hpp"

#include "air_flow_sensor.hpp"
#include "steam_pressure_sensor.hpp"
#include "temperature_sensor.hpp"

#include <iostream>
#include <utility>

namespace incinerator
{

    Furnace::Furnace(int id, const std::string& name)
        : m_id{ id }
        , m_name{ name }
    {
        std::cout << "[Furnace] created: " << m_name << " (id=" << m_id << ")\n";
    }

    Furnace::~Furnace()
    {
        // датчики — unique_ptr на BaseSensor, освободятся сами;
        // виртуальный деструктор BaseSensor гарантирует уничтожение наследников
        std::cout << "[Furnace] destroyed: " << m_name << "\n";
    }

    int Furnace::GetId() const
    {
        return m_id;
    }

    std::string Furnace::GetName() const
    {
        return m_name;
    }

    Furnace::State Furnace::GetState() const
    {
        return m_state;
    }

    double Furnace::GetTemperature() const
    {
        return m_temperature;
    }

    std::size_t Furnace::GetSensorCount() const
    {
        return m_sensorCount;
    }

    void Furnace::AddSensor(SensorType type, double initialValue)
    {
        if (m_sensorCount >= kMaxSensors)
        {
            std::cout << "[Furnace] error: sensor limit reached (" << kMaxSensors << ")\n";
            return;
        }

        // композиция + наследование: печь создаёт нужного НАСЛЕДНИКА и единолично им владеет;
        // хранится через указатель на базовый класс
        std::unique_ptr<BaseSensor> sensor;
        switch (type)
        {
        case SensorType::eTemperature:
            sensor = std::make_unique<TemperatureSensor>("temperature", initialValue);
            break;
        case SensorType::eAirFlow:
            sensor = std::make_unique<AirFlowSensor>("airflow", initialValue);
            break;
        case SensorType::eSteamPressure:
            sensor = std::make_unique<SteamPressureSensor>("steam-pressure", initialValue);
            break;
        }

        m_sensors[m_sensorCount] = std::move(sensor);
        ++m_sensorCount;
    }

    void Furnace::UpdateTemperature(double value)
    {
        if (value > 1200.0)
        {
            std::cout << "[Furnace] error: temperature exceeds upper limit (1200)\n";
            return;
        }
        m_temperature = value;
    }

    void Furnace::SetState(State state)
    {
        m_state = state;
    }

    bool Furnace::CanProcess() const
    {
        if (m_state == State::eIdle)
        {
            std::cout << "[Furnace] cannot process: furnace is idle\n";
            return false;
        }
        if (m_state == State::eSafe)
        {
            std::cout << "[Furnace] cannot process: furnace is in safe state\n";
            return false;
        }
        return true;
    }

} // namespace incinerator
