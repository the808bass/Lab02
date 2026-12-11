using System.Collections.Generic;
using System.Linq;

namespace Incinerator
{
    /// <summary>
    /// ЛР 7: журнал смены. Аналог захвата [this] из C++: в методе класса лямбда получает
    /// доступ к полю объекта — C# захватывает this НЕЯВНО (лямбда в C# захватывает саму
    /// переменную/объект, а не копию). Лямбда не должна жить дольше объекта.
    /// </summary>
    public class ShiftJournal
    {
        private readonly List<ProcessingEntry> _entries = new List<ProcessingEntry>();
        private readonly int _graceMinutes = 3;   // льготные минуты простоя без штрафа

        public void AddEntry(ProcessingEntry entry) => _entries.Add(entry);

        // сколько записей с простоем сверх льготных минут.
        // Лямбда внутри метода видит закрытое поле _graceMinutes через неявно захваченный this.
        public int CountOverGrace() =>
            _entries.Count(entry => entry.DowntimeMinutes > _graceMinutes);
    }
}
