namespace Incinerator
{
    /// <summary>Нарушение правила «температура печи не выше MaxTemperature».
    /// Было: сообщение в консоль + тихий отказ; стало: исключение.</summary>
    public class TemperatureLimitExceededException : DomainException
    {
        public TemperatureLimitExceededException(double value, double limit)
            : base("температура превышает верхний предел (" + limit + "): " + value) { }
    }
}
