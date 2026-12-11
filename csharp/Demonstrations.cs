using System;
using System.Runtime.CompilerServices;

namespace Incinerator
{
    public static class Demonstrations
    {
        public static void Composition()
        {
            Console.WriteLine("1. Композиция: печь сама создаёт датчики");
            var furnace = new Furnace(1, "Furnace-A");
            furnace.AddSensor(SensorType.Temperature, 800.0);
            furnace.AddSensor(SensorType.AirFlow, 120.0);
            furnace.SetState(FurnaceState.Running);
            furnace.UpdateTemperature(850.0);
            Console.WriteLine(furnace);
            Console.WriteLine();
        }

        public static void Aggregation()
        {
            Console.WriteLine("2. Агрегация: партия использует внешнюю печь");
            var shared = new Furnace(2, "Furnace-B");
            shared.SetState(FurnaceState.Running);

            var batch = new Batch(100, "household");
            batch.AssignFurnace(shared);
            batch.StartProcessing();
            batch.Close();
            Console.WriteLine(batch);

            batch = null;
            shared.UpdateTemperature(900.0);
            Console.WriteLine($"Печь после партии: {shared}");
            Console.WriteLine();
        }

        public static void RuleCheck()
        {
            Console.WriteLine("3. Проверка правила: нельзя обрабатывать в простаивающей печи");
            var furnace = new Furnace(3, "Furnace-C");
            var batch = new Batch(101, "industrial");
            batch.AssignFurnace(furnace);
            // ЛР 5: раньше CanProcess печатал сообщение + false и партия молча отказывалась;
            // теперь StartProcessing БРОСАЕТ FurnaceNotRunningException — перехватываем там, где понятно, что делать.
            try
            {
                batch.StartProcessing();
            }
            catch (FurnaceNotRunningException e)
            {
                Console.WriteLine("перехвачено FurnaceNotRunningException: " + e.Message);
            }
            Console.WriteLine(batch);
            Console.WriteLine();
        }

        public static void ReferencesAndCopies()
        {
            Console.WriteLine("4.1. Ссылки: присваивание копирует ссылку, а не объект");
            var first = new Furnace(4, "Ref-Furnace");
            Furnace second = first;
            second.SetState(FurnaceState.Running);
            Console.WriteLine($"first:  {first}");
            Console.WriteLine($"first == second: {first == second}");

            Console.WriteLine("\n4.2. Структура: присваивание копирует значение");
            var a = new SensorReading { Value = 850.0, Unit = "C" };
            SensorReading b = a;
            b.Value = 999.0;
            Console.WriteLine($"a.Value = {a.Value}, b.Value = {b.Value}");
            Console.WriteLine();
        }

        public static void ResourceRelease()
        {
            Console.WriteLine("5. Освобождение ресурса через using");
            using (var log = new OperationLog("Журнал печи"))
            {
                log.Write("партия 100 принята");
                log.Write("партия 100 закрыта");
            }
            Console.WriteLine("вышли из блока using: Dispose уже вызван\n");
        }

        public static void GarbageCollection()
        {
            Console.WriteLine("6. Сборщик мусора");
            WeakReference watcher = CreateTemporaryFurnace();
            Console.WriteLine($"до сборки мусора, объект жив: {watcher.IsAlive}");

            GC.Collect();
            GC.WaitForPendingFinalizers();
            GC.Collect();
            Console.WriteLine($"после сборки мусора, объект жив: {watcher.IsAlive}");
            Console.WriteLine();
        }

        [MethodImpl(MethodImplOptions.NoInlining)]
        private static WeakReference CreateTemporaryFurnace()
        {
            var temp = new Furnace(9, "Temp-Furnace");
            return new WeakReference(temp);
        }
    }
}