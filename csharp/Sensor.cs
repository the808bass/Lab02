using System;

namespace Incinerator
{
    public class Sensor
    {
        public SensorType Type { get; }
        public double Value { get; private set; }

        public Sensor(SensorType type, double value)
        {
            Type = type;
            Value = value;
        }

        public void TakeReading(double value)
        {
            if (value < 0.0)
            {
                Console.WriteLine("[Датчик] Ошибка: показание не может быть отрицательным");
                return;
            }
            Value = value;
        }

        public override string ToString() => $"Датчик {Type}: {Value}";
    }
}