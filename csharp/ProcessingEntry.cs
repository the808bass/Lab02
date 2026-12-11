namespace Incinerator
{
    /// <summary>
    /// ЛР 7: запись журнала смены — простой печи из-за дефектной партии.
    /// Хранится в List&lt;ProcessingEntry&gt; по ссылке (коллекции .NET хранят ссылки на объекты).
    /// </summary>
    public class ProcessingEntry
    {
        public string OperatorName { get; }
        public string WasteClass { get; }
        public int DowntimeMinutes { get; }
        public bool Closed { get; }

        public ProcessingEntry(string operatorName, string wasteClass, int downtimeMinutes, bool closed)
        {
            OperatorName = operatorName;
            WasteClass = wasteClass;
            DowntimeMinutes = downtimeMinutes;
            Closed = closed;
        }

        public override string ToString() =>
            $"{OperatorName} ({WasteClass}, простой {DowntimeMinutes} мин{(Closed ? ", закрыта" : "")})";
    }
}
