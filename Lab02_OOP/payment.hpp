#pragma once

#include "money.hpp"

#include <string>
#include <variant>

namespace incinerator
{

    // ЛР 7: оплата штрафа за простой. У способа оплаты СВОИ данные, поэтому один тип
    // не подходит: std::variant хранит РОВНО ОДНО значение из перечисленных типов.
    // Варианты: наличными (только сумма), картой (сумма + последние цифры),
    // списание (причина, без суммы — например, внутренний заказ).
    struct CashPayment
    {
        Money amount{};
    };

    struct CardPayment
    {
        Money amount{};
        std::string lastDigits{};
    };

    struct Waiver
    {
        std::string reason{};
    };

    using Payment = std::variant<CashPayment, CardPayment, Waiver>;

    // Небольшой шаблон-помощник для std::visit: наследуется от всех лямбд и поднимает
    // их operator() в перегрузки одного имени. Обработать значение — std::visit:
    // он вызывает лямбду с тем типом, который сейчас хранится; если забыть обработать
    // один из типов variant-а, программа НЕ СКОМПИЛИРУЕТСЯ (if по полю-флагу такой
    // проверки не даёт). Шаблон — в заголовочном файле.
    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;   // все operator() лямбд — перегрузки одного
    };

    // правило вывода (CTAD): Overloaded{ лямбда1, лямбда2, ... } -> Overloaded<...>
    template <typename... Handlers>
    Overloaded(Handlers...) -> Overloaded<Handlers...>;

} // namespace incinerator
