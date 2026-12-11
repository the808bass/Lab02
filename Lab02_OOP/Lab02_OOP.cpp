// Лабораторная работа 4. Наследование (C++).
// Абстрактный базовый класс BaseSensor + наследники; конструкторы и копирование;
// строки; this; статические члены; virtual-деструктор; override/final; Clone.
// Продолжение ЛР 3: только умные указатели, ручное выделение памяти не используется.

#include "air_flow_sensor.hpp"
#include "base_sensor.hpp"
#include "batch.hpp"
#include "calibration.hpp"
#include "furnace.hpp"
#include "steam_pressure_sensor.hpp"
#include "temperature_sensor.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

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

    std::cout << "\nStatic total created: " << BaseSensor::GetTotalCreated()
        << ", instance count at end: " << BaseSensor::GetInstanceCount() << "\n";
    std::cout << "end of main\n";
    return 0;
}
