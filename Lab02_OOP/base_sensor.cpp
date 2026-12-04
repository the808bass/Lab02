#include "base_sensor.hpp"

#include <iostream>
#include <utility>

namespace incinerator
{

    BaseSensor::BaseSensor()
        : BaseSensor{ "unnamed", 0.0 }
    {
        std::cout << "[BaseSensor] default ctor: " << m_name << "\n";
    }

    BaseSensor::BaseSensor(std::string name, double value)
        : m_value{ value }
        , m_calibration{ std::make_shared<Calibration>() }
        , m_name{ std::move(name) }
        , m_inventoryNumber{ NextInventoryNumber() }   // статический метод в инициализации поля
    {
        ++s_instanceCount;
        ++s_totalCreated;
        std::cout << "[BaseSensor] ctor(params): " << m_name
            << " #" << m_inventoryNumber << "\n";
    }

    BaseSensor::BaseSensor(const BaseSensor& other)
        : m_value{ other.m_value }
        // ГЛУБОКАЯ копия: у копии свой экземпляр вложенного объекта Calibration
        , m_calibration{ other.m_calibration ? std::make_shared<Calibration>(*other.m_calibration)
                                             : std::make_shared<Calibration>() }
        , m_name{ other.m_name }
        , m_inventoryNumber{ NextInventoryNumber() }   // копия — отдельный объект, новый номер
    {
        ++s_instanceCount;
        ++s_totalCreated;
        std::cout << "[BaseSensor] copy ctor: " << m_name
            << " #" << m_inventoryNumber << "\n";
    }

    BaseSensor::BaseSensor(BaseSensor&& other) noexcept
        : m_value{ other.m_value }
        , m_calibration{ std::move(other.m_calibration) }   // забираем общий указатель
        , m_name{ std::move(other.m_name) }
        , m_inventoryNumber{ other.m_inventoryNumber }
    {
        other.m_value = 0.0;
        other.m_inventoryNumber = 0;
        other.m_calibration = std::make_shared<Calibration>();  // источник остаётся валидным
        ++s_instanceCount;
        ++s_totalCreated;
        std::cout << "[BaseSensor] move ctor: " << m_name
            << " #" << m_inventoryNumber << "\n";
    }

    BaseSensor& BaseSensor::operator=(const BaseSensor& other)
    {
        std::cout << "[BaseSensor] copy assign\n";
        if (this == &other)   // проверка самоприсваивания: a = a не должно ломать объект
        {
            return *this;
        }
        m_value = other.m_value;
        m_calibration = other.m_calibration
            ? std::make_shared<Calibration>(*other.m_calibration)   // глубокое присваивание
            : std::make_shared<Calibration>();
        m_name = other.m_name;
        m_inventoryNumber = other.m_inventoryNumber;
        return *this;   // возврат самого объекта: a = b = c
    }

    BaseSensor& BaseSensor::operator=(BaseSensor&& other) noexcept
    {
        std::cout << "[BaseSensor] move assign\n";
        if (this == &other)
        {
            return *this;
        }
        m_value = other.m_value;
        m_calibration = std::move(other.m_calibration);
        m_name = std::move(other.m_name);
        m_inventoryNumber = other.m_inventoryNumber;
        other.m_value = 0.0;
        other.m_inventoryNumber = 0;
        other.m_calibration = std::make_shared<Calibration>();
        return *this;
    }

    BaseSensor::~BaseSensor()
    {
        --s_instanceCount;
        std::cout << "[BaseSensor] dtor: " << m_name
            << " #" << m_inventoryNumber << "\n";
    }

    std::string BaseSensor::Describe() const
    {
        // базовая реализация виртуального метода
        return Header() + " " + GetUnit()
            + " value=" + std::to_string(m_value)
            + " calibrated=" + std::to_string(ApplyCalibration(m_value));
    }

    std::string BaseSensor::GetName() const
    {
        return m_name;
    }

    double BaseSensor::GetValue() const
    {
        return m_value;
    }

    int BaseSensor::GetInventoryNumber() const
    {
        return m_inventoryNumber;
    }

    const Calibration& BaseSensor::GetCalibration() const
    {
        return *m_calibration;
    }

    std::shared_ptr<Calibration> BaseSensor::GetCalibrationShared() const
    {
        return m_calibration;   // общий владелец; изменение через него видно оригиналу
    }

    void BaseSensor::TakeReading(double value)
    {
        if (value < 0.0)
        {
            std::cout << "[BaseSensor] error: reading cannot be negative\n";
            return;
        }
        m_value = value;
    }

    void BaseSensor::Rename(std::string name)
    {
        m_name = std::move(name);
    }

    void BaseSensor::SetCalibration(std::shared_ptr<Calibration> calibration)
    {
        if (!calibration)
        {
            std::cout << "[BaseSensor] error: null calibration ignored\n";
            return;
        }
        m_calibration = std::move(calibration);
    }

    // ---------- строки ----------

    std::string BaseSensor::FullLabel() const
    {
        // конкатенация std::string
        return m_name + " [" + GetUnit() + "] #" + std::to_string(m_inventoryNumber);
    }

    bool BaseSensor::NameContains(std::string_view needle) const
    {
        // поиск подстроки: npos, если не найдено
        return m_name.find(needle) != std::string::npos;
    }

    std::string BaseSensor::NameSuffix(std::size_t count) const
    {
        // подстрока: count символов с конца
        if (count >= m_name.size())
        {
            return m_name;
        }
        return m_name.substr(m_name.size() - count);
    }

    bool BaseSensor::HasSameNameAs(const BaseSensor& other) const
    {
        // сравнение содержимого, а не адресов
        return m_name == other.m_name;
    }

    // ---------- this ----------

    void BaseSensor::ReportSelf() const
    {
        // передача текущего объекта другому объекту/функции через *this
        PrintSensorDetails(*this);
    }

    // ---------- статические члены ----------

    int BaseSensor::GetInstanceCount()
    {
        return s_instanceCount;   // статический метод видит статические поля
    }

    int BaseSensor::NextInventoryNumber()
    {
        return ++s_lastInventoryNumber;
    }

    int BaseSensor::GetTotalCreated()
    {
        return s_totalCreated;
    }

    // ---------- protected ----------

    std::string BaseSensor::Header() const
    {
        // protected-метод: доступен наследникам, но не внешнему коду
        return m_name + " [#" + std::to_string(m_inventoryNumber) + "]";
    }

    // ---------- свободная функция ----------

    void PrintSensorDetails(const BaseSensor& sensor)
    {
        std::cout << "PrintSensorDetails: " << sensor.Describe() << "\n";
    }

} // namespace incinerator
