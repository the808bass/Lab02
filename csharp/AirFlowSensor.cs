using System;

namespace Incinerator
{
    /// <summary>Наследник: датчик потока воздуха.</summary>
    public class AirFlowSensor : BaseSensor
    {
        public string DuctName { get; set; }

        public AirFlowSensor() : base("airflow", 0.0) { DuctName = "main-duct"; } // по умолчанию
        public AirFlowSensor(string name, double value) : base(name, value) { DuctName = "main-duct"; } // : base(...)
        public AirFlowSensor(string name, double value, string ductName) : base(name, value) { DuctName = ductName; }
        public AirFlowSensor(AirFlowSensor other) : base(other) { DuctName = other.DuctName; } // копирования

        public override SensorType Type => SensorType.AirFlow;
        public override string Unit => "m3/h";
        public override double ApplyCalibration(double rawValue) => Calibration.Apply(rawValue);

        // переопределение БЕЗ вызова метода базового класса — полностью заменяет поведение
        public override string Describe() => $"{Header()} AirFlow {_value} {Unit} duct={DuctName}";

        public override BaseSensor Clone() => new AirFlowSensor(this);

        public AirFlowSensor ShallowCopy() => (AirFlowSensor)MemberwiseClone();
        public AirFlowSensor DeepCopy() => new AirFlowSensor(this);
    }
}
