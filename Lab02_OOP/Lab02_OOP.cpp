// Лабораторная работа 4. Наследование (C++).
// Абстрактный базовый класс BaseSensor + наследники; конструкторы и копирование;
// строки; this; статические члены; virtual-деструктор; override/final; Clone.
// Продолжение ЛР 3: только умные указатели, ручное выделение памяти не используется.
//
// Лабораторная работа 5. Полиморфизм (C++).
// Добавлены интерфейсы IAlarmCapable + IFurnaceProcessingPolicy; множественное наследование;
// раннее и позднее связывание; dynamic_cast; объект поведения в std::unique_ptr на интерфейс;
// проверки правил предметной области переведены на исключения (дерево DomainError);
// деструкторы и перемещающие операции noexcept. Ни одного new/delete.
//
// Лабораторная работа 6. Статический полиморфизм (C++).
// Добавлены перегрузка методов FindSensor (одно имя — три версии); значимый класс Money
// с перегруженными операторами (+ и +=, * и *=, == и <=>) и explicit-конструктором;
// дружественная функция operator<< (Money — доступ к закрытым копейкам) и operator<<
// для иерархии (через ссылку на абстрактный класс выводится описание настоящего типа);
// шаблонная функция Share с концептом Numeric; шаблонный класс CalibrationBench<T>
// с ограничением std::derived_from<T, BaseSensor> и шаблонным методом TakeAll.
// Стандарт C++20. Ни одного new/delete; шаблоны — целиком в заголовочных файлах.
//
// Лабораторная работа 7. Контейнеры, алгоритмы и лямбда-функции (C++).
// Хранение переведено на стандартные контейнеры: std::vector<std::unique_ptr<BaseSensor>>
// (массив демонстрации 11 ЛР 4 переведён в vector; объекты базового и производного
// классов), std::array (плата за тонну по классам отходов), std::list (очередь партий),
// std::map (накопленная плата по печам, структурное связывание), std::span (Total —
// одна функция для vector/array/их части). Ручные циклы заменены алгоритмами
// std::ranges: sort, find/find_if, min_element/max_element, copy/copy_if,
// remove_if + erase и std::erase_if, transform, any_of, count_if, views::filter +
// views::transform (ленивые представления). Условия, правила сравнения и преобразования
// переданы лямбда-функциями; показан захват по значению и по ссылке и захват [this].
// Способ оплаты штрафа за простой хранится в std::variant и обрабатывается std::visit
// (шаблон Overloaded); поведение штрафа — в поле std::function, задаётся и заменяется
// лямбдой; обобщённая лямбда (auto / requires) вызывается с разными типами.

#include "air_flow_sensor.hpp"
#include "base_sensor.hpp"
#include "batch.hpp"
#include "calibration.hpp"
#include "domain_error.hpp"
#include "downtime_fine_calculator.hpp"
#include "furnace.hpp"
#include "i_alarm_capable.hpp"
#include "i_furnace_processing_policy.hpp"
#include "money.hpp"
#include "payment.hpp"
#include "plant_math.hpp"
#include "processing_entry.hpp"
#include "processing_policy.hpp"
#include "sensor_bench.hpp"
#include "shift_journal.hpp"
#include "steam_pressure_sensor.hpp"
#include "temperature_sensor.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

using namespace incinerator;

namespace
{

    void Section(const std::string& title)
    {
        std::cout << "\n=== " << title << " ===\n";
    }

    // ---- ПОВЕРХНОСТНАЯ копия: простая структура с shared_ptr БЕЗ своего копирования ----
    struct ShallowSensor
    {
        std::string name;
        std::shared_ptr<Calibration> calibration;   // вложенный объект по shared_ptr
    };

    // невладеющий приёмник для демонстрации передачи текущего объекта (this)
    void PrintSensorBanner(const BaseSensor& sensor)
    {
        std::cout << "PrintSensorBanner got: " << sensor.FullLabel() << "\n";
    }

} // namespace

