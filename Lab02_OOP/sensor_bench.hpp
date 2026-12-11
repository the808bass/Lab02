#pragma once

#include "base_sensor.hpp"
#include "i_alarm_capable.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace incinerator
{

    // ЛР 6: ШАБЛОННЫЙ КЛАСС — стенд проверки датчиков.
    // Стенду всё равно, какой именно датчик на нём стоит: важно, чтобы это был ДАТЧИК,
    // т.е. наследник абстрактного класса BaseSensor из ЛР 4. Требование к типу записано
    // концептом std::derived_from: SensorBench<Calibration> не скомпилируется.
    //
    // Шаблон ЦЕЛИКОМ находится в заголовочном файле: компилятор создаёт
    // SensorBench<T> там, где его встретил, и для этого ему нужен весь текст шаблона
    // (разнести на .h и .cpp — ошибка компоновщика).
    //
    // Методы:
    //   * Add, Size, GetName, operator[], CountAlarmActive, ReleaseAll — ОБЫЧНЫЕ методы:
    //     всё, что им нужно, задано параметром класса T;
    //   * TakeAll — ШАБЛОННЫЙ МЕТОД: у него свой параметр шаблона U помимо параметра
    //     класса T, и для каждого U компилятор создаёт свою версию.
    //
    // Используется не менее чем с двумя разными типами:
    // SensorBench<TemperatureSensor> (узкий стенд) и SensorBench<BaseSensor> (общий).
    template <typename T>
        requires std::derived_from<T, BaseSensor>
    class SensorBench
    {
    public:
        explicit SensorBench(std::string_view name)
            : m_name{ name }
        {
        }

        void Add(std::unique_ptr<T> sensor)
        {
            m_sensors.push_back(std::move(sensor));
        }

        [[nodiscard]] std::size_t Size() const
        {
            return m_sensors.size();
        }

        [[nodiscard]] const std::string& GetName() const
        {
            return m_name;
        }

        // Обычный метод. Тип элемента известен ТОЧНО: T&, а не BaseSensor&.
        // У температурного стенда tempBench[0] — это TemperatureSensor&, поэтому метод
        // наследника GetWarningThreshold() доступен без dynamic_cast —
        // выигрыш статического полиморфизма перед хранением всего через базовый класс.
        // at проверяет границы (operator[] у вектора — нет).
        [[nodiscard]] T& operator[](std::size_t index)
        {
            return *m_sensors.at(index);
        }

        // сколько датчиков на стенде сейчас сигнализируют об аварии.
        // Тревогу умеет поднимать не каждый датчик: IAlarmCapable (ЛР 5) реализуют только
        // TemperatureSensor и SteamPressureSensor, поэтому внутри — dynamic_cast (ЛР 5):
        // датчик, не реализующий интерфейс, просто не считается.
        [[nodiscard]] std::size_t CountAlarmActive() const
        {
            std::size_t count = 0;
            for (const std::unique_ptr<T>& sensor : m_sensors)
            {
                const IAlarmCapable* alarm = dynamic_cast<const IAlarmCapable*>(sensor.get());
                if (alarm != nullptr && alarm->IsAlarmActive())
                {
                    ++count;
                }
            }
            return count;
        }

        // отдать все датчики и остаться пустым
        std::vector<std::unique_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_sensors, {});
        }

        // ШАБЛОННЫЙ МЕТОД: свой параметр U помимо параметра класса T.
        // Переложить все датчики из более узкого стенда в более общий: U — наследник T
        // (std::derived_from<U, T>). SensorBench<BaseSensor>::TakeAll(tempBench)
        // компилируется; обратное (узкий <- общий) — НЕ СКОМПИЛИРУЕТСЯ:
        // на общем стенде могут быть любые датчики, а SensorBench<TemperatureSensor>
        // принимает только температурные. Ограничение проверяется при компиляции.
        template <typename U>
            requires std::derived_from<U, T>
        void TakeAll(SensorBench<U>& other)
        {
            for (std::unique_ptr<U>& sensor : other.ReleaseAll())
            {
                // unique_ptr<U> -> unique_ptr<T>: преобразование допустимо, т.к. U — наследник T
                std::unique_ptr<T> asT = std::move(sensor);
                m_sensors.push_back(std::move(asT));
            }
        }

    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_sensors{};
    };

} // namespace incinerator
