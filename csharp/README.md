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
