namespace Incinerator
{
    /// <summary>
    /// Реализация 1 объекта поведения: ОБЫЧНАЯ политика.
    /// Правило из ЛР 2: обрабатывать можно только печь в состоянии Running
    /// (не простаивающую Idle и не в безопасном режиме Safe).
    /// </summary>
    public class StandardProcessingPolicy : IFurnaceProcessingPolicy
    {
        public bool AllowsProcessing(Furnace furnace)
        {
            return furnace != null && furnace.State == FurnaceState.Running;
        }

        public string DescribePolicy() => "обычная политика: обработка только в состоянии Running";
    }
}
