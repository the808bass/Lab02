#pragma once

#include <compare>
#include <iosfwd>
#include <span>

namespace incinerator
{

    // ЛР 6: ЗНАЧИМЫЙ КЛАСС — денежная сумма (штрафы за превышение выбросов, плата за переработку).
    // Хранит копейки (long long): суммы складываются и сравниваются, как числа.
    // Класс демонстрирует перегрузку операторов:
    //   * составные присваивания (+=, *=) — МЕТОДЫ: меняют сам объект, возвращают ссылку на него;
    //   * бинарные (+, *) — СВОБОДНЫЕ ФУНКЦИИ-ДРУЗЬЯ: создают НОВЫЙ объект, операнды равноправны;
    //   * сравнения == и <=> (C++20 «космический корабль», = default — сразу все шесть);
    //   * вывод в поток operator<< — ДРУЖЕСТВЕННАЯ ФУНКЦИЯ (нужны закрытые копейки).
    class Money
    {
    public:
        Money() = default;

        // explicit запрещает неявное превращение числа в сумму:
        // Money total = 10; не скомпилируется, чтобы пятёрка не стала пятью рублями незаметно.
        explicit Money(long long rubles, int kopecks = 0);

        // составное присваивание — метод: меняет сам объект и возвращает ссылку на него
        Money& operator+=(const Money& other);
        Money& operator*=(int count);

        // бинарный оператор — свободная функция, выражен через +=.
        // Друг объявлен ВНУТРИ класса и определён прямо в теле: его найдут только по типу
        // аргументов, случайные преобразования других типов не вызовут его.
        friend Money operator+(Money left, const Money& right)
        {
            left += right;
            return left;
        }

        friend Money operator*(Money price, int count)
        {
            price *= count;
            return price;
        }

        // чтобы работал и 12 * price: отдельная перегрузка с обратным порядком аргументов
        // (если бы operator* был методом, price * 12 компилировалось бы, а 12 * price — нет)
        friend Money operator*(int count, const Money& price)
        {
            return price * count;
        }

        // ЛР 6: сравнения. operator<=> = default сравнивает поля по порядку объявления
        // и даёт компилятору <, <=, >, >= сразу; operator== объявлен явно (тоже default),
        // чтобы его было видно в отчёте; != компилятор выводит из == сам (C++20).
        bool operator==(const Money& other) const = default;
        auto operator<=>(const Money& other) const = default;

        // оператор вывода не может быть методом: его ЛЕВЫЙ операнд — поток, а не сумма.
        // Значит это свободная функция, но ей нужны закрытые копейки —
        // поэтому класс сам объявляет её другом (см. money.cpp).
        friend std::ostream& operator<<(std::ostream& out, const Money& money);

        [[nodiscard]] long long GetKopecks() const;

    private:
        long long m_kopecks{ 0 };
    };

    // ЛР 7: сумма сумм. std::span — НЕ контейнер, а «окно» на чужие элементы, лежащие
    // подряд: указатель на начало и длина. Ничего не копирует и ничем не владеет;
    // не должен жить дольше контейнера, на который смотрит. Одна функция принимает
    // и std::vector, и std::array, и их часть (со std::list не работает — элементы
    // списка не лежат подряд).
    inline Money Total(std::span<const Money> amounts)
    {
        Money sum{};
        for (const Money amount : amounts)
        {
            sum += amount;
        }
        return sum;
    }

} // namespace incinerator
