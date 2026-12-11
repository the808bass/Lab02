#include "money.hpp"

#include <iomanip>
#include <ostream>

namespace incinerator
{

    Money::Money(long long rubles, int kopecks)
        : m_kopecks{ rubles * 100 + kopecks }
    {
    }

    Money& Money::operator+=(const Money& other)
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    Money& Money::operator*=(int count)
    {
        m_kopecks *= count;
        return *this;
    }

    long long Money::GetKopecks() const
    {
        return m_kopecks;
    }

    // ДРУЖЕСТВЕННАЯ ФУНКЦИЯ: не метод (нет this, объект передаётся параметром),
    // но имеет доступ к закрытым копейкам, потому что класс сам объявил её другом.
    // Инкапсуляция не нарушается: friend пишется внутри класса, класс сам решает,
    // кому открыть свои закрытые члены; снаружи объявить себя другом чужого класса нельзя.
    std::ostream& operator<<(std::ostream& out, const Money& money)
    {
        return out << money.m_kopecks / 100 << ","
            << std::setw(2) << std::setfill('0') << money.m_kopecks % 100
            << std::setfill(' ') << " руб.";
    }

} // namespace incinerator
