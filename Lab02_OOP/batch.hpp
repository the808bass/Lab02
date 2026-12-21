#pragma once

#include "furnace.hpp"

#include <memory>
#include <string>

namespace incinerator
{

    class Batch
    {
    public:
        enum class Status
        {
            eAccepted,
            eProcessing,
            eClosed,
            eRejected,
        };

        Batch(int id, const std::string& wasteClass);
        ~Batch() noexcept;

        [[nodiscard]] int GetId() const;
        [[nodiscard]] Status GetStatus() const;
        [[nodiscard]] std::shared_ptr<Furnace> GetFurnace() const;

        void AssignFurnace(const std::shared_ptr<Furnace>& furnace);
        void StartProcessing();
        void Close();
        void Reject();

    private:
        int m_id{};
        std::string m_wasteClass{};
        Status m_status{ Status::eAccepted };

        // агрегация: партия печью не владеет и её жизнь не продлевает.
        // weak_ptr — наблюдатель: перед использованием проверяем, жива ли печь.
        std::weak_ptr<Furnace> m_furnace{};
    };

} // namespace incinerator
