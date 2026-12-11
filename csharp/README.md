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

---

# Лабораторная работа №6: Статический полиморфизм (часть 2, C#)

Перенос части 1 (C++). Перегрузка методов — так же, как в C++; операторы — статические
методы C#; дружественных функций в C# нет — показан ближайший аналог `internal`;
вместо шаблонов с концептами — обобщения (generics) с ограничениями `where`.
По-прежнему ни одного ручного управления памятью.

Ветка `lab-06-csharp`. Сдача через Pull Request в `main` (только PR, без мержа).

## Перегрузка методов: `Furnace.FindSensor` (демонстрация C# ЛР6.1)

Три версии метода (не конструкторы): `FindSensor(SensorType)`, `FindSensor(int inventoryNumber)`,
`FindSensor(string name)` — так же, как в C++: версии различаются числом и типами параметров,
тип возвращаемого значения в выборе не участвует, версию выбирает компилятор по типам аргументов.

## Операторы значимого класса `Money` (демонстрация C# ЛР6.2)

`Money.cs` — `struct` (значимый тип: копируется целиком, как `Money` в C++ ч. 1) с суммой
в копейках. В C# перегрузка операторов разрешена; операторы — **статические методы**:

| Оператор | Почему так |
|---|---|
| `+`, `*` (и `int * Money`) | арифметические, создают **новый** объект; оба порядка аргументов |
| `==`, `!=` | перегружаются **только парой**; опираются на `Equals` (ЛР 4) |
| `<`, `>` | тоже перегружаются только парой |
| `Equals`, `GetHashCode` | переопределяются вместе с `==`/`!=`: без этого предупреждение компилятора, а коллекции и `==` считают равными разные объекты |

