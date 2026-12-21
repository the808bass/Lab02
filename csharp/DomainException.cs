using System;

namespace Incinerator
{
    /// <summary>
    /// Базовый класс всех исключений предметной области.
    /// В C# собственное исключение — наследник <see cref="Exception"/>; все исключения непроверяемые.
    /// </summary>
    public class DomainException : Exception
    {
        public DomainException(string message) : base(message) { }
    }
}
