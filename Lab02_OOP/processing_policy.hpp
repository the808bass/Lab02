#pragma once

#include "i_furnace_processing_policy.hpp"

#include <string>

namespace incinerator
{

    // Реализация 1 объекта поведения: ОБЫЧНАЯ политика.
    // Правило из ЛР 2: обрабатывать можно только печь в состоянии eRunning
    // (не простаивающую eIdle и не в безопасном режиме eSafe).
    class StandardProcessingPolicy : public IFurnaceProcessingPolicy
    {
    public:
        [[nodiscard]] bool AllowsProcessing(const Furnace& furnace) const noexcept override;
        [[nodiscard]] std::string DescribePolicy() const override;
    };

    // Реализация 2 объекта поведения: режим ОБСЛУЖИВАНИЯ.
    // Дополнительно к eRunning разрешает обработку в простое eIdle (например, холостой прогон),
    // но НЕ разрешает безопасный режим eSafe. Печь при этом не меняется.
    class MaintenanceProcessingPolicy : public IFurnaceProcessingPolicy
    {
    public:
        [[nodiscard]] bool AllowsProcessing(const Furnace& furnace) const noexcept override;
        [[nodiscard]] std::string DescribePolicy() const override;
    };

} // namespace incinerator