`CompareTo` (IComparable) — из ЛР 5; вывод — переопределённый `ToString()` (ЛР 3):
`operator<<` в C# перегрузить нельзя. По выводу видно: `invoice = fine * 12 + processingFee
+ 0.99 -> 371,49 руб.`; сравнения — `True`/`False`; у равных объектов одинаковый `GetHashCode`.

## Вместо дружественных функций: `internal` (демонстрация C# ЛР6.3)

Друзей (friend) в C# нет. Ближайший аналог — модификатор `internal`: член виден всем классам
**этой сборки** (проекта). Разница с `friend`:

* `friend` в C++ открывает закрытые члены **одной конкретной функции**, которую класс сам
  объявляет другом; `internal` открывает член **всему коду сборки** сразу;
* `friend` пишется внутри чужого класса (класс сам решает, кому доверять), `internal` —
  на самом члене;
* «объявить себя другом чужого класса» нельзя ни в C++, ни в C#;
* вывод в поток, ради которого в C++ чаще всего нужен `friend`, в C# делается
  переопределением `ToString()` — обычного виртуального метода.

Демонстрация: `internal string DescribeForAudit()` в `Furnace` вызывается из `Lab6Demonstrations`
(та же сборка) и не был бы виден другой сборке.

## Обобщённый метод с ограничением: `PlantMath.Share<T>` (демонстрация C# ЛР6.4)

`PlantMath.cs`: `static double Share<T>(T part, T whole) where T : struct, IComparable<T>`
— аналог шаблонной функции `Share` с концептом `Numeric` из ч. 1. Ограничение `struct +
IComparable<T>`: значимый тип, умеющий сравниваться (`CompareTo` из ЛР 5).
`where T : INumber<T>` требует .NET 7 и новее; проект на .NET Framework 4.7.2, поэтому
использовано доступное ограничение — это отличие отмечено в отчёте.

Вызов с недопустимым типом закомментирован в коде; компилятор C# (csc, .NET Framework 4)
отклоняет его при компиляции:

```
error CS0453: Тип "string" должен быть типом необнуляемого значения, чтобы его можно было
использовать как параметр "T" в стандартном типе или методе "Incinerator.PlantMath.Share<T>(T, T)"
```

Отличие от C++: `Share(3, 12.0)` в C# **скомпилировалось** — вывод типа C# выбирает общий
тип аргументов (`T = double`), а в C++ вывод `T` из аргументов разных типов — ошибка.

## Обобщённый класс: `SensorBench<T> where T : BaseSensor` (демонстрация C# ЛР6.5)

`SensorBench.cs` — стенд проверки датчиков, аналог шаблонного класса из ч. 1. Ограничение —
абстрактный класс ЛР 4 (`where T : BaseSensor`): `SensorBench<Calibration>` не скомпилируется.
Используется с **тремя** типами: `SensorBench<TemperatureSensor>`, `SensorBench<AirFlowSensor>`,
`SensorBench<BaseSensor>`.

* обычные члены (тип задан параметром класса `T`): `Add`, `Size`, `this[int]` (индексатор —
  вместо C++ `operator[]`), `CountAlarmActive`, `ReleaseAll`;
* **обобщённый метод** `TakeAll<U>(SensorBench<U>) where U : T` — свой параметр `U` помимо
  `T`: перекладывает датчики из более узкого стенда в более общий; обратное не компилируется;
* индексатор возвращает `T`, а не `BaseSensor`: у температурного стенда `WarningThreshold`
  доступен без приведения типа;
* `CountAlarmActive` — `is IAlarmCapable` (интерфейс ЛР 5) внутри обобщённого класса.

Тело обобщённого класса проверяется компилятором **один раз по ограничению** (внутри доступны
только члены `BaseSensor`); шаблон C++ без концепта проверялся бы на каждом конкретном типе
отдельно, и ошибка нашлась бы уже внутри тела. Сообщение компилятора для
`SensorBench<Calibration>`:

```
error CS0311: Не удается использовать тип "Incinerator.Calibration" в качестве параметра типа
"T" для базового типа или метода "Incinerator.SensorBench<T>". Отсутствует неявное
преобразование ссылки из "Incinerator.Calibration" в "Incinerator.BaseSensor".
```

## Что изменилось при переносе с C++ (шаблоны -> обобщения)

| | C++, шаблоны | C#, обобщения |
|---|---|---|
| Сколько версий кода | своя на каждый тип, при компиляции | одна: `T` стирается до ограничения (`BaseSensor`); для значимых типов (struct) версия создаётся во время работы JIT-ом |
| Тип во время работы | известен | известен |
| Где проверяется тип | при инстанцировании; с концептом — сразу | при компиляции, по ограничению |
| Ограничение | `concept` + `requires std::derived_from` | `where T : BaseSensor` / `struct, IComparable<T>` |
| Операторы | свободные функции/методы | статические методы, `==`/`!=` и `<`/`>` — парами |
| Вывод | `operator<<` (часто friend) | `ToString()` |

## Сборка и запуск из командной строки (C#, ЛР 6)

```bat
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" laba3_oop.csproj /t:Rebuild /p:Configuration=Debug
bin\Debug\laba3_oop.exe
```

(нужен .NET Framework 4.7.2). Новые файлы (`Money.cs`, `PlantMath.cs`, `SensorBench.cs`,
`Lab6Demonstrations.cs`) добавлены в `laba3_oop.csproj`; в `Furnace.cs` добавлены
перегруженные `FindSensor` и `internal`-метод `DescribeForAudit`.

---

# Лабораторная работа №7: Контейнеры, алгоритмы и лямбда-функции (часть 2, C#)

Перенос части 1 (C++/STL) на коллекции .NET и LINQ. Ветка lab-07-csharp. Сдача через
Pull Request в main (только PR, без мержа). Аналоги подобраны по таблице из задания.

## Таблица аналогов из кода проекта

| C++ (ч. 1) | C# (ч. 2) | Где в проекте |
|---|---|---|
| std::array<Money, 3> | массив Money[] | плата за тонну по классу отходов (C# ЛР7.1) |
| std::vector<unique_ptr<BaseSensor>> | List<BaseSensor> | датчики: базовый и производные кладутся **напрямую** — коллекции .NET хранят ссылки, умные указатели не нужны |
| std::list<string> | LinkedList<string> | очередь партий: AddLast в конец, Remove из середины |
| std::map<int, Money> | SortedDictionary<int, Money> | плата по номеру печи; обход **по порядку ключей**; проверка ContainsKey (аналог contains); индексатор по отсутствующему ключу бросает исключение — создание через проверку |
| std::span<const Money> | ArraySegment<Money> | Sum(ArraySegment<Money>) — одна функция для массива и его части (
ew ArraySegment<Money>(fees, 0, 2)); «окно»: ничего не копирует, не владеет |
| min_element / max_element (проекция) | OrderBy(...).First() / .Last() | самый короткий/долгий простой; MinBy/MaxBy появились только в .NET 6 |
| ind_if | Find(predicate) | первая незакрытая запись с простоем > 10 минут |
| copy_if + ack_inserter | Where(...).ToList() | незакрытые записи — в отдельный список |
| copy | ToList() | копия журнала целиком |
| emove_if + erase / std::erase_if | RemoveAll(predicate) | убрать закрытые записи — одной функцией |
| anges::sort + лямбда | List.Sort((a, b) => ...) | сортировка журнала по минутам простоя |
| iews::filter + iews::transform | Where(...).Select(...) (без ToList) | фамилии операторов с простоем > 10 — **ленивая** цепочка, вычисляется при обходе |
| 	ransform | Select(...).ToArray() | штраф за каждую минуту простоя (Money * int из ЛР 6) |
| ny_of | Any(...) | есть ли простой дольше 30 минут |
| std::variant + std::visit | bstract class Payment + sealed наследники + switch с pattern matching | оплата штрафа: наличными / картой / списание (C# ЛР7.4) |
| лямбда | лямбда-выражение | предикаты, компараторы, преобразования |
| std::function в поле | поле Func<int, Money> | DowntimeFineCalculator: поведение задаётся лямбдой и заменяется другой (C# ЛР7.6) |
| обобщённая лямбда (uto) | **обобщённый метод** PrintAll<T>(IEnumerable<T>) | обобщённых лямбд в C# нет — у лямбды один конкретный тип параметра |

## Отличия, отмеченные в отчёте

* **Захват переменной:** в C# лямбда захватывает **саму переменную** (как [&] в C++, но без
  риска повиснуть: переменная живёт, пока жива лямбда) — продемонстрировано: limit меняется
  после создания лямбды, и она видит новое значение (C# ЛР7.5). В Java захватывается копия
  «эффективно финальной» переменной — изменить её после создания лямбды нельзя.
  Захват 	his в C# неявный: лямбда в методе класса видит закрытое поле объекта
  (ShiftJournal.CountOverGrace — аналог [this] из ч. 1).
* **Вместо ecord + switch-выражения** (C# 9/8 из памятки) использованы bstract class +
  sealed наследники + классический switch с pattern matching (C# 7): проект собран на
  .NET Framework 4.7.2, где record недоступен. Смысл тот же: обработан каждый вариант оплаты.
* **std::span** на .NET Framework недоступен без пакета System.Memory; использован стандартный
  аналогичный тип **ArraySegment<T>** (указатель на начало + длина, ничего не копирует,
  не владеет). Для List<T> аналога «окна» нет — GetRange возвращает копию.
* **Обобщённых лямбд нет** — заменены обобщённым методом PrintAll<T>.

## Сборка и запуск из командной строки (C#, ЛР 7)

`at
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" laba3_oop.csproj /t:Rebuild /p:Configuration=Debug
bin\Debug\laba3_oop.exe
`

(нужен .NET Framework 4.7.2). Новые файлы (ProcessingEntry.cs, ShiftJournal.cs,
DowntimeFineCalculator.cs, Payment.cs, Lab7Demonstrations.cs) добавлены в laba3_oop.csproj.
