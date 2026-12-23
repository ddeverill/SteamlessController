// Checks which device instance IDs count as "the controller" when the app looks
// for one that Windows has switched off. No controller needed.
#include "app/ControllerNodeId.h"
#include <cstdio>

static int g_failures = 0;

static void Check(bool expected, const wchar_t* id) {
    const bool ok = DeviceRestart::IsControllerInstanceId(id) == expected;
    if (!ok) ++g_failures;
    printf("  %s  %s  %ls\n", ok ? "ok  " : "FAIL", expected ? "controller" : "ignored   ", id);
}

int main() {
    Check(true,  L"HID\\VID_28DE&PID_1304&MI_02&COL03\\8&848213F&0&0002");
    Check(true,  L"HID\\VID_28DE&PID_1304&MI_05&COL03\\8&3833107E&0&0002");
    Check(true,  L"USB\\VID_28DE&PID_1304&MI_03\\B&29887497&0&0003");
    Check(true,  L"USB\\VID_28DE&PID_1304\\FXB996050189F");
    Check(true,  L"usb\\vid_28de&pid_1304&mi_04\\b&29887497&0&0004");
    Check(true,  L"USB\\VID_28DE&PID_1302\\SERIAL");
    Check(true,  L"HID\\VID_28DE&PID_1302&COL03\\7&1&0&0002");
    Check(true,  L"BTHLEDEVICE\\{00001812-0000-1000-8000-00805F9B34FB}_DEV_VID&0228DE_PID&1303_REV&0001\\9&1&0&0001");
    Check(true,  L"HID\\{00001812-0000-1000-8000-00805F9B34FB}_DEV_VID&0228DE_PID&1303&COL03\\A&1&0&0002");
    Check(true,  L"USB\\VID_28DE&PID_1305\\SERIAL");

    // The dock interface from #166, its USB parent, and the puck's serial port.
    Check(false, L"HID\\VID_28DE&PID_1304&MI_06\\8&2CC01DB2&0&0000");
    Check(false, L"USB\\VID_28DE&PID_1304&MI_06\\B&29887497&0&0006");
    Check(false, L"USB\\VID_28DE&PID_1304&MI_00\\B&29887497&0&0000");
    // Other Valve hardware, and other vendors.
    Check(false, L"USB\\VID_28DE&PID_2432\\00E04C000001");
    Check(false, L"USB\\VID_045E&PID_028E\\1&1");

    printf("\n%s (%d failure(s))\n", g_failures ? "FAILED" : "All checks passed", g_failures);
    return g_failures ? 1 : 0;
}
