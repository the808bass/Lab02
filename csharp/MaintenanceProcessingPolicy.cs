namespace Incinerator
{
    /// <summary>
    /// Реализация 2 объекта поведения: режим ОБСЛУЖИВАНИЯ.
    /// Дополнительно к Running разрешает обработку в простое Idle (например, холостой прогон),
    /// но НЕ разрешает безопасный режим Safe. Печь при этом не меняется.
    /// </summary>
    public class MaintenanceProcessingPolicy : IFurnaceProcessingPolicy
    {
        public bool AllowsProcessing(Furnace furnace)
        {
            if (furnace == null) return false;
            return furnace.State == FurnaceState.Running || furnace.State == FurnaceState.Idle;
        }

        public string DescribePolicy() => "политика обслуживания: обработка в Running и Idle";
    }
}
