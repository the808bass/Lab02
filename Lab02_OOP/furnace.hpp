#pragma once

#include "base_sensor.hpp"
#include "i_furnace_processing_policy.hpp"

#include <cstddef>
#include <memory>
#include <string>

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
