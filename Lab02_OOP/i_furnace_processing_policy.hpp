#pragma once

#include <string>

namespace incinerator
{

    class Furnace;   // опережающее объявление: политика работает с печью по ссылке

    // ИНТЕРФЕЙС ОБЪЕКТА ПОВЕДЕНИЯ (имя по маске I*).
    // Объект поведения: печь не решает сама, можно ли обрабатывать партию,
    // а поручает это объекту-политике, который реализует этот интерфейс.
    // Подставили другой объект поведения — изменилось поведение печи. Полей нет.
    class IFurnaceProcessingPolicy
    {
    public:
        virtual ~IFurnaceProcessingPolicy() noexcept = default;   // виртуальный деструктор, noexcept

        [[nodiscard]] virtual bool AllowsProcessing(const Furnace& furnace) const = 0; // можно ли обрабатывать
        [[nodiscard]] virtual std::string DescribePolicy() const = 0;                  // имя политики
    };

} // namespace incinerator
