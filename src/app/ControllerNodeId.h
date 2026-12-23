#pragma once
#include <cwctype>
#include <string>

namespace DeviceRestart {

// Whether switching this devnode off would leave the app without a controller.
//
// Valve's vendor ID alone is far too wide a net: it also covers hardware that
// is no controller (a Wi-Fi adapter, seen as USB\VID_28DE&PID_2432), and the
// parts of a receiver that carry no game input. A disabled dock interface was
// reported as a disabled controller while the controller worked normally
// (#166).
//
// Takes a device instance ID, for a HID collection or any of its parents. USB
// and Bluetooth spell the IDs differently (VID_28DE / VID&0228DE, PID_1303 /
// PID&1303).
inline bool IsControllerInstanceId(const std::wstring& instanceId) {
    std::wstring id = instanceId;
    for (auto& c : id) c = static_cast<wchar_t>(towupper(c));
    const auto has = [&](const wchar_t* token) { return id.find(token) != std::wstring::npos; };

    if (!has(L"VID_28DE") && !has(L"VID&0228DE")) return false;

    // Wired, then Bluetooth.
    if (has(L"PID_1302") || has(L"PID_1303") || has(L"PID&1303")) return true;

    // The puck: interfaces 2 to 5 are its four controller slots. An ID with no
    // interface number is the whole puck, which takes the slots down with it.
    if (has(L"PID_1304"))
        return !has(L"&MI_") || has(L"&MI_02") || has(L"&MI_03")
                             || has(L"&MI_04") || has(L"&MI_05");

    // Nereid receiver: its interface layout has not been seen, so any part of
    // it still counts.
    return has(L"PID_1305");
}

}
