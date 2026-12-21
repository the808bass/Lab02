#pragma once

#include "calibration.hpp"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace incinerator
{

    enum class SensorType
    {
        eTemperature,
        eAirFlow,
        eSteamPressure,
    };

    // Абстрактный базовый класс (имя по маске Base*).
    // Нельзя создать объект BaseSensor: есть чисто виртуальные методы.
    // Отношение «является»: TemperatureSensor ЯВЛЯЕТСЯ BaseSensor.
    class BaseSensor
    {
    public:
        BaseSensor();                                                   // конструктор по умолчанию
        BaseSensor(std::string name, double value);                      // конструктор с параметрами
        BaseSensor(const BaseSensor& other);                            // конструктор копирования (глубокий)
        BaseSensor(BaseSensor&& other) noexcept;                        // конструктор перемещения
        BaseSensor& operator=(const BaseSensor& other);                 // присваивание копированием (глубокое)
        BaseSensor& operator=(BaseSensor&& other) noexcept;             // присваивание перемещением
        virtual ~BaseSensor() noexcept;                                 // ВИРТУАЛЬНЫЙ деструктор, noexcept

        // ---- чисто виртуальные методы (= 0): наследник обязан реализовать ----
        [[nodiscard]] virtual SensorType GetType() const = 0;                       // вид датчика
        [[nodiscard]] virtual std::string GetUnit() const = 0;                      // единица измерения
        [[nodiscard]] virtual double ApplyCalibration(double rawValue) const = 0;   // приведение показания
        [[nodiscard]] virtual std::unique_ptr<BaseSensor> Clone() const = 0;        // глубокая копия через базу

        // ---- виртуальный метод с реализацией: наследник может заменить или дополнить ----
        [[nodiscard]] virtual std::string Describe() const;

        // ---- обычные геттеры/методы ----
        // НЕВИРТУАЛЬНЫЙ метод: выбирается при компиляции по типу указателя/ссылки (раннее связывание).
        // Наследник может СКРЫТЬ его (hiding), но не переопределить (override); через BaseSensor&
        // всегда выполняется версия BaseSensor::GetKind, а не версия наследника.
        [[nodiscard]] std::string GetKind() const;
        [[nodiscard]] std::string GetName() const;
        [[nodiscard]] double GetValue() const;
        [[nodiscard]] int GetInventoryNumber() const;
        [[nodiscard]] const Calibration& GetCalibration() const;
        [[nodiscard]] std::shared_ptr<Calibration> GetCalibrationShared() const;  // общий (поверхностный) доступ

        void TakeReading(double value);
        void Rename(std::string name);
        void SetCalibration(std::shared_ptr<Calibration> calibration);

        // ---- строки (std::string): конкатенация, find, substr, сравнение ----
        [[nodiscard]] std::string FullLabel() const;                         // конкатенация
        [[nodiscard]] bool NameContains(std::string_view needle) const;      // поиск find
        [[nodiscard]] std::string NameSuffix(std::size_t count) const;       // подстрока substr
        [[nodiscard]] bool HasSameNameAs(const BaseSensor& other) const;     // сравнение содержимого

        // ---- this ----
        // передача текущего объекта другому объекту / функции
        void ReportSelf() const;

        // ---- статические члены ----
        [[nodiscard]] static int GetInstanceCount();      // статический метод
        [[nodiscard]] static int NextInventoryNumber();   // генератор инвентарных номеров
        [[nodiscard]] static int GetTotalCreated();

    protected:
        // PROTECTED: нужен наследникам, но скрыт от остального кода.
        // Сырое показание датчика: наследники вычисляют поверх него, наружу отдаётся GetValue().
        double m_value{ 0.0 };

        // общий вложенный объект калибровки (std::shared_ptr) — для поверхностной/глубокой копии
        std::shared_ptr<Calibration> m_calibration;

        // protected-метод: общая часть описания, из которой наследники собирают своё
        [[nodiscard]] std::string Header() const;

    private:
        std::string m_name{};
        int m_inventoryNumber{ 0 };

        // статические поля (C++17 inline static): одно значение на весь класс
        inline static int s_instanceCount{ 0 };       // сколько объектов сейчас живо
        inline static int s_lastInventoryNumber{ 0 }; // последний выданный инвентарный номер
        inline static int s_totalCreated{ 0 };        // сколько всего создано за время работы
    };

    // свободная функция, которой передают текущий объект (this) изнутри класса
    void PrintSensorDetails(const BaseSensor& sensor);

    // ЛР 6: оператор вывода для иерархии. Это СВОБОДНАЯ ФУНКЦИЯ, не метод:
    // левый операнд у неё — поток, а не датчик. Оператор не может быть виртуальным,
    // поэтому описание настоящего типа объекта он поручает виртуальному Describe():
    // через ссылку на абстрактный класс печатается описание НАСТОЯЩЕГО типа
    // (статический выбор оператора, внутри — позднее связывание).
    // friend здесь НЕ нужен: Describe() открытый. Друг нужен только тогда,
    // когда без доступа к закрытым членам функцию не написать (как у Money).
    std::ostream& operator<<(std::ostream& out, const BaseSensor& sensor);

} // namespace incinerator
