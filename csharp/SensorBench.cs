using System.Collections.Generic;

namespace Incinerator
{
    /// <summary>
    /// ЛР 6: ОБОБЩЁННЫЙ КЛАСС с ограничением where T : BaseSensor (абстрактный класс ЛР 4).
    /// Аналог шаблонного класса SensorBench&lt;T&gt; requires std::derived_from из ч. 1.
    /// Стенд проверки датчиков: стенду всё равно, какой датчик стоит, важно, что это ДАТЧИК.
    /// Внутри обобщённого класса доступны только члены ограничения (BaseSensor) — тело класса
    /// проверяется один раз по ограничению; в C++ шаблон без концепта проверялся бы
    /// на каждом конкретном типе отдельно.
    /// Используется с тремя типами: SensorBench&lt;TemperatureSensor&gt;, SensorBench&lt;AirFlowSensor&gt;,
    /// SensorBench&lt;BaseSensor&gt;.
    /// </summary>
    public class SensorBench<T> where T : BaseSensor
    {
        private readonly List<T> _sensors = new List<T>();

        public string Name { get; }

        public SensorBench(string name)
        {
            Name = name;
        }

        public int Size => _sensors.Count;

        public void Add(T sensor) => _sensors.Add(sensor);

        // индексатор (вместо C++ operator[]): возвращает T, а НЕ BaseSensor —
        // у температурного стенда элемент — TemperatureSensor, метод наследника
        // WarningThreshold доступен без приведения типа (выигрыш обобщений перед хранением через базовый класс)
        public T this[int index] => _sensors[index];

        // сколько датчиков на стенде сейчас сигнализируют об аварии.
        // Тревогу умеет поднимать не каждый датчик: IAlarmCapable (ЛР 5) реализуют только
        // TemperatureSensor и SteamPressureSensor, поэтому внутри — is-проверка интерфейса:
        // датчик, не реализующий интерфейс, просто не считается.
        public int CountAlarmActive()
        {
            int count = 0;
            foreach (T sensor in _sensors)
            {
                if (sensor is IAlarmCapable alarm && alarm.IsAlarmActive)
                {
                    ++count;
                }
            }
            return count;
        }

        // отдать все датчики и остаться пустым
        public List<T> ReleaseAll()
        {
            var released = new List<T>(_sensors);
            _sensors.Clear();
            return released;
        }

        // ОБОБЩЁННЫЙ МЕТОД внутри обобщённого класса: свой параметр U помимо параметра класса T.
        // Переложить датчики из более узкого стенда в более общий: U — наследник T
        // (where U : T). allBench.TakeAll(tempBench) компилируется; обратное —
        // tempBench.TakeAll(allBench) — НЕ СКОМПИЛИРУЕТСЯ (в общем стенде могут быть
        // любые датчики, а SensorBench<TemperatureSensor> принимает только температурные).
        public void TakeAll<U>(SensorBench<U> other) where U : T
        {
            foreach (U sensor in other.ReleaseAll())
            {
                _sensors.Add(sensor);   // U — наследник T, добавление допустимо
            }
        }
    }
}
