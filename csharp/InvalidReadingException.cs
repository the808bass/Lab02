namespace Incinerator
{
    /// <summary>Нарушение правила «показание датчика не может быть отрицательным».
    /// Было: сообщение в консоль + тихий отказ; стало: исключение.</summary>
    public class InvalidReadingException : DomainException
    {
        public InvalidReadingException(double value)
            : base("показание датчика не может быть отрицательным: " + value) { }
    }
}
