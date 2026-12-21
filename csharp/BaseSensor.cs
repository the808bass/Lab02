using System;

namespace Incinerator
{
    /// <summary>
    /// Абстрактный базовый класс (имя по маске Base*).
    /// Нельзя создать объект BaseSensor; есть абстрактные члены, которые наследник обязан реализовать.
    /// Отношение «является»: TemperatureSensor ЯВЛЯЕТСЯ BaseSensor.
    /// </summary>
    public abstract class BaseSensor
    {
        // ---- статические поля ----
        private static int _lastInventoryNumber;   // генератор инвентарных номеров
        private static int _totalCreated;          // сколько всего создано

        // ---- protected: нужно наследникам, скрыто от внешнего кода ----
        protected double _value;                   // сырое показание (protected)

        // общий вложенный объект (ссылочный тип); public, чтобы показать поверхностное/глубокое копирование
        public Calibration Calibration { get; set; }

        // ---- protected-метод: общая часть описания ----
        protected string Header() => $"{Name} [#{InventoryNumber}]";

        public int InventoryNumber { get; }        // присваивается в конструкторе
        public string Name { get; private set; }

        // ---- абстрактные члены: наследник обязан реализовать ----
        public abstract SensorType Type { get; }
        public abstract string Unit { get; }
        public abstract double ApplyCalibration(double rawValue);
        public abstract BaseSensor Clone();        // глубокая копия через базовый тип

        // ---- виртуальный член с реализацией: наследник может заменить/дополнить ----
        public virtual string Describe() =>
            $"{Header()} {Unit} value={_value} calibrated={ApplyCalibration(_value)}";

        public double Value => _value;

        // ---- статические методы ----
        public static int NextInventoryNumber() => ++_lastInventoryNumber;   // static-метод
        public static int TotalCreated => _totalCreated;                     // static-член

        // ---- конструкторы ----
        protected BaseSensor() : this("unnamed", 0.0) { } // конструктор по умолчанию (this(...) -> другой ctor)

        protected BaseSensor(string name, double value)    // конструктор с параметрами
        {
            Name = name;
            _value = value;
            Calibration = new Calibration();
            InventoryNumber = NextInventoryNumber();      // static-метод в инициализации
            ++_totalCreated;
            Console.WriteLine($"[BaseSensor] ctor: {Name} #{InventoryNumber}");
        }

        protected BaseSensor(BaseSensor other)            // конструктор копирования
        {
            if (other == null) throw new ArgumentNullException(nameof(other));
            Name = other.Name;
            _value = other._value;
            // ГЛУБОКАЯ копия: у копии свой экземпляр Calibration
            Calibration = other.Calibration != null ? new Calibration(other.Calibration) : new Calibration();
            InventoryNumber = NextInventoryNumber();      // копия — отдельный объект
            ++_totalCreated;
            Console.WriteLine($"[BaseSensor] copy ctor: {Name} #{InventoryNumber}");
        }

        // C# не имеет конструктора перемещения и правила пяти — переносит сборщик мусора.

        // ---- методы ----
        public void TakeReading(double value)
        {
            if (value < 0.0)
            {
                Console.WriteLine("[BaseSensor] Ошибка: показание не может быть отрицательным");
                return;
            }
            this._value = value; // this — ссылка на текущий объект; здесь отличает поле от смысла
        }

        public void Rename(string name) => this.Name = name; // this

        public void SetCalibration(Calibration calibration)
        {
            if (calibration == null)
            {
                Console.WriteLine("[BaseSensor] Ошибка: null калибровка проигнорирована");
                return;
            }
            this.Calibration = calibration; // ОБЩАЯ ссылка -> поверхностное совместное использование
        }

        // передача текущего объекта другому объекту/методу через this
        public void ReportSelf() => PrintSensorDetails(this);

        public static void PrintSensorDetails(BaseSensor sensor) =>
            Console.WriteLine($"PrintSensorDetails: {sensor.Describe()}");

        // ---- сравнение по содержимому: Equals + GetHashCode (вместе!) ----
        public override bool Equals(object obj)
        {
            if (ReferenceEquals(this, obj)) return true;     // this == obj
            if (!(obj is BaseSensor other)) return false;
            return Type == other.Type
                && Name == other.Name
                && _value.Equals(other._value)
                && Equals(Calibration, other.Calibration);
        }

        public override int GetHashCode()
        {
            unchecked
            {
                int hash = 17;
                hash = hash * 31 + Type.GetHashCode();
                hash = hash * 31 + (Name?.GetHashCode() ?? 0);
                hash = hash * 31 + _value.GetHashCode();
                hash = hash * 31 + (Calibration?.GetHashCode() ?? 0);
                return hash;
            }
        }

        public override string ToString() => Describe();
    }
}
