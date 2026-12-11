using System;

namespace Incinerator
{
    public class Batch
    {
        private readonly string _wasteClass;

        public int Id { get; }
        public BatchStatus Status { get; private set; } = BatchStatus.Accepted;

        // Агрегация: печь создана снаружи и передана готовой
        public Furnace Furnace { get; private set; }

        public Batch(int id, string wasteClass)
        {
            Id = id;
            _wasteClass = wasteClass;
            Console.WriteLine($"[Партия] создана: id={Id}, класс={_wasteClass}");
        }

        public void AssignFurnace(Furnace furnace) => Furnace = furnace;

        public void StartProcessing()
        {
            // ЛР 5: проверки правил ЛР 2 теперь создают исключения (было: сообщение + тихий отказ).
            if (Furnace == null)
            {
                throw new NoFurnaceAssignedException(Id);
            }
            if (!Furnace.CanProcess())
            {
                // печь не готова (решает объект поведения ProcessingPolicy); правило нарушено
                throw new FurnaceNotRunningException($"партия id={Id}: печь «{Furnace.Name}» не готова к обработке");
            }
            // изменение состояния — только после успешных проверок (строгая гарантия безопасности)
            Status = BatchStatus.Processing;
            Console.WriteLine($"[Партия] id={Id} начала обработку");
        }

        public void Close()
        {
            // ЛР 5: проверка правила ЛР 2 «Close только из состояния обработки».
            // Было: сообщение + тихий отказ. Стало: исключение. Проверка ДО изменения состояния.
            if (Status != BatchStatus.Processing)
            {
                throw new InvalidBatchStateException($"партия id={Id} не находится в состоянии обработки");
            }
            Status = BatchStatus.Closed;
            Console.WriteLine($"[Партия] id={Id} закрыта");
        }

        public void Reject()
        {
            Status = BatchStatus.Rejected;
            Console.WriteLine($"[Партия] id={Id} отклонена");
        }

        public override string ToString() => $"Партия {Id} ({_wasteClass}): {Status}";
    }
}