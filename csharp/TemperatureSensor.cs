using System;

namespace Incinerator
{
    /// <summary>Наследник: температурный датчик.</summary>
    public class TemperatureSensor : BaseSensor
    {
        public double WarningThreshold { get; set; } // °C

        public TemperatureSensor() : this("temperature", 0.0) { } // по умолчанию

        public TemperatureSensor(string name, double value) : base(name, value) { } // : base(...)

        public TemperatureSensor(string name, double value, double warningThreshold)
            : base(name, value) // сначала базовый конструктор...
        {
            WarningThreshold = warningThreshold; // ...затем поля наследника
        }

        public TemperatureSensor(TemperatureSensor other) : base(other) // конструктор копирования
        {
            WarningThreshold = other.WarningThreshold;
        }

        public override SensorType Type => SensorType.Temperature;
        public override string Unit => "°C";
        public override double ApplyCalibration(double rawValue) => Calibration.Apply(rawValue);

        public bool IsOverheating => _value > WarningThreshold; // protected _value из базы

        // переопределение С вызовом метода базового класса base.Describe()
        public override string Describe() =>
            base.Describe() + $", warningThreshold={WarningThreshold}" + (IsOverheating ? " [OVERHEATING]" : "");

        // глубокая копия через базовый тип
        public override BaseSensor Clone() => new TemperatureSensor(this);

        // поверхностная копия: копирует поля как есть, ссылки указывают на те же объекты
        public TemperatureSensor ShallowCopy() => (TemperatureSensor)MemberwiseClone();

        // глубокая копия: своя калибровка
        public TemperatureSensor DeepCopy() => new TemperatureSensor(this);

        // сравнение по содержимому: учитываем базу + своё поле
        public override bool Equals(object obj) =>
            obj is TemperatureSensor other && base.Equals(other) && WarningThreshold.Equals(other.WarningThreshold);

        public override int GetHashCode()
        {
            unchecked
            {
                return base.GetHashCode() * 31 + WarningThreshold.GetHashCode();
            }
        }
    }
}
