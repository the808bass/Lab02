#pragma once

#include "base_sensor.hpp"
#include "i_furnace_processing_policy.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

namespace incinerator
{

    class Furnace
    {
    public:
        // максимальное количество датчиков, которое может быть привязано к печи
        static constexpr std::size_t kMaxSensors{ 8 };

        // верхний предел температуры печи (правило предметной области)
        static constexpr double kMaxTemperature{ 1200.0 };

        enum class State
        {
            eRunning,
            eIdle,
            eSafe,
        };

        Furnace(int id, const std::string& name);
        ~Furnace() noexcept;

        Furnace() = delete;
        Furnace(const Furnace&) = delete;
        Furnace& operator=(const Furnace&) = delete;

        [[nodiscard]] int GetId() const;
        [[nodiscard]] std::string GetName() const;
        [[nodiscard]] State GetState() const;
        [[nodiscard]] double GetTemperature() const;
        [[nodiscard]] std::size_t GetSensorCount() const;

        void AddSensor(SensorType type, double initialValue);
        void UpdateTemperature(double value);
        void SetState(State state);

        // ---- ЛР 6: ПЕРЕГРУЗКА МЕТОДОВ (не конструкторов, они уже были в ЛР 2 и ЛР 4) ----
        // Одно действие «найти датчик», три версии: по виду, по инвентарному номеру, по имени.
        // Версии различаются типами параметров; тип возвращаемого значения в выборе не участвует.
        // Какую версию вызвать, компилятор решает ПРИ КОМПИЛЯЦИИ по типам аргументов —
        // статический полиморфизм (в отличие от виртуальных методов ЛР 5).
        [[nodiscard]] const BaseSensor* FindSensor(SensorType type) const;         // по виду датчика
        [[nodiscard]] const BaseSensor* FindSensor(int inventoryNumber) const;     // по инвентарному номеру
        [[nodiscard]] const BaseSensor* FindSensor(std::string_view name) const;   // по имени

        // ЧИСТАЯ ПРОВЕРКА (без вывода, noexcept): можно ли сейчас обрабатывать партию.
        // Решение принимает ОБЪЕКТ ПОВЕДЕНИЯ m_processingPolicy, печь его не знает.
        // Нарушение правила перехватывает вызывающий код как исключение (см. Batch::StartProcessing).
        [[nodiscard]] bool CanProcess() const noexcept;

        // ДИНАМИЧЕСКОЕ КОНФИГУРИРОВАНИЕ: заменить объект поведения во время работы.
        // Объект поведения хранится в std::unique_ptr НА ИНТЕРФЕЙС; перемещающая операция noexcept.
        void SetProcessingPolicy(std::unique_ptr<IFurnaceProcessingPolicy> policy) noexcept;

        [[nodiscard]] const IFurnaceProcessingPolicy& GetProcessingPolicy() const noexcept;

    private:
        int m_id{};
        std::string m_name{};
        State m_state{ State::eIdle };
        double m_temperature{ 20.0 };

        // объект поведения (стратегия обработки); владение — у печи
        std::unique_ptr<IFurnaceProcessingPolicy> m_processingPolicy;

        // композиция: печь — единственный владелец каждого датчика.
        // элементы — указатели на БАЗОВЫЙ класс; внутри лежат разные наследники.
        std::unique_ptr<BaseSensor> m_sensors[kMaxSensors]{};
        std::size_t m_sensorCount{ 0 };
    };

} // namespace incinerator
