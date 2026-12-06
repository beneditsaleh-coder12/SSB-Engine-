#include <SSB/Platform/PlatformSystem.h>
#include <SDL3/SDL.h>
#include <algorithm>
#include <bit>
#include <memory>
#include <system_error>

namespace SSB::Platform {
bool PlatformSystem::Initialize(const std::string& applicationName,
    const std::string& organizationName) noexcept
{
    try {
        std::unique_ptr<const char, void(*)(const char*)> base(SDL_GetBasePath(),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        m_ExecutableDirectory = base ? std::filesystem::u8path(base.get()) : std::filesystem::current_path();
        m_WorkingDirectory = std::filesystem::current_path();
        std::unique_ptr<const char, void(*)(const char*)> pref(
            SDL_GetPrefPath(organizationName.c_str(), applicationName.c_str()),
            [](const char* path) { SDL_free(const_cast<char*>(path)); });
        if (pref) {
            m_UserDataDirectory = std::filesystem::u8path(pref.get());
            std::error_code error;
            std::filesystem::create_directories(GetUserConfigDirectory(), error);
            error.clear();
            std::filesystem::create_directories(GetUserCacheDirectory(), error);
        }
        const char* platform = SDL_GetPlatform();
        m_HostInfo.OperatingSystem = platform ? platform : "Unknown";
#if defined(_M_ARM64) || defined(__aarch64__)
        m_HostInfo.Architecture = "ARM64";
#elif defined(_M_X64) || defined(__x86_64__)
        m_HostInfo.Architecture = "x86_64";
#elif defined(_M_IX86) || defined(__i386__)
        m_HostInfo.Architecture = "x86";
#else
        m_HostInfo.Architecture = "Unknown";
#endif
        m_HostInfo.LogicalCpuCores = static_cast<std::uint32_t>(std::max(SDL_GetNumLogicalCPUCores(), 1));
        m_HostInfo.CpuCacheLineBytes = static_cast<std::uint32_t>(std::max(SDL_GetCPUCacheLineSize(), 0));
        m_HostInfo.SystemMemoryMiB = static_cast<std::uint32_t>(std::max(SDL_GetSystemRAM(), 0));
        m_HostInfo.PointerBits = static_cast<std::uint8_t>(sizeof(void*) * 8);
        m_HostInfo.LittleEndian = std::endian::native == std::endian::little;
        m_Initialized = true;
        return true;
    } catch (...) { return false; }
}
void PlatformSystem::Shutdown() noexcept {
    m_Initialized = false;
    m_ExecutableDirectory.clear(); m_UserDataDirectory.clear(); m_WorkingDirectory.clear();
}
std::filesystem::path PlatformSystem::GetUserConfigDirectory() const { return m_UserDataDirectory / "Config"; }
std::filesystem::path PlatformSystem::GetUserCacheDirectory() const { return m_UserDataDirectory / "Cache"; }
std::filesystem::path PlatformSystem::ResolveAssetPath(const std::filesystem::path& path) const {
    if (path.is_absolute()) return path.lexically_normal();
    const auto fromExecutable = (m_ExecutableDirectory / path).lexically_normal();
    if (std::filesystem::exists(fromExecutable)) return fromExecutable;
    return (m_WorkingDirectory / path).lexically_normal();
}
}
