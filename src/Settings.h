#pragma once
#include <atomic>
#include <cwchar>
#include <string>
#include <windows.h>

namespace mule::settings {
// The overlay publishes preferences only. Apply them on the game script.
// Box ramp: offer the extra steel ramp on box bodies.
inline std::atomic<bool> master{true}, boxRamp{true}, dirty{};

// Plate used for the steel ramp, see choosePlate.
inline std::atomic<int> rampLook{0};
constexpr int RampLooks = 3;
inline void setRampLook(int look) { rampLook = look >= 0 && look < RampLooks ? look : 0; }

inline bool path(wchar_t (&file)[MAX_PATH]) {
    const DWORD n = GetModuleFileNameW(nullptr, file, MAX_PATH);
    auto *slash = n && n < MAX_PATH ? wcsrchr(file, L'\\') : nullptr;
    return slash && wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - file), L"VehicleHauling.ini") == 0;
}
inline void loadFrom(const wchar_t *file) {
    master = GetPrivateProfileIntW(L"Modules", L"Enabled", 1, file) != 0;
    boxRamp = GetPrivateProfileIntW(L"Modules", L"BoxRamp", 1, file) != 0;
    setRampLook(int(GetPrivateProfileIntW(L"Modules", L"RampPlate", 1, file)) - 1);
}
inline void load() {
    wchar_t file[MAX_PATH]{};
    if (path(file))
        loadFrom(file);
}
inline bool saveTo(const wchar_t *file) {
    return WritePrivateProfileStringW(L"Modules", L"Enabled", master ? L"1" : L"0", file) &&
           WritePrivateProfileStringW(L"Modules", L"BoxRamp", boxRamp ? L"1" : L"0", file) &&
           WritePrivateProfileStringW(L"Modules", L"RampPlate", std::to_wstring(rampLook + 1).c_str(), file);
}
inline bool save() {
    wchar_t file[MAX_PATH]{};
    return path(file) && saveTo(file);
}
} // namespace mule::settings
