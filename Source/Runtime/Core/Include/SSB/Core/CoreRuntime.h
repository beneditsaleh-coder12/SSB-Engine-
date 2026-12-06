#pragma once
#include "CoreAPI.h"
#include "ServiceRegistry.h"
#include <array>
#include <cstdint>

namespace SSB::Core {
enum class RuntimeState : std::uint8_t { Cold, Running, Stopped };
struct FrameMetrics {
    std::uint64_t FrameIndex{};
    double DeltaSeconds{};
    double ElapsedSeconds{};
    double AverageFPS{};
    double AverageFrameMilliseconds{};
    double PeakFrameMilliseconds{};
};

// Engine-wide lifecycle and rolling frame telemetry shared with tools/modules.
class SSB_CORE_API CoreRuntime final {
public:
    void Initialize() noexcept;
    void BeginFrame(double deltaSeconds) noexcept;
    void Shutdown() noexcept;
    [[nodiscard]] RuntimeState GetState() const noexcept { return m_State; }
    [[nodiscard]] const FrameMetrics& GetMetrics() const noexcept { return m_Metrics; }
    [[nodiscard]] ServiceRegistry& GetServices() noexcept { return m_Services; }
    [[nodiscard]] const ServiceRegistry& GetServices() const noexcept { return m_Services; }
private:
    static constexpr std::size_t WindowSize = 120;
    RuntimeState m_State{ RuntimeState::Cold };
    FrameMetrics m_Metrics{};
    std::array<double, WindowSize> m_FrameSamples{};
    std::size_t m_SampleCount{};
    double m_SampleSum{};
    ServiceRegistry m_Services{};
};
}
