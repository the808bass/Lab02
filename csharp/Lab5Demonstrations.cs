using System;
using System.Collections.Generic;

namespace Incinerator
{
    /// <summary>Демонстрация ЛР 5 части 2 на C#: полиморфизм.</summary>
    public static class Lab5Demonstrations
    {
        public static void Run()
        {
            Section("C# ЛР5.1. Интерфейс IAlarmCapable + работа через интерфейс");
            // interface; имя по маске I*; только контракт, без полей и реализации.
            // Реализуют ДВА класса: TemperatureSensor и SteamPressureSensor. AirFlowSensor — нет.
            var temp = new TemperatureSensor("oven-temp", 850.0, 800.0);   // перегрет -> тревога
            var steam = new SteamPressureSensor("boiler-steam", 9.0, 10.0); // давление ок -> норма

            Console.WriteLine("-- вызовы через интерфейс IAlarmCapable (конкретные классы неизвестны):");
            Console.WriteLine("TemperatureSensor:");
            ReportAlarm(temp);                    // метод работает через интерфейс
            Console.WriteLine("SteamPressureSensor:");
            ReportAlarm(steam);

            // множественное наследование в C#: class X : BaseSensor, IAlarmCapable (один класс + сколько угодно интерфейсов)
            BaseSensor asSensor = temp;                          // та же переменная...
            IAlarmCapable asAlarm = temp;                        // ...через другой интерфейс
            Console.WriteLine("through BaseSensor Describe(): " + asSensor.Describe());
            Console.WriteLine("through IAlarmCapable IsAlarmActive: " + asAlarm.IsAlarmActive);

            Section("C# ЛР5.2. Раннее и позднее связывание: new против override");
            // В C# метод виртуален, только если объявлен virtual. Скрытие словом new != переопределение override.
            BaseSensor baseRef = temp;

            Console.WriteLine("GetKind (hidden with NEW, NOT virtual):");
            Console.WriteLine("  baseRef.GetKind()  -> " + baseRef.GetKind()
                + "   [РАННЕЕ связывание: BaseSensor.GetKind, по статическому типу]");
            Console.WriteLine("  temp.GetKind()     -> " + temp.GetKind()
                + "   [скрытие hiding: TemperatureSensor.GetKind (new), не override]");

            Console.WriteLine("Describe (VIRTUAL + override):");
            Console.WriteLine("  baseRef.Describe() -> " + baseRef.Describe()
                + "\n   [ПОЗДНЕЕ связывание: TemperatureSensor.Describe, по настоящему типу]");
            Console.WriteLine("  temp.Describe()    -> " + temp.Describe());

            Section("C# ЛР5.3. Проверка типа во время выполнения: is и as");
            var sensors = new List<BaseSensor>
            {
                new TemperatureSensor("temp", 850.0, 800.0),
                new AirFlowSensor("air", 150.0, "duct-1"),     // НЕ IAlarmCapable
                new SteamPressureSensor("steam", 11.0, 10.0),
            };

            Console.WriteLine("-- отбор для аварийного списка только тех, кто реализует IAlarmCapable:");
            foreach (BaseSensor item in sensors)
            {
                // is: реализует ли объект интерфейс + сопоставление с образцом (C# 7)
                if (item is IAlarmCapable alarm)
                {
                    Console.WriteLine("  " + item.Name + ": реализует IAlarmCapable, IsAlarmActive=" + alarm.IsAlarmActive);
                }
                else
                {
                    Console.WriteLine("  " + item.Name + ": НЕ реализует IAlarmCapable, пропуск");
                }
            }

            // as: возвращает null, если не реализует (без исключения); проверять на null
            var maybeAlarm = sensors[1] as IAlarmCapable;        // AirFlowSensor -> null
            Console.WriteLine("  sensors[1] as IAlarmCapable == null: " + (maybeAlarm == null));
            // и обратный is-тест на конкретный класс:
            Console.WriteLine("  sensors[1] is AirFlowSensor: " + (sensors[1] is AirFlowSensor));
            Console.WriteLine("  (длинная цепочка if-температура/else-if-давление/else-if-... — признак, что нужен виртуальный метод)");

            Section("C# ЛР5.4. Стандартный интерфейс IComparable");
            // Реализуем IComparable<BaseSensor>; упорядочивание по Name. Array.Sort знает только об IComparable.
            var byName = new BaseSensor[]
            {
                new AirFlowSensor("steam-x", 1.0),
                new TemperatureSensor("alpha", 1.0, 900.0),
                new SteamPressureSensor("omega", 1.0, 10.0),
            };
            Console.WriteLine("before sort: " + string.Join(", ", Names(byName)));
            Array.Sort(byName);                                  // использует CompareTo
            Console.WriteLine("after Array.Sort: " + string.Join(", ", Names(byName)));

            Section("C# ЛР5.5. Конфигурирование объекта поведения");
            // Поле ProcessingPolicy (интерфейс IFurnaceProcessingPolicy); две реализации; печь не меняется.
            var furnace = new Furnace(7, "Policy-Furnace");
            furnace.SetState(FurnaceState.Idle);                 // печь ПРОСТАИВАЕТ

            Console.WriteLine("state=Idle");
            Console.WriteLine("-- статическое конфигурирование по умолчанию: объект поведения задан в конструкторе");
            Console.WriteLine("  policy: " + furnace.ProcessingPolicy.DescribePolicy());
            Console.WriteLine("  CanProcess()=" + furnace.CanProcess());

            Console.WriteLine("-- ДИНАМИЧЕСКОЕ конфигурирование: заменяем объект поведения во время работы");
            furnace.ProcessingPolicy = new MaintenanceProcessingPolicy();   // свойство Policy
            Console.WriteLine("  policy: " + furnace.ProcessingPolicy.DescribePolicy());
            Console.WriteLine("  CanProcess()=" + furnace.CanProcess() + "   [поведение изменилось, сама печь не менялась]");

            var batchFurnace = new Furnace(8, "Batch-Furnace");
            batchFurnace.SetState(FurnaceState.Idle);
            var batch = new Batch(200, "household");
            batch.AssignFurnace(batchFurnace);

            Console.WriteLine("-- партия на простаивающей печи, обычная политика:");
            try
            {
                batch.StartProcessing();
                Console.WriteLine("  запущена");
            }
            catch (FurnaceNotRunningException e)
            {
                Console.WriteLine("  перехвачено FurnaceNotRunningException: " + e.Message);
            }

            Console.WriteLine("-- та же печь, партия, но объект поведения заменён на MaintenanceProcessingPolicy:");
            batchFurnace.ProcessingPolicy = new MaintenanceProcessingPolicy();
            try
            {
                batch.StartProcessing();
                Console.WriteLine("  запущена [поведение изменилось подстановкой объекта поведения]");
            }
            catch (FurnaceNotRunningException e)
            {
                Console.WriteLine("  перехвачено FurnaceNotRunningException: " + e.Message);
            }

            Section("C# ЛР5.6. Исключения предметной области + finally");
            // Проверки правил ЛР 2, раньше выводившие сообщение или молча отказывавшие, теперь бросают исключение.
            // Собственное дерево: DomainException : Exception. Обработчики catch от ЧАСТНОГО типа к ОБЩЕМУ.
            // Нет пустых catch и нет catch (Exception e) «на всякий случай». Исключения только для нарушений правил.
            var sensor = new TemperatureSensor("exc-temp", 100.0, 900.0);

            Console.WriteLine("-- успешное действие + finally выполняется при любом исходе:");
            try
            {
                sensor.TakeReading(250.0);                       // проверка пройдена
                Console.WriteLine("  TakeReading(250) ок, Value=" + sensor.Value);
            }
            catch (InvalidReadingException e)                    // частный тип — первым
            {
                Console.WriteLine("  перехвачено InvalidReadingException: " + e.Message);
            }
            catch (DomainException e)                            // общий доменный — следом
            {
                Console.WriteLine("  перехвачено DomainException: " + e.Message);
            }
            finally
            {
                // finally выполняется И после успешного блока, И после исключения.
                // (C++ его нет — ту же задачу решает деструктор; освобождение ресурсов отдельно — using.)
                Console.WriteLine("  finally: выполняется всегда (после успеха и после исключения)");
            }

            Console.WriteLine("-- нарушение правила «показание не может быть отрицательным» (правило ЛР 2):");
            try
            {
                sensor.TakeReading(-5.0);                        // БРОСАЕТ InvalidReadingException
                Console.WriteLine("  недостижимо");
            }
            catch (InvalidReadingException e)
            {
                Console.WriteLine("  перехвачено InvalidReadingException: " + e.Message
                    + "; Value сохранилось=" + sensor.Value + " (строгая гарантия)");
            }
            catch (DomainException e)
            {
                Console.WriteLine("  перехвачено DomainException: " + e.Message);
            }
            finally
            {
                Console.WriteLine("  finally: выполняется всегда (после успеха и после исключения)");
            }

            Console.WriteLine("-- нарушение правила «null-калибровка не допускается» (правило ЛР 2):");
            try
            {
                sensor.SetCalibration(null);                     // БРОСАЕТ NullCalibrationException
            }
            catch (NullCalibrationException e)
            {
                Console.WriteLine("  перехвачено NullCalibrationException: " + e.Message);
            }

            Console.WriteLine("-- нарушение правила «температура печи не выше 1200» (правило ЛР 2):");
            var hot = new Furnace(9, "Hot-Furnace");
            try
            {
                hot.UpdateTemperature(1500.0);                   // БРОСАЕТ TemperatureLimitExceededException
            }
            catch (TemperatureLimitExceededException e)
            {
                Console.WriteLine("  перехвачено TemperatureLimitExceededException: " + e.Message);
            }

            Console.WriteLine("-- нарушение правила «не более MaxSensors датчиков» (правило ЛР 2):");
            var small = new Furnace(10, "Small-Furnace");
            try
            {
                for (int i = 0; i < Furnace.MaxSensors + 1; i++)
                {
                    small.AddSensor(SensorType.Temperature, 0.0); // на последнем БРОСАЕТ SensorLimitReachedException
                }
            }
            catch (SensorLimitReachedException e)
            {
                Console.WriteLine("  перехвачено SensorLimitReachedException: " + e.Message
                    + "; датчиков всё равно " + small.SensorCount);
            }

            Console.WriteLine("-- нарушение правила «Close только из состояния обработки» (правило ЛР 2):");
            var batchFurnace2 = new Furnace(11, "Batch-Furnace");
            batchFurnace2.SetState(FurnaceState.Running);
            var batch2 = new Batch(300, "industrial");
            batch2.AssignFurnace(batchFurnace2);
            try
            {
                batch2.Close();                                  // ещё НЕ в обработке -> БРОСАЕТ InvalidBatchStateException
            }
            catch (InvalidBatchStateException e)
            {
                Console.WriteLine("  перехвачено InvalidBatchStateException: " + e.Message);
            }

            Console.WriteLine("-- партия без назначенной печи -> NoFurnaceAssignedException:");
            var orphan = new Batch(301, "household");
            try
            {
                orphan.StartProcessing();
            }
            catch (NoFurnaceAssignedException e)
            {
                Console.WriteLine("  перехвачено NoFurnaceAssignedException: " + e.Message);
            }
        }

        // метод работает через ИНТЕРФЕЙС, не зная конкретных классов
        private static void ReportAlarm(IAlarmCapable source)
        {
            if (source.IsAlarmActive)
            {
                Console.WriteLine("  ТРЕВОГА: " + source.GetAlarmMessage());
            }
            else
            {
                Console.WriteLine("  норма: тревоги нет");
            }
        }

        private static IEnumerable<string> Names(BaseSensor[] sensors)
        {
            var names = new List<string>();
            foreach (var s in sensors) names.Add(s.Name);
            return names;
        }

        private static void Section(string title) => Console.WriteLine("\n=== " + title + " ===");
    }
}
