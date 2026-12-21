# Лабораторная работа №4 (часть 1, C++): Наследование

Продолжение ЛР 3. Добавлена иерархия классов: абстрактный базовый класс
`BaseSensor` (имя по маске `Base*`) и три наследника. Существующий класс
`Sensor` заменён на иерархию. По-прежнему **ни одного `new`/`delete`** —
только `std::make_unique` / `std::make_shared`, `std::unique_ptr` /
`std::shared_ptr` / `std::weak_ptr` (умные указатели из ЛР 3).

## Иерархия

```
BaseSensor (abstract)
├── TemperatureSensor        // переопределяет С вызовом BaseSensor::Describe()
├── AirFlowSensor            // переопределяет БЕЗ вызова базового; правило нуля
└── SteamPressureSensor final // final-класс + final-метод GetUnit; без вызова базы
```

* `BaseSensor` — абстрактный: поля + чисто виртуальные методы
  `GetType()`, `GetUnit()`, `ApplyCalibration()`, `Clone()` (`= 0`);
  виртуальный `Describe()` с реализацией; **виртуальный деструктор** `virtual ~BaseSensor()`.
* У каждого наследника своя реализация чисто виртуальных методов; каждый
  переопределённый метод помечен `override`.
* `Calibration` — вложенный объект (хранится через `std::shared_ptr`),
  нужен для демонстрации поверхностной и глубокой копии.

## protected

`m_value` (сырое показание) и `m_calibration` + метод `Header()` — `protected`:
нужны наследникам, но скрыты от внешнего кода. Поля в остальном `private`,
наружу — `GetValue()` и т.п. Не `public`, чтобы внешний код не менял состояние
в обход проверок; не `private`, чтобы наследники могли использовать.

## Конструкторы и копирование

* по умолчанию, с параметрами, копирования, перемещения; конструктор
  наследника вызывает базовый в списке инициализации (`: BaseSensor(...)`);
* конструкторы и деструкторы выводят сообщения — порядок вызовов виден в выводе;
* порядок: база → наследник при создании; наследник → база при уничтожении;
* **Правило пяти** для `BaseSensor` и `TemperatureSensor`: свой деструктор,
  копирующий/перемещающий конструктор, копирующее/перемещающее присваивание
  (с проверкой самоприсваивания `this == &other` и `return *this`);
* **Правило нуля** для `AirFlowSensor`, `SteamPressureSensor`, `Calibration`.
* поверхностная копия — копия делит вложенный объект (`std::shared_ptr`);
  глубокая — свой экземпляр (конструктор копирования, `std::make_shared`);
* `Clone()` — виртуальная глубокая копия, возвращает `std::unique_ptr<BaseSensor>`;
* уничтожение наследника через `std::unique_ptr<BaseSensor>` требует
  виртуального деструктора.

## Строки / this / статические члены

* `std::string`; конкатенация, `find`, `substr`, сравнение (`==`, `compare`);
* `this`: самоприсваивание, `return *this`, передача `*this` другому объекту;
* `static` поле + `static` метод: счётчик живых объектов `GetInstanceCount()`,
  генератор инвентарных номеров `NextInventoryNumber()`, `GetTotalCreated()`.

## Демонстрация

`main` создаёт `std::array<std::unique_ptr<BaseSensor>, 3>` из разных
наследников и работает через указатель на базовый класс; показаны порядок
конструкторов/деструкторов, `override`, `final`, поверхностная/глубокая копия,
`Clone`, статика, `this`, строки, а также умные указатели ЛР 3 (`Furnace`/`Batch`).

## Сборка и запуск из командной строки

### g++ (C++17)

```bat
g++ Lab02_OOP/air_flow_sensor.cpp Lab02_OOP/base_sensor.cpp Lab02_OOP/batch.cpp Lab02_OOP/calibration.cpp Lab02_OOP/furnace.cpp Lab02_OOP/Lab02_OOP.cpp Lab02_OOP/processing_policy.cpp Lab02_OOP/steam_pressure_sensor.cpp Lab02_OOP/temperature_sensor.cpp -o Debug/lab05_cpp.exe -std=c++17
Debug\lab05_cpp.exe
```

### MSBuild / Visual Studio 2019

