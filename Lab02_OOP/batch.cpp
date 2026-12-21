#include "batch.hpp"

#include "domain_error.hpp"

#include <iostream>
#include <memory>
#include <string>

namespace incinerator
{

    Batch::Batch(int id, const std::string& wasteClass)
        : m_id{ id }
        , m_wasteClass{ wasteClass }
    {
        std::cout << "[Batch] created: id=" << m_id << ", class=" << m_wasteClass << "\n";
    }

    Batch::~Batch() noexcept
    {
        std::cout << "[Batch] destroyed: id=" << m_id << "\n";
    }

    int Batch::GetId() const
    {
        return m_id;
    }

    Batch::Status Batch::GetStatus() const
    {
        return m_status;
    }

    std::shared_ptr<Furnace> Batch::GetFurnace() const
    {
        // lock() возвращает непустой shared_ptr, только если печь ещё жива
        return m_furnace.lock();
    }

    void Batch::AssignFurnace(const std::shared_ptr<Furnace>& furnace)
    {
        m_furnace = furnace;
    }

    void Batch::StartProcessing()
    {
        // ЛР 5: проверки правил ЛР 2 теперь создают исключения (было: сообщение + тихий отказ).
        std::shared_ptr<Furnace> furnace = m_furnace.lock();
        if (!furnace)
        {
            // печь не назначена или уже уничтожена (weak_ptr::lock вернул пустой shared_ptr)
            throw NoFurnaceAssigned{ m_id };
        }

        if (!furnace->CanProcess())
        {
            // печь не может обрабатывать (решает объект поведения печи); правило нарушено
            throw FurnaceNotRunning{ "партия id=" + std::to_string(m_id)
                                     + ": печь «" + furnace->GetName() + "» не готова к обработке" };
        }

        // изменение состояния — только после успешных проверок (строгая гарантия безопасности)
        m_status = Status::eProcessing;
        std::cout << "[Batch] id=" << m_id << " started processing\n";
    }

    void Batch::Close()
    {
        // ЛР 5: проверка правила ЛР 2 «Close только из состояния обработки».
        // Было: сообщение + тихий отказ. Стало: исключение. Проверка ДО изменения состояния.
        if (m_status != Status::eProcessing)
        {
            throw InvalidBatchState{ "партия id=" + std::to_string(m_id)
                                     + " не находится в состоянии обработки" };
        }
        m_status = Status::eClosed;
        std::cout << "[Batch] id=" << m_id << " closed\n";
    }

    void Batch::Reject()
    {
        m_status = Status::eRejected;
        std::cout << "[Batch] id=" << m_id << " rejected\n";
    }

} // namespace incinerator
