using System;
using System.Collections.Generic;
using System.Linq;

namespace Incinerator
{
    /// <summary>Демонстрация ЛР 7 части 2 на C#: коллекции, LINQ и лямбда-функции.</summary>
    public static class Lab7Demonstrations
    {
        public static void Run()
        {
            Section("C# ЛР7.1. Коллекции: массив, List, LinkedList, SortedDictionary");
            // массив T[]: плата за тонну по классу отходов — три значения, ВСЕГДА три (std::array)
            var tonFee = new Money[] { Money.OfRubles(250, 50), Money.OfRubles(400), Money.OfRubles(550) };
            Console.WriteLine("fee for industrial ton: " + tonFee[1]);

            // List<BaseSensor>: объекты БАЗОВОГО и ПРОИЗВОДНОГО классов кладутся напрямую —
            // коллекции .NET хранят ССЫЛКИ, умные указатели не нужны (аналог std::vector<unique_ptr<BaseSensor>>)
            var sensors = new List<BaseSensor>
            {
                new TemperatureSensor("list-temp", 820.0, 900.0),
                new AirFlowSensor("list-air", 150.0, "duct-1"),
                new SteamPressureSensor("list-steam", 11.0, 10.0),
            };
            foreach (BaseSensor sensor in sensors)
            {
                Console.WriteLine("  " + sensor);     // ToString -> Describe (ЛР 3)
            }

            // LinkedList<string>: очередь партий — встают в конец, уходят из середины (std::list)
            var batchQueue = new LinkedList<string>(new[] { "household-100", "industrial-200", "household-101" });
            batchQueue.AddLast("medical-300");
            batchQueue.Remove("household-101");       // из середины
            Console.WriteLine("batch queue: " + string.Join(" ", batchQueue));

            // SortedDictionary<int, Money>: справочник по ключу, обход по ПОРЯДКУ ключей (std::map)
            var furnaceFees = new SortedDictionary<int, Money>
            {
                { 2, Money.OfRubles(400) },
                { 1, Money.OfRubles(250, 50) },
            };
            furnaceFees[1] += Money.OfRubles(120);            // ключ есть — прибавили
            if (!furnaceFees.ContainsKey(3))                  // проверка без создания (contains/find)
            {
                furnaceFees[3] = Money.OfRubles(90, 50);      // ключа не было — создали
            }
            foreach (KeyValuePair<int, Money> pair in furnaceFees)
            {
                Console.WriteLine("  furnace #" + pair.Key + ": " + pair.Value);
            }

            Section("C# ЛР7.2. ArraySegment — «окно» на часть массива (аналог std::span)");
            // std::span на .NET Framework недоступен без пакета System.Memory; стандартное
            // «окно» в .NET Framework — ArraySegment<T>: указатель на начало и длина,
            // ничего не копирует и не владеет. Одна функция принимает массив и его часть.
            var fees = new Money[] { Money.OfRubles(250, 50), Money.OfRubles(120), Money.OfRubles(90, 50), Money.OfRubles(400) };
            Console.WriteLine("Sum(fees) = " + Sum(new ArraySegment<Money>(fees)));
            Console.WriteLine("Sum(first 2) = " + Sum(new ArraySegment<Money>(fees, 0, 2)));

            Section("C# ЛР7.3. Алгоритмы-аналоги: методы коллекций и LINQ");
            var entries = new List<ProcessingEntry>
            {
                new ProcessingEntry("Иванов",   "household",   0, true),
                new ProcessingEntry("Петров",   "industrial", 12, false),
                new ProcessingEntry("Сидорова", "medical",    40, false),
                new ProcessingEntry("Козлов",   "industrial",  2, false),
            };

            // sort: правило сравнения — лямбда-компаратор (List.Sort, аналог std::ranges::sort)
            entries.Sort((left, right) => left.DowntimeMinutes - right.DowntimeMinutes);
            Console.WriteLine("sorted by downtime: " + string.Join(" ", entries));

            // min/max_element: MaxBy/MinBy появились в .NET 6; на .NET Framework 4.7.2 —
            // OrderBy + First/Last (аналогично min/max по проекции)
            var byDowntime = entries.OrderBy(entry => entry.DowntimeMinutes).ToList();
            Console.WriteLine("shortest downtime: " + byDowntime.First());
            Console.WriteLine("longest downtime: " + byDowntime.Last());

            // find_if -> Find (первая незакрытая запись с простоем > 10 минут)
            var firstBig = entries.Find(entry => entry.DowntimeMinutes > 10 && !entry.Closed);
            Console.WriteLine("first big open downtime: " + firstBig);

            // copy_if -> Where(...).ToList(); copy -> ToList()
            var openEntries = entries.Where(entry => !entry.Closed).ToList();
            Console.WriteLine("open entries copied: " + openEntries.Count);
            var archive = entries.ToList();
            Console.WriteLine("archive copied: " + archive.Count);

            // remove_if + erase -> RemoveAll (одной функцией, аналог std::erase_if)
            entries.RemoveAll(entry => entry.Closed);
            Console.WriteLine("after RemoveAll: " + entries.Count + " (закрытые убраны)");

            // transform -> Select(...).ToArray(): штраф за минуту простоя (Money * int из ЛР 6)
            var fines = entries.Select(entry => Money.OfRubles(10) * entry.DowntimeMinutes).ToArray();
            Console.WriteLine("total fines: " + Sum(new ArraySegment<Money>(fines)));

            // any_of -> Any: есть ли простой дольше 30 минут
            Console.WriteLine("repair needed: " + entries.Any(entry => entry.DowntimeMinutes > 30));

            // ленивое представление: Where+Select БЕЗ ToList — вычисляется при обходе
            // (аналог views::filter | views::transform)
            var longDowntimeNames = entries
                .Where(entry => entry.DowntimeMinutes > 10)
                .Select(entry => entry.OperatorName);
            Console.Write("operators with downtime > 10:");
            foreach (string name in longDowntimeNames)
            {
                Console.Write(" " + name);
            }
            Console.WriteLine();

            Section("C# ЛР7.4. Вместо std::variant: abstract class + sealed + switch");
            // У способа оплаты свои данные. sealed-наследники + pattern matching в switch:
            // обработан каждый вариант. Аналог std::visit из ч. 1 (там проверка полнее:
            // забытый вариант variant-а не скомпилируется; здесь добавлена ветка default).
            var payments = new Payment[]
            {
                new CashPayment(Money.OfRubles(120)),
                new CardPayment(Money.OfRubles(400), "4421"),
                new Waiver("внутренний заказ"),
            };
            foreach (Payment payment in payments)
            {
                Console.WriteLine(PaymentDescribe.Describe(payment));
            }

            Section("C# ЛР7.5. Захват переменной: лямбда видит её изменение");
            // В C# лямбда захватывает САМУ переменную (как [&] в C++, но без риска повиснуть:
            // переменная живёт, пока жива лямбда). В Java захватывается КОПИЯ «эффективно
            // финальной» переменной — изменить её после создания лямбды нельзя (не скомпилируется).
            int limit = 10;
            Func<ProcessingEntry, bool> isOver = entry => entry.DowntimeMinutes > limit;
            limit = 30;     // переменная изменилась ПОСЛЕ создания лямбды
            Console.WriteLine("count isOver (сравнивает с 30): " + entries.Count(isOver));

            // захват this в C# — неявный: лямбда в методе класса видит закрытое поле объекта
            // (аналог [this] из ч. 1, ShiftJournal::CountOverGrace)
            var journal = new ShiftJournal();
            journal.AddEntry(new ProcessingEntry("Иванов",   "household",   2, true));
            journal.AddEntry(new ProcessingEntry("Петров",   "industrial", 12, false));
            journal.AddEntry(new ProcessingEntry("Сидорова", "medical",    40, false));
            Console.WriteLine("over grace minutes: " + journal.CountOverGrace());

            Section("C# ЛР7.6. Func<int, Money> в поле; обобщённый метод вместо обобщённой лямбды");
            // поле-делегат Func<int, Money>: поведение задаётся лямбдой и заменяется другой —
            // по выводу видна смена (аналог std::function в поле из ч. 1)
            var calculator = new DowntimeFineCalculator(minutes => Money.OfRubles(10) * minutes);
            Console.WriteLine("FineFor(12) = " + calculator.FineFor(12));           // 120,00
            // льготный тариф: 5 руб. за минуту, но не больше 100 руб.
            calculator.SetPolicy(minutes =>
            {
                var fine = Money.OfRubles(5) * minutes;
                return fine > Money.OfRubles(100) ? Money.OfRubles(100) : fine;
            });
            Console.WriteLine("FineFor(12) = " + calculator.FineFor(12));           // 60,00
            Console.WriteLine("FineFor(40) = " + calculator.FineFor(40));           // 100,00 — потолок

            // Обобщённых лямбд в C# нет: у лямбды один конкретный тип параметра.
            // Вместо неё — обобщённый метод PrintAll<T> (аналог printAll с auto из ч. 1).
            PrintAll(fines);          // Money[]
            PrintAll(batchQueue);     // LinkedList<string>

            Console.WriteLine("конец демонстраций ЛР 7");
        }

        private static Money Sum(ArraySegment<Money> amounts)
        {
            Money sum = default;                        // default(Money) = 0 копеек
            foreach (Money amount in amounts)
            {
                sum += amount;                          // operator+= нет — используем + (a = a + b)
            }
            return sum;
        }

        // обобщённый метод вместо обобщённой лямбды (в C# у лямбды один конкретный тип)
        private static void PrintAll<T>(IEnumerable<T> items)
        {
            foreach (T item in items)
            {
                Console.Write(item + "; ");
            }
            Console.WriteLine();
        }

        private static void Section(string title) => Console.WriteLine("\n=== " + title + " ===");
    }
}
