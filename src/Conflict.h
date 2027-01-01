#pragma once
#include <atomic>
#include <cwchar>
#include <iterator>
#include <windows.h>
#include <psapi.h>

// Enhanced Trucks, the mod this one is based on, uses the same game functions.
namespace mule::conflict {
inline constexpr char message[] =
    "Vehicle Hauling: Enhanced Trucks is loaded. Not starting, remove one of the two mods.";
inline std::atomic<bool> found{};

// VISE may load "EnhancedTrucks.asi" as ".vise-hot\\EnhancedTrucks.<n>.<pid>.asi".
// A renamed copy is still known by its workshop export. Older builds were
// called MuleRamp. `own` marks any generation of this plugin.
inline bool isOriginal(const wchar_t *path, bool workshop, bool own) {
    if (own)
        return false;
    const wchar_t *slash = wcsrchr(path, L'\\');
    const wchar_t *name = slash ? slash + 1 : path;
    return workshop || !_wcsnicmp(name, L"EnhancedTrucks.", 15) || !_wcsnicmp(name, L"MuleRamp.", 9);
}
inline bool originalLoaded() {
    static HMODULE modules[2048];
    DWORD bytes{};
    if (!K32EnumProcessModules(GetCurrentProcess(), modules, sizeof modules, &bytes))
        return false;
    const size_t count = bytes / sizeof *modules;
    for (size_t i = 0; i < count && i < std::size(modules); ++i) {
        wchar_t path[MAX_PATH]{};
        if (!GetModuleFileNameW(modules[i], path, MAX_PATH))
            continue;
        if (isOriginal(path, GetProcAddress(modules[i], "gbw_benson_workshop_v1") != nullptr,
                       GetProcAddress(modules[i], "vehicle_hauling_v1") != nullptr))
            return true;
    }
    return false;
}
} // namespace mule::conflict
