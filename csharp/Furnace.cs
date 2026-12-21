using System;
using System.Collections.Generic;

namespace Incinerator
{
    public class Furnace
    {
        public const int MaxSensors = 8;

        // верхний предел температуры печи (правило предметной области)
        public const double MaxTemperature = 1200.0;

        // Композиция: список закрыт, датчики создаются внутри печи и наружу не отдаются
        private readonly List<BaseSensor> _sensors = new List<BaseSensor>();

        public int Id { get; }
        public string Name { get; }
        public FurnaceState State { get; private set; } = FurnaceState.Idle;
        public double Temperature { get; private set; } = 20.0;
        public int SensorCount => _sensors.Count;

        // ОБЪЕКТ ПОВЕДЕНИЯ. Свойство Policy/ProcessingPolicy: печь делегирует решение «можно ли обрабатывать».
        // Две реализации: StandardProcessingPolicy / MaintenanceProcessingPolicy.
        // СТАТИЧЕСКОЕ конфигурирование — задаётся в конструкторе; ДИНАМИЧЕСКОЕ — присваивание во время работы.
        public IFurnaceProcessingPolicy ProcessingPolicy { get; set; }

        public Furnace(int id, string name)
        {
            Id = id;
            Name = name;
            ProcessingPolicy = new StandardProcessingPolicy();   // статическое конфигурирование по умолчанию
            Console.WriteLine($"[Печь] создана: {Name} (id={Id})");
        }

        public void AddSensor(SensorType type, double initialValue)
        {
            // ЛР 5: проверка правила ЛР 2 «не более MaxSensors датчиков».
            // Было: сообщение + тихий отказ. Стало: исключение. Проверка ДО изменения состояния.
            if (_sensors.Count >= MaxSensors)
            {
                throw new SensorLimitReachedException(MaxSensors);
            }
            // композиция + наследование: печь создаёт нужного НАСЛЕДНИКА; хранится как BaseSensor
            BaseSensor sensor;
            switch (type)
            {
                case SensorType.Temperature:
                    sensor = new TemperatureSensor("temperature", initialValue);
                    break;
                case SensorType.AirFlow:
                    sensor = new AirFlowSensor("airflow", initialValue);
                    break;
                case SensorType.SteamPressure:
                    sensor = new SteamPressureSensor("steam-pressure", initialValue);
                    break;
                default:
                    // ЛР 5: неизвестное значение enum — не молчаливый отказ, а исключение
                    throw new ArgumentOutOfRangeException(nameof(type));
            }
            _sensors.Add(sensor);
        }

        public void UpdateTemperature(double value)
        {
            // ЛР 5: проверка правила ЛР 2 «температура печи не выше MaxTemperature».
            // Было: сообщение + тихий отказ. Стало: исключение. Проверка ДО изменения состояния.
            if (value > MaxTemperature)
            {
                throw new TemperatureLimitExceededException(value, MaxTemperature);
            }
            Temperature = value;
        }

        public void SetState(FurnaceState state) => State = state;

        // ---- ЛР 6: ПЕРЕГРУЗКА МЕТОДОВ (не конструкторов, они уже были в ЛР 2 и ЛР 4) ----
        // Одно действие «найти датчик», три версии: по виду, по инвентарному номеру, по имени.
        // Версии различаются типами параметров; тип возвращаемого значения в выборе не участвует.
        // Версию выбирает компилятор по типу аргумента ещё до запуска — статический полиморфизм.
        public BaseSensor FindSensor(SensorType type)
        {
            foreach (BaseSensor sensor in _sensors)
            {
                if (sensor.Type == type) return sensor;
            }
            return null;
        }

        public BaseSensor FindSensor(int inventoryNumber)
        {
            foreach (BaseSensor sensor in _sensors)
            {
                if (sensor.InventoryNumber == inventoryNumber) return sensor;
            }
            return null;
        }

        public BaseSensor FindSensor(string name)
        {
            foreach (BaseSensor sensor in _sensors)
            {
                if (sensor.Name == name) return sensor;
            }
            return null;
        }

        // ЛР 6: internal — ближайший аналог «доступа для своих» (в C++ для этого friend).
        // Член виден любому коду ЭТОЙ сборки (проекта), но не коду других сборок.
        // Отличия от friend: internal открывает доступ не одной функции, а всей сборке целиком;
        // объявляется на самом члене, а не в чужом классе; «сделать себя другом» извне нельзя и здесь.
        internal string DescribeForAudit() => $"{Name} (id={Id}): датчиков {SensorCount}";

        // ЧИСТАЯ ПРОВЕРКА (без вывода): можно ли сейчас обрабатывать партию.
        // Решение принимает ОБЪЕКТ ПОВЕДЕНИЯ ProcessingPolicy, печь его не знает.
        // Нарушение правила сообщается исключением вызывающему коду (см. Batch.StartProcessing).
        public bool CanProcess() => ProcessingPolicy != null && ProcessingPolicy.AllowsProcessing(this);

        public override string ToString() =>
            $"{Name} (id={Id}): {State}, {Temperature} °C, датчиков: {SensorCount}";
    }
}