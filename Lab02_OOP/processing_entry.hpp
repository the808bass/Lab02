#pragma once

#include <string>

namespace incinerator
{

    // ЛР 7: запись журнала смены — простой печи из-за дефектной партии.
    // Правило нуля: только строки и числа, копирование/перемещение/деструктор
    // генерирует компилятор. Хранится в std::vector по значению (не иерархия — срезки нет).
    struct ProcessingEntry
    {
        std::string operatorName{};   // оператор смены
        std::string wasteClass{};     // класс отходов партии
        int downtimeMinutes{ 0 };     // минут простоя печи
        bool closed{ false };         // заявка закрыта
    };

} // namespace incinerator
