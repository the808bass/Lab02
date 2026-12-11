#include "furnace.hpp"

#include "air_flow_sensor.hpp"
#include "domain_error.hpp"
#include "processing_policy.hpp"
#include "steam_pressure_sensor.hpp"
#include "temperature_sensor.hpp"

#include <iostream>
#include <utility>

namespace incinerator
{

    Furnace::Furnace(int id, const std::string& name)
        : m_id{ id }
        , m_name{ name }
        // СТАТИЧЕСКОЕ КОНФИГУРИРОВАНИЕ по умолчанию: объект поведения задаётся при создании;
        // дальше его можно заменить через SetProcessingPolicy (динамическое конфигурирование).
        , m_processingPolicy{ std::make_unique<StandardProcessingPolicy>() }
    {
        std::cout << "[Furnace] created: " << m_name << " (id=" << m_id << ")\n";
    }

    Furnace::~Furnace() noexcept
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
        // ЛР 5: проверка правила ЛР 2 «не более kMaxSensors датчиков».
        // Было: сообщение + тихий отказ. Стало: исключение. Проверка ДО изменения состояния.
        if (m_sensorCount >= kMaxSensors)
        {
            throw SensorLimitReached{ kMaxSensors };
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
        // ЛР 5: проверка правила ЛР 2 «температура не выше kMaxTemperature».
        // Было: сообщение + тихий отказ. Стало: исключение. Проверка ДО изменения состояния.
        if (value > kMaxTemperature)
        {
            throw TemperatureLimitExceeded{ value, kMaxTemperature };
        }
        m_temperature = value;
    }

    void Furnace::SetState(State state)
    {
        m_state = state;
    }

    // ---- ЛР 6: перегрузка методов: одно имя FindSensor, три версии ----
    // Компилятор выбирает версию по типу аргумента ещё до запуска программы.

    const BaseSensor* Furnace::FindSensor(SensorType type) const
    {
        for (std::size_t i = 0; i < m_sensorCount; ++i)
        {
            if (m_sensors[i]->GetType() == type)
            {
                return m_sensors[i].get();
            }
        }
        return nullptr;
    }

    const BaseSensor* Furnace::FindSensor(int inventoryNumber) const
    {
        for (std::size_t i = 0; i < m_sensorCount; ++i)
        {
            if (m_sensors[i]->GetInventoryNumber() == inventoryNumber)
            {
                return m_sensors[i].get();
            }
        }
        return nullptr;
    }

    const BaseSensor* Furnace::FindSensor(std::string_view name) const
    {
        for (std::size_t i = 0; i < m_sensorCount; ++i)
        {
            if (std::string_view{ m_sensors[i]->GetName() } == name)
            {
                return m_sensors[i].get();
            }
        }
        return nullptr;
    }

    bool Furnace::CanProcess() const noexcept
    {
        // ЛР 5: сама проверка правила делегирована объекту поведения.
        // Раньше (ЛР 2/4) здесь печаталось сообщение и возвращалось false, а вызывающий молча отказывался;
        // теперь печь ничего не печатает, вызывающий проверяет результат и создаёт исключение.
        return m_processingPolicy->AllowsProcessing(*this);
    }

    void Furnace::SetProcessingPolicy(std::unique_ptr<IFurnaceProcessingPolicy> policy) noexcept
    {
        if (policy)   // nullptr-политика игнорируется: печь остаётся с прежним объектом поведения
        {
            m_processingPolicy = std::move(policy);
        }
    }

    const IFurnaceProcessingPolicy& Furnace::GetProcessingPolicy() const noexcept
    {
        return *m_processingPolicy;
    }

} // namespace incinerator
