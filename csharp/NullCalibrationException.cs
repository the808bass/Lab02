namespace Incinerator
{
    /// <summary>Нарушение правила «калибровка не может быть null».
    /// Было: сообщение в консоль + тихий отказ; стало: исключение.</summary>
    public class NullCalibrationException : DomainException
    {
        public NullCalibrationException() : base("null-калибровка не допускается") { }
    }
}
