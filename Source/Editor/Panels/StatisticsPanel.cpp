#include "StatisticsPanel.h"

#include "../Core/EditorContext.h"

#include <SSB/UI/Immediate.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <Pdh.h>
#include <PdhMsg.h>
#include <Psapi.h>
#endif

namespace SSB::Editor {
namespace {

struct SystemSample { float CPU = 0.0f, MemoryMiB = 0.0f, GPU = -1.0f; };

#if defined(_WIN32)
std::uint64_t FileTimeValue(const FILETIME& value) {
    ULARGE_INTEGER result{};
    result.LowPart = value.dwLowDateTime;
    result.HighPart = value.dwHighDateTime;
    return result.QuadPart;
}

class WindowsUsageSampler {
public:
    ~WindowsUsageSampler() { if (m_Query) PdhCloseQuery(m_Query); }

    SystemSample Sample() {
        SystemSample result{};
        FILETIME creation{}, exit{}, kernel{}, user{};
        LARGE_INTEGER now{}, frequency{};
        QueryPerformanceCounter(&now);
        QueryPerformanceFrequency(&frequency);
        if (GetProcessTimes(GetCurrentProcess(), &creation, &exit, &kernel, &user) && frequency.QuadPart > 0) {
            const std::uint64_t cpu = FileTimeValue(kernel) + FileTimeValue(user);
            if (m_HasPrevious) {
                const double wall = static_cast<double>(now.QuadPart - m_PreviousWall) /
                    static_cast<double>(frequency.QuadPart);
                const double process = static_cast<double>(cpu - m_PreviousCPU) / 10000000.0;
                SYSTEM_INFO info{};
                GetSystemInfo(&info);
                const DWORD cores = std::max<DWORD>(info.dwNumberOfProcessors, 1);
                result.CPU = static_cast<float>(std::clamp(process / std::max(wall, 0.000001) * 100.0 / cores, 0.0, 100.0));
            }
            m_PreviousWall = now.QuadPart;
            m_PreviousCPU = cpu;
            m_HasPrevious = true;
        }

        PROCESS_MEMORY_COUNTERS_EX memory{};
        memory.cb = sizeof(memory);
        if (GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory), sizeof(memory)))
            result.MemoryMiB = static_cast<float>(memory.WorkingSetSize) / (1024.0f * 1024.0f);

        result.GPU = SampleGPU();
        return result;
    }

private:
    float SampleGPU() {
        if (!m_Query) {
            if (PdhOpenQueryW(nullptr, 0, &m_Query) != ERROR_SUCCESS)
                return -1.0f;
            if (PdhAddEnglishCounterW(m_Query, L"\\GPU Engine(*)\\Utilization Percentage", 0, &m_GPUCounter) != ERROR_SUCCESS) {
                PdhCloseQuery(m_Query);
                m_Query = nullptr;
                m_GPUCounter = nullptr;
                return -1.0f;
            }
            PdhCollectQueryData(m_Query);
            return -1.0f;
        }

        if (PdhCollectQueryData(m_Query) != ERROR_SUCCESS)
            return -1.0f;
        DWORD bytes = 0, count = 0;
        const PDH_STATUS initial = PdhGetFormattedCounterArrayW(m_GPUCounter,
            PDH_FMT_DOUBLE, &bytes, &count, nullptr);
        if (initial != PDH_MORE_DATA || bytes == 0)
            return -1.0f;
        std::vector<std::byte> storage(bytes);
        auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(storage.data());
        if (PdhGetFormattedCounterArrayW(m_GPUCounter, PDH_FMT_DOUBLE,
            &bytes, &count, items) != ERROR_SUCCESS)
            return -1.0f;
        const std::wstring processInstance = L"pid_" + std::to_wstring(GetCurrentProcessId()) + L"_";
        double total = 0.0;
        bool found = false;
        for (DWORD i = 0; i < count; ++i) {
            if (!items[i].szName || std::wstring_view(items[i].szName).find(processInstance) == std::wstring_view::npos)
                continue;
            if (items[i].FmtValue.CStatus == PDH_CSTATUS_VALID_DATA ||
                items[i].FmtValue.CStatus == PDH_CSTATUS_NEW_DATA) {
                total += std::max(0.0, items[i].FmtValue.doubleValue);
                found = true;
            }
        }
        return found ? static_cast<float>(std::clamp(total, 0.0, 100.0)) : -1.0f;
    }

    PDH_HQUERY m_Query = nullptr;
    PDH_HCOUNTER m_GPUCounter = nullptr;
    std::uint64_t m_PreviousCPU = 0;
    std::int64_t m_PreviousWall = 0;
    bool m_HasPrevious = false;
};

SystemSample SampleSystemUsage() {
    static WindowsUsageSampler sampler;
    return sampler.Sample();
}
#else
SystemSample SampleSystemUsage() { return {}; }
#endif

