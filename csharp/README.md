# Лабораторная работа №4 (часть 2, C#): Наследование

Та же иерархия, что в части 1 (C++), перенесённая на C#. Продолжение ЛР 3
(проект C# на .NET Framework 4.7.2). Дополнения ЛР 4 в `Lab4Demonstrations.cs`.

## Иерархия

```
BaseSensor (abstract)
├── TemperatureSensor        // override + base.Describe()
├── AirFlowSensor            // override без base.*
└── SteamPressureSensor sealed // sealed-класс
```

* `BaseSensor` — `abstract`, `namespace Incinerator`; абстрактные члены
  `Type`, `Unit`, `ApplyCalibration(...)`, `Clone()`; виртуальный `Describe()`.
* `protected` `_value` + `protected string Header()`; конструктор `base(...)`.
* `protected BaseSensor()` — базовый конструктор доступен только наследникам.

## Что продемонстрировано (соответствие ЛР 4 ч. 2)

* `abstract` + ≥2 наследника; `override`; `sealed` (класс);
* `: base(...)`; `override` + `base.Method()` в одном классе, без вызова базы в другом;
* `protected`;
* поверхностная копия `MemberwiseClone()`; глубокая копия (конструктор копирования
  `public X(X other) : base(other)`, своя `Calibration`); `Clone()`;
* `this` (поля, `this(...)`, `ReferenceEquals(this, ...)`, передача `this`);
* `static` поле + `static` метод (`NextInventoryNumber()`, `TotalCreated`);
* `Equals` + `GetHashCode` (по содержимому; работает в `HashSet`);
* `using static System.Math;` и псевдоним `using SensorList = System.Collections.Generic.List<Incinerator.BaseSensor>;`;
* в C# нет деструктора C++ и правила пяти; память — сборщик мусора;
  нет конструктора перемещения.

## Сборка и запуск из командной строки

```bat
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" laba3_oop.csproj /t:Rebuild /p:Configuration=Debug
bin\Debug\laba3_oop.exe
```

(или `dotnet msbuild laba3_oop.csproj ...` при установленном .NET SDK; нужен .NET Framework 4.7.2).



---

# Лабораторная работа №5: Полиморфизм (часть 2, C#)

Та же иерархия, что в части 1 (C++), перенесённая на C#. Продолжение ЛР 4 (проект C# на
.NET Framework 4.7.2). Дополнения ЛР 5 в `Lab5Demonstrations.cs` (вызываются из `Program.Main`
после `Lab4Demonstrations.Run()`).

## Что добавлено

### Интерфейсы (`interface`, имя по маске `I*`)

В C# отдельное слово `interface`; только контракт, **без полей** и без реализации.

* `IAlarmCapable` — `bool IsAlarmActive { get; }`, `string GetAlarmMessage();`.
  Реализуют **два** класса: `TemperatureSensor` и `SteamPressureSensor`. `AirFlowSensor` — нет.
  Код работает через интерфейс, не зная конкретных классов (`ReportAlarm(IAlarmCapable source)`).
* `IFurnaceProcessingPolicy` — объект поведения `bool AllowsProcessing(Furnace furnace)`,
  `string DescribePolicy();`. Реализации: `StandardProcessingPolicy`, `MaintenanceProcessingPolicy`.

### Множественное наследование

В C# класс наследуется от одного класса + сколько угодно интерфейсов:
`class TemperatureSensor : BaseSensor, IAlarmCapable`, `class SteamPressureSensor : BaseSensor, IAlarmCapable`
(аналог C++ `class X : public BaseSensor, public IAlarmCapable`). `SteamPressureSensor` — `sealed`.

### Раннее и позднее связывание

* **Позднее:** `virtual` + `override` (`Describe`, `Unit`, `ApplyCalibration`, `Clone`, ...) —
  вызов через переменную базового типа `BaseSensor` выполняет версию наследника.
* **Раннее:** метод **скрытый словом `new`** против `override`. В C# метод виртуален, только если
  объявлен `virtual`; метод наследника с тем же именем без `override` скрывает метод базы — `new`.
  `BaseSensor.GetKind()` невиртуальный; `TemperatureSensor`/`AirFlowSensor`/`SteamPressureSensor`
  объявляют `public new string GetKind()`. Через `BaseSensor`-ссылку вызовется базовая версия,
  через тип наследника — его. (Сравнить с C++, где скрытие не требует слова.)

### Проверка типа во время выполнения

