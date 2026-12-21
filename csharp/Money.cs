using System;

namespace Incinerator
{
    /// <summary>
    /// ЛР 6: ЗНАЧИМЫЙ КЛАСС — денежная сумма (штрафы за превышение выбросов, плата за переработку).
    /// struct в C# — значимый тип: копируется целиком, как Money в C++ (ч. 1).
    /// Перегрузка операторов: операторы — СТАТИЧЕСКИЕ методы; == и != перегружаются
    /// ТОЛЬКО ПАРОЙ, вместе с ними переопределяются Equals и GetHashCode (ЛР 4):
    /// без этого компилятор выдаёт предупреждение, а коллекции и == считают равными
    /// разные объекты. < и > тоже перегружаются парой. Вывод — переопределённый ToString()
    /// (operator<< в C# перегрузить нельзя). Арифметические операторы создают НОВЫЙ объект.
    /// </summary>
    public struct Money : IEquatable<Money>, IComparable<Money>
    {
        // сумма хранится в копейках (auto-property с get-only: значение задаётся в конструкторе)
        public long Kopecks { get; }

        public Money(long kopecks) => Kopecks = kopecks;

        // фабрика для наглядной записи сумм: Money.OfRubles(250, 50) = 250 руб. 50 коп.
        public static Money OfRubles(long rubles, int kopecks = 0) => new Money(rubles * 100 + kopecks);

        // ---- арифметические операторы (статические методы, создают НОВЫЙ объект) ----
        public static Money operator +(Money left, Money right) => new Money(left.Kopecks + right.Kopecks);

        public static Money operator *(Money price, int count) => new Money(price.Kopecks * count);

        // чтобы работал и 5 * fine: перегрузка с обратным порядком аргументов
        public static Money operator *(int count, Money price) => price * count;

        // ---- сравнения: == и != перегружаются ТОЛЬКО ПАРОЙ; < и > тоже парой ----
        public static bool operator ==(Money left, Money right) => left.Equals(right);
        public static bool operator !=(Money left, Money right) => !left.Equals(right);
        public static bool operator <(Money left, Money right) => left.Kopecks < right.Kopecks;
        public static bool operator >(Money left, Money right) => left.Kopecks > right.Kopecks;

        // ---- Equals + GetHashCode: согласованы с == (одинаковое содержимое -> равные и одинаковый хеш) ----
        public bool Equals(Money other) => Kopecks == other.Kopecks;

        public override bool Equals(object obj) => obj is Money other && Equals(other);

        public override int GetHashCode() => Kopecks.GetHashCode();

        // IComparable<Money> (упорядочивание); сравнение по содержимому — Equals (ЛР 4)
        public int CompareTo(Money other) => Kopecks.CompareTo(other.Kopecks);

        // вывод вместо operator<< (в C# перегрузка operator<< невозможна)
        public override string ToString() => $"{Kopecks / 100},{Kopecks % 100:D2} руб.";
    }
}
