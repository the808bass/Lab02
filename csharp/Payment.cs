using System;

namespace Incinerator
{
    /// <summary>
    /// ЛР 7: аналоги std::variant + std::visit из ч. 1. У способа оплаты свои данные,
    /// поэтому один тип не подходит. Аналог по памятке — abstract record + наследники +
    /// switch-выражение (C# 9/8); проект собран на .NET Framework 4.7.2 (C# 7.3), где
    /// record недоступен, поэтому использован ближайший аналог: ABSTRACT CLASS +
    /// SEALED наследники + классический switch с pattern matching (C# 7) — тот же смысл.
    /// В отличие от if по полю-флагу, компилятор проверяет типы вариантов.
    /// </summary>
    public abstract class Payment
    {
    }

    public sealed class CashPayment : Payment
    {
        public Money Amount { get; }

        public CashPayment(Money amount)
        {
            Amount = amount;
        }
    }

    public sealed class CardPayment : Payment
    {
        public Money Amount { get; }
        public string LastDigits { get; }

        public CardPayment(Money amount, string lastDigits)
        {
            Amount = amount;
            LastDigits = lastDigits;
        }
    }

    public sealed class Waiver : Payment
    {
        public string Reason { get; }

        public Waiver(string reason)
        {
            Reason = reason;
        }
    }

    public static class PaymentDescribe
    {
        // обработка каждого варианта: pattern matching в switch (аналог std::visit)
        public static string Describe(Payment payment)
        {
            switch (payment)
            {
                case CashPayment cash:
                    return "наличными " + cash.Amount;
                case CardPayment card:
                    return "картой *" + card.LastDigits + " " + card.Amount;
                case Waiver waiver:
                    return "списан: " + waiver.Reason;
                default:
                    throw new ArgumentOutOfRangeException(nameof(payment));
            }
        }
    }
}
