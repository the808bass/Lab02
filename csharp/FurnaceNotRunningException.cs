namespace Incinerator
{
    /// <summary>Нарушение правила «партия обрабатывается только в работающей печи».
    /// Было: CanProcess печатал сообщение + возвращал false, вызывающий молча отказывался;
    /// стало: исключение в точке проверки правила.</summary>
    public class FurnaceNotRunningException : DomainException
    {
        public FurnaceNotRunningException(string message) : base(message) { }
    }
}
