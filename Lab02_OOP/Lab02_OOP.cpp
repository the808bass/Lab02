#include "batch.hpp"
#include "furnace.hpp"

#include <cstddef>
#include <iostream>
#include <memory>

using namespace incinerator;

// обычные указатель и ссылка допустимы только как параметры функции,
// которая объектом не владеет и нигде его не сохраняет
void ProcessViaReference(Furnace& furnace)
{
    std::cout << "processing via reference: " << furnace.GetName() << "\n";
    furnace.UpdateTemperature(850.0);
}

void ProcessViaPointer(Furnace* furnace)
{
    std::cout << "processing via pointer: " << furnace->GetName() << "\n";
    furnace->UpdateTemperature(860.0);
}

int main()
{
    std::cout << "1. unique_ptr: composition, the furnace owns its sensors\n";
    {
        std::unique_ptr<Furnace> furnace = std::make_unique<Furnace>(1, "Furnace-A");
        furnace->AddSensor(SensorType::eTemperature, 800.0);
        furnace->AddSensor(SensorType::eAirFlow, 120.0);
        furnace->SetState(Furnace::State::eRunning);
        furnace->UpdateTemperature(850.0);
    } // печь и её датчики уничтожены здесь, без delete
    std::cout << "block exited: furnace and its sensors destroyed automatically\n\n";

    std::cout << "2. unique_ptr: ownership transfer via std::move\n";
    std::unique_ptr<Furnace> first = std::make_unique<Furnace>(2, "Moved-Furnace");
    std::unique_ptr<Furnace> second = std::move(first); // владение передано
    if (!first)
    {
        std::cout << "first is empty: ownership moved to second\n";
    }
    second->SetState(Furnace::State::eRunning);
    second->UpdateTemperature(800.0);
    std::cout << "second now owns: " << second->GetName() << "\n\n";

    std::cout << "3. shared_ptr: the plant furnace has several owners\n";
    std::shared_ptr<Furnace> sharedFurnace = std::make_shared<Furnace>(3, "Furnace-B");
    sharedFurnace->SetState(Furnace::State::eRunning);
    std::cout << "owners: " << sharedFurnace.use_count() << "\n"; // 1
    {
        std::shared_ptr<Furnace> copy = sharedFurnace; // копия указателя — второй владелец
        std::cout << "owners after copy: " << sharedFurnace.use_count() << "\n"; // 2
    } // copy исчез
    std::cout << "owners after copy destroyed: " << sharedFurnace.use_count() << "\n\n"; // 1

    std::cout << "4. weak_ptr: aggregation, the batch does not own the furnace\n";
    {
        Batch batch(100, "household");
        batch.AssignFurnace(sharedFurnace);
        batch.StartProcessing();
        batch.Close();
    }
    std::cout << "batch destroyed, but the furnace is still alive: "
        << sharedFurnace->GetName() << "\n\n";

    std::cout << "5. Rule check: cannot process in idle furnace\n";
    sharedFurnace->SetState(Furnace::State::eIdle);
    {
        Batch batch2(101, "industrial");
        batch2.AssignFurnace(sharedFurnace);
        batch2.StartProcessing(); // проверка правила срабатывает
    }
    std::cout << "rule check demonstrated\n\n";

    std::cout << "6. weak_ptr: lock() returns empty after the last owner is gone\n";
    {
        Batch batch3(102, "construction");
        batch3.AssignFurnace(sharedFurnace);
        sharedFurnace.reset(); // последний владелец отказался от объекта — печь уничтожена
        batch3.StartProcessing(); // lock() пуст — программа корректно обрабатывает
    }

    std::cout << "\n7. Static / dynamic objects, non-owning reference and pointer\n";
    Furnace staticFurnace(4, "Static-Furnace");
    staticFurnace.SetState(Furnace::State::eRunning);
    ProcessViaReference(staticFurnace);
    ProcessViaPointer(&staticFurnace);

    std::unique_ptr<Furnace> heapFurnace = std::make_unique<Furnace>(5, "Heap-Furnace");
    heapFurnace->SetState(Furnace::State::eRunning);
    ProcessViaPointer(heapFurnace.get());
    heapFurnace.reset(); // уничтожена здесь, delete не нужен

    std::cout << "\n8. Array of smart pointers instead of new[] / delete[]\n";
    std::unique_ptr<Furnace> furnaces[2];
    furnaces[0] = std::make_unique<Furnace>(6, "Array-Furnace-1");
    furnaces[1] = std::make_unique<Furnace>(7, "Array-Furnace-2");

    for (std::size_t i = 0; i < 2; ++i)
    {
        furnaces[i]->SetState(Furnace::State::eRunning);
        furnaces[i]->UpdateTemperature(800.0 + i * 10);
    }
    // никаких new/delete в проекте: вся память освобождается сама

    std::cout << "\nend of main\n";
    return 0;
}
