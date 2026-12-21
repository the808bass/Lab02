namespace Incinerator
{
    /// <summary>Нарушение правила «Close() только для партии в состоянии обработки».
    /// Было: сообщение в консоль + тихий отказ; стало: исключение.</summary>
    public class InvalidBatchStateException : DomainException
    {
        public InvalidBatchStateException(string message) : base(message) { }
    }
}
