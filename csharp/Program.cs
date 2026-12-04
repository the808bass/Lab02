using System;
using System.Text;

namespace Incinerator
{
    public static class Program
    {
        public static void Main()
        {
            Console.OutputEncoding = Encoding.UTF8;

            Demonstrations.Composition();
            Demonstrations.Aggregation();
            Demonstrations.RuleCheck();
            Demonstrations.ReferencesAndCopies();
            Demonstrations.ResourceRelease();
            Demonstrations.GarbageCollection();

            // Лабораторная работа 4: наследование
            Lab4Demonstrations.Run();

            // Лабораторная работа 5: полиморфизм
            Lab5Demonstrations.Run();

            Console.WriteLine("конец программы");
        }
    }
}