#pragma once

#include "money.hpp"

#include <functional>

namespace incinerator
{

    // ЛР 7: поведение объекта — в поле std::function. В ЛР 5 правило было ОБЪЕКТОМ
    // ПОВЕДЕНИЯ: интерфейс IFurnaceProcessingPolicy и класс на каждое правило.
    // Если поведение — одна короткая функция, его можно хранить в std::function
    // и задавать лямбдой: std::function<Money(int)> хранит что угодно, что можно
    // вызвать с int и получить Money (лямбду, обычную функцию, функциональный объект).
    // Пустой std::function при вызове бросает std::bad_function_call.
    class DowntimeFineCalculator
    {
    public:
        explicit DowntimeFineCalculator(std::function<Money(int)> policy)
            : m_policy{ std::move(policy) }
        {
        }

        // поведение можно заменить другой лямбдой во время работы — по выводу видно смену
        void SetPolicy(std::function<Money(int)> policy)
        {
            m_policy = std::move(policy);
        }

        [[nodiscard]] Money FineFor(int downtimeMinutes) const
        {
            return m_policy(downtimeMinutes);
        }

    private:
        std::function<Money(int)> m_policy{};   // принимает минуты простоя, возвращает сумму
    };

} // namespace incinerator
