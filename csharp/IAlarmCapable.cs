namespace Incinerator
{
    /// <summary>
    /// ИНТЕРФЕЙС (имя по маске I*): отдельный контракт, не свойство всех датчиков.
    /// В C# слово <c>interface</c>; только контракт, БЕЗ полей и реализации.
    /// Умение сигнализировать об аварии есть не у каждого датчика, поэтому в BaseSensor ему не место.
    /// </summary>
    public interface IAlarmCapable
    {
        /// <summary>Условие тревоги.</summary>
        bool IsAlarmActive { get; }

        /// <summary>Текст тревоги.</summary>
        string GetAlarmMessage();
    }
}
