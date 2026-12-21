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
            if (Furnace == null)
            {
                Console.WriteLine("[Партия] Ошибка: печь не назначена");
                return;
            }
            if (!Furnace.CanProcess())
            {
                return;
            }
            Status = BatchStatus.Processing;
            Console.WriteLine($"[Партия] id={Id} начала обработку");
        }

        public void Close()
        {
            if (Status != BatchStatus.Processing)
            {
                Console.WriteLine("[Партия] Ошибка: партия не находится в состоянии обработки");
                return;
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