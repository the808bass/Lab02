using System;
using System.Collections.Generic;

// using static — члены типа без имени класса:
using static System.Math;
// псевдоним типа (alias), не только using System;:
using SensorList = System.Collections.Generic.List<Incinerator.BaseSensor>;

namespace Incinerator
{
    /// <summary>Демонстрация ЛР 4 части 2 на C#.</summary>
    public static class Lab4Demonstrations
    {
        public static void Run()
        {
            Section("C# 1. abstract + derived, : base(...)");
            // var bad = new BaseSensor("x", 1.0); // НЕ КОМПИЛИРУЕТСЯ: абстрактный класс
            var temp = new TemperatureSensor("oven-temp", 850.0, 900.0); // : base(name, value)
            var air = new AirFlowSensor("air", 120.0, "duct-7");         // : base(...)
            var steam = new SteamPressureSensor("steam", 12.0, 10.0);    // : base(...)
            Console.WriteLine("temp:   " + temp.Describe());
            Console.WriteLine("air:    " + air.Describe());
            Console.WriteLine("steam:  " + steam.Describe());
            // sealed-класс SteamPressureSensor: от него нельзя наследоваться.

            Section("C# 2. override + base.Method() / без него; sealed");
            Console.WriteLine("TemperatureSensor (WITH base.Describe()): " + temp.Describe());
            Console.WriteLine("AirFlowSensor (WITHOUT base call):        " + air.Describe());

            Section("C# 3. protected");
            // temp._value; // НЕ КОМПИЛИРУЕТСЯ снаружи: _value protected, скрыт от внешнего кода
            Console.WriteLine("outside uses public Value: " + temp.Value + ", IsOverheating=" + temp.IsOverheating);

            Section("C# 4. shallow (MemberwiseClone) vs deep (copy ctor)");
            // поверхностная копия
            var shallowOriginal = new TemperatureSensor("shallow", 100.0);
            var shallowCopy = shallowOriginal.ShallowCopy();            // MemberwiseClone()
            Console.WriteLine("shallow: same Calibration reference? " +
                ReferenceEquals(shallowOriginal.Calibration, shallowCopy.Calibration));
            // поля-значения скопированы; ссылочные поля (Calibration) указывают на тот же объект
            shallowCopy.Calibration.Scale = 3.0;                        // меняем через копию...
            Console.WriteLine("after change via shallow copy, original scale=" + shallowOriginal.Calibration.Scale);

            // глубокая копия
            var deepOriginal = new TemperatureSensor("deep", 100.0);
            var deepCopy = deepOriginal.DeepCopy();                     // copy ctor + своя Calibration
            Console.WriteLine("deep: different Calibration reference? " +
                !ReferenceEquals(deepOriginal.Calibration, deepCopy.Calibration));

            // Clone через базовый тип (неизвестно, какой наследник)
            BaseSensor poly = new AirFlowSensor("poly-air", 50.0, "duct-x");
            BaseSensor twin = poly.Clone();
            Console.WriteLine("Clone kept type: " + twin.GetType().Name + " -> " + twin.Describe());

            Section("C# 5. this");
            temp.Rename("renamed-temp");          // this.Name = name
            temp.ReportSelf();                    // PrintSensorDetails(this)
            // this(...) в конструкторе; this в Equals (ReferenceEquals(this, obj)) — см. BaseSensor
            Console.WriteLine("name after rename: " + temp.Name);

            Section("C# 6. static field + static method");
            Console.WriteLine("BaseSensor.TotalCreated=" + BaseSensor.TotalCreated);   // static
            Console.WriteLine("NextInventoryNumber()=" + BaseSensor.NextInventoryNumber()); // static method

            Section("C# 7. Equals + GetHashCode (by content)");
            var b1 = new TemperatureSensor("temp", 100.0, 900.0);
            var b2 = new TemperatureSensor("temp", 100.0, 900.0); // разные объекты, одинаковое содержимое
            Console.WriteLine("ReferenceEquals: " + ReferenceEquals(b1, b2));     // false
            Console.WriteLine("Equals: " + b1.Equals(b2));                        // true (по содержимому)
            Console.WriteLine("hash equal: " + (b1.GetHashCode() == b2.GetHashCode()));
            var set = new HashSet<BaseSensor> { b1 };
            Console.WriteLine("HashSet contains equal copy: " + set.Contains(b2));

            Section("C# 8. polymorphic list + Clone");
            var sensors = new SensorList   // псевдоним типа
            {
                new TemperatureSensor("arr-temp", 820.0, 900.0),
                new AirFlowSensor("arr-air", 150.0, "duct-1"),
                new SteamPressureSensor("arr-steam", 11.0, 10.0),
            };
            foreach (BaseSensor sensor in sensors)
            {
                Console.WriteLine("  " + sensor.Describe());
            }
            foreach (BaseSensor sensor in sensors)
            {
                BaseSensor clone = sensor.Clone();
                Console.WriteLine("  clone " + clone.GetType().Name + " -> " + clone.Describe());
            }

            Section("C# 9. using static System.Math");
            int overdue = 3;
            Console.WriteLine("Max(0, overdue)=" + Max(0, overdue)); // Math.Max без имени класса
            Console.WriteLine("Round(2.5)=" + Round(2.5));

            Section("C# 10. no C++-style destructors / rule-of-five");
            Console.WriteLine("C#: нет деструктора-finalizer как в C++; память — сборщик мусора (GC).");
            Console.WriteLine("C#: нет конструктора перемещения; поверхностное копирование — MemberwiseClone; глубокое — copy ctor.");
        }

        private static void Section(string title) => Console.WriteLine("\n=== " + title + " ===");
    }
}
