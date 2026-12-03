#pragma once

#include <string>

namespace incinerator
{

    // Вложенный объект датчика: параметры приведения показания к физической величине.
    // Отдельный класс нужен, чтобы показать разницу поверхностной и глубокой копии:
    // поверхностная копия делит один объект Calibration, глубокая создаёт свой.
    class Calibration
    {
    public:
        Calibration();                                              // конструктор по умолчанию
        Calibration(std::string name, double scale, double offset); // с параметрами

        // Правило нуля: только строки и числа, копирование/перемещение/деструктор
        // генерирует компилятор, свои операции писать не нужно.

        [[nodiscard]] std::string GetName() const;
        [[nodiscard]] double GetScale() const;
        [[nodiscard]] double GetOffset() const;

        void Rename(const std::string& name);
        void SetScale(double scale);
        void SetOffset(double offset);

        // приведение сырого показания: raw * scale + offset
        [[nodiscard]] double Apply(double rawValue) const;

        [[nodiscard]] std::string Describe() const;

        [[nodiscard]] bool operator==(const Calibration& other) const;
        [[nodiscard]] bool operator!=(const Calibration& other) const;

    private:
        std::string m_name{ "default" };
        double m_scale{ 1.0 };
        double m_offset{ 0.0 };
    };

} // namespace incinerator
