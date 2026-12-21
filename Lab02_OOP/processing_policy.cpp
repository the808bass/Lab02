#include "processing_policy.hpp"

#include "furnace.hpp"

namespace incinerator
{

    bool StandardProcessingPolicy::AllowsProcessing(const Furnace& furnace) const noexcept
    {
        return furnace.GetState() == Furnace::State::eRunning;
    }

    std::string StandardProcessingPolicy::DescribePolicy() const
    {
        return "обычная политика: обработка только в состоянии eRunning";
    }

    bool MaintenanceProcessingPolicy::AllowsProcessing(const Furnace& furnace) const noexcept
    {
        const Furnace::State state = furnace.GetState();
        return state == Furnace::State::eRunning || state == Furnace::State::eIdle;
    }

    std::string MaintenanceProcessingPolicy::DescribePolicy() const
    {
        return "политика обслуживания: обработка в eRunning и eIdle";
    }

} // namespace incinerator
