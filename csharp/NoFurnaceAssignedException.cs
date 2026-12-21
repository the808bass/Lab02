namespace Incinerator
{
    /// <summary>Нарушение правила «партия не может обрабатываться без назначенной печи».
    /// Было: сообщение в консоль + тихий отказ; стало: исключение.</summary>
    public class NoFurnaceAssignedException : DomainException
    {
        public NoFurnaceAssignedException(int batchId)
            : base("партии id=" + batchId + " не назначена печь") { }
    }
}
