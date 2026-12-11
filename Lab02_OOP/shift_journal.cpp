#include "shift_journal.hpp"

#include <algorithm>
#include <utility>

namespace incinerator
{

    void ShiftJournal::AddEntry(ProcessingEntry entry)
    {
        m_entries.push_back(std::move(entry));
    }

    long long ShiftJournal::CountOverGrace() const
    {
        // ЛР 7: [this] захватывает указатель на текущий объект — лямбда видит поле
        // m_graceMinutes. Захвачено явно, а не через [&]: видно, от чего зависит лямбда.
        return std::ranges::count_if(m_entries, [this](const ProcessingEntry& entry) {
            return entry.downtimeMinutes > m_graceMinutes;   // this->m_graceMinutes
        });
    }

} // namespace incinerator
