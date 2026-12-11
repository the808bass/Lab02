using System;

namespace Incinerator
{
    /// <summary>Наследник: датчик давления пара. sealed — от класса нельзя наследоваться.
    /// МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ в C#: class SteamPressureSensor : BaseSensor, IAlarmCapable.
    /// Реализует IAlarmCapable и стандартный IComparable (через базу).</summary>
    public sealed class SteamPressureSensor : BaseSensor, IAlarmCapable
    {
        public double MaxPressure { get; set; } // bar

        public SteamPressureSensor() : base("steam-pressure", 0.0) { } // по умолчанию
        public SteamPressureSensor(string name, double value) : base(name, value) { } // : base(...)
        public SteamPressureSensor(string name, double value, double maxPressure) : base(name, value) { MaxPressure = maxPressure; }
        public SteamPressureSensor(SteamPressureSensor other) : base(other) { MaxPressure = other.MaxPressure; } // копирования

        public override SensorType Type => SensorType.SteamPressure;
        public override string Unit => "bar";   // член sealed-класса; переопределять дальше нельзя
        public override double ApplyCalibration(double rawValue) => Calibration.Apply(rawValue);

        public bool IsOverpressure => _value > MaxPressure;

        // РАННЕЕ связывание в C#: метод, СКРЫТЫЙ словом new (не override)
        public new string GetKind() => "датчик давления пара";

        // ---- реализация интерфейса IAlarmCapable ----
        public bool IsAlarmActive => IsOverpressure;                                  // давление выше допустимого
        public string GetAlarmMessage() =>
            $"{Name}: переполнение, давление {_value} выше допустимого {MaxPressure}";

        // переопределение БЕЗ вызова метода базового класса
        public override string Describe() => $"SteamPressure {Name} {_value} {Unit}" + (IsOverpressure ? " [OVERPRESSURE]" : "");

        public override BaseSensor Clone() => new SteamPressureSensor(this);

        public SteamPressureSensor ShallowCopy() => (SteamPressureSensor)MemberwiseClone();
        public SteamPressureSensor DeepCopy() => new SteamPressureSensor(this);
    }
}
