using System;
using System.Collections.Generic;

namespace Incinerator
{
    /// <summary>Демонстрация ЛР 6 части 2 на C#: статический полиморфизм.</summary>
    public static class Lab6Demonstrations
    {
        public static void Run()
        {
            Section("C# ЛР6.1. Перегрузка методов: Furnace.FindSensor");
            // ПЕРЕГРУЗКА — несколько методов с одним именем и разными параметрами.
            // Одно действие «найти датчик» — три версии: по виду, по инвентарному номеру, по имени.
            // Конструкторы уже перегружались в ЛР 2 и ЛР 4; здесь перегружены ОБЫЧНЫЕ методы.
            // Версию выбирает компилятор по типу аргумента ещё до запуска (статический полиморфизм);
            // тип возвращаемого значения в выборе не участвует — так же, как в C++.
            var furnace = new Furnace(12, "Find-Furnace");
            furnace.AddSensor(SensorType.Temperature, 850.0);
            furnace.AddSensor(SensorType.AirFlow, 150.0);
            furnace.AddSensor(SensorType.SteamPressure, 9.0);

            BaseSensor byType = furnace.FindSensor(SensorType.AirFlow);        // версия 1: enum
            Console.WriteLine("FindSensor(AirFlow) -> " + (byType != null ? byType.Describe() : "null"));

            int number = byType.InventoryNumber;
            BaseSensor byNumber = furnace.FindSensor(number);                  // версия 2: int
            Console.WriteLine("FindSensor(" + number + ") -> " + (byNumber != null ? byNumber.Describe() : "null"));

            BaseSensor byName = furnace.FindSensor("temperature");             // версия 3: строка
            Console.WriteLine("FindSensor(\"temperature\") -> " + (byName != null ? byName.Describe() : "null"));

            BaseSensor missing = furnace.FindSensor("no-such-sensor");
            Console.WriteLine("FindSensor(\"no-such-sensor\") -> " + (missing == null ? "null (датчика нет)" : "found"));

            Section("C# ЛР6.2. Операторы значимого класса Money (struct)");
            // struct — значимый тип: копируется целиком, как Money в C++. Операторы — статические методы.
            // == и != перегружаются ТОЛЬКО ПАРОЙ и опираются на Equals + GetHashCode (ЛР 4);
            // < и > тоже перегружаются парой; арифметические операторы создают НОВЫЙ объект.
            var fine = Money.OfRubles(10);                 // штраф 10 руб. в день за превышение выбросов
            var processingFee = Money.OfRubles(250, 50);   // плата за переработку 250 руб. 50 коп.
            var deposit = Money.OfRubles(1500, 25);        // залог 1500 руб. 25 коп.

            Money invoice = fine * 12 + processingFee;     // * и + — статические операторы: новый объект
            invoice += Money.OfRubles(0, 99);              // += выражается через + (a += b -> a = a + b)
            Console.WriteLine("invoice = fine * 12 + processingFee + 0.99 -> " + invoice);
            Console.WriteLine("5 * fine -> " + 5 * fine + "   [перегрузка (int, Money): работает и в обратном порядке]");
            Console.WriteLine("fine < processingFee: " + (fine < processingFee));
            Console.WriteLine("fine == Money.OfRubles(10): " + (fine == Money.OfRubles(10)));
            Console.WriteLine("fine != processingFee: " + (fine != processingFee));
            Console.WriteLine("fine.Equals(Money.OfRubles(10)): " + fine.Equals(Money.OfRubles(10))
                + "   [Equals согласован с ==]");
            Console.WriteLine("одинаковый GetHashCode у равных: "
                + (fine.GetHashCode() == Money.OfRubles(10).GetHashCode()));

            Section("C# ЛР6.3. Вместо дружественных функций: internal");
            // Друзей (friend) в C# нет. Ближайший аналог — модификатор internal: член виден
            // всем классам ЭТОЙ сборки (проекта). Отличия от friend: internal открывает доступ
            // не одной функции, а всей сборке; объявляется на самом члене, а не в чужом классе.
            // Вывод в поток в C# делается не operator<<, а переопределением ToString().
            Console.WriteLine("furnace.DescribeForAudit() [internal-член, вызывается из этой же сборки]: "
                + furnace.DescribeForAudit());
            Console.WriteLine("deposit.ToString() [аналог operator<<]: " + deposit);

            Section("C# ЛР6.4. Обобщённый метод с ограничением: PlantMath.Share<T>");
            // Одна формула «доля, %», а типы разные: массы — double, счётчики партий — int.
            // Ограничение where T : struct, IComparable<T> проверяется при компиляции по ограничению.
            // INumber<T> требует .NET 7+; проект на .NET Framework 4.7.2, поэтому IComparable<T>.
            Console.WriteLine("Share(12.5, 50.0) = " + PlantMath.Share(12.5, 50.0) + "%");
            Console.WriteLine("Share(7, 8) = " + PlantMath.Share(7, 8) + "%");
            Console.WriteLine("Share(3, 12.0) = " + PlantMath.Share(3, 12.0)
                + "%   [C# вывел T=double: общий тип аргументов; в C++ это не компилировалось]");
            // PlantMath.Share("3", "12");   // НЕ СКОМПИЛИРУЕТСЯ: string — ссылочный тип,
            //                               // ограничение where T : struct не выполнено (CS0453)

            Section("C# ЛР6.5. Обобщённый класс: SensorBench<T> where T : BaseSensor");
            // Ограничение — абстрактный класс ЛР 4. Add, Size, this[int], CountAlarmActive, ReleaseAll —
            // обычные члены; TakeAll<U> — ОБОБЩЁННЫЙ МЕТОД (свой параметр U помимо T).
            var tempBench = new SensorBench<TemperatureSensor>("temperature-bench");
            tempBench.Add(new TemperatureSensor("bench-temp-1", 20.0, 100.0));
            tempBench.Add(new TemperatureSensor("bench-temp-2", 150.0, 100.0));   // перегрет

            var airBench = new SensorBench<AirFlowSensor>("airflow-bench");
            airBench.Add(new AirFlowSensor("bench-air", 120.0, "duct-2"));

            Console.WriteLine("tempBench: size=" + tempBench.Size
                + ", alarmActive=" + tempBench.CountAlarmActive() + "   [bench-temp-2 перегрет]");
            Console.WriteLine("airBench: size=" + airBench.Size
                + ", alarmActive=" + airBench.CountAlarmActive()
                + "   [AirFlowSensor не реализует IAlarmCapable]");

            // индексатор возвращает T (= TemperatureSensor): метод наследника доступен без приведения
            Console.WriteLine("tempBench[0].WarningThreshold = " + tempBench[0].WarningThreshold);

            var allBench = new SensorBench<BaseSensor>("all-bench");
            allBench.TakeAll(tempBench);      // обобщённый метод: U = TemperatureSensor — наследник BaseSensor
            allBench.TakeAll(airBench);       // U = AirFlowSensor
            Console.WriteLine("after TakeAll: allBench size=" + allBench.Size
                + ", tempBench size=" + tempBench.Size + " (более узкие стенды опустели)");
            Console.WriteLine("allBench.CountAlarmActive()=" + allBench.CountAlarmActive());
            Console.WriteLine("allBench[0].Describe(): " + allBench[0].Describe());

            // var bad = new SensorBench<Calibration>("bad");   // НЕ СКОМПИЛИРУЕТСЯ: Calibration
            //                                                  // НЕ наследник BaseSensor (CS0311)
            // tempBench.TakeAll(allBench);                     // НЕ СКОМПИЛИРУЕТСЯ: U=BaseSensor
            //                                                  // НЕ наследник T=TemperatureSensor (CS0314)
        }

        private static void Section(string title) => Console.WriteLine("\n=== " + title + " ===");
    }
}
