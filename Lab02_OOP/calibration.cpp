#include "calibration.hpp"

#include <cmath>

namespace incinerator
{

    Calibration::Calibration() = default;

    Calibration::Calibration(std::string name, double scale, double offset)
        : m_name{ std::move(name) }
        , m_scale{ scale }
        , m_offset{ offset }
    {
    }

    std::string Calibration::GetName() const
    {
        return m_name;
    }

    double Calibration::GetScale() const
    {
        return m_scale;
    }

    double Calibration::GetOffset() const
    {
        return m_offset;
    }

    void Calibration::Rename(const std::string& name)
    {
        m_name = name;
    }

    void Calibration::SetScale(double scale)
    {
        m_scale = scale;
    }

    void Calibration::SetOffset(double offset)
    {
        m_offset = offset;
    }

    double Calibration::Apply(double rawValue) const
    {
        return rawValue * m_scale + m_offset;
    }

    std::string Calibration::Describe() const
    {
        return "Calibration[" + m_name + " scale=" + std::to_string(m_scale)
            + " offset=" + std::to_string(m_offset) + "]";
    }

    bool Calibration::operator==(const Calibration& other) const
    {
        return m_name == other.m_name
            && m_scale == other.m_scale
            && m_offset == other.m_offset;
    }

    bool Calibration::operator!=(const Calibration& other) const
    {
        return !(*this == other);
    }

} // namespace incinerator
