using System;

namespace Incinerator
{
    /// <summary>
    /// ЛР 7: поведение объекта — в поле-делегате Func&lt;int, Money&gt; (аналог std::function
    /// из ч. 1). В ЛР 5 правило было ОБЪЕКТОМ ПОВЕДЕНИЯ (интерфейс IFurnaceProcessingPolicy
    /// и класс на каждое правило). Если поведение — одна короткая функция, его можно хранить
    /// в делегате и задавать лямбдой; лямбду можно заменить другой — по выводу видна смена.
    /// </summary>
    public class DowntimeFineCalculator
    {
        private Func<int, Money> _policy;   // принимает минуты простоя, возвращает сумму

        public DowntimeFineCalculator(Func<int, Money> policy)
        {
            _policy = policy;
        }

        // поведение можно заменить другой лямбдой во время работы
        public void SetPolicy(Func<int, Money> policy)
        {
            _policy = policy;
        }

        public Money FineFor(int downtimeMinutes) => _policy(downtimeMinutes);
    }
}
