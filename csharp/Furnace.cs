using System;
using System.Collections.Generic;

namespace Incinerator
{
    public class Furnace
    {
        public const int MaxSensors = 8;

        // Композиция: список закрыт, датчики создаются внутри печи и наружу не отдаются
        private readonly List<BaseSensor> _sensors = new List<BaseSensor>();

        public int Id { get; }
        public string Name { get; }
        public FurnaceState State { get; private set; } = FurnaceState.Idle;
        public double Temperature { get; private set; } = 20.0;
        public int SensorCount => _sensors.Count;

        public Furnace(int id, string name)
        {
            Id = id;
            Name = name;
            Console.WriteLine($"[Печь] создана: {Name} (id={Id})");
        }

        public void AddSensor(SensorType type, double initialValue)
        {
            if (_sensors.Count >= MaxSensors)
            {
                Console.WriteLine($"[Печь] Ошибка: достигнут лимит датчиков ({MaxSensors})");
                return;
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
                    return;
            }
            _sensors.Add(sensor);
        }

        public void UpdateTemperature(double value)
        {
            if (value > 1200.0)
            {
                Console.WriteLine("[Печь] Ошибка: температура превышает верхний предел (1200)");
                return;
            }
            Temperature = value;
        }

        public void SetState(FurnaceState state) => State = state;

        public bool CanProcess()
        {
            if (State == FurnaceState.Idle)
            {
                Console.WriteLine("[Печь] не может обрабатывать: печь простаивает");
                return false;
            }
            if (State == FurnaceState.Safe)
            {
                Console.WriteLine("[Печь] не может обрабатывать: печь в безопасном режиме");
                return false;
            }
            return true;
        }

        public override string ToString() =>
            $"{Name} (id={Id}): {State}, {Temperature} °C, датчиков: {SensorCount}";
    }
}