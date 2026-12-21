namespace Incinerator
{
    /// <summary>Нарушение правила «к печи нельзя привязать больше MaxSensors датчиков».
    /// Было: сообщение в консоль + тихий отказ; стало: исключение.</summary>
    public class SensorLimitReachedException : DomainException
    {
        public SensorLimitReachedException(int limit)
            : base("достигнут лимит датчиков: " + limit) { }
    }
}
