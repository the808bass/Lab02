using System;

namespace Incinerator
{
    public sealed class OperationLog : IDisposable
    {
        private readonly string _title;

        public OperationLog(string title)
        {
            _title = title;
            Console.WriteLine($"[+] журнал открыт: {_title}");
        }

        public void Write(string line) => Console.WriteLine($"    {line}");

        public void Dispose() => Console.WriteLine($"[-] журнал закрыт: {_title}");
    }
}