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
g++ Lab02_OOP/air_flow_sensor.cpp Lab02_OOP/base_sensor.cpp Lab02_OOP/batch.cpp Lab02_OOP/calibration.cpp Lab02_OOP/furnace.cpp Lab02_OOP/Lab02_OOP.cpp Lab02_OOP/steam_pressure_sensor.cpp Lab02_OOP/temperature_sensor.cpp -o Debug/lab04_cpp.exe -std=c++17
Debug\lab04_cpp.exe
```

### MSBuild / Visual Studio 2019

```bat
"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" Lab02_OOP.vcxproj /t:Rebuild /p:Configuration=Debug /p:Platform=x64
Lab02_OOP\x64\Debug\Lab02_OOP.exe
```

(или открыть `Lab02_OOP.sln` в Visual Studio и F5). Проект настроен на `/std:c++17`.
