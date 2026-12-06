#include <SSB/Core/CoreRuntime.h>
#include <algorithm>
#include <cmath>

namespace SSB::Core {
void ServiceRegistry::RegisterRaw(std::type_index type, void* service) {
    std::scoped_lock lock(m_Mutex);
    if (service) m_Services.insert_or_assign(type, service);
    else m_Services.erase(type);
}
void* ServiceRegistry::GetRaw(std::type_index type) const {
    std::scoped_lock lock(m_Mutex);
    const auto found = m_Services.find(type);
    return found == m_Services.end() ? nullptr : found->second;
}
void ServiceRegistry::RemoveRaw(std::type_index type) {
    std::scoped_lock lock(m_Mutex); m_Services.erase(type);
}
void ServiceRegistry::Clear() noexcept {
    std::scoped_lock lock(m_Mutex); m_Services.clear();
}
std::size_t ServiceRegistry::GetServiceCount() const noexcept {
    std::scoped_lock lock(m_Mutex); return m_Services.size();
}
void CoreRuntime::Initialize() noexcept {
    m_Services.Clear(); m_Metrics = {}; m_FrameSamples.fill(0.0);
    m_SampleCount = 0; m_SampleSum = 0.0; m_State = RuntimeState::Running;
}
void CoreRuntime::BeginFrame(double deltaSeconds) noexcept {
    if (m_State != RuntimeState::Running || !std::isfinite(deltaSeconds) || deltaSeconds < 0.0) return;
    const std::size_t index = static_cast<std::size_t>(m_Metrics.FrameIndex % WindowSize);
    if (m_SampleCount == WindowSize) m_SampleSum -= m_FrameSamples[index];
    else ++m_SampleCount;
    m_FrameSamples[index] = deltaSeconds; m_SampleSum += deltaSeconds;
    ++m_Metrics.FrameIndex; m_Metrics.DeltaSeconds = deltaSeconds; m_Metrics.ElapsedSeconds += deltaSeconds;
    const double average = m_SampleCount ? m_SampleSum / static_cast<double>(m_SampleCount) : 0.0;
    m_Metrics.AverageFPS = average > 0.0 ? 1.0 / average : 0.0;
    m_Metrics.AverageFrameMilliseconds = average * 1000.0;
    m_Metrics.PeakFrameMilliseconds = std::max(m_Metrics.PeakFrameMilliseconds, deltaSeconds * 1000.0);
}
void CoreRuntime::Shutdown() noexcept {
    m_Services.Clear(); m_State = RuntimeState::Stopped;
}
}
