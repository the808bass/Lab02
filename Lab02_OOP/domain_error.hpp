#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

namespace incinerator
{

    // Базовый класс всех исключений предметной области.
    // Наследник std::runtime_error (имя по теме): единый catch (const std::exception&)
    // перехватывает и свои исключения, и стандартные.
    class DomainError : public std::runtime_error
    {
    public:
        explicit DomainError(const std::string& message)
            : std::runtime_error{ message }
        {
        }
    };

    // Нарушение правила «показание датчика не может быть отрицательным».
    // Было: сообщение в консоль + тихий отказ; стало: исключение.
    class InvalidReading : public DomainError
    {
    public:
        explicit InvalidReading(double value)
            : DomainError{ "показание датчика не может быть отрицательным: "
                           + std::to_string(value) }
        {
        }
    };

    // Нарушение правила «к печи нельзя привязать больше kMaxSensors датчиков».
    // Было: сообщение в консоль + тихий отказ; стало: исключение.
    class SensorLimitReached : public DomainError
    {
    public:
        explicit SensorLimitReached(std::size_t limit)
            : DomainError{ "достигнут лимит датчиков: " + std::to_string(limit) }
        {
        }
    };

    // Нарушение правила «температура печи не выше kMaxTemperature».
    // Было: сообщение в консоль + тихий отказ; стало: исключение.
    class TemperatureLimitExceeded : public DomainError
    {
    public:
        TemperatureLimitExceeded(double value, double limit)
            : DomainError{ "температура превышает верхний предел ("
                           + std::to_string(limit) + "): " + std::to_string(value) }
        {
        }
    };

    // Нарушение правила «калибровка не может быть nullptr».
    // Было: сообщение в консоль + тихий отказ; стало: исключение.
    class NullCalibration : public DomainError
    {
    public:
        NullCalibration()
            : DomainError{ "null-калибровка не допускается" }
        {
        }
    };

    // Нарушение правила «партия обрабатывается только в работающей печи».
    // Было: CanProcess печатал сообщение + возвращал false, вызывающий молча отказывался;
    // стало: исключение в точке проверки правила.
    class FurnaceNotRunning : public DomainError
    {
    public:
        explicit FurnaceNotRunning(const std::string& message)
            : DomainError{ message }
        {
        }
    };

    // Нарушение правила «партия не может обрабатываться без назначенной печи».
    // Было: сообщение в консоль + тихий отказ; стало: исключение.
    class NoFurnaceAssigned : public DomainError
    {
    public:
        explicit NoFurnaceAssigned(int batchId)
            : DomainError{ "партии id=" + std::to_string(batchId) + " не назначена печь" }
        {
        }
    };

    // Нарушение правила «Close() только для партии в состоянии обработки».
    // Было: сообщение в консоль + тихий отказ; стало: исключение.
    class InvalidBatchState : public DomainError
    {
    public:
        explicit InvalidBatchState(const std::string& message)
            : DomainError{ message }
        {
        }
    };

} // namespace incinerator
