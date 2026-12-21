using System;

namespace Incinerator
{
    /// <summary>
    /// Вложенный объект датчика: параметры приведения показания.
    /// Ссылочный тип — нужен для демонстрации поверхностной и глубокой копии.
    /// </summary>
    public class Calibration
    {
        public string Name { get; set; }
        public double Scale { get; set; }
        public double Offset { get; set; }

        public Calibration() : this("default", 1.0, 0.0) { } // конструктор по умолчанию

        public Calibration(string name, double scale, double offset) // с параметрами
        {
            Name = name;
            Scale = scale;
            Offset = offset;
        }

        public Calibration(Calibration other) // конструктор копирования (глубокая копия)
        {
            if (other == null) throw new ArgumentNullException(nameof(other));
            Name = other.Name;
            Scale = other.Scale;
            Offset = other.Offset;
        }

        public double Apply(double rawValue) => rawValue * Scale + Offset;

        public string Describe() => $"Calibration[{Name} scale={Scale} offset={Offset}]";

        public override bool Equals(object obj) =>
            obj is Calibration other &&
            Name == other.Name && Scale == other.Scale && Offset == other.Offset;

        public override int GetHashCode()
        {
            unchecked
            {
                int hash = 17;
                hash = hash * 31 + (Name?.GetHashCode() ?? 0);
                hash = hash * 31 + Scale.GetHashCode();
                hash = hash * 31 + Offset.GetHashCode();
                return hash;
            }
        }

        public override string ToString() => Describe();
    }
}
