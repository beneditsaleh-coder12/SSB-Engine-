#pragma once

#include "EditorPanel.h"

#include <array>
#include <cstddef>

namespace SSB::Editor
{
    class StatisticsPanel final : public EditorPanel
    {
    public:
        StatisticsPanel() = default;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const noexcept override
        {
            return "Statistics";

        }

        void SetFrameTime(float milliseconds) noexcept;
        void SetFPS(float fps) noexcept;

    private:
        float m_FrameTime = 0.0f;
        float m_FPS = 0.0f;
        float m_SampleClock = 0.0f;
        float m_CPUPercent = 0.0f;
        float m_MemoryMiB = 0.0f;
        float m_SystemMemoryMiB = 0.0f;
        float m_GPUPercent = -1.0f;
        std::array<float, 120> m_CPUHistory{};
        std::array<float, 120> m_MemoryHistory{};
        std::array<float, 120> m_GPUHistory{};
        std::size_t m_HistoryCount = 0;
        std::size_t m_HistoryNext = 0;
    };
}
