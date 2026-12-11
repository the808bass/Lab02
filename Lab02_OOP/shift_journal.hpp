#pragma once

#include "processing_entry.hpp"

#include <cstddef>
#include <vector>

namespace incinerator
{

    // ЛР 7: журнал смены. Демонстрирует захват [this]: в методе класса лямбда получает
    // доступ к полю объекта через захват this (указателя, а не копии объекта —
    // лямбда не должна жить дольше объекта).
    class ShiftJournal
    {
    public:
        void AddEntry(ProcessingEntry entry);

        // сколько записей с простоем сверх льготных минут (m_graceMinutes).
        // Захват [this]: лямбда внутри метода видит закрытое поле m_graceMinutes
        // через this->m_graceMinutes (раннее связывание — тип известен при компиляции).
        [[nodiscard]] long long CountOverGrace() const;

    private:
        int m_graceMinutes{ 3 };                       // льготные минуты простоя без штрафа
        std::vector<ProcessingEntry> m_entries{};
    };

} // namespace incinerator
