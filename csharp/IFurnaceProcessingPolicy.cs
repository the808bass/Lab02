namespace Incinerator
{
    /// <summary>
    /// ИНТЕРФЕЙС ОБЪЕКТА ПОВЕДЕНИЯ (имя по маске I*).
    /// Печь не решает сама, можно ли обрабатывать партию, а делегирует это объекту-политике.
    /// Подставили другой объект поведения — изменилось поведение. Полей нет.
    /// </summary>
    public interface IFurnaceProcessingPolicy
    {
        /// <summary>Можно ли сейчас обрабатывать партию в печи.</summary>
        bool AllowsProcessing(Furnace furnace);

        /// <summary>Имя/описание политики.</summary>
        string DescribePolicy();
    }
}
