#pragma once

#include <concepts>
#include <stdexcept>

namespace incinerator
{

    // ЛР 6: КОНЦЕПТ — именованное требование к типу, проверяемое при компиляции.
    // Собран из готовых концептов <concepts>: тип — целое или с плавающей точкой.
    // Шаблон с неподходящим типом не скомпилируется, причём компилятор откажет СРАЗУ
    // и назовёт причину (constraints not satisfied), а не «где-то внутри тела».
    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    // ЛР 6: ШАБЛОННАЯ ФУНКЦИЯ — не в классе, сама что-то вычисляет.
    // Формула доли одна, а типы разные: массы отходов — double, счётчики партий — int.
    // Компилятор выводит T из аргументов и создаёт по версии функции на каждый тип
    // (инстанцирование): Share<double> и Share<int>. Какая версия выполнится,
    // решается ПРИ КОМПИЛЯЦИИ по типам аргументов — статический полиморфизм.
    // Ограничение записано концептом: Numeric вместо typename.
    template <Numeric T>
    [[nodiscard]] double Share(T part, T whole)
    {
        if (whole == T{ 0 })
        {
            throw std::invalid_argument{ "Share: whole == 0" };
        }
        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }

} // namespace incinerator
