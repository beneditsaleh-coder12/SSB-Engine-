#pragma once
#include "PlatformAPI.h"
#include <cstdint>
#include <filesystem>
#include <string>
namespace SSB::Platform {
struct HostInfo {
    std::string OperatingSystem, Architecture;
    std::uint32_t LogicalCpuCores{}, CpuCacheLineBytes{}, SystemMemoryMiB{};
    std::uint8_t PointerBits{};
    bool LittleEndian{};
};
class SSB_PLATFORM_API PlatformSystem final {
public:
    bool Initialize(const std::string& applicationName = "SSBEngine", const std::string& organizationName = "SSB") noexcept;
    void Shutdown() noexcept;
    [[nodiscard]] bool IsInitialized() const noexcept { return m_Initialized; }
    [[nodiscard]] const HostInfo& GetHostInfo() const noexcept { return m_HostInfo; }
    [[nodiscard]] const std::filesystem::path& GetExecutableDirectory() const noexcept { return m_ExecutableDirectory; }
    [[nodiscard]] const std::filesystem::path& GetUserDataDirectory() const noexcept { return m_UserDataDirectory; }
    [[nodiscard]] const std::filesystem::path& GetWorkingDirectory() const noexcept { return m_WorkingDirectory; }
    [[nodiscard]] std::filesystem::path GetUserConfigDirectory() const;
    [[nodiscard]] std::filesystem::path GetUserCacheDirectory() const;
    [[nodiscard]] std::filesystem::path ResolveAssetPath(const std::filesystem::path& path) const;
private:
    HostInfo m_HostInfo{};
    std::filesystem::path m_ExecutableDirectory, m_UserDataDirectory, m_WorkingDirectory;
    bool m_Initialized{};
};
}
