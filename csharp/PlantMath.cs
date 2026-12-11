using System;

namespace Incinerator
{
    /// <summary>
    /// ЛР 6: ОБОБЩЁННЫЙ МЕТОД с ограничением типа (аналог шаблонной функции с концептом из ч. 1).
    /// Ограничение в C# проверяется при компиляции ПО ОГРАНИЧЕНИЮ (where), а не по каждому
    /// конкретному типу, как шаблон C++: внутри обобщённого метода доступны только члены ограничения.
    /// INumber&lt;T&gt; требует .NET 7 и новее; проект на .NET Framework 4.7.2, поэтому ограничение:
    /// struct (значимый тип) + IComparable&lt;T&gt; (умеет сравниваться — CompareTo из ЛР 5).
    /// </summary>
    public static class PlantMath
    {
        // Одна формула «доля, %», а типы разные: массы отходов — double, счётчики партий — int.
        // В отличие от шаблона C++ Share(3, 12.0) здесь СКОМПИЛИРУЕТСЯ: вывод типа C#
        // выбирает общий тип аргументов (double). Вызов с недопустимым типом отклоняется при компиляции.
        public static double Share<T>(T part, T whole) where T : struct, IComparable<T>
        {
            if (whole.CompareTo(default(T)) == 0)
            {
                throw new ArgumentException("Share: whole == 0", nameof(whole));
            }
            return 100.0 * Convert.ToDouble(part) / Convert.ToDouble(whole);
        }
    }
}