int main()
{
    std::cout << "Lab 4. Inheritance. Static total created at start: "
        << BaseSensor::GetTotalCreated() << "\n";

    // ============================================================
    Section("1. Abstract base + derived, constructor order");
    // BaseSensor base{ "x", 1.0 };  // НЕ СКОМПИЛИРУЕТСЯ: абстрактный класс нельзя создать
    {
        std::cout << "-- construct TemperatureSensor (params): base first, then derived\n";
        TemperatureSensor temp{ "oven-temp", 850.0, 900.0 };
        std::cout << "temp.Describe(): " << temp.Describe() << "\n";
        std::cout << "temp.GetType() -> temperature, unit=" << temp.GetUnit() << "\n";
        std::cout << "temp.IsOverheating()=" << temp.IsOverheating() << "\n";
        std::cout << "-- leaving scope: derived dtor first, then base dtor\n";
    }

    // ============================================================
    Section("2. Kinds of constructors: default, params, copy, move");
    TemperatureSensor original{ "furnace-temp", 800.0, 950.0 };   // с параметрами
    original.SetCalibration(std::make_shared<Calibration>("k-type", 1.01, -0.5));

    TemperatureSensor defaultConstructed;                          // по умолчанию
    std::cout << "defaultConstructed.Describe(): " << defaultConstructed.Describe() << "\n";

    TemperatureSensor copyConstructed{ original };                 // копирования
    std::cout << "copy shares nothing: original cal scale="
        << original.GetCalibration().GetScale()
        << ", copy cal scale=" << copyConstructed.GetCalibration().GetScale() << "\n";

    TemperatureSensor movedConstructed{ std::move(copyConstructed) }; // перемещения
    std::cout << "moved-from name='" << copyConstructed.GetName() << "'\n";
    std::cout << "moved-to name='" << movedConstructed.GetName() << "'\n";

    // копирующее присваивание + возврат *this + самоприсваивание + цепочка a = b = c
    TemperatureSensor assigned;
    TemperatureSensor chained;
    assigned = movedConstructed;                 // operator=(const&)
    chained = assigned = movedConstructed;       // a = b = c работает, т.к. возвращаем *this
    assigned = assigned;                         // самоприсваивание не ломает объект
    std::cout << "assigned.Describe(): " << assigned.Describe() << "\n";

    TemperatureSensor moveAssigned;
    moveAssigned = std::move(chained);           // operator=(&&)
    std::cout << "moveAssigned name='" << moveAssigned.GetName() << "'\n";

    // ============================================================
    Section("3. protected member");
    // m_value — protected: наследники используют, внешний код — нет.
    // std::cout << original.m_value;  // НЕ СКОМПИЛИРУЕТСЯ: protected/private недоступны снаружи
    std::cout << "outside code reads value via public getter GetValue(): " << original.GetValue() << "\n";
    std::cout << "IsOverheating() inside derived uses protected m_value: "
        << original.IsOverheating() << "\n";

    // ============================================================
    Section("4. Virtual destructor through base pointer (unique_ptr<BaseSensor>)");
    {
        std::unique_ptr<BaseSensor> asBase = std::make_unique<TemperatureSensor>("scoped-temp", 700.0);
        std::cout << "asBase->Describe(): " << asBase->Describe() << "\n";
        std::cout << "leaving scope: unique_ptr<BaseSensor> destroys the DERIVED object\n";
    } // ~TemperatureSensor, затем ~BaseSensor; без virtual был бы только ~BaseSensor

    std::cout << "static instance count now: " << BaseSensor::GetInstanceCount() << "\n";

    // ============================================================
    Section("5. Override: with base call vs without; final");
    TemperatureSensor t{ "temp", 500.0 };
    AirFlowSensor a{ "air", 120.0, "duct-7" };
    SteamPressureSensor s{ "steam", 12.0, 10.0 };

    std::cout << "TemperatureSensor::Describe (WITH BaseSensor::Describe call):\n  "
        << t.Describe() << "\n";
    std::cout << "AirFlowSensor::Describe (WITHOUT base call):\n  " << a.Describe() << "\n";
    std::cout << "SteamPressureSensor::Describe (WITHOUT base call):\n  " << s.Describe() << "\n";
    // SteamPressureSensor is final -> cannot be inherited; GetUnit is final -> cannot be overridden further.

    // ============================================================
    Section("6. Shallow vs deep copy");
    // --- поверхностная копия: копия делит вложенный объект (std::shared_ptr) ---
    auto sharedCal = std::make_shared<Calibration>("shared", 1.0, 0.0);
    ShallowSensor shallowOriginal{ "original", sharedCal };
    ShallowSensor shallowCopy = shallowOriginal;          // копируется shared_ptr, НЕ объект Calibration
    std::cout << "shallow: same Calibration address? "
        << (shallowOriginal.calibration.get() == shallowCopy.calibration.get()) << "\n";
    shallowCopy.calibration->SetScale(3.0);               // меняем через копию...
    std::cout << "after change via shallow copy, original scale="
        << shallowOriginal.calibration->GetScale() << " (original affected!)\n";

    // --- глубокая копия: копия получает собственный экземпляр (конструктор копирования) ---
    TemperatureSensor deepOriginal{ "deep", 100.0 };
    deepOriginal.SetCalibration(std::make_shared<Calibration>("k-type", 1.0, 0.0));
    TemperatureSensor deepCopy{ deepOriginal };            // глубокий конструктор копирования
    std::cout << "deep: original cal addr != copy cal addr? "
        << (&deepOriginal.GetCalibration() != &deepCopy.GetCalibration()) << "\n";
    // меняем калибровку копии через её общий указатель; оригинал не затрагивается
    deepCopy.SetCalibration(std::make_shared<Calibration>("changed", 9.0, 0.0));
    std::cout << "after change, original cal='" << deepOriginal.GetCalibration().GetName()
        << "', copy cal='" << deepCopy.GetCalibration().GetName() << "'\n";

    // --- Clone() через указатель на базовый класс (неизвестно, какой наследник) ---
    std::unique_ptr<BaseSensor> poly = std::make_unique<AirFlowSensor>("poly-air", 50.0, "duct-x");
    std::unique_ptr<BaseSensor> twin = poly->Clone();      // виртуальный Clone -> make_unique<AirFlowSensor>
    std::cout << "Clone kept dynamic type; twin.Describe(): " << twin->Describe() << "\n";

    // ============================================================
    Section("7. Rule of three / five / zero");
    std::cout << "BaseSensor: rule of FIVE (custom dtor+copy+move, virtual dtor, prints)\n";
    std::cout << "TemperatureSensor: rule of FIVE explicitly + prints\n";
    std::cout << "AirFlowSensor / SteamPressureSensor: rule of ZERO (no own resources)\n";
    std::cout << "Calibration: rule of ZERO\n";

    // ============================================================
    Section("8. std::string: concat, find, substr, compare");
    std::string title = "furnace-temperature";
    std::string label = title + " [" + t.GetUnit() + "]";            // конкатенация
    label += " extra";                                               // дописать в конец
    std::cout << "label=" << label << "\n";
    const std::size_t pos = title.find("temp");                      // поиск
    std::cout << "title.find(\"temp\")=" << (pos != std::string::npos ? std::to_string(pos) : std::string("npos")) << "\n";
    if (pos != std::string::npos)
    {
        std::cout << "title.substr(pos)=" << title.substr(pos) << "\n";     // подстрока с позиции
        std::cout << "title.substr(0,pos)=" << title.substr(0, pos) << "\n"; // подстрока диапазон
    }
    std::cout << "title == \"furnace-temperature\": " << (title == "furnace-temperature") << "\n";
    std::cout << "title.compare(\"furnace\") > 0: " << (title.compare("furnace") > 0) << "\n";

    // методы иерархии на строках
    std::cout << "FullLabel(): " << t.FullLabel() << "\n";
    std::cout << "NameContains(\"furn\")=" << t.NameContains("furn") << "\n";
    std::cout << "NameSuffix(4)=" << t.NameSuffix(4) << "\n";
    TemperatureSensor sameName{ "temp", 1.0 };
    std::cout << "HasSameNameAs(same name, other obj)=" << t.HasSameNameAs(sameName) << "\n";

    // ============================================================
    Section("9. this");
    // self-assignment check + return *this реализованы в operator= (см. base_sensor.cpp, temperature_sensor.cpp)
    original = original;                                   // this == &other -> return *this
    // передача текущего объекта другому объекту/функции
    original.ReportSelf();                                 // PrintSensorDetails(*this)
    PrintSensorBanner(original);                           // текущий объект как аргумент
    std::cout << "name=value style still fine: name=" << original.GetName() << "\n";

    // ============================================================
    Section("10. Static members");
    std::cout << "BaseSensor::GetInstanceCount()=" << BaseSensor::GetInstanceCount() << "\n"; // метод через класс
    std::cout << "BaseSensor::NextInventoryNumber() peek: next=" << (BaseSensor::GetTotalCreated() + 1) << "\n";
    std::cout << "BaseSensor::GetTotalCreated()=" << BaseSensor::GetTotalCreated() << "\n";
    {
        TemperatureSensor tmp{ "temporary", 1.0 };
        std::cout << "inside scope GetInstanceCount()=" << BaseSensor::GetInstanceCount() << "\n";
    }
    std::cout << "after scope GetInstanceCount()=" << BaseSensor::GetInstanceCount() << "\n";

    // ============================================================
    Section("11. Array of unique_ptr<BaseSensor>, mixed derived (polymorphism)");
    {
        std::array<std::unique_ptr<BaseSensor>, 3> sensors{};
        sensors[0] = std::make_unique<TemperatureSensor>("arr-temp", 820.0, 900.0);
        sensors[1] = std::make_unique<AirFlowSensor>("arr-air", 150.0, "duct-1");
        sensors[2] = std::make_unique<SteamPressureSensor>("arr-steam", 11.0, 10.0);

        std::cout << "-- working through pointers to the BASE class:\n";
        for (const std::unique_ptr<BaseSensor>& sensor : sensors)
        {
            std::cout << "  type-unit=" << sensor->GetUnit()
                << " | " << sensor->Describe() << "\n";   // виртуальные вызовы
        }

        // Clone каждого через базовый указатель
        std::cout << "-- clones:\n";
        for (const std::unique_ptr<BaseSensor>& sensor : sensors)
        {
            std::unique_ptr<BaseSensor> clone = sensor->Clone();
            std::cout << "  clone -> " << clone->Describe() << "\n";
        }
        std::cout << "-- leaving scope: all derived destroyed via virtual ~BaseSensor\n";
    }

    // ============================================================
    Section("12. Lab 3 smart pointers still intact (Furnace / Batch)");
    {
        std::unique_ptr<Furnace> furnace = std::make_unique<Furnace>(1, "Furnace-A");
        furnace->AddSensor(SensorType::eTemperature, 800.0);   // создаёт TemperatureSensor
        furnace->AddSensor(SensorType::eAirFlow, 120.0);       // создаёт AirFlowSensor
        furnace->AddSensor(SensorType::eSteamPressure, 9.0);   // создаёт SteamPressureSensor
        furnace->SetState(Furnace::State::eRunning);
        furnace->UpdateTemperature(850.0);
        std::cout << "furnace sensors: " << furnace->GetSensorCount() << "\n";
    }

    std::shared_ptr<Furnace> sharedFurnace = std::make_shared<Furnace>(2, "Furnace-B");
    sharedFurnace->SetState(Furnace::State::eRunning);
    {
        Batch batch(100, "household");
        batch.AssignFurnace(sharedFurnace);                    // weak_ptr, не владеет
        batch.StartProcessing();
        batch.Close();
    }
    std::cout << "batch destroyed, furnace still alive: " << sharedFurnace->GetName() << "\n";

    // ============================================================
    Section("13. ЛР5 Интерфейс IAlarmCapable + работа через интерфейс");
    // Интерфейс — только чисто виртуальные методы + virtual ~IAlarmCapable() noexcept = default; полей нет.
    // Реализуют ДВА класса: TemperatureSensor и SteamPressureSensor. AirFlowSensor — нет.
    {
        TemperatureSensor temp{ "oven-temp", 850.0, 800.0 };        // перегрет -> тревога
        SteamPressureSensor steam{ "boiler-steam", 9.0, 10.0 };     // давление ок -> норма

        std::cout << "-- вызовы через интерфейс IAlarmCapable& (конкретные классы неизвестны):\n";
        std::cout << "TemperatureSensor:\n";
        ReportAlarm(temp);                 // ReportAlarm работает через интерфейс
        std::cout << "SteamPressureSensor:\n";
        ReportAlarm(steam);

        // множественное наследование: TemperatureSensor : BaseSensor + IAlarmCapable
        BaseSensor& asSensor = temp;                 // та же часть объекта...
        IAlarmCapable& asAlarm = temp;               // ...через другой базовый интерфейс
        std::cout << "through BaseSensor& Describe(): " << asSensor.Describe() << "\n";
        std::cout << "through IAlarmCapable& IsAlarmActive(): " << asAlarm.IsAlarmActive() << "\n";
    }

    // ============================================================
    Section("14. ЛР5 Раннее и позднее связывание");
    // Раннее: НЕвиртуальный метод выбирается при компиляции по типу указателя/ссылки.
    // Позднее: виртуальный метод выбирается во время работы по настоящему типу объекта (vtable).
    {
        TemperatureSensor temp{ "temp", 500.0, 900.0 };
        BaseSensor& baseRef = temp;

        std::cout << "GetKind (NON-virtual):\n";
        std::cout << "  baseRef.GetKind()  -> " << baseRef.GetKind()
            << "   [РАННЕЕ связывание: BaseSensor::GetKind]\n";
        std::cout << "  temp.GetKind()     -> " << temp.GetKind()
            << "   [скрытие hiding: TemperatureSensor::GetKind, не override]\n";

        std::cout << "Describe (VIRTUAL):\n";
        std::cout << "  baseRef.Describe() -> " << baseRef.Describe()
            << "\n   [ПОЗДНЕЕ связывание: TemperatureSensor::Describe]\n";
        std::cout << "  temp.Describe()    -> " << temp.Describe() << "\n";
    }

    // ============================================================
    Section("15. ЛР5 Проверка типа во время выполнения: dynamic_cast");
    // dynamic_cast к указателю возвращает nullptr, если объект не того типа.
    // Проверка уместна на границе: «умеет ли объект это вообще».
    // Цепочка if-книга/иначе-если-журнал/иначе-если-справочник — признак, что нужен виртуальный метод.
    {
        std::vector<std::unique_ptr<BaseSensor>> sensors{};
        sensors.push_back(std::make_unique<TemperatureSensor>("temp", 850.0, 800.0));
        sensors.push_back(std::make_unique<AirFlowSensor>("air", 150.0, "duct-1"));   // НЕ IAlarmCapable
        sensors.push_back(std::make_unique<SteamPressureSensor>("steam", 11.0, 10.0));

        std::cout << "-- отбор для аварийного списка только тех, кто реализует IAlarmCapable:\n";
        for (const std::unique_ptr<BaseSensor>& sensor : sensors)
        {
            // dynamic_cast<IAlarmCapable*>(BaseSensor*) -> nullptr, если интерфейс не реализован
            if (auto* alarm = dynamic_cast<IAlarmCapable*>(sensor.get()))
            {
                std::cout << "  " << sensor->GetName() << ": реализует IAlarmCapable, "
                    << "IsAlarmActive()=" << alarm->IsAlarmActive() << "\n";
            }
            else
            {
                std::cout << "  " << sensor->GetName() << ": НЕ реализует IAlarmCapable, пропуск\n";
            }
        }

        // каст к ссылке бросает std::bad_cast при несоответствии (в отличие от nullptr для указателя)
        try
        {
            BaseSensor& plainAir = *sensors[1];
            IAlarmCapable& alarmRef = dynamic_cast<IAlarmCapable&>(plainAir);   // бросит std::bad_cast
            (void)alarmRef;
        }
        catch (const std::bad_cast& error)
        {
            std::cout << "  dynamic_cast к ссылке на нереализующий объект -> std::bad_cast: "
                << error.what() << "\n";
        }
    }

    // ============================================================
    Section("16. ЛР5 Конфигурирование объекта поведения");
    // Печь не решает сама, можно ли обрабатывать; правило — в объекте поведения IFurnaceProcessingPolicy.
    // Объект хранит объект поведения в std::unique_ptr<IFurnaceProcessingPolicy>.
    // Две реализации: StandardProcessingPolicy и MaintenanceProcessingPolicy. Динамическая замена.
    {
        Furnace furnace{ 7, "Policy-Furnace" };
        furnace.SetState(Furnace::State::eIdle);   // печь ПРОСТАИВАЕТ

        std::cout << "state=eIdle\n";
        std::cout << "-- статическое конфигурирование по умолчанию: объект поведения задан при создании\n";
        std::cout << "  policy: " << furnace.GetProcessingPolicy().DescribePolicy() << "\n";
        std::cout << "  CanProcess()=" << furnace.CanProcess() << "\n";

        std::cout << "-- ДИНАМИЧЕСКОЕ конфигурирование: заменяем объект поведения во время работы\n";
        furnace.SetProcessingPolicy(std::make_unique<MaintenanceProcessingPolicy>());
        std::cout << "  policy: " << furnace.GetProcessingPolicy().DescribePolicy() << "\n";
        std::cout << "  CanProcess()=" << furnace.CanProcess()
            << "   [поведение изменилось, сама печь не менялась]\n";

        // а с партией: в простое при обычной политике StartProcessing бросает, при обслуживании — нет
        std::shared_ptr<Furnace> sharedFurnace = std::make_shared<Furnace>(8, "Batch-Furnace");
        sharedFurnace->SetState(Furnace::State::eIdle);
        Batch batch(200, "household");
        batch.AssignFurnace(sharedFurnace);

        std::cout << "-- партия на простаивающей печи, обычная политика:\n";
        try
        {
            batch.StartProcessing();
            std::cout << "  запущена\n";
        }
        catch (const FurnaceNotRunning& error)
        {
            std::cout << "  перехвачено FurnaceNotRunning: " << error.what() << "\n";
        }

        std::cout << "-- та же печь, партия, но объект поведения заменён на MaintenanceProcessingPolicy:\n";
        sharedFurnace->SetProcessingPolicy(std::make_unique<MaintenanceProcessingPolicy>());
        try
        {
            batch.StartProcessing();
            std::cout << "  запущена [поведение изменилось подстановкой объекта поведения]\n";
        }
        catch (const FurnaceNotRunning& error)
        {
            std::cout << "  перехвачено FurnaceNotRunning: " << error.what() << "\n";
        }
    }

    // ============================================================
    Section("17. ЛР5 Исключения предметной области");
    // Проверки правил ЛР 2, которые раньше выводили сообщение или молча отказывали, теперь бросают исключение.
    // Собственные классы наследуют DomainError : std::runtime_error.
    // Обработчики catch идут от ЧАСТНОГО типа к ОБЩЕМУ; исключения ловятся по const&; нет пустых catch и catch(...).
    // По выводу видно и успешное действие, и перехваченное нарушение правила.
    {
        TemperatureSensor sensor{ "exc-temp", 100.0, 900.0 };

        std::cout << "-- успешное действие:\n";
        try
        {
            sensor.TakeReading(250.0);                 // проверка пройдена
            std::cout << "  TakeReading(250) ок, value=" << sensor.GetValue() << "\n";
            std::cout << "  noexcept-деструкторы и noexcept-перемещения: см. объявления классов\n";
        }
        catch (const InvalidReading& error)             // частный тип — первым
        {
            std::cout << "  перехвачено InvalidReading: " << error.what() << "\n";
        }
        catch (const DomainError& error)                // общий доменный — следом
        {
            std::cout << "  перехвачено DomainError: " << error.what() << "\n";
        }
        catch (const std::exception& error)             // самый общий — последним
        {
            std::cout << "  перехвачено std::exception: " << error.what() << "\n";
        }

        std::cout << "-- нарушение правила «показание не может быть отрицательным» (правило ЛР 2):\n";
        try
        {
            sensor.TakeReading(-5.0);                  // БРОСАЕТ InvalidReading
            std::cout << "  недостижимо\n";
        }
        catch (const InvalidReading& error)
        {
            std::cout << "  перехвачено InvalidReading: " << error.what()
                << "; value сохранилось=" << sensor.GetValue() << " (строгая гарантия)\n";
        }
        catch (const DomainError& error)
        {
            std::cout << "  перехвачено DomainError: " << error.what() << "\n";
        }

        std::cout << "-- нарушение правила «null-калибровка не допускается» (правило ЛР 2):\n";
        try
        {
            sensor.SetCalibration(nullptr);            // БРОСАЕТ NullCalibration
        }
        catch (const NullCalibration& error)
        {
            std::cout << "  перехвачено NullCalibration: " << error.what() << "\n";
        }

        std::cout << "-- нарушение правила «температура печи не выше 1200» (правило ЛР 2):\n";
        Furnace furnace{ 9, "Hot-Furnace" };
        try
        {
            furnace.UpdateTemperature(1500.0);         // БРОСАЕТ TemperatureLimitExceeded
        }
        catch (const TemperatureLimitExceeded& error)
        {
            std::cout << "  перехвачено TemperatureLimitExceeded: " << error.what() << "\n";
        }

        std::cout << "-- нарушение правила «не более kMaxSensors датчиков» (правило ЛР 2):\n";
        Furnace small{ 10, "Small-Furnace" };
        try
        {
            for (int i = 0; i < static_cast<int>(Furnace::kMaxSensors) + 1; ++i)
            {
                small.AddSensor(SensorType::eTemperature, 0.0);   // на последнем БРОСАЕТ SensorLimitReached
            }
        }
        catch (const SensorLimitReached& error)
        {
            std::cout << "  перехвачено SensorLimitReached: " << error.what()
                << "; датчиков всё равно " << small.GetSensorCount() << "\n";
        }

        std::cout << "-- нарушение правила «Close только из состояния обработки» (правило ЛР 2):\n";
        std::shared_ptr<Furnace> batchFurnace = std::make_shared<Furnace>(11, "Batch-Furnace");
        batchFurnace->SetState(Furnace::State::eRunning);
        Batch batch(300, "industrial");
        batch.AssignFurnace(batchFurnace);
        try
        {
            batch.Close();                             // партия ещё НЕ в обработке -> БРОСАЕТ InvalidBatchState
        }
        catch (const InvalidBatchState& error)
        {
            std::cout << "  перехвачено InvalidBatchState: " << error.what() << "\n";
        }

        std::cout << "-- партия без назначенной печи -> NoFurnaceAssigned:\n";
        Batch orphan(301, "household");
        try
        {
            orphan.StartProcessing();
        }
        catch (const NoFurnaceAssigned& error)
        {
            std::cout << "  перехвачено NoFurnaceAssigned: " << error.what() << "\n";
        }
    }

    // ============================================================
    Section("18. ЛР6 Перегрузка методов: Furnace::FindSensor");
    // ПЕРЕГРУЗКА — несколько методов с одним именем и разными параметрами.
    // Одно действие «найти датчик» — три версии: по виду, по инвентарному номеру, по имени.
    // Конструкторы уже перегружались в ЛР 2 и ЛР 4; здесь перегружены ОБЫЧНЫЕ методы.
    // Версию выбирает компилятор по типу аргумента ещё до запуска (статический полиморфизм);
    // тип возвращаемого значения в выборе не участвует.
    {
        Furnace furnace{ 12, "Find-Furnace" };
        furnace.AddSensor(SensorType::eTemperature, 850.0);
        furnace.AddSensor(SensorType::eAirFlow, 150.0);
        furnace.AddSensor(SensorType::eSteamPressure, 9.0);

        const BaseSensor* byType = furnace.FindSensor(SensorType::eAirFlow);   // версия 1: SensorType
        std::cout << "FindSensor(eAirFlow) -> " << (byType ? byType->FullLabel() : "nullptr") << "\n";

        const int number = byType->GetInventoryNumber();
        const BaseSensor* byNumber = furnace.FindSensor(number);               // версия 2: int
        std::cout << "FindSensor(" << number << ") -> "
            << (byNumber ? byNumber->FullLabel() : "nullptr") << "\n";

        const BaseSensor* byName = furnace.FindSensor("temperature");          // версия 3: строка
        std::cout << "FindSensor(\"temperature\") -> "
            << (byName ? byName->FullLabel() : "nullptr") << "\n";

        const BaseSensor* missing = furnace.FindSensor("no-such-sensor");
        std::cout << "FindSensor(\"no-such-sensor\") -> "
            << (missing != nullptr ? "found" : "nullptr (датчика нет)") << "\n";
    }

    // ============================================================
    Section("19. ЛР6 Операторы значимого класса Money");
    // Деньги хранят копейки и ведут себя как числа: складываются, умножаются, сравниваются.
    // Составные операторы (+=, *=) — МЕТОДЫ: меняют левый объект и возвращают ссылку на него.
    // Бинарные (+, *) — СВОБОДНЫЕ ФУНКЦИИ-ДРУЗЬЯ: создают новый объект, операнды равноправны.
    // operator<=> = default даёт все шесть сравнений; == объявлен явно; != выводится из == (C++20).
    // explicit у конструктора запрещает неявное превращение числа в сумму.
    std::cout << std::boolalpha;                        // печатать bool словами, а не 1 и 0
    const Money fine{ 10 };                             // штраф 10 руб. в день за превышение выбросов
    const Money processingFee{ 250, 50 };               // плата за переработку 250 руб. 50 коп.
    // Money implicit = 10;                             // НЕ СКОМПИЛИРУЕТСЯ: explicit запрещает неявное
    //                                                  // превращение числа в сумму незаметно

    Money invoice = fine * 12 + processingFee;          // * и + — свободные функции: создают НОВЫЙ объект
    invoice += Money{ 0, 99 };                          // += — метод: меняет сам объект
    std::cout << "invoice = fine * 12 + processingFee + 0.99 -> " << invoice << "\n";
    std::cout << "5 * fine -> " << 5 * fine
        << "   [operator*(int, Money): работает и в обратном порядке]\n";
    std::cout << "fine < processingFee: " << (fine < processingFee) << "\n";
    std::cout << "fine == Money{10, 0}: " << (fine == Money{ 10, 0 }) << "\n";
    std::cout << "fine != processingFee: " << (fine != processingFee) << "\n";

    // ============================================================
    Section("20. ЛР6 Дружественная функция: operator<< для Money и для иерархии");
    // operator<< не может быть методом Money: его ЛЕВЫЙ операнд — поток, а не сумма.
    // Значит это свободная функция, но ей нужны закрытые копейки — класс сам объявляет её ДРУГОМ.
    // Инкапсуляция не нарушается: friend пишется внутри класса, снаружи «сделать себя другом» нельзя.
    {
        const Money deposit{ 1500, 25 };
        std::cout << "deposit: " << deposit << "   [оператору видны закрытые копейки]\n";

        // operator<< для иерархии ЛР 4: оператор НЕ может быть виртуальным (свободная функция),
        // поэтому описание настоящего типа выбирает виртуальный Describe().
        // Оба вида полиморфизма сочетаются: оператор выбран статически (по типам аргументов),
        // внутри него работает динамический выбор Describe() по настоящему типу объекта.
        std::array<std::unique_ptr<BaseSensor>, 3> sensors{};
        sensors[0] = std::make_unique<TemperatureSensor>("out-temp", 820.0, 900.0);
        sensors[1] = std::make_unique<AirFlowSensor>("out-air", 150.0, "duct-1");
        sensors[2] = std::make_unique<SteamPressureSensor>("out-steam", 11.0, 10.0);

        std::cout << "-- std::cout << *sensor через указатель на абстрактный BaseSensor:\n";
        for (const std::unique_ptr<BaseSensor>& sensor : sensors)
        {
            std::cout << "  " << *sensor << "\n";
        }
    }

    // ============================================================
    Section("21. ЛР6 Шаблонная функция с концептом: Share");
    // Одна формула «доля, %», а типы разные: массы отходов — double, счётчики партий — int.
    // Вместо двух одинаковых функций — шаблон: компилятор создаёт версию на каждый тип
    // (инстанцирование). Концепт Numeric отклоняет неподходящие типы при компиляции.
    const double ashMass = 12.5;             // золы за смену, кг
    const double inputMass = 50.0;           // исходная масса отходов, кг
    const int processed = 7;                 // партий переработано
    const int total = 8;                     // партий поступило
    std::cout << "Share(12.5, 50.0) = " << Share(ashMass, inputMass)
        << "%   [создана Share<double>]\n";
    std::cout << "Share(7, 8) = " << Share(processed, total)
        << "%   [создана Share<int>]\n";
    // Share(std::string{ "3" }, std::string{ "12" });  // НЕ СКОМПИЛИРУЕТСЯ:
    //                                                  // концепт Numeric не пускает std::string
    // Share(3, 12.0);                                  // НЕ СКОМПИЛИРУЕТСЯ:
    //                                                  // из аргументов выводятся разные T (int и double)

    // ============================================================
    Section("22. ЛР6 Шаблонный класс: SensorBench<T>");
    // Требование к типу — концепт std::derived_from<T, BaseSensor> (абстрактный класс ЛР 4).
    // Add, Size, CountAlarmActive, operator[] — ОБЫЧНЫЕ методы (тип задан параметром класса T);
    // TakeAll — ШАБЛОННЫЙ МЕТОД: свой параметр U помимо T (перекладывает датчики из более
    // узкого стенда в более общий). Шаблон используется с тремя типами; целиком в заголовке.
    {
        SensorBench<TemperatureSensor> tempBench{ "temperature-bench" };
        tempBench.Add(std::make_unique<TemperatureSensor>("bench-temp-1", 20.0, 100.0));
        tempBench.Add(std::make_unique<TemperatureSensor>("bench-temp-2", 150.0, 100.0));   // перегрет

        SensorBench<AirFlowSensor> airBench{ "airflow-bench" };
        airBench.Add(std::make_unique<AirFlowSensor>("bench-air", 120.0, "duct-2"));

        std::cout << "tempBench: size=" << tempBench.Size()
            << ", alarmActive=" << tempBench.CountAlarmActive()
            << "   [bench-temp-2 перегрет]\n";
        std::cout << "airBench: size=" << airBench.Size()
            << ", alarmActive=" << airBench.CountAlarmActive()
            << "   [AirFlowSensor не реализует IAlarmCapable]\n";

        // operator[] возвращает TemperatureSensor&, а НЕ BaseSensor&: метод наследника
        // доступен без dynamic_cast — тип известен точно (выигрыш статического полиморфизма)
        std::cout << "tempBench[0].GetWarningThreshold()=" << tempBench[0].GetWarningThreshold() << "\n";

        SensorBench<BaseSensor> allBench{ "all-bench" };
        allBench.TakeAll(tempBench);        // шаблонный метод: U = TemperatureSensor — наследник BaseSensor
        allBench.TakeAll(airBench);         // U = AirFlowSensor
        std::cout << "after TakeAll: allBench size=" << allBench.Size()
            << ", tempBench size=" << tempBench.Size()
            << " (более узкие стенды опустели)\n";
        std::cout << "allBench.CountAlarmActive()=" << allBench.CountAlarmActive() << "\n";
        std::cout << "allBench[0].Describe(): " << allBench[0].Describe() << "\n";

        // SensorBench<Calibration> bad{ "bad" };        // НЕ СКОМПИЛИРУЕТСЯ: Calibration
        //                                               // НЕ наследник BaseSensor (std::derived_from)
        // tempBench.TakeAll(allBench);                  // НЕ СКОМПИЛИРУЕТСЯ: U=BaseSensor
        //                                               // НЕ наследник T=TemperatureSensor
    }

    // ============================================================
    Section("23. ЛР7 Контейнер std::vector: объекты базового и производного классов");
    // Массив std::array<std::unique_ptr<BaseSensor>, 3> из демонстрации 11 (ЛР 4)
    // переведён в std::vector: размер меняется во время работы (push_back добавляет).
    // По значению объекты иерархии хранить нельзя: vector<BaseSensor> не скомпилируется
    // (BaseSensor абстрактный), для неабстрактной базы была бы СРЕЗКА (ЛР 4).
    // Хранят умные указатели на базу: вектор ВЛАДЕЕТ объектами — при уничтожении вектора
    // уничтожаются и они; new/delete не нужны.
    {
        std::vector<std::unique_ptr<BaseSensor>> fund;
        fund.push_back(std::make_unique<TemperatureSensor>("vec-temp", 820.0, 900.0));
        fund.push_back(std::make_unique<AirFlowSensor>("vec-air", 150.0, "duct-1"));
        fund.push_back(std::make_unique<SteamPressureSensor>("vec-steam", 11.0, 10.0));
        fund.push_back(std::make_unique<TemperatureSensor>("vec-temp-2", 100.0));

        for (const std::unique_ptr<BaseSensor>& sensor : fund)
        {
            std::cout << "  " << *sensor << "\n";    // operator<< из ЛР 6 -> виртуальный Describe()
        }
        std::cout << "vector size: " << fund.size() << " (push_back добавил четвёртый элемент)\n";
        // std::vector<std::unique_ptr<BaseSensor>> copy = fund; // НЕ СКОМПИЛИРУЕТСЯ:
        //                                                       // unique_ptr нельзя копировать
        std::vector<std::unique_ptr<BaseSensor>> moved = std::move(fund);   // только переместить
        std::cout << "after move: moved.size()=" << moved.size()
            << ", fund.size()=" << fund.size() << "\n";
    }

    // ============================================================
    Section("24. ЛР7 Контейнеры: std::array, std::list, std::map");
    {
        // std::array: плата за тонну по классу отходов — три класса, ВСЕГДА три значения,
        // размер известен при компиляции; доступ по номеру.
        enum class WasteClass
        {
            eHousehold,
            eIndustrial,
            eMedical,
        };
        const std::array<Money, 3> TON_FEE{
            Money{ 250, 50 },
            Money{ 400 },
            Money{ 550 },
        };
        const WasteClass wasteClass = WasteClass::eIndustrial;
        std::cout << "fee for industrial ton: " << TON_FEE[static_cast<std::size_t>(wasteClass)] << "\n";

        // std::list: очередь партий на печь — партии встают в КОНЕЦ и уходят ИЗ СЕРЕДИНЫ
        // (вставка/удаление в найденной позиции — быстрая операция списка).
        std::list<std::string> batchQueue{ "household-100", "industrial-200", "household-101" };
        batchQueue.push_back("medical-300");                        // в конец
        auto emergency = std::ranges::find(batchQueue, std::string{ "household-101" });   // std::find: через operator==
        if (emergency != batchQueue.end())
        {
            batchQueue.erase(emergency);                            // из середины — экстренная партия ушла на печь
        }
        std::cout << "batch queue:";
        for (const std::string& batch : batchQueue)
        {
            std::cout << " " << batch;
        }
        std::cout << "\n";

        // std::map: накопленная плата по номеру печи — справочник по ключу; обход
        // идёт по ПОРЯДКУ ключей (упорядоченное дерево). operator[] СОЗДАЁТ элемент,
        // если ключа нет: нет ключа — создаётся Money{}, затем +=.
        std::map<int, Money> furnaceFees{
            { 2, Money{ 400 } },
            { 1, Money{ 250, 50 } },
        };
        furnaceFees[1] += Money{ 120 };                             // печь есть — прибавили
        furnaceFees[3] += Money{ 90, 50 };                          // печи нет — создана и заполнена
        for (const auto& [id, fee] : furnaceFees)                   // структурное связывание
        {
            std::cout << "  furnace #" << id << ": " << fee << "\n";
        }
        std::cout << "contains(4): " << furnaceFees.contains(4)
            << "   [проверка ключа без его создания — contains/find]\n";
    }

    // ============================================================
    Section("25. ЛР7 std::span: одна функция для разных контейнеров");
    {
        std::vector<Money> fees{
            Money{ 250, 50 },
            Money{ 120 },
            Money{ 90, 50 },
            Money{ 400 },
        };
        const std::array<Money, 3> TON_FEE{ Money{ 250, 50 }, Money{ 400 }, Money{ 550 } };

        std::cout << "Total(fees) = " << Total(fees) << "\n";                       // весь vector
        std::cout << "Total(first 2) = " << Total(std::span{ fees }.first(2)) << "\n";   // часть vector
        std::cout << "Total(array) = " << Total(TON_FEE) << "\n";                   // std::array
    }

    // ============================================================
    Section("26. ЛР7 Алгоритмы: сортировка и поиск");
    // Журнал смены: записи о простое печи из-за дефектных партий (ЛР 7: vector по значению).
    // Алгоритм ничего не знает о контейнере — работает через итераторы/диапазон.
    std::vector<ProcessingEntry> entries{
        { "Иванов",   "household",   0, true },
        { "Петров",   "industrial", 12, false },
        { "Сидорова", "medical",    40, false },
        { "Козлов",   "industrial",  2, false },
    };

    // sort: правило сравнения — ЛЯМБДА, отвечает на вопрос «левый СТРОГО меньше правого?»
    // и возвращает bool; с правилом <= («меньше или равно») сортировка ломается.
    std::ranges::sort(entries, [](const ProcessingEntry& left, const ProcessingEntry& right) {
        return left.downtimeMinutes < right.downtimeMinutes;
    });
    std::cout << "sorted by downtime:";
    for (const ProcessingEntry& entry : entries)
    {
        std::cout << " " << entry.operatorName << "(" << entry.downtimeMinutes << ")";
    }
    std::cout << "\n";

    // min/max_element: ПРОЕКЦИЯ вместо правила сравнения — какое поле сравнивать
    const ProcessingEntry& longest = *std::ranges::max_element(entries, {}, &ProcessingEntry::downtimeMinutes);
    const ProcessingEntry& shortest = *std::ranges::min_element(entries, {}, &ProcessingEntry::downtimeMinutes);
    std::cout << "longest downtime: " << longest.operatorName
        << " (" << longest.downtimeMinutes << " мин)\n";
    std::cout << "shortest downtime: " << shortest.operatorName
        << " (" << shortest.downtimeMinutes << " мин)\n";

    // find_if: первая незакрытая запись с простоем больше 10 минут.
    // Возвращает итератор на найденный элемент или end() — перед разыменованием ПРОВЕРЯТЬ.
    auto firstBig = std::ranges::find_if(entries, [](const ProcessingEntry& entry) {
        return entry.downtimeMinutes > 10 && !entry.closed;
    });
    if (firstBig != entries.end())
    {
        std::cout << "first big open downtime: " << firstBig->operatorName
            << " (" << firstBig->downtimeMinutes << " мин)\n";
    }

    // ============================================================
    Section("27. ЛР7 Алгоритмы: копирование, удаление, преобразование, проверка");
    // copy_if: все незакрытые записи — в отдельный вектор. back_inserter при каждой записи
    // вызывает push_back — без него алгоритм писал бы в пустой вектор за его границу.
    std::vector<ProcessingEntry> openEntries;
    std::ranges::copy_if(entries, std::back_inserter(openEntries), [](const ProcessingEntry& entry) {
        return !entry.closed;
    });
    std::cout << "open entries copied: " << openEntries.size() << "\n";

    // copy: копия целиком
    std::vector<ProcessingEntry> archive;
    std::ranges::copy(entries, std::back_inserter(archive));
    std::cout << "archive copied: " << archive.size() << "\n";

    // remove_if НИЧЕГО не удаляет: переставляет «оставшиеся» в начало и возвращает границу;
    // удаляет хвост метод erase. После erase старые итераторы не используются.
    auto removedRange = std::ranges::remove_if(entries, &ProcessingEntry::closed);   // проекция как предикат
    entries.erase(removedRange.begin(), removedRange.end());
    std::cout << "after remove_if+erase: " << entries.size() << " (закрытые убраны)\n";

    // std::erase_if — то же самое одной функцией (C++20):
    std::erase_if(openEntries, [](const ProcessingEntry& entry) { return entry.downtimeMinutes == 0; });

    // transform: штраф за каждую минуту простоя — Money * int из ЛР 6, суммы собираются в vector
    std::vector<Money> fines;
    std::ranges::transform(entries, std::back_inserter(fines), [](const ProcessingEntry& entry) {
        return Money{ 10 } * entry.downtimeMinutes;      // 10 руб. за минуту простоя
    });
    std::cout << "total fines: " << Total(fines) << "\n";

    // any_of: есть ли простой дольше 30 минут (нужен внеочередной ремонт).
    // Рядом — all_of («все ли») и none_of («ни одного»).
    const bool repairNeeded = std::ranges::any_of(entries, [](const ProcessingEntry& entry) {
        return entry.downtimeMinutes > 30;
    });
    std::cout << "repair needed: " << repairNeeded << "\n";

    // Представления — ЛЕНИВЫЙ «взгляд»: строка с | ничего не вычисляет и не копирует,
    // фильтр и преобразование выполняются при обходе в for. Представление смотрит на
    // entries и не живёт дольше него. (Заголовок <ranges>.)
    auto longDowntimeNames = entries
        | std::views::filter([](const ProcessingEntry& entry) { return entry.downtimeMinutes > 10; })
        | std::views::transform([](const ProcessingEntry& entry) { return entry.operatorName; });
    std::cout << "operators with downtime > 10:";
    for (const std::string& name : longDowntimeNames)
    {
        std::cout << " " << name;
    }
    std::cout << "\n";

    // ============================================================
    Section("28. ЛР7 Лямбда-захват: по значению и по ссылке; [this]");
    int limit = 10;
    // [limit] — КОПИЯ на момент создания лямбды (изменить копию внутри можно только с mutable)
    auto byValue = [limit](const ProcessingEntry& entry) {
        return entry.downtimeMinutes > limit;
    };
    // [&limit] — ССЫЛКА: лямбда видит текущее значение; она не живёт дольше переменной
    auto byReference = [&limit](const ProcessingEntry& entry) {
        return entry.downtimeMinutes > limit;
    };
    limit = 30;     // переменная изменилась ПОСЛЕ создания лямбд
    std::cout << "count byValue (>10): " << std::ranges::count_if(entries, byValue) << "\n";
    std::cout << "count byReference (>30): " << std::ranges::count_if(entries, byReference) << "\n";
    // [=] и [&] захватывают всё, что используется в теле; лучше перечислять захваченное явно:
    // так видно, от чего зависит лямбда.

    // Захват [this] в методе класса: лямбда внутри ShiftJournal::CountOverGrace видит
    // закрытое поле m_graceMinutes через this. [this] захватывает УКАЗАТЕЛЬ, а не копию
    // объекта: лямбда не должна жить дольше объекта (здесь — живёт внутри метода).
    ShiftJournal journal;
    journal.AddEntry({ "Иванов",   "household",   2, true });
    journal.AddEntry({ "Петров",   "industrial", 12, false });
    journal.AddEntry({ "Сидорова", "medical",    40, false });
    std::cout << "over grace minutes: " << journal.CountOverGrace() << "\n";

    // ============================================================
    Section("29. ЛР7 std::variant: оплата штрафа за простой");
    // У способа оплаты свои данные; variant хранит РОВНО ОДНО значение из перечисленных
    // типов. Обработка — std::visit: вызывает лямбду с тем типом, который сейчас хранится;
    // у каждого типа своя лямбда, собрать их в одну помогает шаблон Overloaded (payment.hpp).
    std::vector<Payment> payments{
        CashPayment{ Money{ 120 } },
        CardPayment{ Money{ 400 }, "4421" },
        Waiver{ "внутренний заказ" },
    };
    for (const Payment& payment : payments)
    {
        std::visit(Overloaded{
            [](const CashPayment& cash) {
                std::cout << "наличными " << cash.amount << "\n";
            },
            [](const CardPayment& card) {
                std::cout << "картой *" << card.lastDigits << " " << card.amount << "\n";
            },
            [](const Waiver& waiver) {
                std::cout << "списан: " << waiver.reason << "\n";
            },
        }, payment);
    }
    // Если забыть обработать один из типов — программа НЕ СКОМПИЛИРУЕТСЯ; цепочка if по
    // полю-флагу такой проверки не даёт. Иерархия (ЛР 5) удобна, когда добавляются ВИДЫ
    // объектов; variant — когда набор видов фиксирован и добавляются ОПЕРАЦИИ.

    // ============================================================
    Section("30. ЛР7 std::function в поле и обобщённая лямбда");
    // Поле std::function<Money(int)> хранит что угодно, что можно вызвать с int и получить
    // Money. Поведение задаётся лямбдой и ЗАМЕНЯЕТСЯ другой лямбдой — по выводу видна смена.
    DowntimeFineCalculator calculator{ [](int minutes) { return Money{ 10 } * minutes; } };
    std::cout << "FineFor(12) = " << calculator.FineFor(12) << "\n";            // 120,00
    // льготный тариф: 5 руб. за минуту, но не больше 100 руб. (std::min через operator< от <=>)
    calculator.SetPolicy([](int minutes) {
        return std::min(Money{ 5 } * minutes, Money{ 100 });
    });
    std::cout << "FineFor(12) = " << calculator.FineFor(12) << "\n";            // 60,00
    std::cout << "FineFor(40) = " << calculator.FineFor(40) << "\n";            // 100,00 — потолок

    // Обобщённая лямбда: параметр auto делает лямбду ШАБЛОНОМ — её operator()
    // инстанцируется для каждого типа аргумента, как шаблонная функция из ЛР 6.
    auto printAll = [](const auto& container) {
        for (const auto& element : container)
        {
            std::cout << element << "; ";
        }
        std::cout << "\n";
    };
    const std::list<std::string> queueSnapshot{ "household-100", "industrial-200", "medical-300" };
    printAll(fines);            // std::vector<Money>
    printAll(queueSnapshot);    // std::list<std::string>

    // Обобщённая лямбда в std::visit: несколько вариантов обрабатываются одинаково.
    // if constexpr с requires проверяет НА КОМПИЛЯЦИИ, есть ли поле amount у конкретного типа.
    Money paid{};
    for (const Payment& payment : payments)
    {
        std::visit([&paid](const auto& concrete) {
            if constexpr (requires { concrete.amount; })
            {
                paid += concrete.amount;        // наличные и карта; списание без суммы — мимо
            }
        }, payment);
    }
    std::cout << "paid = " << paid << "\n";     // 520,00: наличные + карта

    std::cout << "\nStatic total created: " << BaseSensor::GetTotalCreated()
        << ", instance count at end: " << BaseSensor::GetInstanceCount() << "\n";
    std::cout << "end of main\n";
    return 0;
}