`is` и `as` (аналог C++ `dynamic_cast`): `if (item is IAlarmCapable alarm) { ... }` (сопоставление
с образцом, C# 7); `var maybe = sensor as IAlarmCapable;` возвращает `null`, если не реализует.
Проверка уместна на границе; длинная цепочка проверок типов — признак, что нужен виртуальный метод.

### Стандартный интерфейс `IComparable`

`public abstract class BaseSensor : IComparable<BaseSensor>`; `CompareTo` упорядочивает по `Name`.
`Array.Sort(...)` знает только об `IComparable`. (Аналог C++ `operator<`, только в C# стандартный
интерфейс языка; в C++ для этого не нужна ЛР 5.)

### Конфигурирование объекта поведения

`Furnace.ProcessingPolicy` (`IFurnaceProcessingPolicy`, свойство `Policy`-стиля). Объект поведения
задаётся в конструкторе (**статическое** конфигурирование; по умолчанию `StandardProcessingPolicy`)
и может быть заменён во время работы (**динамическое**: `furnace.ProcessingPolicy = new
MaintenanceProcessingPolicy();`). Печь не меняется; `CanProcess()` делегирует политике. Реализаций
не менее двух. `CanProcess()` — чистая проверка без вывода. Демонстрация `C# ЛР5.5`.

### Исключения предметной области + `finally`

Проверки правил, которые **раньше выводили сообщение или молча отказывали**, теперь бросают
исключение (`throw new ...Exception(...)`); проверка до изменения состояния (строгая гарантия).

Собственное дерево, база `DomainException : Exception`; `*Exception`-имена:

`DomainException`; `InvalidReadingException`, `SensorLimitReachedException`,
`TemperatureLimitExceededException`, `NullCalibrationException`, `FurnaceNotRunningException`,
`NoFurnaceAssignedException`, `InvalidBatchStateException`.

| Правило предметной области | Было (ЛР 2/4) | Стало (ЛР 5) | Где создаётся |
|---|---|---|---|
| Показание датчика не отрицательно | сообщение + тихий отказ | `InvalidReadingException` | `BaseSensor.TakeReading` |
| Калибровка не `null` | сообщение + тихий отказ | `NullCalibrationException` | `BaseSensor.SetCalibration` |
| Не более `MaxSensors` датчиков | сообщение + тихий отказ | `SensorLimitReachedException` | `Furnace.AddSensor` |
| Температура печи не выше `MaxTemperature` (1200) | сообщение + тихий отказ | `TemperatureLimitExceededException` | `Furnace.UpdateTemperature` |
| Обработка только в готовой печи | `CanProcess` печатал + `false`, тихий отказ | `FurnaceNotRunningException` | `Batch.StartProcessing` |
| Печь назначена | сообщение + тихий отказ | `NoFurnaceAssignedException` | `Batch.StartProcessing` |
| `Close` только из состояния обработки | сообщение + тихий отказ | `InvalidBatchStateException` | `Batch.Close` |
| Неизвестное значение `SensorType` | `default: return;` тихий отказ | `ArgumentOutOfRangeException` | `Furnace.AddSensor` |

* `CanProcess()` стал чистой проверкой без вывода; правило решает объект поведения
  `ProcessingPolicy`; нарушение — исключение вызывающему коду. Соответственно `Demonstrations.RuleCheck`
  (ЛР 3) обновлён: вызов в `try/catch (FurnaceNotRunningException)`.
* `try` / `catch`: перехват там, где понятно, что делать; **обработчики `catch` от частного типа к
  общему** (`catch (InvalidReadingException)`, затем `catch (DomainException)`); **нет пустых `catch`**
  и нет `catch (Exception e)` «на всякий случай»; исключения только для нарушений правил и ошибок.
* **`finally`** — действие, которое выполняется при любом исходе: и после успеха, и после исключения
  (печать «finally выполняется всегда» в обоих случаях). В C++ `finally` нет — ту же задачу решает
  деструктор (RAII); освобождение ресурса отдельно делает `using`/`IDisposable` (ЛР 3) — здесь нужен
  именно `finally`. `using` из ЛР 3 (`OperationLog`) сохранён.

## Что изменилось при переносе из C++ (часть 1 -> часть 2)

* `interface` вместо абстрактного класса только из чисто виртуальных методов; имя `I*` сохранено.
* Ключевое слово `class X : BaseSensor, IAlarmCapable` вместо `class X : public BaseSensor, public IAlarmCapable`.
* **Позднее связывание по умолчанию для `virtual`**: в C# метод виртуален только с `virtual`, нужен
  явный `override`; **раннее** — невиртуальный метод и скрытие **словом `new`** (в C++ скрытие без `new`).
* `is`/`as` вместо `dynamic_cast`; `as` -> `null`, без исключения.
* Добавлен стандартный интерфейс **`IComparable<BaseSensor>`** + `Array.Sort` (в части 1 C++ не требуется).
* Собственное исключение — `: Exception` вместо `: std::runtime_error`; `throw new X(...)` вместо `throw X{...}`.
* **`finally`** есть в C# (в C++ его нет); `using` (`IDisposable`) — отдельно.
* Нет `noexcept`: память освобождает сборщик мусора (GC); деструкторов/финализаторов как в C++ нет.
* Объект поведения — поле-интерфейс + свойство `ProcessingPolicy`; в C++ — `std::unique_ptr<IFurnaceProcessingPolicy>`.
* Ссылки: присваивание копирует ссылку, а не объект; `null` вместо `nullptr`.

## Сборка и запуск из командной строки

```bat
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" laba3_oop.csproj /t:Rebuild /p:Configuration=Debug
bin\Debug\laba3_oop.exe
```

(нужен .NET Framework 4.7.2; при установленном .NET SDK можно `dotnet msbuild laba3_oop.csproj ...`).
Новые файлы (`IAlarmCapable.cs`, `IFurnaceProcessingPolicy.cs`, `StandardProcessingPolicy.cs`,
`MaintenanceProcessingPolicy.cs`, `DomainException.cs`, `*Exception.cs`, `Lab5Demonstrations.cs`)
добавлены в `laba3_oop.csproj`. `Console.OutputEncoding = Encoding.UTF8`.

Сдача через Pull Request в `main` из ветки `lab-05-csharp` (только PR, без мержа).