```bat
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" Lab02_OOP.vcxproj /t:Rebuild /p:Configuration=Debug /p:Platform=x64
Lab02_OOP\x64\Debug\Lab02_OOP.exe
```

(или открыть `Lab02_OOP.sln` в Visual Studio и F5). Проект настроен на `/std:c++17`.



---

# Лабораторная работа №5: Полиморфизм (часть 1, C++)

Продолжение ЛР 4. Добавлены **интерфейсы**, **множественное наследование**, **раннее и позднее
связывание**, **dynamic_cast**, **конфигурирование объекта поведения** и перевод проверок правил
предметной области на **исключения**. По-прежнему ни одного `new`/`delete`; только
`std::make_unique` / `std::make_shared`. Стиль кода — Code Style C++ (`code-style.cpp`).

Ветка `lab-05-cpp`. Сдача через Pull Request в `main` (только PR, без мержа).

## Интерфейсы (имя по маске `I*`)

В C++ отдельного слова `interface` нет: интерфейс — абстрактный класс **только** из чисто
виртуальных методов и виртуального деструктора; **полей нет**.

```
IAlarmCapable (interface)                 IFurnaceProcessingPolicy (interface, объект поведения)
├── ~IAlarmCapable() noexcept = default   ├── ~IFurnaceProcessingPolicy() noexcept = default
├── IsAlarmActive() const = 0             ├── AllowsProcessing(const Furnace&) const = 0
└── GetAlarmMessage() const = 0           └── DescribePolicy() const = 0
```

* `i_alarm_capable.hpp` — `IAlarmCapable`. Реализуют **два** класса: `TemperatureSensor`
  (температура выше порога предупреждения) и `SteamPressureSensor` (давление выше допустимого).
  `AirFlowSensor` интерфейс не реализует. Код работает через интерфейс, не зная конкретных классов:
  `void ReportAlarm(const IAlarmCapable& source);`.
* `i_furnace_processing_policy.hpp` — `IFurnaceProcessingPolicy`. Объект поведения: печь не решает
  сама, можно ли обрабатывать партию, а делегирует политике.

## Множественное наследование

`class TemperatureSensor : public BaseSensor, public IAlarmCapable` и
`class SteamPressureSensor final : public BaseSensor, public IAlarmCapable`.
Один базовый класс с состоянием (`BaseSensor`, ЛР 4) + сколько угодно интерфейсов без полей —
правило, избавляющее от «ромба».

## Раннее и позднее связывание

* **Позднее** (late binding): виртуальные методы (`Describe`, `GetUnit`, `ApplyCalibration`,
  `Clone`, `IsAlarmActive`, ...) выбираются во время работы по настоящему типу объекта (vtable).
* **Раннее** (early binding): невиртуальный метод выбирается при компиляции по типу указателя/ссылки.
  `BaseSensor::GetKind()` невиртуальный; наследники `TemperatureSensor` / `AirFlowSensor` /
  `SteamPressureSensor` его **скрывают** (hiding, не `override`): через `BaseSensor&` всегда вызовется
  `BaseSensor::GetKind`, через наследника — его собственная версия. (Демонстрация 14.)

## dynamic_cast

`if (auto* alarm = dynamic_cast<IAlarmCapable*>(sensor.get())) { ... }` — к указателю возвращает
`nullptr`, если объект не реализует интерфейс; каст к ссылке бросает `std::bad_cast`.
Проверка уместна на границе «умеет ли объект это вообще». Длинная цепочка `if тип-A / else if тип-B /
else if тип-C` — признак, что различие в поведении должно быть **виртуальным методом** базового класса
(иначе каждый новый наследник требует правки всех цепочек). (Демонстрация 15.)

## Конфигурирование объекта поведения

`Furnace::m_processingPolicy` — `std::unique_ptr<IFurnaceProcessingPolicy>`. Поведение меняется
подстановкой другого объекта поведения, печь не меняется. Реализаций **не менее двух**:

* `StandardProcessingPolicy` — обычная политика: обработка только в `eRunning` (правило ЛР 2);
* `MaintenanceProcessingPolicy` — режим обслуживания: обработка в `eRunning` и `eIdle`.