template<std::size_t N>
void DrawGraph(const std::array<float, N>& history, std::size_t count, std::size_t next,
    float maximum, SSB::UI::Color color) {
    using namespace SSB::UI::Immediate;
    constexpr float graphHeight = 72.0f;
    Dummy({0.0f, graphHeight});
    const Float2 min = GetItemRectMin();
    const Float2 max = GetItemRectMax();
    SSB::UI::DrawList* draw = GetWindowDrawList();
    if (!draw || max.x <= min.x || max.y <= min.y)
        return;
    draw->AddRectFilled(min, max, std::uint32_t{0xff202329});
    for (int row = 1; row <= 3; ++row) {
        const float y = min.y + (max.y - min.y) * static_cast<float>(row) / 4.0f;
        draw->AddLine({min.x, y}, {max.x, y}, SSB::UI::Color{0.30f, 0.32f, 0.36f, 0.48f}, 1.0f);
    }
    if (count < 2)
        return;
    const std::size_t first = count == N ? next : 0;
    const float plotWidth = max.x - min.x - 8.0f;
    const float plotHeight = max.y - min.y - 8.0f;
    for (std::size_t i = 1; i < count; ++i) {
        const float previousValue = std::clamp(history[(first + i - 1) % N] / maximum, 0.0f, 1.0f);
        const float currentValue = std::clamp(history[(first + i) % N] / maximum, 0.0f, 1.0f);
        const Float2 a{min.x + 4.0f + plotWidth * static_cast<float>(i - 1) / static_cast<float>(count - 1),
            max.y - 4.0f - plotHeight * previousValue};
        const Float2 b{min.x + 4.0f + plotWidth * static_cast<float>(i) / static_cast<float>(count - 1),
            max.y - 4.0f - plotHeight * currentValue};
        draw->AddLine(a, b, color, 2.0f);
    }
}

}

void StatisticsPanel::OnSSBUIRender(EditorContext& context) {
    using namespace SSB::UI::Immediate;
    if (!m_IsOpen)
        return;

    const auto& frameStats = context.GetDebugStats();
    m_FrameTime = frameStats.FrameTimeMilliseconds;
    m_FPS = frameStats.FPS;
    m_SampleClock += std::max(frameStats.DeltaTime, 0.0f);
    if (m_SampleClock >= 0.5f) {
        m_SampleClock = std::fmod(m_SampleClock, 0.5f);
        const SystemSample sample = SampleSystemUsage();
        m_CPUPercent = sample.CPU;
        m_MemoryMiB = sample.MemoryMiB;
        m_GPUPercent = sample.GPU;
        m_CPUHistory[m_HistoryNext] = m_CPUPercent;
        m_MemoryHistory[m_HistoryNext] = m_MemoryMiB;
        m_GPUHistory[m_HistoryNext] = std::max(m_GPUPercent, 0.0f);
        m_HistoryNext = (m_HistoryNext + 1) % m_CPUHistory.size();
        m_HistoryCount = std::min(m_HistoryCount + 1, m_CPUHistory.size());
    }

    if (Begin("Statistics", &m_IsOpen)) {
        Text("Editor Performance");
        Separator();
        Text("FPS: %.1f     Frame time: %.2f ms", m_FPS, m_FrameTime);
        Text("CPU   %.1f%%", m_CPUPercent);
        DrawGraph(m_CPUHistory, m_HistoryCount, m_HistoryNext, 100.0f, {0.34f, 0.76f, 0.48f, 1.0f});
        Text("Memory   %.0f MiB", m_MemoryMiB);
        const float memoryScale = std::max(256.0f, std::ceil(m_MemoryMiB / 256.0f) * 256.0f);
        DrawGraph(m_MemoryHistory, m_HistoryCount, m_HistoryNext, memoryScale, {0.31f, 0.62f, 0.96f, 1.0f});
        if (m_GPUPercent >= 0.0f) {
            Text("GPU   %.1f%%", m_GPUPercent);
            DrawGraph(m_GPUHistory, m_HistoryCount, m_HistoryNext, 100.0f, {0.91f, 0.61f, 0.31f, 1.0f});
        } else {
            TextDisabled("GPU utilization counter unavailable on this system.");
        }

        if (Engine* runtime = context.GetRuntime()) {
            const auto& physics = runtime->GetPhysicsWorld();
            const auto jobs = runtime->GetJobSystem().GetStats();
            Separator();
            Text("Runtime Systems");
            Text("Physics bodies: %llu  |  contacts: %llu",
                static_cast<unsigned long long>(physics.GetBodyCount()),
                static_cast<unsigned long long>(runtime->GetPhysicsContacts().size()));
            Text("AI agents: %llu  |  animated entities: %llu",
                static_cast<unsigned long long>(runtime->GetAISystem().GetAgentCount()),
                static_cast<unsigned long long>(runtime->GetAnimationSystem().GetAnimatedEntityCount()));
            Text("Jobs: %llu completed / %llu queued / %llu active",
                static_cast<unsigned long long>(jobs.CompletedJobs),
                static_cast<unsigned long long>(jobs.QueuedJobs),
                static_cast<unsigned long long>(jobs.ActiveJobs));
            const auto& host = runtime->GetPlatformSystem().GetHostInfo();
            Text("Host: %s / %s | %u cores | %u MiB RAM",
                host.OperatingSystem.c_str(), host.Architecture.c_str(),
                host.LogicalCpuCores, host.SystemMemoryMiB);
        }
    }
    End();
}

void StatisticsPanel::SetFrameTime(float milliseconds) noexcept { m_FrameTime = milliseconds; }
void StatisticsPanel::SetFPS(float fps) noexcept { m_FPS = fps; }

}