**Статическое конфигурирование** — объект поведения задаётся при создании (конструктор `Furnace`
ставит `StandardProcessingPolicy`); **динамическое** — замена во время работы
`furnace.SetProcessingPolicy(std::make_unique<MaintenanceProcessingPolicy>());`. По выводу видно,
что `CanProcess()` изменился при том же состоянии печи. `SetProcessingPolicy` — `noexcept`.
Демонстрация 16.

## Исключения предметной области

Проверки правил предметной области, которые **раньше выводили сообщение или молча отказывали**,
теперь **создают исключение** (`throw`); проверка идёт **до** изменения состояния (строгая гарантия
безопасности). Собственное дерево исключений (`domain_error.hpp`), база `DomainError` —
наследник `std::runtime_error`:

`domain_error.hpp`: `DomainError`; `InvalidReading`, `SensorLimitReached`, `TemperatureLimitExceeded`,
`NullCalibration`, `FurnaceNotRunning`, `NoFurnaceAssigned`, `InvalidBatchState`.

| Правило предметной области | Было (ЛР 2/4) | Стало (ЛР 5) | Где создаётся |
|---|---|---|---|
| Показание датчика не отрицательно | сообщение + тихий отказ | `InvalidReading` | `BaseSensor::TakeReading` |
| Калибровка не `nullptr` | сообщение + тихий отказ | `NullCalibration` | `BaseSensor::SetCalibration` |
| Не более `kMaxSensors` датчиков | сообщение + тихий отказ | `SensorLimitReached` | `Furnace::AddSensor` |
| Температура печи не выше `kMaxTemperature` (1200) | сообщение + тихий отказ | `TemperatureLimitExceeded` | `Furnace::UpdateTemperature` |
| Обработка только в готовой печи | `CanProcess` печатал + `false`, тихий отказ | `FurnaceNotRunning` | `Batch::StartProcessing` |
| Печь назначена | сообщение + тихий отказ | `NoFurnaceAssigned` | `Batch::StartProcessing` |
| `Close` только из состояния обработки | сообщение + тихий отказ | `InvalidBatchState` | `Batch::Close` |

* Исключение перехватывается там, где понятно, что с ним делать. **Обработчики `catch` идут от
  частного типа к общему**: `catch (const InvalidReading&)`, затем `catch (const DomainError&)`,
  затем `catch (const std::exception&)`. (Демонстрации 16, 17.)
* **Исключения ловятся по `const&`** (без копирования и срезки). **Нет пустых `catch`** и нет
  перехвата всего «на всякий случай» `catch (...)`.
* `Furnace::CanProcess()` стал чистой проверкой без вывода (`noexcept`); правило решает объект
  поведения; нарушение сообщается исключением вызывающему коду.
* Исключения используются **только для нарушения правил и ошибок**, не для обычного хода программы.
* Свёртка стека (stack unwinding): на пути к `catch` уничтожаются локальные объекты; умные указатели
  не утекают; поэтому **деструкторы не бросают**. **Деструкторы и перемещающие операции помечены
  `noexcept`** (`~BaseSensor`, `~TemperatureSensor`, `~Furnace`, `~Batch`, `~IAlarmCapable`,
  `~IFurnaceProcessingPolicy`, `operator=(&&)`, `SetProcessingPolicy`, ...).

## Сборка и запуск из командной строки (C++, ЛР 5)

### g++ (C++17)

```bat
g++ Lab02_OOP/air_flow_sensor.cpp Lab02_OOP/base_sensor.cpp Lab02_OOP/batch.cpp Lab02_OOP/calibration.cpp Lab02_OOP/furnace.cpp Lab02_OOP/Lab02_OOP.cpp Lab02_OOP/processing_policy.cpp Lab02_OOP/steam_pressure_sensor.cpp Lab02_OOP/temperature_sensor.cpp -o Debug/lab05_cpp.exe -std=c++17
Debug\lab05_cpp.exe
```

### MSBuild / Visual Studio 2019

```bat
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" Lab02_OOP.vcxproj /t:Rebuild /p:Configuration=Debug /p:Platform=x64
Lab02_OOP\x64\Debug\Lab02_OOP.exe
```

(новые файлы `processing_policy.cpp`, `domain_error.hpp`, `i_alarm_capable.hpp`,
`i_furnace_processing_policy.hpp`, `processing_policy.hpp` добавлены в `Lab02_OOP.vcxproj`).
