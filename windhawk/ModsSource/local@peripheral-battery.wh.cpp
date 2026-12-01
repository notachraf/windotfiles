// ==WindhawkMod==
// @id              peripheral-battery
// @name            Peripheral Battery
// @description     Battery levels of your mice, keyboards, headsets and controllers in the tray (Bluetooth, Logitech LIGHTSPEED/Bolt/Unifying, Xbox)
// @version         1.0.0
// @author          notachraf
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -lgdi32 -ladvapi32 -lhid -lsetupapi -lcomctl32 -ld2d1 -ldwrite -ldwmapi -loleacc -lwinhttp
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Peripheral Battery

Battery levels of your wireless peripherals in the tray: mice, keyboards,
headsets and game controllers.

Pick the devices you care about and each gets its own battery button on the
taskbar, next to network and volume. The app icon opens a flyout, styled
like the Windows 11 Quick Settings, that lists every device with its level,
charging state and connection.

## Supported devices

* **Bluetooth LE** devices that use the standard battery service: most
  Bluetooth mice, keyboards (for example Royal Kludge in Bluetooth mode),
  Xbox Series X|S controllers and more. Phones, watches and computers are
  ignored.
* **Logitech** devices that use HID++ 2.0 or the older HID++ 1.0,
  connected through a LIGHTSPEED, Bolt or Unifying receiver, their own
  dongle, a USB cable or Bluetooth. For example the PRO X Superlight and
  other G mice and keyboards, older Unifying mice and keyboards, and the PRO
  X Wireless headset. A mouse or keyboard that goes to sleep keeps showing
  its last level for up to 15 minutes.
  * **With G HUB running**, levels come from G HUB itself, so they match
    what G HUB shows exactly, also while charging, with the time left when
    G HUB knows it. Plugging in, unplugging and level changes show the
    moment G HUB reports them.
  * **Without G HUB**, the mod reads the devices directly. Headsets report
    a voltage, read every 2 seconds and turned into a level with G HUB's
    battery model for the device when G HUB is installed. Levels estimated
    from a generic voltage curve are marked approximate.
* **AirPods and Beats** connected over Bluetooth: left, right and case
  levels (in 10% steps), read from the battery broadcast they send to
  nearby Apple devices. The tray shows the lower earbud.
* **Xbox controllers** on the Xbox Wireless Adapter or USB (XInput,
  reported as Full / Medium / Low / Empty).
* **Royal Kludge 2.4G dongles** (experimental): the keyboard is listed while
  it's connected, with its level for models that report one. Some models,
  such as the S98, don't report their battery over 2.4G; use Bluetooth mode
  to see their level.

## Tray

The **app icon** (a keyboard and a phone) is always there: click it for the
flyout, right-click it for a menu. It's dimmed while nothing is connected,
and its tooltip lists every device.

Each device you add to the tray (see Flyout) gets an **indicator**, in the
order you added them. It hides while the device is disconnected and comes
back when it reconnects. Clicking a Logitech device's indicator opens
G HUB.

| Indicator | Meaning |
| --- | --- |
| Battery and `72%` | Battery level |
| `≈70%` | Estimated level (voltage-based) |
| `Full`, `Med`, `Low`, `Empty` | Coarse level (Xbox controllers) |
| Amber / red | At your low battery level / at 10% |
| Green, with a bolt | Charging |
| Dimmed battery and `…` | Connected, waiting for a level |
| Plug | Wired device without a battery level |

Indicators are **taskbar buttons**, drawn in the taskbar by the mod's part
in Explorer, as in the Logitech Battery Tray mod. Where the mod can't add
buttons (an unrecognized taskbar, or 32-bit Windows), or if they don't come
up within 30 seconds, they become **notification icons**: one battery icon
per device, with the level in its tooltip. You can also choose notification
icons in Settings.

## Flyout

* The first line tells you whether anything needs charging, and which
  device.
* Each device shows its level as a bar: your accent color, amber at your low
  battery level, red at 10%. Coarse levels (Xbox controllers) show as three
  segments, and levels estimated from a voltage are marked approximate.
* Devices are listed in the order picked by the *Sort by* setting.
  Click a device to pin it to the top of the list so it stays put; click it
  again to unpin it. Pinned devices keep the order you pinned them in.
* Click a device's level to add it to the tray, or remove it. Levels in the
  tray sit in a highlighted pill with a taskbar glyph. You can also
  right-click a device (or press
  Shift+F10) and choose *Show in the tray*. New devices aren't added on
  their own.
* Click a device's icon (or right-click it and choose *Change icon…*) to
  give it another one: mouse, keyboard, headphones, AirPods and AirPods Pro
  (a pair, a single bud or the case), phone, tablet and more. Taskbar
  buttons show it too. AirPods get the matching AirPods icon by default.
* Right-click a device to pin or unpin it too.
* Bluetooth settings and the mod's settings are one click away. Esc
  or a click outside closes the flyout; Tab and the arrow keys move between
  items.

Right-click the app icon for the same actions as a menu.

## Settings

Click the gear at the bottom of the flyout (or choose *Settings* in the
app icon's menu) to open the Settings page. Changes apply right away; Esc or the
back arrow returns to your devices.

* **Tray**: taskbar buttons or notification icons; where the buttons go
  (far left, before or after network and volume, or by the clock); the
  button icon (battery, device or both); the level and a level bar on the
  buttons; button width and icon size; the color of notification icons
  (auto, white or black); and whether clicking a Logitech device opens
  G HUB.
* **Flyout**: the material and the order of the devices. **Acrylic blur**
  shows a blurred, tinted view of what's behind the flyout; **Simple** is
  plain transparency. With Windows' Transparency effects off, or in high
  contrast, the flyout is solid.
* **Alerts**: a notification when a battery drops to your low level, and
  again at 10% and 5%.
* **Devices**: how often levels are read, and which kinds of devices to look
  for.

Settings made on the Windhawk settings page of earlier versions carry over.

## How it works

Devices are read in the mod's own `windhawk.exe` process (a Windhawk "tool
mod"). A small part of the mod runs in Explorer only to draw the taskbar
buttons: it gets the levels from the tool process through shared memory and
reads no device itself. If that part can't run, the notification icons
still work.

## Credits and license

Icons and Bluetooth logic are based on
[XBatteryStatus](https://github.com/tommaier123/XBatteryStatus) by
tommaier123 (GPL v3). The Logitech headset protocol and fallback voltage curve
come from [HeadsetControl](https://github.com/Sapd/HeadsetControl) (GPL v3),
and the AirPods broadcast format from
[OpenPods](https://github.com/adolfintel/OpenPods) (GPL v3). The G HUB
reading, HID++ 1.0 support and headset handling follow the Logitech Battery
Tray mod by uMk0 (GPL v3 or later), which the taskbar buttons are also
adapted from (with XAML root access from
[Taskbar Folder Menus](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-folder-menus.wh.cpp)
by sb4ssman), with the G HUB protocol from
[LogiBAT](https://github.com/someweirdhuman/LogiBAT) and
[LGBattery](https://github.com/bmrussell/LGBattery), and the battery
features from [Solaar](https://github.com/pwr-Solaar/Solaar). The G HUB
interface is unofficial and may change with G HUB updates; the mod only
connects to it on this computer (127.0.0.1).
This mod is licensed under the GNU GPL v3.
*/
// ==/WindhawkModReadme==

#include <windows.h>

#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <devpropdef.h>
#include <hidsdi.h>
#include <oleacc.h>
#include <sddl.h>
#include <setupapi.h>
#include <shellapi.h>
#include <windowsx.h>
#include <winhttp.h>
#include <xinput.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>

// The taskbar buttons, drawn inside Explorer.
#undef GetCurrentTime
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

#include <windhawk_utils.h>

namespace wf = winrt::Windows::Foundation;
using namespace winrt::Windows::Devices::Bluetooth;
using namespace winrt::Windows::Devices::Bluetooth::Advertisement;
using namespace winrt::Windows::Devices::Bluetooth::GenericAttributeProfile;
using namespace winrt::Windows::Devices::Enumeration;
using namespace winrt::Windows::Devices::Radios;
using namespace winrt::Windows::Storage::Streams;

////////////////////////////////////////////////////////////////////////////////
// Shared state.

enum class IconColor { Auto, White, Black };

std::atomic<IconColor> g_iconColor{IconColor::Auto};
std::atomic<bool> g_acrylic{true};  // flyout material: acrylic blur or simple

enum class SortBy { Name, Battery, Type, Source };
std::atomic<SortBy> g_sortBy{SortBy::Name};

// Device indicators in the tray. Taskbar buttons are drawn by the mod's part
// in Explorer; notification icons are the fallback, and the only kind on
// taskbars the mod can't add buttons to.
enum class TrayDisplay { Buttons, NotificationIcons };
// Where the taskbar buttons go, relative to network and volume.
enum class TrayPosition { AfterOmni, BeforeIcons, BeforeOmni, BeforeClock };
enum class TrayIconStyle { BatteryAndDevice, Battery, Device };
std::atomic<TrayDisplay> g_trayDisplay{TrayDisplay::Buttons};
std::atomic<TrayPosition> g_trayPosition{TrayPosition::AfterOmni};
std::atomic<TrayIconStyle> g_trayIconStyle{TrayIconStyle::BatteryAndDevice};
std::atomic<bool> g_trayShowPercent{true};
std::atomic<bool> g_trayBatteryBar{false};
std::atomic<int> g_trayButtonWidth{80};  // DIPs, 58-120
std::atomic<int> g_trayIconSize{16};     // DIPs, 12-24
std::atomic<bool> g_openGhubOnClick{true};
std::atomic<bool> g_batteryAlert{true};
std::atomic<int> g_lowThreshold{15};
std::atomic<int> g_pollSeconds{10};
std::atomic<bool> g_sourceBluetooth{true};
std::atomic<bool> g_sourceLogitech{true};
std::atomic<bool> g_sourceXInput{true};
std::atomic<bool> g_sourceRk{true};
std::atomic<bool> g_sourceApple{true};

enum class DeviceType { Mouse, Keyboard, Headset, Controller, Other };

enum class ReadingKind {
    Waiting,       // wireless device that hasn't reported a level yet
    WiredNoLevel,  // wired device without a battery level
    Percent,       // exact percentage
    NamedLevel,    // coarse level (XInput: Empty / Low / Medium / Full)
    Unknown,       // connected, but the device never reports a level
};

struct DeviceReading {
    std::wstring key;  // stable identity, unique across sources
    std::wstring name;
    DeviceType type = DeviceType::Other;
    ReadingKind kind = ReadingKind::Waiting;
    int percent = 0;
    std::wstring levelName;
    bool charging = false;
    bool full = false;         // on its charger and fully charged
    bool approximate = false;  // estimated from a voltage or coarse level
    bool viaGhub = false;      // level from Logitech G HUB
    bool wired = false;
    std::wstring detail;  // extra text, e.g. per-earbud levels
};

bool SameReadings(const std::vector<DeviceReading>& a,
                  const std::vector<DeviceReading>& b) {
    return std::equal(
        a.begin(), a.end(), b.begin(), b.end(),
        [](const DeviceReading& x, const DeviceReading& y) {
            return x.key == y.key && x.name == y.name && x.type == y.type &&
                   x.kind == y.kind && x.percent == y.percent &&
                   x.levelName == y.levelName && x.charging == y.charging &&
                   x.full == y.full && x.approximate == y.approximate &&
                   x.viaGhub == y.viaGhub && x.wired == y.wired &&
                   x.detail == y.detail;
        });
}

constexpr UINT WM_APP_TRAY = WM_APP + 1;
constexpr UINT WM_APP_READING = WM_APP + 2;
constexpr UINT WM_APP_SETTINGS = WM_APP + 3;
constexpr UINT kTrayIconId = 1;
constexpr ULONGLONG kDiscoverIntervalMs = 60000;
constexpr UINT kMenuRefresh = 1;
constexpr UINT kMenuOpen = 3;
constexpr UINT kMenuBluetooth = 4;
constexpr UINT kMenuSettings = 5;
constexpr UINT kMenuTrayDeviceBase = 100;

HANDLE g_stopEvent;
HANDLE g_wakeEvent;
HANDLE g_uiReadyEvent;
HANDLE g_uiThread;
HANDLE g_workerThread;
HWND g_hwnd;

// Set from event handlers, consumed by the worker thread.
std::atomic<bool> g_rediscover{false};
std::atomic<bool> g_bleConnectionChanged{false};

// How long BLE readings right after a connect are treated as provisional,
// and how often to poll meanwhile.
constexpr ULONGLONG kSettleMs = 15000;
constexpr DWORD kSettlePollMs = 2000;

std::mutex g_pendingMutex;
std::optional<std::vector<DeviceReading>> g_pending;

void WakeWorker(bool rediscover) {
    if (rediscover) {
        g_rediscover = true;
    }
    SetEvent(g_wakeEvent);
}

void LogWinrtError(const wchar_t* where) {
    try {
        throw;
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"%s failed: 0x%08X %s", where,
               static_cast<uint32_t>(e.code()), e.message().c_str());
    } catch (...) {
        Wh_Log(L"%s failed", where);
    }
}

const wchar_t* TypeLabel(DeviceType type) {
    switch (type) {
        case DeviceType::Mouse:
            return L"Mouse";
        case DeviceType::Keyboard:
            return L"Keyboard";
        case DeviceType::Headset:
            return L"Headset";
        case DeviceType::Controller:
            return L"Controller";
        case DeviceType::Other:
            break;
    }
    return L"Device";
}

////////////////////////////////////////////////////////////////////////////////
// HID helpers.

struct HidInterface {
    std::wstring path;
    USHORT vid = 0;
    USHORT pid = 0;
    USHORT usagePage = 0;
    USHORT usage = 0;
    USHORT inputLength = 0;
    USHORT outputLength = 0;
    std::wstring product;
};

std::vector<HidInterface> EnumerateHid(USHORT vid) {
    std::vector<HidInterface> result;

    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO set = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr,
                                        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) {
        return result;
    }

    SP_DEVICE_INTERFACE_DATA ifd{sizeof(ifd)};
    for (DWORD i = 0;
         SetupDiEnumDeviceInterfaces(set, nullptr, &hidGuid, i, &ifd); i++) {
        DWORD size = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &ifd, nullptr, 0, &size,
                                         nullptr);
        if (size < sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) {
            continue;
        }
        std::vector<BYTE> buffer(size);
        auto* detail =
            reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buffer.data());
        detail->cbSize = sizeof(*detail);
        if (!SetupDiGetDeviceInterfaceDetailW(set, &ifd, detail, size, nullptr,
                                              nullptr)) {
            continue;
        }

        // No access rights needed to query attributes and capabilities.
        HANDLE h = CreateFileW(detail->DevicePath, 0,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                               OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) {
            continue;
        }

        HIDD_ATTRIBUTES attributes{sizeof(attributes)};
        PHIDP_PREPARSED_DATA preparsed = nullptr;
        if (HidD_GetAttributes(h, &attributes) && attributes.VendorID == vid &&
            HidD_GetPreparsedData(h, &preparsed)) {
            HIDP_CAPS caps{};
            if (HidP_GetCaps(preparsed, &caps) == HIDP_STATUS_SUCCESS) {
                HidInterface hid;
                hid.path = detail->DevicePath;
                hid.vid = attributes.VendorID;
                hid.pid = attributes.ProductID;
                hid.usagePage = caps.UsagePage;
                hid.usage = caps.Usage;
                hid.inputLength = caps.InputReportByteLength;
                hid.outputLength = caps.OutputReportByteLength;
                WCHAR product[128] = {};
                if (HidD_GetProductString(h, product, sizeof(product))) {
                    hid.product = product;
                }
                result.push_back(std::move(hid));
            }
            HidD_FreePreparsedData(preparsed);
        }
        CloseHandle(h);
    }

    SetupDiDestroyDeviceInfoList(set);
    return result;
}

// Linear interpolation over a descending voltage table.
int VoltageToPercent(int mv, const int* voltages, const int* percents,
                     int count) {
    if (count <= 0) {
        return 0;
    }
    if (mv >= voltages[0]) {
        return percents[0];
    }
    for (int i = 0; i + 1 < count; i++) {
        if (mv >= voltages[i + 1]) {
            int range = voltages[i] - voltages[i + 1];
            if (range <= 0) {
                return percents[i + 1];
            }
            return percents[i + 1] + ((mv - voltages[i + 1]) *
                                          (percents[i] - percents[i + 1]) +
                                      range / 2) /
                                         range;
        }
    }
    return percents[count - 1];
}

// Voltage-to-percent table, voltages descending.
struct VoltageCurve {
    std::vector<int> mv;
    std::vector<int> percent;

    bool Empty() const { return mv.empty(); }
    int Lookup(int voltage) const {
        return VoltageToPercent(voltage, mv.data(), percent.data(),
                                static_cast<int>(mv.size()));
    }
};

struct BatteryModel {
    VoltageCurve discharge;
    VoltageCurve charging;
};

// The PRO X Wireless headset (046D:0ABA), derived from G HUB's power model
// (discharge time left at each 5%). Used when G HUB isn't installed.
BatteryModel ProXWirelessModel() {
    BatteryModel model;
    model.discharge.mv = {4102, 4053, 4015, 3968, 3936, 3905, 3871,
                          3838, 3812, 3792, 3776, 3763, 3752, 3742,
                          3731, 3717, 3701, 3681, 3659, 3620, 3293};
    for (int p = 100; p >= 0; p -= 5) {
        model.discharge.percent.push_back(p);
    }
    model.charging.mv = {4261, 4224, 4193, 4164, 4139, 4117, 4097,
                         4078, 4062, 4049, 4038, 4029, 4019, 4001,
                         3973, 3942, 3903, 3444};
    for (int p = 85; p >= 0; p -= 5) {
        model.charging.percent.push_back(p);
    }
    return model;
}

std::string ReadWholeFile(const std::wstring& path) {
    std::string data;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return data;
    }
    LARGE_INTEGER size;
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 &&
        size.QuadPart < 16 * 1024 * 1024) {
        data.resize(static_cast<size_t>(size.QuadPart));
        DWORD read = 0;
        if (!ReadFile(file, data.data(), static_cast<DWORD>(data.size()),
                      &read, nullptr)) {
            read = 0;
        }
        data.resize(read);
    }
    CloseHandle(file);
    return data;
}

// Rows of comma-separated numbers in the first CDATA block after `tag`.
std::vector<std::vector<double>> CdataRows(const std::string& xml,
                                           const char* tag) {
    std::vector<std::vector<double>> rows;
    size_t at = xml.find(tag);
    if (at == std::string::npos) {
        return rows;
    }
    size_t begin = xml.find("<![CDATA[", at);
    if (begin == std::string::npos) {
        return rows;
    }
    begin += 9;
    size_t end = xml.find("]]>", begin);
    if (end == std::string::npos) {
        return rows;
    }

    const char* p = xml.c_str() + begin;
    const char* stop = xml.c_str() + end;
    while (p < stop) {
        while (p < stop && isspace(static_cast<unsigned char>(*p))) {
            p++;
        }
        std::vector<double> row;
        while (p < stop && !isspace(static_cast<unsigned char>(*p))) {
            char* next = nullptr;
            double value = strtod(p, &next);
            if (next == p) {
                break;
            }
            row.push_back(value);
            p = next;
            if (p < stop && *p == ',') {
                p++;
            }
        }
        while (p < stop && !isspace(static_cast<unsigned char>(*p))) {
            p++;  // skip anything unparsable
        }
        if (!row.empty()) {
            rows.push_back(std::move(row));
        }
    }
    return rows;
}

// Parses a G HUB power model (`<device>_battery.xml`): a discharge curve of
// (minutes, volts, mAh used) rows and a charging curve of (volts, state of
// charge) rows.
std::optional<std::pair<USHORT, BatteryModel>> ParseGhubBatteryModel(
    const std::string& xml) {
    size_t pidAt = xml.find("pid=\"");
    if (pidAt == std::string::npos) {
        return std::nullopt;
    }
    USHORT pid =
        static_cast<USHORT>(strtoul(xml.c_str() + pidAt + 5, nullptr, 16));

    BatteryModel model;

    std::vector<std::vector<double>> discharge =
        CdataRows(xml, "<discharge");
    discharge.erase(std::remove_if(discharge.begin(), discharge.end(),
                                   [](const std::vector<double>& row) {
                                       return row.size() != 3;
                                   }),
                    discharge.end());
    if (discharge.size() < 2 || discharge.back()[0] <= 0) {
        return std::nullopt;
    }
    // G HUB's percentage is the share of the discharge time left, not of
    // the capacity (mAh): reading it by mAh shows ~4 points more than G HUB
    // around 75%.
    double total = discharge.back()[0];
    for (int p = 100; p >= 0; p -= 5) {
        double used = total * (100 - p) / 100;
        auto row = std::find_if(
            discharge.begin(), discharge.end(),
            [&](const std::vector<double>& r) { return r[0] >= used; });
        int mv = static_cast<int>(
            ((row != discharge.end() ? *row : discharge.back())[1]) * 1000 +
            0.5);
        if (!model.discharge.mv.empty()) {
            mv = std::min(mv, model.discharge.mv.back());
        }
        model.discharge.mv.push_back(mv);
        model.discharge.percent.push_back(p);
    }

    std::vector<std::vector<double>> ascending =
        CdataRows(xml, "<ascending");
    std::vector<std::pair<int, int>> charging;
    for (int p = 0; p <= 100; p += 5) {
        auto row = std::find_if(ascending.begin(), ascending.end(),
                                [&](const std::vector<double>& r) {
                                    return r.size() == 2 && r[1] >= p;
                                });
        if (row == ascending.end()) {
            break;
        }
        int mv = static_cast<int>((*row)[0] * 1000 + 0.5);
        if (!charging.empty()) {
            mv = std::max(mv, charging.back().first);
        }
        charging.push_back({mv, p});
    }
    for (auto it = charging.rbegin(); it != charging.rend(); ++it) {
        model.charging.mv.push_back(it->first);
        model.charging.percent.push_back(it->second);
    }

    return std::make_pair(pid, std::move(model));
}

// Battery models by USB product id: built-in ones, overridden by the ones
// G HUB installed (%ProgramData%\LGHUB\depots\<build>\<package>\
// *_battery.xml).
std::map<USHORT, BatteryModel> LoadBatteryModels() {
    std::map<USHORT, BatteryModel> models;
    models[0x0ABA] = ProXWirelessModel();

    WCHAR programData[MAX_PATH];
    DWORD length = GetEnvironmentVariableW(L"ProgramData", programData,
                                           ARRAYSIZE(programData));
    if (!length || length >= ARRAYSIZE(programData)) {
        return models;
    }
    std::wstring depots = std::wstring(programData) + L"\\LGHUB\\depots\\";

    auto forEach = [](const std::wstring& pattern, bool directories,
                      auto&& callback) {
        WIN32_FIND_DATAW data;
        HANDLE find = FindFirstFileW(pattern.c_str(), &data);
        if (find == INVALID_HANDLE_VALUE) {
            return;
        }
        do {
            bool isDir = data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
            if (isDir != directories || wcscmp(data.cFileName, L".") == 0 ||
                wcscmp(data.cFileName, L"..") == 0) {
                continue;
            }
            callback(std::wstring(data.cFileName));
        } while (FindNextFileW(find, &data));
        FindClose(find);
    };

    forEach(depots + L"*", true, [&](const std::wstring& build) {
        std::wstring buildDir = depots + build + L"\\";
        forEach(buildDir + L"*", true, [&](const std::wstring& package) {
            std::wstring packageDir = buildDir + package + L"\\";
            forEach(packageDir + L"*_battery.xml", false,
                    [&](const std::wstring& file) {
                        auto parsed = ParseGhubBatteryModel(
                            ReadWholeFile(packageDir + file));
                        if (parsed) {
                            Wh_Log(L"G HUB battery model for %04X: %s",
                                   parsed->first, file.c_str());
                            models[parsed->first] = std::move(parsed->second);
                        }
                    });
        });
    });

    return models;
}

////////////////////////////////////////////////////////////////////////////////
// Bluetooth LE battery service. Only used from the worker thread.

class BleProvider {
   public:
    void Init() {
        try {
            for (const auto& radio : Radio::GetRadiosAsync().get()) {
                if (radio.Kind() == RadioKind::Bluetooth) {
                    m_radio = radio;
                    m_radioToken = m_radio.StateChanged(
                        [](const Radio&, const wf::IInspectable&) {
                            WakeWorker(true);
                        });
                    break;
                }
            }
        } catch (...) {
            LogWinrtError(L"GetRadiosAsync");
        }
        if (!m_radio) {
            Wh_Log(L"No Bluetooth adapter found");
        }
    }

    void Discover() {
        if (!RadioOn()) {
            for (auto& pad : m_pads) {
                ReleaseBattery(*pad);
            }
            return;
        }

        DeviceInformationCollection devices{nullptr};
        try {
            devices = DeviceInformation::FindAllAsync(
                          BluetoothLEDevice::GetDeviceSelectorFromPairingState(
                              true))
                          .get();
        } catch (...) {
            LogWinrtError(L"FindAllAsync");
            return;
        }

        std::vector<std::unique_ptr<Pad>> previous = std::move(m_pads);
        std::vector<std::unique_ptr<Pad>> found;

        for (const auto& info : devices) {
            std::wstring id{info.Id()};

            auto known = std::find_if(
                previous.begin(), previous.end(),
                [&](const std::unique_ptr<Pad>& pad) {
                    return pad && pad->id == id;
                });
            if (known != previous.end()) {
                found.push_back(std::move(*known));
                continue;
            }

            if (m_ignored.count(id)) {
                continue;
            }

            BluetoothLEDevice device{nullptr};
            try {
                device = BluetoothLEDevice::FromIdAsync(id).get();
                if (!device) {
                    continue;
                }

                std::optional<DeviceType> type =
                    TypeFromAppearance(device.Appearance());
                if (!type) {
                    // Phones, computers, watches: never peripherals.
                    m_ignored.insert(id);
                    device.Close();
                    continue;
                }

                GattDeviceService service{nullptr};
                if (!FindBatteryCharacteristic(device,
                                               BluetoothCacheMode::Cached,
                                               service)) {
                    device.Close();
                    continue;
                }
                service.Close();

                auto pad = std::make_unique<Pad>();
                pad->id = std::move(id);
                pad->type = *type;
                pad->device = device;
                pad->token = device.ConnectionStatusChanged(
                    [](const BluetoothLEDevice&, const wf::IInspectable&) {
                        g_bleConnectionChanged = true;
                        WakeWorker(false);
                    });
                Wh_Log(L"Found Bluetooth device: %s (%s)",
                       device.Name().c_str(), TypeLabel(*type));
                found.push_back(std::move(pad));
            } catch (const winrt::hresult_invalid_argument&) {
                // Not an LE device after all (e.g. a phone's classic
                // entry); it will never be one.
                m_ignored.insert(id);
            } catch (...) {
                LogWinrtError(L"Inspecting Bluetooth device");
                if (device) {
                    device.Close();
                }
            }
        }

        // Whatever is left in `previous` is no longer paired.
        for (auto& pad : previous) {
            if (pad) {
                ClosePad(*pad);
            }
        }

        m_pads = std::move(found);
    }

    void Poll(std::vector<DeviceReading>& out) {
        g_bleConnectionChanged = false;

        if (!RadioOn()) {
            return;
        }

        for (auto& padPtr : m_pads) {
            Pad& pad = *padPtr;
            if (!EnsureBattery(pad)) {
                continue;
            }
            if (std::optional<DeviceReading> reading = Read(pad)) {
                out.push_back(std::move(*reading));
            } else if (pad.lastReading) {
                // Connected but the read failed; keep the last level.
                out.push_back(*pad.lastReading);
            }
        }
    }

    // While a device settles, the worker polls faster so the real level
    // shows soon.
    bool Settling() {
        return std::any_of(m_pads.begin(), m_pads.end(),
                           [](const std::unique_ptr<Pad>& pad) {
                               return pad->settling && pad->characteristic;
                           });
    }

    void Shutdown() {
        for (auto& pad : m_pads) {
            ClosePad(*pad);
        }
        m_pads.clear();
        if (m_radio) {
            try {
                m_radio.StateChanged(m_radioToken);
            } catch (...) {
            }
            m_radio = nullptr;
        }
    }

   private:
    struct Pad {
        std::wstring id;
        DeviceType type = DeviceType::Other;
        BluetoothLEDevice device{nullptr};
        winrt::event_token token{};

        // Set while connected.
        GattDeviceService service{nullptr};
        GattCharacteristic characteristic{nullptr};
        winrt::event_token valueToken{};
        // Battery level pushed by the device (GATT notification), -1 if
        // none. Shared with the event handler, which may outlive the pad.
        std::shared_ptr<std::atomic<int>> notified =
            std::make_shared<std::atomic<int>>(-1);
        ULONGLONG connectedAt = 0;
        bool settling = false;
        int firstLevel = -1;
        int lastNotified = -1;  // last level the device pushed, -1 if none
        std::optional<DeviceReading> lastReading;
    };

    Radio m_radio{nullptr};
    winrt::event_token m_radioToken{};
    std::vector<std::unique_ptr<Pad>> m_pads;
    std::set<std::wstring> m_ignored;

    bool RadioOn() {
        try {
            return m_radio && m_radio.State() == RadioState::On;
        } catch (...) {
            return false;
        }
    }

    static std::optional<DeviceType> TypeFromAppearance(
        const BluetoothLEAppearance& appearance) {
        uint16_t category = appearance.Category();
        if (category == BluetoothLEAppearanceCategories::Phone() ||
            category == BluetoothLEAppearanceCategories::Computer() ||
            category == BluetoothLEAppearanceCategories::Watch() ||
            category == BluetoothLEAppearanceCategories::Display() ||
            category == BluetoothLEAppearanceCategories::MediaPlayer()) {
            return std::nullopt;
        }
        if (category ==
            BluetoothLEAppearanceCategories::HumanInterfaceDevice()) {
            uint16_t sub = appearance.SubCategory();
            if (sub == BluetoothLEAppearanceSubcategories::Keyboard()) {
                return DeviceType::Keyboard;
            }
            if (sub == BluetoothLEAppearanceSubcategories::Mouse()) {
                return DeviceType::Mouse;
            }
            if (sub == BluetoothLEAppearanceSubcategories::Gamepad() ||
                sub == BluetoothLEAppearanceSubcategories::Joystick()) {
                return DeviceType::Controller;
            }
        }
        return DeviceType::Other;
    }

    // The level Windows shows in Settings (DEVPKEY_Bluetooth_Battery on the
    // BTHLE device node), or -1. Windows' own driver keeps it current from
    // the device's battery notifications. Some devices, such as the Royal
    // Kludge S98, answer a plain read with a fixed 100% and only report
    // their real level in notifications, so this beats reading.
    static int WindowsBatteryLevel(uint64_t address) {
        // {104EA319-6EE2-4701-BD47-8DDBF425BBE5}, 2
        static const DEVPROPKEY kBatteryKey = {
            {0x104EA319, 0x6EE2, 0x4701,
             {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}},
            2};

        HDEVINFO set = SetupDiGetClassDevsW(nullptr, L"BTHLE", nullptr,
                                            DIGCF_ALLCLASSES | DIGCF_PRESENT);
        if (set == INVALID_HANDLE_VALUE) {
            return -1;
        }
        // Instance ids look like BTHLE\DEV_FF23001F2F7E\A&33DB6C13&0&...
        wchar_t want[32];
        swprintf_s(want, L"\\DEV_%012llX\\",
                   static_cast<unsigned long long>(address));
        int level = -1;
        SP_DEVINFO_DATA info{sizeof(info)};
        for (DWORD i = 0; level < 0 && SetupDiEnumDeviceInfo(set, i, &info);
             i++) {
            wchar_t id[200];
            if (!SetupDiGetDeviceInstanceIdW(set, &info, id, ARRAYSIZE(id),
                                             nullptr)) {
                continue;
            }
            _wcsupr_s(id);
            if (!wcsstr(id, want)) {
                continue;
            }
            DEVPROPTYPE type = 0;
            BYTE value = 0;
            if (SetupDiGetDevicePropertyW(set, &info, &kBatteryKey, &type,
                                          &value, sizeof(value), nullptr, 0) &&
                type == DEVPROP_TYPE_BYTE && value <= 100) {
                level = value;
            }
        }
        SetupDiDestroyDeviceInfoList(set);
        return level;
    }

    static GattCharacteristic FindBatteryCharacteristic(
        const BluetoothLEDevice& device,
        BluetoothCacheMode mode,
        GattDeviceService& serviceOut) {
        GattDeviceServicesResult services =
            device.GetGattServicesForUuidAsync(GattServiceUuids::Battery(), mode)
                .get();
        if (services.Status() != GattCommunicationStatus::Success) {
            return nullptr;
        }

        GattCharacteristic match{nullptr};
        for (const auto& service : services.Services()) {
            if (!match) {
                GattCharacteristicsResult characteristics =
                    service
                        .GetCharacteristicsForUuidAsync(
                            GattCharacteristicUuids::BatteryLevel(), mode)
                        .get();
                if (characteristics.Status() ==
                        GattCommunicationStatus::Success &&
                    characteristics.Characteristics().Size() > 0) {
                    match = characteristics.Characteristics().GetAt(0);
                    serviceOut = service;
                    continue;
                }
            }
            service.Close();
        }

        return match;
    }

    static bool IsConnected(Pad& pad) {
        try {
            return pad.device.ConnectionStatus() ==
                   BluetoothConnectionStatus::Connected;
        } catch (...) {
            return false;
        }
    }

    void ClosePad(Pad& pad) {
        ReleaseBattery(pad);
        try {
            pad.device.ConnectionStatusChanged(pad.token);
            pad.device.Close();
        } catch (...) {
        }
        pad.device = nullptr;
    }

    static void ReleaseBattery(Pad& pad) {
        if (pad.characteristic && pad.valueToken) {
            try {
                pad.characteristic.ValueChanged(pad.valueToken);
            } catch (...) {
            }
        }
        pad.valueToken = {};
        if (pad.service) {
            try {
                pad.service.Close();
            } catch (...) {
            }
        }
        pad.service = nullptr;
        pad.characteristic = nullptr;
        pad.lastReading.reset();
    }

    // Asks the device to push its level whenever it changes. Optional:
    // polling still works if the device doesn't support it.
    static void SubscribeToLevelChanges(Pad& pad) {
        try {
            std::weak_ptr<std::atomic<int>> weak = pad.notified;
            pad.valueToken = pad.characteristic.ValueChanged(
                [weak](const GattCharacteristic&,
                       const GattValueChangedEventArgs& args) {
                    try {
                        DataReader reader =
                            DataReader::FromBuffer(args.CharacteristicValue());
                        if (reader.UnconsumedBufferLength() >= 1) {
                            if (auto notified = weak.lock()) {
                                *notified = reader.ReadByte();
                                WakeWorker(false);
                            }
                        }
                    } catch (...) {
                    }
                });

            GattCommunicationStatus result =
                pad.characteristic
                    .WriteClientCharacteristicConfigurationDescriptorAsync(
                        GattClientCharacteristicConfigurationDescriptorValue::
                            Notify)
                    .get();
            if (result != GattCommunicationStatus::Success) {
                Wh_Log(L"Battery notifications unavailable (%d)",
                       static_cast<int>(result));
            }
        } catch (...) {
            LogWinrtError(L"Subscribing to battery notifications");
        }
    }

    // Returns true if the device is connected and its battery
    // characteristic is ready.
    bool EnsureBattery(Pad& pad) {
        if (!IsConnected(pad)) {
            if (pad.characteristic) {
                Wh_Log(L"Disconnected: %s", pad.device.Name().c_str());
                ReleaseBattery(pad);
            }
            return false;
        }

        if (pad.characteristic) {
            return true;
        }

        try {
            GattDeviceService service{nullptr};
            GattCharacteristic characteristic = FindBatteryCharacteristic(
                pad.device, BluetoothCacheMode::Cached, service);
            if (!characteristic) {
                characteristic = FindBatteryCharacteristic(
                    pad.device, BluetoothCacheMode::Uncached, service);
            }
            if (!characteristic) {
                return false;
            }

            pad.service = service;
            pad.characteristic = characteristic;
            pad.connectedAt = GetTickCount64();
            pad.settling = true;
            pad.firstLevel = -1;
            pad.lastNotified = -1;
            *pad.notified = -1;
            Wh_Log(L"Connected to %s", pad.device.Name().c_str());
            SubscribeToLevelChanges(pad);
            return true;
        } catch (...) {
            LogWinrtError(L"Connecting");
            return false;
        }
    }

    std::optional<DeviceReading> Read(Pad& pad) {
        // A value the device pushed itself is always current. Next best is
        // the level Windows keeps from those same notifications, then the
        // last one we received. Only then read from the device (never from
        // the GATT cache, which can hold a stale or default value right after
        // connecting): some devices answer reads with a placeholder.
        int level = pad.notified->exchange(-1);
        bool pushed = level >= 0;
        if (pushed) {
            pad.lastNotified = level;
        } else {
            try {
                level = WindowsBatteryLevel(pad.device.BluetoothAddress());
            } catch (...) {
            }
            if (level >= 0) {
                pushed = true;
            } else if (pad.lastNotified >= 0) {
                level = pad.lastNotified;
                pushed = true;
            }
        }
        if (!pushed) {
            try {
                GattReadResult result =
                    pad.characteristic
                        .ReadValueAsync(BluetoothCacheMode::Uncached)
                        .get();
                if (result.Status() == GattCommunicationStatus::Success) {
                    DataReader reader = DataReader::FromBuffer(result.Value());
                    if (reader.UnconsumedBufferLength() >= 1) {
                        level = reader.ReadByte();
                    }
                }
            } catch (...) {
                LogWinrtError(L"ReadValueAsync");
            }
        }

        if (level < 0) {
            return std::nullopt;
        }

        level = std::clamp(level, 0, 100);

        DeviceReading reading;
        reading.key = L"ble:" + pad.id;
        reading.type = pad.type;
        try {
            reading.name = pad.device.Name();
        } catch (...) {
        }
        if (reading.name.empty()) {
            reading.name = L"Bluetooth device";
        }

        // Right after connecting, some devices report a placeholder level
        // until their fuel gauge settles. Show "waiting" until the device
        // pushes a value, the value changes, or kSettleMs passes.
        if (pad.settling) {
            ULONGLONG elapsed = GetTickCount64() - pad.connectedAt;
            if (pushed || (pad.firstLevel >= 0 && level != pad.firstLevel) ||
                elapsed >= kSettleMs) {
                pad.settling = false;
                Wh_Log(L"%s settled at %d%% after %llu ms",
                       reading.name.c_str(), level, elapsed);
            } else {
                if (pad.firstLevel < 0) {
                    pad.firstLevel = level;
                }
                reading.kind = ReadingKind::Waiting;
                return reading;
            }
        }

        reading.kind = ReadingKind::Percent;
        reading.percent = level;
        pad.lastReading = reading;
        return reading;
    }
};

////////////////////////////////////////////////////////////////////////////////
// Logitech HID++ 1.0 and 2.0 (LIGHTSPEED, Bolt and Unifying receivers,
// devices with their own dongle such as the PRO X Wireless headset, USB
// cables and Bluetooth). Only used from the worker thread.
//
// Requests only: no configuration registers, pairing or firmware writes.

// A packet received outside a request: a battery notification, a
// connection change, or a reply to another app's request (G HUB reads the
// headset's battery itself, and its replies are as good as ours).
struct HidppPacket {
    BYTE data[20] = {};
};

class HidppChannel {
   public:
    enum class Status { Ok, Error, Timeout, Dead };
    // Returns false to hold a reply and keep listening for a better one.
    using Accept = bool (*)(const BYTE* payload);

    HidppChannel() = default;
    HidppChannel(const HidppChannel&) = delete;
    HidppChannel& operator=(const HidppChannel&) = delete;
    ~HidppChannel() { Close(); }

    // `longPath` is the 20-byte collection, `shortPath` the 7-byte one
    // receivers use for HID++ 1.0 (may be empty). `direct`: a device that
    // isn't behind a receiver; some answer as device 0 instead of 0xFF.
    bool Open(const std::wstring& longPath,
              const std::wstring& shortPath,
              bool direct) {
        m_direct = direct;
        if (!m_long.Open(longPath, 20)) {
            return false;
        }
        if (!shortPath.empty() && !m_short.Open(shortPath, 7)) {
            m_short.Close();
        }
        m_writeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        return m_writeEvent != nullptr;
    }

    void Close() {
        m_long.Close();
        m_short.Close();
        if (m_writeEvent) {
            CloseHandle(m_writeEvent);
            m_writeEvent = nullptr;
        }
    }

    bool HasShort() const { return m_short.handle != nullptr; }

    // HID++ 2.0 request on the long collection. On Status::Error, `*error`
    // is the error code and `*legacyError` tells whether it came as a HID++
    // 1.0 error (from a receiver, or from a HID++ 1.0 device).
    Status Request(BYTE device,
                   BYTE feature,
                   BYTE function,
                   const BYTE* params,
                   int paramCount,
                   BYTE (&response)[20],
                   BYTE* error,
                   DWORD timeoutMs,
                   bool* legacyError = nullptr,
                   Accept accept = nullptr) {
        // A new software id for each request, so a late reply to an earlier
        // request (or another app's reply) isn't taken for this one.
        m_softwareId = m_softwareId >= kLastSoftwareId ? kFirstSoftwareId
                                                       : m_softwareId + 1;
        BYTE request[20] = {0x11, device, feature,
                            static_cast<BYTE>((function << 4) | m_softwareId)};
        for (int i = 0; i < paramCount && i < 16; i++) {
            request[4 + i] = params[i];
        }
        return Transact(m_long, request, 20, response, error, timeoutMs,
                        legacyError, accept);
    }

    // HID++ 1.0 register read: `subId` 0x81 (short register, reply on the
    // short collection) or 0x83 (long register, reply on the long one).
    Status ReadRegister(BYTE device,
                        BYTE subId,
                        BYTE reg,
                        const BYTE* params,
                        int paramCount,
                        BYTE (&response)[20],
                        BYTE* error,
                        DWORD timeoutMs) {
        if (!HasShort()) {
            return Status::Error;
        }
        BYTE request[7] = {0x10, device, subId, reg};
        for (int i = 0; i < paramCount && i < 3; i++) {
            request[4 + i] = params[i];
        }
        return Transact(m_short, request, 7, response, error, timeoutMs,
                        nullptr, nullptr);
    }

    // Collects what arrived since the last request, without waiting.
    // Returns false if the device is gone.
    bool Pump() {
        for (int i = 0; i < 64; i++) {
            HidppPacket packet;
            int got = Next(0, packet);
            if (got < 0) {
                return false;
            }
            if (got == 0) {
                break;
            }
            Keep(packet);
        }
        return true;
    }

    std::vector<HidppPacket> TakeUnsolicited() {
        return std::exchange(m_unsolicited, {});
    }

    // Handles that are signaled when a packet arrives.
    void AppendWaitHandles(std::vector<HANDLE>& handles) const {
        for (const Endpoint* e : {&m_long, &m_short}) {
            if (e->handle && e->pending) {
                handles.push_back(e->event);
            }
        }
    }

    // A reply from `actual` answers a request to `expected`.
    bool SameDevice(BYTE expected, BYTE actual) const {
        return expected == actual ||
               (m_direct && expected == 0xFF && actual == 0);
    }

   private:
    struct Endpoint {
        HANDLE handle = nullptr;
        HANDLE event = nullptr;
        OVERLAPPED overlapped{};
        BYTE buffer[64] = {};
        bool pending = false;

        bool Open(const std::wstring& path, int) {
            handle = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                 OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
            if (handle == INVALID_HANDLE_VALUE) {
                handle = nullptr;
                return false;
            }
            event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            return event != nullptr;
        }

        void Close() {
            if (handle) {
                if (pending) {
                    DWORD transferred = 0;
                    CancelIoEx(handle, &overlapped);
                    GetOverlappedResult(handle, &overlapped, &transferred,
                                        TRUE);
                    pending = false;
                }
                CloseHandle(handle);
                handle = nullptr;
            }
            if (event) {
                CloseHandle(event);
                event = nullptr;
            }
        }

        // Keeps a read pending. Returns false if the device is gone.
        bool Arm() {
            if (!handle || pending) {
                return true;
            }
            overlapped = {};
            overlapped.hEvent = event;
            ResetEvent(event);
            if (!ReadFile(handle, buffer, sizeof(buffer), nullptr,
                          &overlapped) &&
                GetLastError() != ERROR_IO_PENDING) {
                return false;
            }
            // Completed or pending: either way the event gets signaled.
            pending = true;
            return true;
        }
    };

    // Waits up to `timeoutMs` for a packet. 1: got one, 0: none, -1: gone.
    int Next(DWORD timeoutMs, HidppPacket& packet) {
        if (!m_long.Arm()) {
            return -1;
        }
        if (!m_short.Arm()) {
            m_short.Close();  // HID++ 1.0 is optional
        }
        HANDLE events[2];
        Endpoint* endpoints[2];
        DWORD count = 0;
        for (Endpoint* e : {&m_long, &m_short}) {
            if (e->handle) {
                events[count] = e->event;
                endpoints[count] = e;
                count++;
            }
        }
        DWORD wait = WaitForMultipleObjects(count, events, FALSE, timeoutMs);
        if (wait == WAIT_TIMEOUT) {
            return 0;
        }
        if (wait >= WAIT_OBJECT_0 + count) {
            return -1;
        }
        Endpoint& e = *endpoints[wait - WAIT_OBJECT_0];
        DWORD transferred = 0;
        bool ok = GetOverlappedResult(e.handle, &e.overlapped, &transferred,
                                      FALSE);
        e.pending = false;
        if (!ok) {
            if (&e == &m_short) {
                m_short.Close();
                return 0;
            }
            return -1;
        }
        memset(packet.data, 0, sizeof(packet.data));
        memcpy(packet.data, e.buffer,
               std::min<DWORD>(transferred, sizeof(packet.data)));
        return transferred >= 4 ? 1 : 0;
    }

    void Keep(const HidppPacket& packet) {
        if (packet.data[0] != 0x10 && packet.data[0] != 0x11) {
            return;
        }
        if (m_unsolicited.size() >= 64) {
            m_unsolicited.erase(m_unsolicited.begin());
        }
        m_unsolicited.push_back(packet);
    }

    Status Transact(Endpoint& out,
                    const BYTE* request,
                    DWORD length,
                    BYTE (&response)[20],
                    BYTE* error,
                    DWORD timeoutMs,
                    bool* legacyError,
                    Accept accept) {
        if (!out.handle) {
            return Status::Error;
        }
        OVERLAPPED write{};
        write.hEvent = m_writeEvent;
        ResetEvent(m_writeEvent);
        DWORD transferred = 0;
        if (!WriteFile(out.handle, request, length, nullptr, &write)) {
            if (GetLastError() != ERROR_IO_PENDING) {
                return Status::Dead;
            }
            if (WaitForSingleObject(m_writeEvent, timeoutMs) != WAIT_OBJECT_0) {
                CancelIoEx(out.handle, &write);
                GetOverlappedResult(out.handle, &write, &transferred, TRUE);
                return Status::Timeout;
            }
        }
        if (!GetOverlappedResult(out.handle, &write, &transferred, FALSE)) {
            return Status::Dead;
        }

        const BYTE device = request[1];
        const BYTE feature = request[2];
        const BYTE address = request[3];
        ULONGLONG deadline = GetTickCount64() + timeoutMs;
        ULONGLONG holdUntil = 0;
        bool held = false;
        while (true) {
            ULONGLONG now = GetTickCount64();
            ULONGLONG limit = held ? std::min(deadline, holdUntil) : deadline;
            if (now >= limit) {
                break;
            }
            HidppPacket packet;
            int got = Next(static_cast<DWORD>(limit - now), packet);
            if (got < 0) {
                return Status::Dead;
            }
            if (got == 0) {
                continue;
            }
            const BYTE* in = packet.data;
            if (!SameDevice(device, in[1])) {
                Keep(packet);
                continue;
            }
            // Errors: 2.0 is 11 <dev> FF <feature> <address> <code>, 1.0 is
            // 10 <dev> 8F <sub id> <address> <code>.
            bool error20 = in[0] == 0x11 && in[2] == 0xFF;
            bool error10 = in[0] == 0x10 && in[2] == 0x8F;
            if ((error20 || error10) && in[3] == feature &&
                in[4] == address) {
                if (error) {
                    *error = in[5];
                }
                if (legacyError) {
                    *legacyError = error10;
                }
                return Status::Error;
            }
            if (in[2] == feature && in[3] == address) {
                memcpy(response, in, sizeof(response));
                if (accept && !accept(in + 4)) {
                    // Some headsets send an empty ADC reply first and the
                    // real one right after, for the same request.
                    held = true;
                    holdUntil = now + kHoldMs;
                    continue;
                }
                return Status::Ok;
            }
            Keep(packet);
        }
        return held ? Status::Ok : Status::Timeout;
    }

    // Software ids we cycle through (0 is reserved for notifications).
    static constexpr BYTE kFirstSoftwareId = 0x02;
    static constexpr BYTE kLastSoftwareId = 0x0F;
    // How long to wait for a better reply after a held one.
    static constexpr DWORD kHoldMs = 300;
    BYTE m_softwareId = kFirstSoftwareId;
    bool m_direct = false;

    Endpoint m_long;
    Endpoint m_short;
    HANDLE m_writeEvent = nullptr;
    std::vector<HidppPacket> m_unsolicited;
};

// Plausible range of a single Li-ion cell, in mV.
constexpr int kMinCellMv = 2500;
constexpr int kMaxCellMv = 4500;

enum class HidppBatteryFeature {
    None,
    Unified,       // 0x1004
    Status,        // 0x1000
    Voltage,       // 0x1001
    Adc,           // 0x1F20 (headsets)
    LegacyCharge,  // HID++ 1.0 register 0x0D
    LegacyStatus,  // HID++ 1.0 register 0x07
};

struct HidppBattery {
    enum class Result { Valid, Off, Invalid };
    Result result = Result::Invalid;
    int percent = 0;
    bool charging = false;
    bool full = false;
    bool approximate = false;
    int mv = 0;  // voltage features only
};

// Decodes a battery reply or notification; `p` is the payload (byte 4 on).
HidppBattery DecodeHidppBattery(HidppBatteryFeature feature, const BYTE* p) {
    HidppBattery b;
    switch (feature) {
        case HidppBatteryFeature::Unified:
            // state of charge, level flags, charging status, external power.
            if (p[0] > 100 || p[2] > 6) {
                return b;
            }
            b.percent = p[0];
            if (b.percent == 0 && p[1]) {
                // Devices without a state of charge report a level only.
                b.percent = (p[1] & 8) ? 90 : (p[1] & 4) ? 50
                            : (p[1] & 2) ? 20 : 5;
                b.approximate = true;
            }
            b.charging = p[2] >= 1 && p[2] <= 3;
            b.full = p[2] == 3;
            break;
        case HidppBatteryFeature::Status:
            // level, next level, status (0 discharging, 1 recharging,
            // 2 almost full, 3 full, 4 slow recharge, 5-6 errors).
            if (p[0] > 100 || p[2] > 6) {
                return b;
            }
            b.percent = p[0];
            b.charging = p[2] >= 1 && p[2] <= 4;
            b.full = p[2] == 3;
            if (b.percent == 0 && b.full) {
                b.percent = 100;
            }
            break;
        case HidppBatteryFeature::Voltage:
        case HidppBatteryFeature::Adc: {
            b.mv = (p[0] << 8) | p[1];
            if (feature == HidppBatteryFeature::Adc) {
                // ADC flags are a status, not independent bits:
                // 1 discharging, 3 charging, 7 full. No voltage with flags
                // 0 or 0F: the headset is off.
                if (b.mv == 0 && (p[2] == 0 || p[2] == 0x0F)) {
                    b.result = HidppBattery::Result::Off;
                    return b;
                }
                if (p[2] != 1 && p[2] != 3 && p[2] != 7) {
                    return b;
                }
                b.charging = (p[2] & 2) != 0;
                b.full = p[2] == 7;
            } else {
                b.charging = (p[2] & 0x80) != 0;
            }
            if (b.mv < kMinCellMv || b.mv > kMaxCellMv) {
                return b;
            }
            break;  // the percentage comes from a curve
        }
        case HidppBatteryFeature::LegacyCharge:
            // Register 0x0D: charge, -, status (high nibble: 3 discharging,
            // 5 recharging, 9 full).
            if (p[0] > 100) {
                return b;
            }
            b.percent = p[0];
            b.charging = (p[2] & 0xF0) == 0x50 || (p[2] & 0xF0) == 0x90;
            b.full = (p[2] & 0xF0) == 0x90;
            break;
        case HidppBatteryFeature::LegacyStatus:
            // Register 0x07: level (1 critical ... 7 full), status flags.
            b.percent = p[0] == 7 ? 90 : p[0] == 5 ? 50 : p[0] == 3 ? 20
                        : p[0] == 1 ? 5 : -1;
            if (b.percent < 0) {
                return b;
            }
            b.approximate = true;
            b.charging = (p[1] & 0x21) == 0x21 || (p[1] & 0x22) == 0x22;
            b.full = (p[1] & 0x22) == 0x22;
            break;
        case HidppBatteryFeature::None:
            return b;
    }
    if (b.full) {
        b.charging = true;  // plugged in
    }
    b.result = HidppBattery::Result::Valid;
    return b;
}

class HidppProvider {
   public:
    void Discover() {
        if (!m_modelsLoaded) {
            m_models = LoadBatteryModels();
            m_modelsLoaded = true;
        }

        std::vector<HidInterface> interfaces = EnumerateHid(0x046D);

        // A receiver has a short (7-byte, HID++ 1.0) and a long (20-byte)
        // collection; they differ in COLxx and the last part of the
        // instance id. Pair them by product id and instance.
        struct Group {
            USHORT pid = 0;
            std::wstring product;
            std::wstring longPath, shortPath;
            bool headset = false;
        };
        std::map<std::wstring, Group> groups;
        for (const auto& hid : interfaces) {
            bool isLong = hid.outputLength == 20 && hid.inputLength == 20 &&
                          (hid.usagePage == 0xFF00 || hid.usagePage == 0xFF43 ||
                           (hid.pid == 0x0AC4 && hid.usagePage == 0x000C));
            bool isShort = hid.usagePage == 0xFF00 && hid.usage == 1 &&
                           hid.outputLength == 7;
            if (!isLong && !isShort) {
                continue;
            }
            std::wstring path = hid.path;
            std::transform(path.begin(), path.end(), path.begin(), towlower);
            size_t first = path.find(L'#');
            size_t begin = first == std::wstring::npos
                               ? first
                               : path.find(L'#', first + 1);
            size_t end = begin == std::wstring::npos
                             ? begin
                             : path.find(L'#', begin + 1);
            std::wstring instance =
                end == std::wstring::npos
                    ? path
                    : path.substr(begin + 1, end - begin - 1);
            size_t suffix = instance.find_last_of(L'&');
            if (suffix != std::wstring::npos) {
                instance.resize(suffix);
            }
            Group& group = groups[std::to_wstring(hid.pid) + L":" + instance];
            group.pid = hid.pid;
            group.product = hid.product;
            if (isLong) {
                group.longPath = hid.path;
                group.headset |= hid.usagePage != 0xFF00;
            } else {
                group.shortPath = hid.path;
            }
        }

        std::vector<std::unique_ptr<Port>> previous = std::move(m_ports);
        std::vector<std::unique_ptr<Port>> found;

        for (auto& [key, group] : groups) {
            if (group.longPath.empty()) {
                continue;
            }

            auto known = std::find_if(
                previous.begin(), previous.end(),
                [&](const std::unique_ptr<Port>& port) {
                    return port && port->path == group.longPath;
                });
            if (known != previous.end()) {
                found.push_back(std::move(*known));
                found.back()->probeEmptySlots = true;
                continue;
            }

            auto port = std::make_unique<Port>();
            port->path = group.longPath;
            port->pid = group.pid;
            port->product = group.product;
            port->headset = group.headset;
            // Receivers (C5xx) address paired devices 1-6; other devices
            // answer as 0xFF.
            port->receiver =
                !group.headset &&
                ((group.pid & 0xFF00) == 0xC500 ||
                 Lowercase(group.product).find(L"receiver") !=
                     std::wstring::npos);
            if (!port->channel.Open(group.longPath, group.shortPath,
                                    !port->receiver)) {
                Wh_Log(L"Can't open Logitech HID device %04X (%u)", group.pid,
                       GetLastError());
                continue;
            }

            if (port->receiver) {
                for (BYTE index = 1; index <= 6; index++) {
                    port->slots.push_back(Slot{index});
                }
            } else {
                port->slots.push_back(Slot{0xFF});
            }
            Wh_Log(L"Found Logitech HID device %04X%s", group.pid,
                   port->channel.HasShort() ? L" (HID++ 1.0 too)" : L"");
            found.push_back(std::move(port));
        }

        m_ports = std::move(found);
    }

    // `full`: read every device; otherwise only the ones due (headsets are
    // read every 2 seconds, and devices whose state is being confirmed).
    void Poll(std::vector<DeviceReading>& out, bool full) {
        // A device plugged in by cable to charge answers both through its
        // receiver and directly over USB. Both readings carry the same key
        // (its unit id); keep one.
        struct Candidate {
            DeviceReading reading;
            bool fresh;   // answered now, not a kept reading
            bool direct;  // over its own cable or dongle
        };
        std::vector<Candidate> candidates;
        ULONGLONG pollStart = GetTickCount64();

        for (auto it = m_ports.begin(); it != m_ports.end();) {
            Port& port = **it;
            bool dead = !port.channel.Pump();
            if (!dead) {
                HandlePackets(port);
            }
            for (Slot& slot : port.slots) {
                if (dead) {
                    break;
                }
                std::vector<DeviceReading> readings;
                if (full || GetTickCount64() >= slot.nextPoll) {
                    if (!PollSlot(port, slot, readings)) {
                        dead = true;
                        break;
                    }
                } else if (slot.shown && slot.last) {
                    readings.push_back(*slot.last);
                }
                for (auto& reading : readings) {
                    candidates.push_back({std::move(reading),
                                          slot.lastAt >= pollStart,
                                          slot.index == 0xFF});
                }
            }
            if (full) {
                port.probeEmptySlots = false;
            }
            if (dead) {
                Wh_Log(L"Logitech HID device %04X removed", port.pid);
                it = m_ports.erase(it);
                continue;
            }
            ++it;
        }

        auto better = [](const Candidate& a, const Candidate& b) {
            if (a.fresh != b.fresh) {
                return a.fresh;
            }
            if (a.reading.charging != b.reading.charging) {
                return a.reading.charging;
            }
            return a.direct && !b.direct;
        };
        std::vector<Candidate> unique;
        for (auto& c : candidates) {
            auto same = std::find_if(
                unique.begin(), unique.end(), [&](const Candidate& u) {
                    return u.reading.key == c.reading.key;
                });
            if (same == unique.end()) {
                unique.push_back(std::move(c));
            } else if (better(c, *same)) {
                *same = std::move(c);
            }
        }
        for (auto& u : unique) {
            out.push_back(std::move(u.reading));
        }
    }

    // When the next device is due, for the worker's wait.
    ULONGLONG NextDue() const {
        ULONGLONG due = kNever;
        for (const auto& port : m_ports) {
            for (const Slot& slot : port->slots) {
                due = std::min(due, slot.nextPoll);
            }
        }
        return due;
    }

    // Handles signaled when a device sends something (a notification, or
    // a reply to G HUB's own request).
    void AppendWaitHandles(std::vector<HANDLE>& handles) const {
        for (const auto& port : m_ports) {
            port->channel.AppendWaitHandles(handles);
        }
    }

    void Shutdown() { m_ports.clear(); }

   private:
    static constexpr ULONGLONG kNever = ~0ULL;

    struct Slot {
        BYTE index;
        bool resolved = false;  // features looked up
        bool everSeen = false;
        bool legacy = false;  // HID++ 1.0 device
        std::wstring name;
        // Unit id (Device Information, 0x0003), the same through a receiver
        // and over a cable. Empty if the device doesn't report one.
        std::wstring unitId;
        DeviceType type = DeviceType::Other;
        BYTE batteryIndex = 0;
        HidppBatteryFeature battery = HidppBatteryFeature::None;
        // Last good reading, shown for a while when the device stops
        // answering (asleep).
        std::optional<DeviceReading> last;
        ULONGLONG lastAt = 0;
        // On screen. A headset that was off must answer for a second
        // before it's shown, and say it's off for 5 seconds before it's
        // hidden: a powered-off headset on its charger blips on and off.
        bool shown = false;
        ULONGLONG validSince = 0;
        ULONGLONG offSince = 0;
        ULONGLONG nextPoll = kNever;
    };

    struct Port {
        std::wstring path;
        USHORT pid = 0;
        std::wstring product;
        bool receiver = false;
        bool headset = false;  // FF43 collection: a headset dongle
        HidppChannel channel;
        std::vector<Slot> slots;
        bool probeEmptySlots = true;
    };

    std::vector<std::unique_ptr<Port>> m_ports;
    std::map<USHORT, BatteryModel> m_models;
    bool m_modelsLoaded = false;

    // Short timeout for slots that never answered: an empty or sleeping
    // receiver slot may not answer at all.
    static constexpr DWORD kProbeTimeoutMs = 300;
    static constexpr DWORD kRequestTimeoutMs = 700;
    // Mice and keyboards sleep after a few idle minutes and stop answering.
    // Keep showing their last level meanwhile.
    static constexpr ULONGLONG kKeepAsleepMs = 15 * 60 * 1000;
    // A headset dongle always answers; silence is a hiccup, not sleep.
    static constexpr ULONGLONG kKeepHeadsetMs = 30 * 1000;
    static constexpr ULONGLONG kConfirmOnMs = 1000;
    static constexpr ULONGLONG kConfirmOffMs = 5000;
    static constexpr ULONGLONG kConfirmPollMs = 1000;
    static constexpr ULONGLONG kHeadsetPollMs = 2000;

    static std::wstring Lowercase(std::wstring text) {
        std::transform(text.begin(), text.end(), text.begin(), towlower);
        return text;
    }

    static bool VoltageBased(const Slot& slot) {
        return slot.battery == HidppBatteryFeature::Voltage ||
               slot.battery == HidppBatteryFeature::Adc;
    }

    // The device's own voltage curve, if known. Only for devices with their
    // own dongle: behind a receiver, the USB product id is the receiver's.
    const VoltageCurve* CurveFor(const Port& port,
                                 const Slot& slot,
                                 bool charging) const {
        if (slot.index != 0xFF) {
            return nullptr;
        }
        auto it = m_models.find(port.pid);
        if (it == m_models.end()) {
            return nullptr;
        }
        const VoltageCurve& curve =
            charging && !it->second.charging.Empty() ? it->second.charging
                                                     : it->second.discharge;
        return curve.Empty() ? nullptr : &curve;
    }

    DeviceReading MakeReading(const Port& port,
                              const Slot& slot,
                              const HidppBattery& b) const {
        DeviceReading reading;
        reading.key = slot.unitId.empty()
                          ? L"hidpp:" + port.path + L"#" +
                                std::to_wstring(slot.index)
                          : L"hidpp:unit:" + slot.unitId;
        reading.name = slot.name;
        reading.type = slot.type;
        reading.kind = ReadingKind::Percent;
        reading.percent = b.percent;
        reading.charging = b.charging;
        reading.full = b.full;
        reading.approximate = b.approximate;

        if (VoltageBased(slot)) {
            if (const VoltageCurve* curve =
                    CurveFor(port, slot, b.charging)) {
                reading.percent = curve->Lookup(b.mv);
            } else if (slot.battery == HidppBatteryFeature::Adc) {
                // HeadsetControl's curve, for headsets without a model.
                static constexpr int kVoltages[] = {4150, 3830, 3780,
                                                    3740, 3670, 3320};
                static constexpr int kPercents[] = {100, 50, 30, 20, 5, 0};
                reading.percent = VoltageToPercent(
                    b.mv, kVoltages, kPercents, ARRAYSIZE(kVoltages));
                reading.approximate = true;
            } else {
                static constexpr int kVoltages[] = {
                    4186, 4067, 3989, 3922, 3859, 3811, 3778,
                    3751, 3717, 3671, 3646, 3579, 3500};
                static constexpr int kPercents[] = {100, 90, 80, 70, 60,
                                                    50,  40, 30, 20, 10,
                                                    5,   2,  0};
                reading.percent = VoltageToPercent(
                    b.mv, kVoltages, kPercents, ARRAYSIZE(kVoltages));
                reading.approximate = true;
            }
            if (b.full) {
                reading.percent = 100;
            }
            // A voltage read while charging is higher than at rest by an
            // amount that depends on the charge current, and the charging
            // curves only fit a battery charged from empty: plugging in a
            // 75% headset reads as ~5%. Charging only adds charge, so never
            // show less than before.
            if (b.charging && slot.last) {
                reading.percent =
                    std::max(reading.percent, slot.last->percent);
            }
        }
        reading.percent = std::clamp(reading.percent, 0, 100);
        return reading;
    }

    enum class Outcome { Valid, Off, Unreachable, Ignore };

    // Applies one result to the slot's state and adds what to show to
    // `out`.
    void Report(Slot& slot,
                Outcome outcome,
                const DeviceReading* reading,
                std::vector<DeviceReading>& out) {
        ULONGLONG now = GetTickCount64();
        switch (outcome) {
            case Outcome::Valid:
                slot.offSince = 0;
                if (!slot.shown && VoltageBased(slot)) {
                    if (!slot.validSince) {
                        slot.validSince = now;
                    }
                    if (now - slot.validSince < kConfirmOnMs) {
                        slot.nextPoll =
                            std::min(slot.nextPoll, now + kConfirmPollMs);
                        return;
                    }
                }
                slot.validSince = 0;
                slot.shown = true;
                slot.last = *reading;
                slot.lastAt = now;
                out.push_back(*reading);
                return;
            case Outcome::Off:
                slot.validSince = 0;
                if (slot.shown && slot.last) {
                    if (!slot.offSince) {
                        slot.offSince = now;
                    }
                    if (now - slot.offSince < kConfirmOffMs) {
                        slot.nextPoll =
                            std::min(slot.nextPoll, now + kConfirmPollMs);
                        out.push_back(*slot.last);
                        return;
                    }
                }
                slot.shown = false;
                slot.offSince = 0;
                slot.last.reset();
                return;
            case Outcome::Unreachable: {
                slot.validSince = 0;
                ULONGLONG keep = slot.battery == HidppBatteryFeature::Adc
                                     ? kKeepHeadsetMs
                                     : kKeepAsleepMs;
                if (slot.shown && slot.last && now - slot.lastAt < keep) {
                    out.push_back(*slot.last);
                } else {
                    slot.shown = false;
                    slot.last.reset();
                }
                return;
            }
            case Outcome::Ignore:
                if (slot.shown && slot.last) {
                    out.push_back(*slot.last);
                }
                return;
        }
    }

    Outcome FromBattery(const Port& port,
                        const Slot& slot,
                        const HidppBattery& b,
                        DeviceReading& reading) const {
        switch (b.result) {
            case HidppBattery::Result::Valid:
                reading = MakeReading(port, slot, b);
                return Outcome::Valid;
            case HidppBattery::Result::Off:
                return Outcome::Off;
            case HidppBattery::Result::Invalid:
                break;
        }
        return Outcome::Ignore;
    }

    // Notifications and replies to other apps' requests.
    void HandlePackets(Port& port) {
        std::vector<DeviceReading> ignored;
        for (const HidppPacket& packet : port.channel.TakeUnsolicited()) {
            const BYTE* in = packet.data;
            for (Slot& slot : port.slots) {
                if (!port.channel.SameDevice(slot.index, in[1])) {
                    continue;
                }
                // Device connection (HID++ 1.0 notification 0x41): look the
                // device up again, now.
                if (in[0] == 0x10 && in[2] == 0x41) {
                    slot.resolved = false;
                    slot.everSeen |= port.receiver;
                    slot.nextPoll = 0;
                    continue;
                }
                if (!slot.resolved || slot.legacy || !slot.batteryIndex ||
                    in[0] != 0x11 || in[2] != slot.batteryIndex ||
                    (in[3] >> 4) != 0) {
                    continue;
                }
                // Function 0 with software id 0 is the battery event. For
                // the ADC, function 0 is also the read: take another app's
                // reply too.
                if ((in[3] & 0x0F) != 0 &&
                    slot.battery != HidppBatteryFeature::Adc) {
                    continue;
                }
                HidppBattery b = DecodeHidppBattery(slot.battery, in + 4);
                DeviceReading reading;
                Outcome outcome = FromBattery(port, slot, b, reading);
                if (outcome == Outcome::Ignore) {
                    continue;
                }
                Report(slot, outcome,
                       outcome == Outcome::Valid ? &reading : nullptr,
                       ignored);
            }
        }
    }

    static DeviceType TypeFromHidpp(BYTE type) {
        switch (type) {
            case 0:  // keyboard
            case 2:  // numpad
                return DeviceType::Keyboard;
            case 3:  // mouse
            case 4:  // trackpad
            case 5:  // trackball
                return DeviceType::Mouse;
            case 8:  // headset
                return DeviceType::Headset;
            case 10:  // steering wheel
            case 11:  // joystick
            case 12:  // gamepad
                return DeviceType::Controller;
        }
        return DeviceType::Other;
    }

    enum class Resolve { Done, Unreachable, Off, Skip, Dead };

    Resolve ResolveSlot(Port& port, Slot& slot) {
        using Status = HidppChannel::Status;
        BYTE r[20];
        BYTE error = 0;
        bool legacyError = false;

        if (!slot.everSeen && !port.probeEmptySlots) {
            return Resolve::Skip;
        }

        // Root feature, function 1: ping / protocol version.
        BYTE ping[3] = {0, 0, 0xA5};
        Status s = port.channel.Request(
            slot.index, 0, 1, ping, 3, r, &error,
            slot.everSeen ? kRequestTimeoutMs : kProbeTimeoutMs, &legacyError);
        if (s == Status::Dead) {
            return Resolve::Dead;
        }
        // A HID++ 1.0 device doesn't know the request (error 1).
        bool legacy = (s == Status::Error && legacyError && error == 1) ||
                      (s == Status::Ok && r[4] < 2);
        if (!legacy && s != Status::Ok) {
            // No answer, or the receiver can't reach it: asleep. A 2.0
            // error from the device itself: switched off.
            return s == Status::Error && !legacyError ? Resolve::Off
                                                      : Resolve::Unreachable;
        }

        slot.name.clear();
        slot.unitId.clear();
        slot.type = DeviceType::Other;
        slot.battery = HidppBatteryFeature::None;
        slot.batteryIndex = 0;
        slot.legacy = legacy;

        if (legacy) {
            ResolveLegacy(port, slot);
        } else {
            ResolveFeatures(port, slot);
        }

        if (port.headset && slot.type == DeviceType::Other) {
            slot.type = DeviceType::Headset;
        }
        if (slot.name.empty()) {
            slot.name = !port.receiver && !port.product.empty()
                            ? port.product
                            : L"Logitech device";
        }
        slot.resolved = true;
        if (!slot.everSeen) {
            slot.everSeen = true;
            Wh_Log(L"Found Logitech device: %s (%s), HID++ %s, battery %d",
                   slot.name.c_str(), TypeLabel(slot.type),
                   legacy ? L"1.0" : L"2.0", static_cast<int>(slot.battery));
        }
        return Resolve::Done;
    }

    void ResolveFeatures(Port& port, Slot& slot) {
        using Status = HidppChannel::Status;
        BYTE r[20];

        auto lookUp = [&](uint16_t id) -> BYTE {
            BYTE params[2] = {static_cast<BYTE>(id >> 8),
                              static_cast<BYTE>(id)};
            if (port.channel.Request(slot.index, 0, 0, params, 2, r, nullptr,
                                     kRequestTimeoutMs) == Status::Ok) {
                return r[4];
            }
            return 0;
        };

        // Feature set (0x0001), function 1, maps an index back to its
        // feature id: used to check each lookup, since reading the wrong
        // feature (the name, say) as the battery gives nonsense.
        BYTE featureSet = lookUp(0x0001);
        if (featureSet &&
            (port.channel.Request(slot.index, featureSet, 1, &featureSet, 1,
                                  r, nullptr, kRequestTimeoutMs) !=
                 Status::Ok ||
             ((r[4] << 8) | r[5]) != 0x0001)) {
            featureSet = 0;  // can't check; trust the lookups
        }
        auto getFeature = [&](uint16_t id) -> BYTE {
            BYTE index = lookUp(id);
            if (!index || !featureSet) {
                return index;
            }
            Status check = port.channel.Request(slot.index, featureSet, 1,
                                                &index, 1, r, nullptr,
                                                kRequestTimeoutMs);
            if (check == Status::Ok && ((r[4] << 8) | r[5]) != id) {
                Wh_Log(L"Feature %04X: index %u is %04X, ignoring", id, index,
                       (r[4] << 8) | r[5]);
                return 0;
            }
            return index;
        };

        if (BYTE nameIndex = getFeature(0x0005)) {
            ReadName(port, slot, nameIndex);
        }

        // Device Information, function 0: entity count, unit id (4 bytes),
        // transports, model ids...
        if (BYTE infoIndex = getFeature(0x0003)) {
            if (port.channel.Request(slot.index, infoIndex, 0, nullptr, 0, r,
                                     nullptr, kRequestTimeoutMs) ==
                    Status::Ok &&
                (r[5] | r[6] | r[7] | r[8]) != 0) {
                wchar_t id[9];
                swprintf_s(id, L"%02X%02X%02X%02X", r[5], r[6], r[7], r[8]);
                slot.unitId = id;
            }
        }

        static constexpr std::pair<uint16_t, HidppBatteryFeature> kFeatures[] =
            {{0x1004, HidppBatteryFeature::Unified},
             {0x1000, HidppBatteryFeature::Status},
             {0x1001, HidppBatteryFeature::Voltage},
             {0x1F20, HidppBatteryFeature::Adc}};
        for (const auto& [id, feature] : kFeatures) {
            if ((slot.batteryIndex = getFeature(id))) {
                slot.battery = feature;
                break;
            }
        }
    }

    // HID++ 1.0: the battery is a register on the device, the name and
    // kind are in the receiver's pairing information.
    void ResolveLegacy(Port& port, Slot& slot) {
        using Status = HidppChannel::Status;
        BYTE r[20];

        for (auto [reg, feature] :
             {std::pair{BYTE{0x0D}, HidppBatteryFeature::LegacyCharge},
              std::pair{BYTE{0x07}, HidppBatteryFeature::LegacyStatus}}) {
            if (port.channel.ReadRegister(slot.index, 0x81, reg, nullptr, 0,
                                          r, nullptr, kRequestTimeoutMs) ==
                    Status::Ok &&
                DecodeHidppBattery(feature, r + 4).result ==
                    HidppBattery::Result::Valid) {
                slot.battery = feature;
                slot.batteryIndex = reg;
                break;
            }
        }

        if (!port.receiver || slot.index < 1 || slot.index > 6) {
            return;
        }
        // Receiver register B5: 0x20+n pairing info (kind at byte 7),
        // 0x40+n the name (length, then the text).
        BYTE info = static_cast<BYTE>(0x20 + slot.index - 1);
        if (port.channel.ReadRegister(0xFF, 0x83, 0xB5, &info, 1, r, nullptr,
                                      kRequestTimeoutMs) == Status::Ok &&
            r[4] == info) {
            switch (r[11] & 0x0F) {
                case 1:  // keyboard
                case 3:  // numpad
                    slot.type = DeviceType::Keyboard;
                    break;
                case 2:  // mouse
                case 8:  // trackball
                case 9:  // touchpad
                    slot.type = DeviceType::Mouse;
                    break;
            }
        }
        BYTE nameInfo = static_cast<BYTE>(0x40 + slot.index - 1);
        if (port.channel.ReadRegister(0xFF, 0x83, 0xB5, &nameInfo, 1, r,
                                      nullptr, kRequestTimeoutMs) ==
                Status::Ok &&
            r[4] == nameInfo) {
            int length = std::min<int>(r[5], 14);
            std::string name(reinterpret_cast<const char*>(r + 6), length);
            name = name.c_str();  // drop any NULs
            if (!name.empty()) {
                int size = MultiByteToWideChar(CP_UTF8, 0, name.c_str(), -1,
                                               nullptr, 0);
                std::wstring wide(size, L'\0');
                MultiByteToWideChar(CP_UTF8, 0, name.c_str(), -1, wide.data(),
                                    size);
                wide.resize(wcslen(wide.c_str()));
                slot.name = std::move(wide);
            }
        }
    }

    // Returns false if the port is gone.
    bool PollSlot(Port& port, Slot& slot, std::vector<DeviceReading>& out) {
        using Status = HidppChannel::Status;
        ULONGLONG now = GetTickCount64();
        // Headsets are read every 2 seconds, everything else with every
        // full poll. Report() may ask for sooner.
        slot.nextPoll = slot.battery == HidppBatteryFeature::Adc
                            ? now + kHeadsetPollMs
                            : kNever;

        if (!slot.resolved) {
            switch (ResolveSlot(port, slot)) {
                case Resolve::Dead:
                    return false;
                case Resolve::Skip:
                    return true;
                case Resolve::Unreachable:
                    Report(slot, Outcome::Unreachable, nullptr, out);
                    return true;
                case Resolve::Off:
                    Report(slot, Outcome::Off, nullptr, out);
                    return true;
                case Resolve::Done:
                    break;
            }
            if (slot.battery == HidppBatteryFeature::Adc) {
                slot.nextPoll = std::min(slot.nextPoll, now + kHeadsetPollMs);
            }
        }

        if (slot.battery == HidppBatteryFeature::None) {
            return true;
        }

        BYTE r[20];
        BYTE error = 0;
        bool legacyError = false;
        Status s;
        if (slot.legacy) {
            s = port.channel.ReadRegister(slot.index, 0x81, slot.batteryIndex,
                                          nullptr, 0, r, &error,
                                          kRequestTimeoutMs);
            legacyError = true;
        } else {
            // Unified battery uses function 1 (get_status), the others
            // function 0. An ADC reply without a voltage is held while a
            // real one may follow.
            BYTE function =
                slot.battery == HidppBatteryFeature::Unified ? 1 : 0;
            HidppChannel::Accept accept =
                slot.battery == HidppBatteryFeature::Adc
                    ? [](const BYTE* p) { return (p[0] | p[1]) != 0; }
                    : nullptr;
            s = port.channel.Request(slot.index, slot.batteryIndex, function,
                                     nullptr, 0, r, &error, kRequestTimeoutMs,
                                     &legacyError, accept);
            if (s == Status::Timeout &&
                slot.battery == HidppBatteryFeature::Adc) {
                s = port.channel.Request(slot.index, slot.batteryIndex,
                                         function, nullptr, 0, r, &error,
                                         kRequestTimeoutMs, &legacyError,
                                         accept);
            }
        }
        if (s == Status::Dead) {
            return false;
        }
        if (s != Status::Ok) {
            // Device off or out of range (the receiver or dongle answers
            // with an error or not at all). Look the features up again when
            // it comes back; it may be a different device.
            slot.resolved = false;
            bool off = s == Status::Error && !legacyError;
            Report(slot, off ? Outcome::Off : Outcome::Unreachable, nullptr,
                   out);
            return true;
        }

        HidppBattery b = DecodeHidppBattery(slot.battery, r + 4);
        DeviceReading reading;
        Outcome outcome = FromBattery(port, slot, b, reading);
        if (outcome == Outcome::Ignore) {
            // Not a battery reading; look the features up again.
            slot.resolved = false;
        }
        Report(slot, outcome, outcome == Outcome::Valid ? &reading : nullptr,
               out);
        return true;
    }

    static void ReadName(Port& port, Slot& slot, BYTE nameIndex) {
        using Status = HidppChannel::Status;
        BYTE r[20];

        if (port.channel.Request(slot.index, nameIndex, 0, nullptr, 0, r,
                                 nullptr, kRequestTimeoutMs) != Status::Ok) {
            return;
        }
        int length = std::min<int>(r[4], 64);

        std::string name;
        while (static_cast<int>(name.size()) < length) {
            BYTE offset = static_cast<BYTE>(name.size());
            if (port.channel.Request(slot.index, nameIndex, 1, &offset, 1, r,
                                     nullptr, kRequestTimeoutMs) !=
                Status::Ok) {
                break;
            }
            int chunk =
                std::min<int>(16, length - static_cast<int>(name.size()));
            name.append(reinterpret_cast<const char*>(r + 4), chunk);
        }
        name = name.c_str();  // drop any NULs

        if (!name.empty()) {
            int size =
                MultiByteToWideChar(CP_UTF8, 0, name.c_str(), -1, nullptr, 0);
            std::wstring wide(size, L'\0');
            MultiByteToWideChar(CP_UTF8, 0, name.c_str(), -1, wide.data(),
                                size);
            wide.resize(wcslen(wide.c_str()));
            slot.name = std::move(wide);
        }

        if (port.channel.Request(slot.index, nameIndex, 2, nullptr, 0, r,
                                 nullptr, kRequestTimeoutMs) == Status::Ok) {
            slot.type = TypeFromHidpp(r[4]);
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// Logitech G HUB. When G HUB runs, its own battery estimate is the most
// accurate one (it tracks the charge over time, also while charging), and
// it's what G HUB shows. Read over G HUB's local websocket
// (ws://127.0.0.1:9010, unofficial; see LogiBAT and LGBattery).
//
// The device list and levels are read with each full poll, from the worker
// thread. In between, a second connection subscribes to G HUB's battery
// events, so charging and level changes show right away.

struct GhubReading {
    std::wstring id;
    std::wstring unitId;  // %08X, as HID++ reports it
    DeviceReading reading;
    double hours = -1;       // time left G HUB reports (shown on battery)
    ULONGLONG revision = 0;  // of the last event applied
};

class GhubClient {
   public:
    GhubClient() = default;
    GhubClient(const GhubClient&) = delete;
    GhubClient& operator=(const GhubClient&) = delete;
    ~GhubClient() { Close(); }

    bool Connected() const { return m_socket != nullptr; }
    HINTERNET Socket() const { return m_socket; }

    // `wait`: receives wait for as long as it takes (the event
    // connection), instead of timing out.
    bool Connect(bool wait = false) {
        Close();
        m_session = WinHttpOpen(L"Peripheral Battery",
                                WINHTTP_ACCESS_TYPE_NO_PROXY,
                                WINHTTP_NO_PROXY_NAME,
                                WINHTTP_NO_PROXY_BYPASS, 0);
        if (!m_session) {
            return false;
        }
        WinHttpSetTimeouts(m_session, 1000, 1000, 1500, kReceiveTimeoutMs);
        m_connection = WinHttpConnect(m_session, L"127.0.0.1", 9010, 0);
        if (!m_connection) {
            Close();
            return false;
        }
        HINTERNET request = WinHttpOpenRequest(
            m_connection, L"GET", L"/", nullptr, WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
        if (!request) {
            Close();
            return false;
        }
        // Never follow a redirect away from the local endpoint.
        DWORD redirects = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
        WinHttpSetOption(request, WINHTTP_OPTION_REDIRECT_POLICY, &redirects,
                         sizeof(redirects));
        DWORD status = 0;
        DWORD size = sizeof(status);
        bool upgraded =
            WinHttpSetOption(request, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET,
                             nullptr, 0) &&
            WinHttpSendRequest(request, L"Sec-WebSocket-Protocol: json\r\n",
                               static_cast<DWORD>(-1), WINHTTP_NO_REQUEST_DATA,
                               0, 0, 0) &&
            WinHttpReceiveResponse(request, nullptr) &&
            WinHttpQueryHeaders(
                request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
                WINHTTP_NO_HEADER_INDEX) &&
            status == 101;
        if (upgraded) {
            // The handshake has a timeout; waiting for events doesn't.
            if (wait) {
                DWORD forever = 0;
                WinHttpSetOption(request, WINHTTP_OPTION_RECEIVE_TIMEOUT,
                                 &forever, sizeof(forever));
            }
            m_socket = WinHttpWebSocketCompleteUpgrade(request, 0);
        }
        WinHttpCloseHandle(request);
        if (!m_socket) {
            Close();
            return false;
        }
        return true;
    }

    void Close() {
        for (HINTERNET* handle : {&m_socket, &m_connection, &m_session}) {
            if (*handle) {
                WinHttpCloseHandle(*handle);
                *handle = nullptr;
            }
        }
    }

    // Throws on a transport error.
    void Send(const std::wstring& path, const wchar_t* verb) {
        winrt::Windows::Data::Json::JsonObject request;
        request.SetNamedValue(
            L"path", winrt::Windows::Data::Json::JsonValue::CreateStringValue(
                         path));
        request.SetNamedValue(
            L"verb", winrt::Windows::Data::Json::JsonValue::CreateStringValue(
                         verb));
        std::string bytes = winrt::to_string(request.Stringify());
        if (WinHttpWebSocketSend(m_socket,
                                 WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE,
                                 bytes.data(),
                                 static_cast<DWORD>(bytes.size())) !=
            NO_ERROR) {
            throw winrt::hresult_error(E_FAIL, L"G HUB send failed");
        }
    }

    // Sends a GET and waits for its response. Throws on a transport error.
    winrt::Windows::Data::Json::JsonObject Get(const std::wstring& path) {
        Send(path, L"GET");
        // Other messages (events) can come in between; skip them.
        ULONGLONG deadline = GetTickCount64() + 3000;
        for (int i = 0; i < 32 && GetTickCount64() < deadline; i++) {
            winrt::Windows::Data::Json::JsonObject response;
            if (!winrt::Windows::Data::Json::JsonObject::TryParse(
                    winrt::to_hstring(Receive()), response)) {
                continue;
            }
            if (response.GetNamedString(L"path", L"") == path) {
                return response;
            }
        }
        throw winrt::hresult_error(E_FAIL, L"No G HUB response");
    }

    // One complete message. Throws on a transport error or a close.
    std::string Receive() {
        std::string message;
        char buffer[16384];
        while (true) {
            DWORD read = 0;
            WINHTTP_WEB_SOCKET_BUFFER_TYPE type;
            if (WinHttpWebSocketReceive(m_socket, buffer, sizeof(buffer),
                                        &read, &type) != NO_ERROR) {
                throw winrt::hresult_error(E_FAIL, L"G HUB receive failed");
            }
            if (type != WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE &&
                type != WINHTTP_WEB_SOCKET_UTF8_FRAGMENT_BUFFER_TYPE) {
                throw winrt::hresult_error(E_FAIL, L"G HUB disconnected");
            }
            message.append(buffer, read);
            if (message.size() > 1024 * 1024) {
                throw winrt::hresult_error(E_FAIL, L"G HUB message too large");
            }
            if (type == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE) {
                return message;
            }
        }
    }

   private:
    static constexpr DWORD kReceiveTimeoutMs = 1500;
    HINTERNET m_session = nullptr;
    HINTERNET m_connection = nullptr;
    HINTERNET m_socket = nullptr;
};

std::wstring GhubHoursLeft(const DeviceReading& r, double hours) {
    if (r.charging || !std::isfinite(hours) || hours <= 0) {
        return L"";
    }
    if (hours < 1) {
        return L"Under 1 h left";
    }
    return L"About " + std::to_wstring(static_cast<int>(std::lround(hours))) +
           L" h left";
}

// Shared by the worker thread and the event thread. The event thread may
// outlive the provider by a moment on shutdown, so it holds a reference.
struct GhubShared {
    std::mutex mutex;
    std::vector<GhubReading> readings;
    ULONGLONG revision = 0;
    bool needList = false;  // read the device list on the next round
    HINTERNET eventSocket = nullptr;
    std::atomic<bool> stop{false};
    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE retry = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    GhubShared() = default;
    GhubShared(const GhubShared&) = delete;
    GhubShared& operator=(const GhubShared&) = delete;
    ~GhubShared() {
        CloseHandle(changed);
        CloseHandle(retry);
    }

    // Applies a /battery/state/changed event. Returns true if anything
    // changed or the device list needs reading.
    bool ApplyEvent(const winrt::Windows::Data::Json::JsonObject& event) {
        if (event.GetNamedString(L"path", L"") != L"/battery/state/changed") {
            return false;
        }
        auto payload = event.GetNamedObject(L"payload", nullptr);
        if (!payload) {
            return false;
        }
        std::wstring id(payload.GetNamedString(L"deviceId", L""));
        if (id.empty()) {
            return false;
        }
        std::lock_guard lock(mutex);
        auto it = std::find_if(readings.begin(), readings.end(),
                               [&](const GhubReading& g) { return g.id == id; });
        if (it == readings.end()) {
            // A device that just came on, or one not in the list yet.
            needList = true;
            return true;
        }
        if (payload.GetNamedBoolean(L"isBatteryRemoved", false)) {
            readings.erase(it);
            return true;
        }
        DeviceReading& r = it->reading;
        DeviceReading before = r;
        bool hasPercent = payload.HasKey(L"percentage");
        bool hasCharging = payload.HasKey(L"charging");
        if (!hasPercent && !hasCharging) {
            return false;
        }
        if (hasPercent) {
            double percent = payload.GetNamedNumber(L"percentage", -1);
            if (!std::isfinite(percent) || percent < 0 || percent > 100) {
                return false;
            }
            r.percent = static_cast<int>(std::lround(percent));
        }
        if (payload.HasKey(L"fullyCharged")) {
            r.full = payload.GetNamedBoolean(L"fullyCharged", false);
        } else if (hasCharging) {
            r.full = r.full && payload.GetNamedBoolean(L"charging", false);
        }
        if (hasCharging) {
            r.charging = payload.GetNamedBoolean(L"charging", false) || r.full;
        }
        if (payload.HasKey(L"mileage")) {
            it->hours = payload.GetNamedNumber(L"mileage", -1);
        }
        r.detail = GhubHoursLeft(r, it->hours);
        it->revision = ++revision;
        return !SameReadings({before}, {r});
    }
};

DWORD WINAPI GhubEventThread(void* param) {
    auto* reference = static_cast<std::shared_ptr<GhubShared>*>(param);
    std::shared_ptr<GhubShared> shared = std::move(*reference);
    delete reference;
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    DWORD backoff = 2000;
    while (!shared->stop) {
        ULONGLONG connectedAt = 0;
        {
            GhubClient client;
            if (client.Connect(true)) {
                {
                    std::lock_guard lock(shared->mutex);
                    shared->eventSocket = client.Socket();
                }
                try {
                    if (!shared->stop) {
                        client.Send(L"/battery/state/changed", L"SUBSCRIBE");
                        connectedAt = GetTickCount64();
                        Wh_Log(L"G HUB battery events connected");
                        // Events may have been missed while disconnected.
                        {
                            std::lock_guard lock(shared->mutex);
                            shared->needList = true;
                        }
                        SetEvent(shared->changed);
                    }
                    while (!shared->stop) {
                        winrt::Windows::Data::Json::JsonObject event;
                        if (winrt::Windows::Data::Json::JsonObject::TryParse(
                                winrt::to_hstring(client.Receive()), event) &&
                            shared->ApplyEvent(event)) {
                            SetEvent(shared->changed);
                        }
                    }
                } catch (...) {
                }
                std::lock_guard lock(shared->mutex);
                shared->eventSocket = nullptr;
            }
        }
        if (shared->stop) {
            break;
        }
        if (connectedAt) {
            Wh_Log(L"G HUB battery events disconnected");
            // It lasted a while: G HUB restarted, or was updated.
            if (GetTickCount64() - connectedAt >= 60000) {
                backoff = 2000;
            }
        }
        HANDLE handles[] = {g_stopEvent, shared->retry};
        DWORD wait = WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE,
                                            backoff);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) {
            break;
        }
        // Retry: the worker just reached G HUB.
        backoff = wait == WAIT_OBJECT_0 + 1
                      ? 2000
                      : std::min<DWORD>(backoff * 2, 60000);
    }

    winrt::uninit_apartment();
    return 0;
}

class GhubProvider {
   public:
    GhubProvider() = default;
    GhubProvider(const GhubProvider&) = delete;
    GhubProvider& operator=(const GhubProvider&) = delete;
    ~GhubProvider() { Shutdown(); }

    // Signaled when an event changed a level, or the list needs reading.
    HANDLE ChangedEvent() const { return m_shared->changed; }

    // `full`: a full poll, which reads G HUB's device list and levels.
    // Otherwise the levels G HUB's events left are used, and the list is
    // read only when an event named a device that isn't in it.
    void Poll(std::vector<GhubReading>& out, bool full) {
        StartEvents();
        bool list = full;
        {
            std::lock_guard lock(m_shared->mutex);
            list |= std::exchange(m_shared->needList, false);
        }
        if (list) {
            Refresh();
        }
        std::lock_guard lock(m_shared->mutex);
        out = m_shared->readings;
    }

    void Shutdown() {
        m_client.Close();
        if (!m_thread) {
            return;
        }
        m_shared->stop = true;
        SetEvent(m_shared->retry);
        {
            // Closing the connection ends the event thread's wait.
            std::lock_guard lock(m_shared->mutex);
            if (m_shared->eventSocket) {
                WinHttpWebSocketShutdown(m_shared->eventSocket,
                                         WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS,
                                         nullptr, 0);
            }
        }
        WaitForSingleObject(m_thread, 2000);
        CloseHandle(m_thread);
        m_thread = nullptr;
    }

   private:
    void StartEvents() {
        if (m_thread) {
            return;
        }
        auto* reference = new std::shared_ptr<GhubShared>(m_shared);
        m_thread =
            CreateThread(nullptr, 0, GhubEventThread, reference, 0, nullptr);
        if (!m_thread) {
            delete reference;
        }
    }

    void Refresh() {
        ULONGLONG now = GetTickCount64();
        if (!m_client.Connected()) {
            if (now < m_retryAt) {
                Store({}, 0);
                return;
            }
            if (!m_client.Connect()) {
                // Not running: try again later, quietly.
                m_retryAt = now + m_backoff;
                m_backoff = std::min<DWORD>(m_backoff * 2, 60000);
                Store({}, 0);
                return;
            }
            Wh_Log(L"Connected to G HUB");
            m_backoff = 2000;
            SetEvent(m_shared->retry);  // subscribe now, too
        }

        ULONGLONG revision;
        {
            std::lock_guard lock(m_shared->mutex);
            revision = m_shared->revision;
        }
        std::vector<GhubReading> readings;
        try {
            Query(readings);
        } catch (...) {
            LogWinrtError(L"Reading G HUB");
            m_client.Close();
            m_retryAt = now + m_backoff;
            Store({}, 0);
            return;
        }
        Store(std::move(readings), revision);
    }

    // Keeps levels from events that came in while the list was being read:
    // they are newer than what the read got.
    void Store(std::vector<GhubReading> readings, ULONGLONG since) {
        std::lock_guard lock(m_shared->mutex);
        for (GhubReading& g : readings) {
            auto old = std::find_if(
                m_shared->readings.begin(), m_shared->readings.end(),
                [&](const GhubReading& o) { return o.id == g.id; });
            if (old != m_shared->readings.end() && old->revision > since) {
                g.reading.percent = old->reading.percent;
                g.reading.charging = old->reading.charging;
                g.reading.full = old->reading.full;
                g.reading.detail = old->reading.detail;
                g.hours = old->hours;
                g.revision = old->revision;
            }
        }
        m_shared->readings = std::move(readings);
    }

    static bool Succeeded(const winrt::Windows::Data::Json::JsonObject& r) {
        auto result = r.GetNamedObject(L"result", nullptr);
        return result && result.GetNamedString(L"code", L"") == L"SUCCESS";
    }

    static DeviceType TypeFromGhub(std::wstring type) {
        std::transform(type.begin(), type.end(), type.begin(), towlower);
        if (type.find(L"mouse") != std::wstring::npos) {
            return DeviceType::Mouse;
        }
        if (type.find(L"keyboard") != std::wstring::npos) {
            return DeviceType::Keyboard;
        }
        if (type.find(L"head") != std::wstring::npos ||
            type.find(L"ear") != std::wstring::npos) {
            return DeviceType::Headset;
        }
        if (type.find(L"wheel") != std::wstring::npos ||
            type.find(L"controller") != std::wstring::npos ||
            type.find(L"joystick") != std::wstring::npos) {
            return DeviceType::Controller;
        }
        return DeviceType::Other;
    }

    void Query(std::vector<GhubReading>& out) {
        using winrt::Windows::Data::Json::JsonObject;
        JsonObject list = m_client.Get(L"/devices/list");
        if (!Succeeded(list)) {
            return;
        }
        auto payload = list.GetNamedObject(L"payload", nullptr);
        auto devices =
            payload ? payload.GetNamedArray(L"deviceInfos", nullptr) : nullptr;
        if (!devices) {
            return;
        }
        for (auto value : devices) {
            if (out.size() >= 32 ||
                WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
                break;
            }
            if (value.ValueType() !=
                winrt::Windows::Data::Json::JsonValueType::Object) {
                continue;
            }
            JsonObject info = value.GetObject();
            auto capabilities = info.GetNamedObject(L"capabilities", nullptr);
            if (capabilities && capabilities.HasKey(L"hasBatteryStatus") &&
                !capabilities.GetNamedBoolean(L"hasBatteryStatus", false)) {
                continue;
            }
            std::wstring id(info.GetNamedString(L"id", L""));
            // Devices that are off or out of range keep their last level
            // in G HUB; HID++ knows better.
            if (id.empty() ||
                info.GetNamedString(L"state", L"") != L"ACTIVE") {
                continue;
            }

            JsonObject state = m_client.Get(L"/battery/" + id + L"/state");
            auto battery = state.GetNamedObject(L"payload", nullptr);
            if (!Succeeded(state) || !battery ||
                !battery.HasKey(L"percentage") ||
                battery.GetNamedBoolean(L"isBatteryRemoved", false) ||
                battery.GetNamedString(L"batteryStateOfChargeSupport", L"") ==
                    L"STATE_OF_CHARGE_UNSUPPORTED") {
                continue;
            }
            double percent = battery.GetNamedNumber(L"percentage", -1);
            if (!std::isfinite(percent) || percent < 0 || percent > 100) {
                continue;
            }

            GhubReading g;
            g.id = id;
            std::wstring unit(info.GetNamedString(L"deviceUnitId", L""));
            if (!unit.empty()) {
                wchar_t* end = nullptr;
                unsigned long long number = wcstoull(unit.c_str(), &end, 10);
                if (end && !*end && number) {
                    wchar_t text[24];
                    swprintf_s(text, L"%08llX", number);
                    g.unitId = text;
                }
            }
            DeviceReading& r = g.reading;
            r.key = g.unitId.empty() ? L"ghub:" + id
                                     : L"hidpp:unit:" + g.unitId;
            r.name = info.GetNamedString(
                L"displayName", info.GetNamedString(L"deviceModel", L""));
            if (r.name.empty()) {
                r.name = L"Logitech device";
            }
            r.type = TypeFromGhub(
                std::wstring(info.GetNamedString(L"deviceType", L"")));
            r.kind = ReadingKind::Percent;
            r.percent = static_cast<int>(std::lround(percent));
            r.full = battery.GetNamedBoolean(L"fullyCharged", false);
            r.charging = battery.GetNamedBoolean(L"charging", false) || r.full;
            r.viaGhub = true;
            g.hours = battery.GetNamedNumber(L"mileage", -1);
            r.detail = GhubHoursLeft(r, g.hours);
            out.push_back(std::move(g));
        }
    }

    std::shared_ptr<GhubShared> m_shared = std::make_shared<GhubShared>();
    HANDLE m_thread = nullptr;
    GhubClient m_client;
    ULONGLONG m_retryAt = 0;
    DWORD m_backoff = 2000;
};

// The same Logitech device from G HUB and from HID++: by unit id first,
// then by name ("PRO X Wireless" and "PRO X Wireless Gaming Headset").
bool SameLogitechUnit(const GhubReading& g, const DeviceReading& hid) {
    static const std::wstring kUnitPrefix = L"hidpp:unit:";
    return !g.unitId.empty() && hid.key.starts_with(kUnitPrefix) &&
           hid.key.substr(kUnitPrefix.size()) == g.unitId;
}

bool SameLogitechName(const GhubReading& g, const DeviceReading& hid) {
    auto lower = [](std::wstring text) {
        std::transform(text.begin(), text.end(), text.begin(), towlower);
        return text;
    };
    std::wstring a = lower(g.reading.name);
    std::wstring b = lower(hid.name);
    if (a.size() < 4 || b.size() < 4 || a == L"logitech device" ||
        b == L"logitech device") {
        return false;
    }
    return a.find(b) != std::wstring::npos || b.find(a) != std::wstring::npos;
}

// G HUB's level wins over HID++'s for the same device; the HID++ key and
// name stay, so pins and the tray choice don't move.
void CombineLogitech(std::vector<GhubReading> ghub,
                     std::vector<DeviceReading>& hid) {
    const size_t hidCount = hid.size();
    std::vector<bool> taken(hidCount);
    std::vector<size_t> match(ghub.size(), hidCount);
    for (auto same : {SameLogitechUnit, SameLogitechName}) {
        for (size_t i = 0; i < ghub.size(); i++) {
            for (size_t j = 0; j < hidCount && match[i] == hidCount; j++) {
                if (!taken[j] && same(ghub[i], hid[j])) {
                    match[i] = j;
                    taken[j] = true;
                }
            }
        }
    }
    for (size_t i = 0; i < ghub.size(); i++) {
        GhubReading& g = ghub[i];
        if (match[i] == hidCount) {
            hid.push_back(std::move(g.reading));
            continue;
        }
        DeviceReading* same = &hid[match[i]];
        same->kind = ReadingKind::Percent;
        same->percent = g.reading.percent;
        same->charging = g.reading.charging;
        same->full = g.reading.full;
        same->approximate = false;
        same->detail = g.reading.detail;
        same->viaGhub = true;
        if (same->type == DeviceType::Other) {
            same->type = g.reading.type;
        }
    }
}


////////////////////////////////////////////////////////////////////////////////
// Royal Kludge 2.4G dongles (experimental). The protocol follows the RK
// Keyboard Software. On the dongle's 20-byte vendor collection, requests are
// 13 <cmd> 01 00 <len> 00... <sum of bytes 0-18>, and replies echo the
// command: 13 <cmd> <packets|0x80 on error> <index> <len> <data...>.
// * cmd 0x07: is the keyboard connected to the dongle (data[0] != 0).
// * cmd 0x4A: battery level and status. Not every model answers it (the S98
//   doesn't).
// Keyboards can also push their battery: <id> 0A ... with type 5, level and
// status (high nibble 1 = charging) at bytes 5-7 of 20-byte reports, or 2-4
// of 8-byte ones. Only used from the worker thread.

class RkProvider {
   public:
    RkProvider() = default;
    RkProvider(const RkProvider&) = delete;
    RkProvider& operator=(const RkProvider&) = delete;
    ~RkProvider() { Shutdown(); }

    void Discover() {
        std::vector<HidInterface> interfaces = EnumerateHid(0x258A);

        // Drop ports that are gone.
        for (auto it = m_ports.begin(); it != m_ports.end();) {
            bool present = std::any_of(
                interfaces.begin(), interfaces.end(),
                [&](const HidInterface& hid) { return hid.path == (*it)->path; });
            if (!present) {
                ClosePort(**it);
                it = m_ports.erase(it);
            } else {
                ++it;
            }
        }

        for (const auto& hid : interfaces) {
            if (hid.usagePage < 0xFF00 ||
                (hid.inputLength != 8 && hid.inputLength != 20)) {
                continue;
            }
            bool known = std::any_of(
                m_ports.begin(), m_ports.end(),
                [&](const std::unique_ptr<Port>& port) {
                    return port->path == hid.path;
                });
            if (known) {
                continue;
            }

            auto port = std::make_unique<Port>();
            port->path = hid.path;
            port->pid = hid.pid;
            port->length = hid.inputLength;
            port->buffer.resize(hid.inputLength);
            port->name = hid.product.find(L"RK") != std::wstring::npos
                             ? hid.product
                             : L"RK keyboard";
            port->command = hid.inputLength == 20 && hid.outputLength == 20;
            port->handle = CreateFileW(
                hid.path.c_str(),
                GENERIC_READ | (port->command ? GENERIC_WRITE : 0),
                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                FILE_FLAG_OVERLAPPED, nullptr);
            if (port->handle == INVALID_HANDLE_VALUE && port->command) {
                // Listen only.
                port->command = false;
                port->handle = CreateFileW(
                    hid.path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                    OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
            }
            if (port->handle == INVALID_HANDLE_VALUE) {
                port->handle = nullptr;
                continue;
            }
            port->overlapped.hEvent =
                CreateEventW(nullptr, TRUE, FALSE, nullptr);
            port->writeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (!port->overlapped.hEvent || !port->writeEvent ||
                !StartRead(*port)) {
                ClosePort(*port);
                continue;
            }
            Wh_Log(L"Listening to RK HID device %04X%s", hid.pid,
                   port->command ? L" (commands)" : L"");
            m_ports.push_back(std::move(port));
        }
    }

    void Poll(std::vector<DeviceReading>& out) {
        for (auto it = m_ports.begin(); it != m_ports.end();) {
            Port& port = **it;
            if (!Drain(port)) {
                ClosePort(port);
                it = m_ports.erase(it);
                continue;
            }
            ++it;
        }

        // One reading per dongle (PID), from whichever collection reported.
        struct Dongle {
            const Port* level = nullptr;
            const Port* any = nullptr;
            int online = -1;  // -1 = unknown
        };
        std::map<USHORT, Dongle> dongles;
        ULONGLONG now = GetTickCount64();
        for (const auto& port : m_ports) {
            Dongle& dongle = dongles[port->pid];
            dongle.any = port.get();
            if (port->level >= 0 &&
                (!dongle.level || port->seenAt > dongle.level->seenAt)) {
                dongle.level = port.get();
            }
            if (port->online >= 0 && now - port->onlineAt < kOnlineMaxAgeMs) {
                dongle.online = std::max(dongle.online, port->online);
            }
        }

        for (const auto& [pid, dongle] : dongles) {
            if (dongle.online == 0) {
                continue;  // keyboard off or out of range
            }
            DeviceReading reading;
            reading.key = L"rk:" + std::to_wstring(pid);
            reading.name = dongle.any->name;
            reading.type = DeviceType::Keyboard;
            if (dongle.level) {
                reading.kind = ReadingKind::Percent;
                reading.percent = dongle.level->level;
                reading.charging = dongle.level->charging;
            } else if (dongle.online == 1) {
                // Connected, but this model doesn't report its battery.
                reading.kind = ReadingKind::Unknown;
            } else {
                continue;
            }
            out.push_back(std::move(reading));
        }

        // Ask again; the replies are read on the next poll.
        for (const auto& port : m_ports) {
            if (port->command) {
                SendCommand(*port, 0x07);
                SendCommand(*port, 0x4A);
            }
        }
    }

    void Shutdown() {
        for (auto& port : m_ports) {
            ClosePort(*port);
        }
        m_ports.clear();
    }

   private:
    struct Port {
        std::wstring path;
        std::wstring name;
        USHORT pid = 0;
        USHORT length = 0;
        HANDLE handle = nullptr;
        OVERLAPPED overlapped{};
        std::vector<BYTE> buffer;
        int level = -1;
        bool charging = false;
        ULONGLONG seenAt = 0;
        bool command = false;  // opened for writing requests
        HANDLE writeEvent = nullptr;
        int online = -1;
        ULONGLONG onlineAt = 0;
    };

    static constexpr ULONGLONG kOnlineMaxAgeMs = 60 * 1000;

    std::vector<std::unique_ptr<Port>> m_ports;

    static void SendCommand(Port& port, BYTE cmd) {
        BYTE request[20] = {0x13, cmd, 0x01};
        BYTE sum = 0;
        for (int i = 0; i < 19; i++) {
            sum += request[i];
        }
        request[19] = sum;

        OVERLAPPED write{};
        write.hEvent = port.writeEvent;
        ResetEvent(port.writeEvent);
        DWORD transferred = 0;
        if (!WriteFile(port.handle, request, sizeof(request), nullptr,
                       &write)) {
            if (GetLastError() != ERROR_IO_PENDING) {
                return;
            }
            if (WaitForSingleObject(port.writeEvent, 500) != WAIT_OBJECT_0) {
                CancelIoEx(port.handle, &write);
            }
        }
        GetOverlappedResult(port.handle, &write, &transferred, TRUE);
    }

    static bool StartRead(Port& port) {
        ResetEvent(port.overlapped.hEvent);
        if (!ReadFile(port.handle, port.buffer.data(), port.length, nullptr,
                      &port.overlapped) &&
            GetLastError() != ERROR_IO_PENDING) {
            return false;
        }
        return true;
    }

    // Processes every report that arrived since the last poll. Returns
    // false if the device is gone.
    static bool Drain(Port& port) {
        while (HasOverlappedIoCompleted(&port.overlapped)) {
            DWORD transferred = 0;
            if (!GetOverlappedResult(port.handle, &port.overlapped,
                                     &transferred, FALSE)) {
                return false;
            }
            Parse(port, port.buffer.data(), transferred);
            if (!StartRead(port)) {
                return false;
            }
        }
        return true;
    }

    static void Parse(Port& port, const BYTE* b, DWORD size) {
        if (size < 8) {
            return;
        }

        // Replies to our requests.
        if (port.command && size >= 20 && b[0] == 0x13 && !(b[2] & 0x80)) {
            int length = b[4] & 0x0F;
            if (b[1] == 0x07 && length >= 1) {
                if (b[5] != port.online) {
                    Wh_Log(L"RK keyboard %s",
                           b[5] ? L"connected" : L"disconnected");
                }
                port.online = b[5] ? 1 : 0;
                port.onlineAt = GetTickCount64();
                return;
            }
            if (b[1] == 0x4A && length >= 2 && b[5] <= 100) {
                if (b[5] != port.level) {
                    Wh_Log(L"RK battery: %d%%, status %02X", b[5], b[6]);
                }
                port.level = b[5];
                port.charging = (b[6] & 0xF0) == 0x10;
                port.seenAt = GetTickCount64();
                return;
            }
        }

        if (b[1] != 0x0A) {
            return;
        }
        BYTE type, level, status;
        if (port.length == 20) {
            type = b[5];
            level = b[6];
            status = b[7];
        } else {
            type = b[2];
            level = b[3];
            status = b[4];
        }
        if (type != 5 || level > 100) {
            return;
        }
        if (level != port.level) {
            Wh_Log(L"RK battery report: %d%%, status %02X", level, status);
        }
        port.level = level;
        port.charging = (status & 0xF0) == 0x10;
        port.seenAt = GetTickCount64();
    }

    static void ClosePort(Port& port) {
        if (port.handle) {
            CancelIo(port.handle);
            DWORD transferred;
            GetOverlappedResult(port.handle, &port.overlapped, &transferred,
                                TRUE);
            CloseHandle(port.handle);
            port.handle = nullptr;
        }
        if (port.overlapped.hEvent) {
            CloseHandle(port.overlapped.hEvent);
            port.overlapped.hEvent = nullptr;
        }
        if (port.writeEvent) {
            CloseHandle(port.writeEvent);
            port.writeEvent = nullptr;
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// Apple AirPods and Beats. Windows has no battery level for them, but they
// broadcast one in Apple's "proximity pairing" BLE advertisement
// (manufacturer data, company 0x004C, type 0x07): left, right and case in
// 10% steps. The advertisement carries the model id, which is matched to
// the paired device's Bluetooth product id. Only used from the worker
// thread, except for the advertisement handler.

class AppleAudioProvider {
   public:
    AppleAudioProvider() = default;
    AppleAudioProvider(const AppleAudioProvider&) = delete;
    AppleAudioProvider& operator=(const AppleAudioProvider&) = delete;

    void Discover() {
        std::vector<std::pair<uint64_t, USHORT>> paired = FindPairedAudio();

        std::vector<Pair> previous = std::move(m_pairs);
        for (const auto& [address, model] : paired) {
            auto known = std::find_if(
                previous.begin(), previous.end(),
                [&](const Pair& pair) { return pair.address == address; });
            if (known != previous.end()) {
                m_pairs.push_back(std::move(*known));
                continue;
            }

            Pair pair;
            pair.address = address;
            pair.model = model;
            try {
                pair.device =
                    BluetoothDevice::FromBluetoothAddressAsync(address).get();
            } catch (...) {
                LogWinrtError(L"FromBluetoothAddressAsync");
            }
            if (!pair.device) {
                continue;
            }
            Wh_Log(L"Found Apple audio device: %s (model %04X)",
                   pair.device.Name().c_str(), model);
            m_pairs.push_back(std::move(pair));
        }

        EnsureWatcher();
    }

    void Poll(std::vector<DeviceReading>& out) {
        if (m_pairs.empty()) {
            return;
        }
        EnsureWatcher();

        for (const Pair& pair : m_pairs) {
            bool connected = false;
            std::wstring name;
            try {
                connected = pair.device.ConnectionStatus() ==
                            BluetoothConnectionStatus::Connected;
                name = pair.device.Name();
            } catch (...) {
            }
            if (!connected) {
                continue;
            }

            DeviceReading reading;
            WCHAR key[32];
            swprintf_s(key, L"apple:%012llX", pair.address);
            reading.key = key;
            reading.name = name.empty() ? L"AirPods" : name;
            reading.type = DeviceType::Headset;
            reading.kind = ReadingKind::Waiting;

            std::optional<Advert> advert;
            {
                std::lock_guard lock(s_mutex);
                auto it = s_adverts.find(pair.model);
                if (it != s_adverts.end() &&
                    GetTickCount64() - it->second.at < kAdvertMaxAgeMs) {
                    advert = it->second;
                }
            }

            if (advert && (advert->left >= 0 || advert->right >= 0)) {
                reading.kind = ReadingKind::Percent;
                if (advert->left >= 0 && advert->right >= 0) {
                    reading.percent = std::min(advert->left, advert->right);
                } else {
                    reading.percent = std::max(advert->left, advert->right);
                }
                reading.charging = advert->leftCharging || advert->rightCharging;

                auto part = [](const wchar_t* label, int level, bool charging) {
                    std::wstring text = label;
                    text += level >= 0 ? std::to_wstring(level) + L"%" : L"–";
                    if (charging) {
                        text += L" charging";
                    }
                    return text;
                };
                reading.detail =
                    part(L"L ", advert->left, advert->leftCharging) + L", " +
                    part(L"R ", advert->right, advert->rightCharging);
                if (advert->caseLevel >= 0) {
                    reading.detail +=
                        L", " + part(L"case ", advert->caseLevel,
                                     advert->caseCharging);
                }
            }

            out.push_back(std::move(reading));
        }
    }

    void Shutdown() {
        if (m_watcher) {
            try {
                m_watcher.Received(m_receivedToken);
                m_watcher.Stop();
            } catch (...) {
            }
            m_watcher = nullptr;
        }
        m_pairs.clear();
    }

   private:
    struct Pair {
        uint64_t address = 0;
        USHORT model = 0;
        BluetoothDevice device{nullptr};
    };

    struct Advert {
        int left = -1;  // percent, -1 = unknown
        int right = -1;
        int caseLevel = -1;
        bool leftCharging = false;
        bool rightCharging = false;
        bool caseCharging = false;
        int rssi = -127;
        ULONGLONG at = 0;
    };

    // Ignore far-away devices (someone else's AirPods of the same model).
    static constexpr int kMinRssi = -75;
    static constexpr ULONGLONG kAdvertMaxAgeMs = 2 * 60 * 1000;

    std::vector<Pair> m_pairs;
    BluetoothLEAdvertisementWatcher m_watcher{nullptr};
    winrt::event_token m_receivedToken{};

    // Latest advertisement per model id, written by the watcher's handler.
    static inline std::mutex s_mutex;
    static inline std::map<USHORT, Advert> s_adverts;

    // Paired Apple (vendor 0x004C) audio sinks, from their Bluetooth
    // service device nodes:
    // BTHENUM\{0000110B-...}_VID&0001004C_PID&<model>\...&<address>_C00000000
    static std::vector<std::pair<uint64_t, USHORT>> FindPairedAudio() {
        std::vector<std::pair<uint64_t, USHORT>> result;

        HDEVINFO set = SetupDiGetClassDevsW(
            nullptr, L"BTHENUM", nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
        if (set == INVALID_HANDLE_VALUE) {
            return result;
        }

        SP_DEVINFO_DATA info{sizeof(info)};
        for (DWORD i = 0; SetupDiEnumDeviceInfo(set, i, &info); i++) {
            WCHAR id[512];
            if (!SetupDiGetDeviceInstanceIdW(set, &info, id, ARRAYSIZE(id),
                                             nullptr)) {
                continue;
            }
            std::wstring instance = id;
            for (auto& c : instance) {
                c = towupper(c);
            }

            // Audio sink (A2DP) service: headphones, not phones.
            if (instance.find(L"{0000110B-") == std::wstring::npos) {
                continue;
            }
            size_t vid = instance.find(L"_VID&0001004C_PID&");
            if (vid == std::wstring::npos) {
                continue;
            }
            USHORT model = static_cast<USHORT>(
                wcstoul(instance.substr(vid + 18, 4).c_str(), nullptr, 16));

            size_t tail = instance.rfind(L"_C");
            size_t amp = instance.rfind(L'&', tail);
            if (tail == std::wstring::npos || amp == std::wstring::npos ||
                tail - amp - 1 != 12) {
                continue;
            }
            uint64_t address =
                wcstoull(instance.substr(amp + 1, 12).c_str(), nullptr, 16);
            if (!address) {
                continue;
            }

            if (std::none_of(result.begin(), result.end(),
                             [&](const auto& r) { return r.first == address; })) {
                result.push_back({address, model});
            }
        }

        SetupDiDestroyDeviceInfoList(set);
        return result;
    }

    void EnsureWatcher() {
        if (m_pairs.empty()) {
            return;
        }
        try {
            if (!m_watcher) {
                m_watcher = BluetoothLEAdvertisementWatcher();
                m_watcher.ScanningMode(BluetoothLEScanningMode::Passive);
                m_receivedToken = m_watcher.Received(&OnAdvertisement);
            }
            auto status = m_watcher.Status();
            if (status != BluetoothLEAdvertisementWatcherStatus::Started &&
                status != BluetoothLEAdvertisementWatcherStatus::Stopping) {
                m_watcher.Start();
            }
        } catch (...) {
            LogWinrtError(L"Starting the advertisement watcher");
        }
    }

    static void OnAdvertisement(
        const BluetoothLEAdvertisementWatcher&,
        const BluetoothLEAdvertisementReceivedEventArgs& args) {
        try {
            int rssi = args.RawSignalStrengthInDBm();
            if (rssi < kMinRssi) {
                return;
            }
            for (const auto& data : args.Advertisement().ManufacturerData()) {
                if (data.CompanyId() != 0x004C) {
                    continue;
                }
                DataReader reader = DataReader::FromBuffer(data.Data());
                std::vector<uint8_t> b(reader.UnconsumedBufferLength());
                reader.ReadBytes(b);
                // 07 <length> 01 <model lo> <model hi> <status> <buds>
                // <charging | case> ...
                if (b.size() < 8 || b[0] != 0x07 || b[2] != 0x01) {
                    continue;
                }

                USHORT model = static_cast<USHORT>(b[3] | (b[4] << 8));
                // Which bud is in the high nibble depends on which one is
                // primary.
                bool flip = (b[5] & 0x20) == 0;
                int high = b[6] >> 4;
                int low = b[6] & 0x0F;
                int charging = b[7] >> 4;
                int caseLevel = b[7] & 0x0F;
                // Each step is the level rounded down to 10% (7 = 70-79%):
                // show the middle of that band, which matches MagicPods.
                // 10 = full, 15 = unknown.
                auto percent = [](int v) {
                    if (v > 10) {
                        return -1;
                    }
                    return v == 10 ? 100 : v * 10 + 5;
                };

                Advert advert;
                advert.left = percent(flip ? high : low);
                advert.right = percent(flip ? low : high);
                advert.caseLevel = percent(caseLevel);
                advert.leftCharging = charging & (flip ? 0x02 : 0x01);
                advert.rightCharging = charging & (flip ? 0x01 : 0x02);
                advert.caseCharging = charging & 0x04;
                advert.rssi = rssi;
                advert.at = GetTickCount64();

                std::lock_guard lock(s_mutex);
                Advert& current = s_adverts[model];
                // Keep the nearest device of that model.
                if (current.at == 0 || advert.rssi >= current.rssi - 10 ||
                    advert.at - current.at > 15000) {
                    current = advert;
                }
            }
        } catch (...) {
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// XInput (Xbox Wireless Adapter, USB). Only used from the worker thread.

class XInputProvider {
   public:
    XInputProvider() {
        m_module = LoadLibraryExW(L"xinput1_4.dll", nullptr,
                                  LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (m_module) {
            m_getBattery = reinterpret_cast<GetBatteryInformation_t>(
                GetProcAddress(m_module, "XInputGetBatteryInformation"));
            m_getCapabilities = reinterpret_cast<GetCapabilities_t>(
                GetProcAddress(m_module, "XInputGetCapabilities"));
        }
        if (!m_getBattery || !m_getCapabilities) {
            Wh_Log(L"XInput is unavailable");
        }
    }

    ~XInputProvider() {
        if (m_module) {
            FreeLibrary(m_module);
        }
    }

    XInputProvider(const XInputProvider&) = delete;
    XInputProvider& operator=(const XInputProvider&) = delete;

    void Poll(std::vector<DeviceReading>& out) {
        if (!m_getBattery || !m_getCapabilities) {
            return;
        }

        for (DWORD i = 0; i < XUSER_MAX_COUNT; i++) {
            XINPUT_BATTERY_INFORMATION battery{};
            if (m_getBattery(i, BATTERY_DEVTYPE_GAMEPAD, &battery) !=
                ERROR_SUCCESS) {
                continue;
            }

            XINPUT_CAPABILITIES caps{};
            bool wireless =
                m_getCapabilities(i, XINPUT_FLAG_GAMEPAD, &caps) ==
                    ERROR_SUCCESS &&
                (caps.Flags & XINPUT_CAPS_WIRELESS);

            bool hasLevel = battery.BatteryType != BATTERY_TYPE_DISCONNECTED &&
                            battery.BatteryType != BATTERY_TYPE_WIRED &&
                            battery.BatteryLevel != BATTERY_LEVEL_EMPTY;

            DeviceReading reading;
            reading.key = L"xinput:" + std::to_wstring(i);
            reading.name = L"Controller " + std::to_wstring(i + 1);
            reading.type = DeviceType::Controller;
            reading.wired = !wireless;
            if (hasLevel) {
                reading.kind = ReadingKind::NamedLevel;
                reading.percent = LevelToPercent(battery.BatteryLevel);
                reading.levelName = LevelToName(battery.BatteryLevel);
            } else {
                // A wireless controller can't run without a battery, so no
                // level means it hasn't been reported yet.
                reading.kind = wireless ? ReadingKind::Waiting
                                        : ReadingKind::WiredNoLevel;
            }
            out.push_back(std::move(reading));
        }
    }

   private:
    using GetBatteryInformation_t =
        DWORD(WINAPI*)(DWORD, BYTE, XINPUT_BATTERY_INFORMATION*);
    using GetCapabilities_t = DWORD(WINAPI*)(DWORD, DWORD, XINPUT_CAPABILITIES*);

    HMODULE m_module = nullptr;
    GetBatteryInformation_t m_getBattery = nullptr;
    GetCapabilities_t m_getCapabilities = nullptr;

    static const wchar_t* LevelToName(BYTE level) {
        switch (level) {
            case BATTERY_LEVEL_EMPTY:
                return L"Empty";
            case BATTERY_LEVEL_LOW:
                return L"Low";
            case BATTERY_LEVEL_MEDIUM:
                return L"Medium";
            case BATTERY_LEVEL_FULL:
                return L"Full";
        }
        return L"Unknown";
    }

    static int LevelToPercent(BYTE level) {
        switch (level) {
            case BATTERY_LEVEL_LOW:
                return 40;
            case BATTERY_LEVEL_MEDIUM:
                return 70;
            case BATTERY_LEVEL_FULL:
                return 100;
        }
        return 10;
    }
};

////////////////////////////////////////////////////////////////////////////////
// Worker thread: discovery and polling.

void PublishReadings(std::vector<DeviceReading> readings) {
    {
        std::lock_guard lock(g_pendingMutex);
        g_pending = std::move(readings);
    }
    PostMessageW(g_hwnd, WM_APP_READING, 0, 0);
}

DWORD WINAPI WorkerThread(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    {
        BleProvider ble;
        HidppProvider hidpp;
        GhubProvider ghub;
        RkProvider rk;
        AppleAudioProvider apple;
        XInputProvider xinput;
        ble.Init();

        ULONGLONG lastDiscover = 0;
        bool firstRun = true;
        // Bluetooth, Royal Kludge and AirPods are read at the user's
        // interval. Logitech headsets are read more often, and Logitech
        // devices can push a level any time; those rounds reuse the other
        // sources' last readings.
        ULONGLONG nextFull = 0;
        std::vector<DeviceReading> bleReadings, rkReadings, appleReadings,
            xinputReadings;
        std::vector<DeviceReading> published;
        // Logitech devices can send many packets (G HUB lighting, say);
        // handle them at most this often.
        constexpr ULONGLONG kMinRoundMs = 250;
        ULONGLONG roundStart = 0;

        while (true) {
            ULONGLONG now = GetTickCount64();
            roundStart = now;
            if (firstRun || g_rediscover.exchange(false) ||
                now - lastDiscover >= kDiscoverIntervalMs) {
                firstRun = false;
                lastDiscover = now;
                nextFull = 0;
                if (g_sourceBluetooth) {
                    ble.Discover();
                }
                if (g_sourceLogitech) {
                    hidpp.Discover();
                }
                if (g_sourceRk) {
                    rk.Discover();
                }
                if (g_sourceApple) {
                    apple.Discover();
                }
            }

            bool full = now >= nextFull;
            if (full) {
                bleReadings.clear();
                rkReadings.clear();
                appleReadings.clear();
                if (g_sourceBluetooth) {
                    ble.Poll(bleReadings);
                }
                if (g_sourceRk) {
                    rk.Poll(rkReadings);
                }
                if (g_sourceApple) {
                    apple.Poll(appleReadings);
                }
                DWORD interval = static_cast<DWORD>(g_pollSeconds.load()) * 1000;
                if (g_sourceBluetooth && ble.Settling()) {
                    interval = std::min<DWORD>(interval, kSettlePollMs);
                }
                nextFull = GetTickCount64() + interval;
            }

            std::vector<DeviceReading> logitech;
            if (g_sourceLogitech) {
                hidpp.Poll(logitech, full);
                std::vector<GhubReading> fromGhub;
                ghub.Poll(fromGhub, full);
                CombineLogitech(std::move(fromGhub), logitech);
            }

            std::vector<DeviceReading> readings = bleReadings;
            readings.insert(readings.end(), logitech.begin(), logitech.end());
            readings.insert(readings.end(), rkReadings.begin(),
                            rkReadings.end());
            readings.insert(readings.end(), appleReadings.begin(),
                            appleReadings.end());
            if (full) {
                xinputReadings.clear();
                // A Bluetooth controller also shows up in XInput; prefer
                // the exact Bluetooth reading.
                bool bleController = std::any_of(
                    readings.begin(), readings.end(),
                    [](const DeviceReading& r) {
                        return r.type == DeviceType::Controller;
                    });
                if (g_sourceXInput && !bleController) {
                    xinput.Poll(xinputReadings);
                }
            }
            readings.insert(readings.end(), xinputReadings.begin(),
                            xinputReadings.end());

            if (full || !SameReadings(readings, published)) {
                published = readings;
                PublishReadings(std::move(readings));
            }

            std::vector<HANDLE> handles = {g_stopEvent, g_wakeEvent};
            ULONGLONG due = nextFull;
            now = GetTickCount64();
            if (g_sourceLogitech) {
                // G HUB's events, then the Logitech devices' own packets.
                handles.push_back(ghub.ChangedEvent());
                due = std::min(due, hidpp.NextDue());
                hidpp.AppendWaitHandles(handles);
            }
            if (handles.size() > MAXIMUM_WAIT_OBJECTS) {
                handles.resize(MAXIMUM_WAIT_OBJECTS);
            }
            DWORD timeout =
                due <= now ? 0
                           : static_cast<DWORD>(std::min<ULONGLONG>(
                                 due - now, 24 * 60 * 60 * 1000));
            DWORD wait = WaitForMultipleObjects(
                static_cast<DWORD>(handles.size()), handles.data(), FALSE,
                timeout);
            if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) {
                break;
            }
            if (wait >= WAIT_OBJECT_0 + 3 &&
                wait < WAIT_OBJECT_0 + handles.size()) {
                // A Logitech packet. Packets wait in the HID buffer, so
                // keep rounds apart.
                ULONGLONG elapsed = GetTickCount64() - roundStart;
                if (elapsed < kMinRoundMs) {
                    wait = WaitForMultipleObjects(
                        2, handles.data(), FALSE,
                        static_cast<DWORD>(kMinRoundMs - elapsed));
                    if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) {
                        break;
                    }
                }
            }
            if (wait == WAIT_OBJECT_0 + 1) {
                nextFull = 0;  // refresh, settings or a Bluetooth event
            }
        }

        apple.Shutdown();
        rk.Shutdown();
        ghub.Shutdown();
        hidpp.Shutdown();
        ble.Shutdown();
    }

    winrt::uninit_apartment();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Icon rendering: glyphs of Segoe Fluent Icons (Windows 11) or Segoe MDL2
// Assets (Windows 10), drawn with Direct2D at the size the shell shows the
// icon, so they stay crisp at any scale.

bool TaskbarUsesLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return false;
}

// Battery glyphs from empty to full. BatteryCharging9 and 10 aren't next to
// the others.
constexpr wchar_t kBatteryGlyphs[11] = {0xE850, 0xE851, 0xE852, 0xE853,
                                        0xE854, 0xE855, 0xE856, 0xE857,
                                        0xE858, 0xE859, 0xE83F};
constexpr wchar_t kChargingGlyphs[11] = {0xE85A, 0xE85B, 0xE85C, 0xE85D,
                                         0xE85E, 0xE85F, 0xE860, 0xE861,
                                         0xE862, 0xE83E, 0xEA93};
constexpr wchar_t kGlyphApp = 0xE772;   // Devices: a keyboard and a phone
constexpr wchar_t kGlyphPlug = 0xE95F;  // wired, without a battery level
constexpr wchar_t kGlyphBolt = 0xE945;  // LightningBolt

wchar_t BatteryGlyph(int percent, bool charging) {
    int level = percent < 0 ? 0 : std::clamp(percent / 10, 0, 10);
    return charging ? kChargingGlyphs[level] : kBatteryGlyphs[level];
}

wchar_t DeviceGlyph(DeviceType type) {
    switch (type) {
        case DeviceType::Mouse:
            return 0xE962;
        case DeviceType::Keyboard:
            return 0xE765;
        case DeviceType::Headset:
            return 0xE7F6;
        case DeviceType::Controller:
            return 0xE7FC;
        case DeviceType::Other:
            break;
    }
    return 0xE772;
}

// How a level is colored in the tray.
enum class Tint : uint8_t { Normal, Low, Critical, Charging };

// The colors of logitech-battery-tray's taskbar buttons, for a dark or a
// light taskbar.
uint32_t TintRgb(Tint tint, bool darkTaskbar) {
    switch (tint) {
        case Tint::Low:
            return darkTaskbar ? 0xFCE100 : 0x9D5D00;
        case Tint::Critical:
            return darkTaskbar ? 0xFF99A4 : 0xC42B1C;
        case Tint::Charging:
            return darkTaskbar ? 0x6CCB5F : 0x1A7F37;
        case Tint::Normal:
            break;
    }
    return darkTaskbar ? 0xFFFFFF : 0x000000;
}

// Whether notification icons are drawn for a dark taskbar (light glyphs).
bool IconsOnDark(IconColor color = g_iconColor.load()) {
    switch (color) {
        case IconColor::White:
            return true;
        case IconColor::Black:
            return false;
        case IconColor::Auto:
            break;
    }
    return !TaskbarUsesLightTheme();
}

// The size of a notification icon on the taskbar's monitor, in pixels.
int TrayIconSize() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT dpi = taskbar ? GetDpiForWindow(taskbar) : 0;
    if (!dpi) {
        dpi = GetDpiForSystem();
    }
    return std::max(1, GetSystemMetricsForDpi(SM_CXSMICON, dpi));
}

class GlyphIconRenderer {
   public:
    // `glyph` in `rgb` at `alpha`, its ink scaled to fill `fill` of a
    // `size` x `size` icon and centered.
    HICON Render(int size,
                 wchar_t glyph,
                 uint32_t rgb,
                 float alpha = 1,
                 float fill = 1) {
        if (size <= 0 || !Ensure()) {
            return nullptr;
        }

        // The glyph's ink at a reference size, to scale it to the icon.
        constexpr float kRef = 100;
        winrt::com_ptr<IDWriteTextFormat> format;
        winrt::com_ptr<IDWriteTextLayout> layout;
        if (FAILED(m_dwrite->CreateTextFormat(
                m_font.c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, kRef,
                L"", format.put())) ||
            FAILED(m_dwrite->CreateTextLayout(&glyph, 1, format.get(),
                                              2 * kRef, 2 * kRef,
                                              layout.put()))) {
            return nullptr;
        }
        // Overhangs run from the edges of the layout box to the ink.
        DWRITE_OVERHANG_METRICS overhang{};
        if (FAILED(layout->GetOverhangMetrics(&overhang))) {
            return nullptr;
        }
        float inkLeft = -overhang.left;
        float inkTop = -overhang.top;
        float inkWidth = 2 * kRef + overhang.right - inkLeft;
        float inkHeight = 2 * kRef + overhang.bottom - inkTop;
        if (inkWidth <= 0 || inkHeight <= 0) {
            return nullptr;
        }
        float box = size * fill;
        float scale = std::min(box / inkWidth, box / inkHeight);
        float x = std::round((size - inkWidth * scale) / 2 - inkLeft * scale);
        float y = std::round((size - inkHeight * scale) / 2 - inkTop * scale);

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
        bmi.bmiHeader.biWidth = size;
        bmi.bmiHeader.biHeight = -size;  // top-down
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        HDC dc = CreateCompatibleDC(nullptr);
        void* bits = nullptr;
        HBITMAP color =
            dc ? CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0)
               : nullptr;
        if (!color) {
            if (dc) {
                DeleteDC(dc);
            }
            return nullptr;
        }
        HGDIOBJ previous = SelectObject(dc, color);

        bool drawn = false;
        auto props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96, 96);
        winrt::com_ptr<ID2D1DCRenderTarget> target;
        RECT rect{0, 0, size, size};
        if (SUCCEEDED(m_d2d->CreateDCRenderTarget(&props, target.put())) &&
            SUCCEEDED(target->BindDC(dc, &rect))) {
            winrt::com_ptr<ID2D1SolidColorBrush> brush;
            target->BeginDraw();
            target->Clear(D2D1::ColorF(0, 0));
            target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            if (SUCCEEDED(target->CreateSolidColorBrush(
                    D2D1::ColorF(rgb, alpha), brush.put()))) {
                target->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) *
                                     D2D1::Matrix3x2F::Translation(x, y));
                target->DrawTextLayout({0, 0}, layout.get(), brush.get());
            }
            drawn = SUCCEEDED(target->EndDraw());
        }
        GdiFlush();
        SelectObject(dc, previous);
        DeleteDC(dc);

        HICON icon = nullptr;
        if (drawn) {
            // Direct2D draws premultiplied alpha; icons use straight alpha.
            auto* pixels = static_cast<uint32_t*>(bits);
            for (int i = 0; i < size * size; i++) {
                uint32_t p = pixels[i];
                uint32_t a = p >> 24;
                if (!a) {
                    pixels[i] = 0;
                    continue;
                }
                auto straight = [a](uint32_t c) {
                    return std::min<uint32_t>(255, (c * 255 + a / 2) / a);
                };
                pixels[i] = (a << 24) | (straight((p >> 16) & 0xFF) << 16) |
                            (straight((p >> 8) & 0xFF) << 8) |
                            straight(p & 0xFF);
            }
            // Ignored for 32-bit icons with alpha, but required.
            HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
            ICONINFO info{};
            info.fIcon = TRUE;
            info.hbmMask = mask;
            info.hbmColor = color;
            icon = CreateIconIndirect(&info);
            if (mask) {
                DeleteObject(mask);
            }
        }
        DeleteObject(color);
        return icon;
    }

   private:
    bool Ensure() {
        if (m_dwrite) {
            return true;
        }
        winrt::com_ptr<ID2D1Factory> d2d;
        winrt::com_ptr<IDWriteFactory> dwrite;
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     __uuidof(ID2D1Factory), nullptr,
                                     d2d.put_void())) ||
            FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(dwrite.put())))) {
            Wh_Log(L"Can't create the icon renderer");
            return false;
        }
        m_font = L"Segoe MDL2 Assets";
        winrt::com_ptr<IDWriteFontCollection> fonts;
        UINT32 index;
        BOOL exists = FALSE;
        if (SUCCEEDED(dwrite->GetSystemFontCollection(fonts.put())) &&
            SUCCEEDED(fonts->FindFamilyName(L"Segoe Fluent Icons", &index,
                                            &exists)) &&
            exists) {
            m_font = L"Segoe Fluent Icons";
        }
        m_d2d = std::move(d2d);
        m_dwrite = std::move(dwrite);
        return true;
    }

    winrt::com_ptr<ID2D1Factory> m_d2d;
    winrt::com_ptr<IDWriteFactory> m_dwrite;
    std::wstring m_font;
};

// UI thread only.
GlyphIconRenderer g_iconRenderer;

// Opens Logitech G HUB, if it's installed.
void OpenGhub() {
    WCHAR programFiles[MAX_PATH]{};
    if (!GetEnvironmentVariableW(L"ProgramW6432", programFiles,
                                 ARRAYSIZE(programFiles))) {
        GetEnvironmentVariableW(L"ProgramFiles", programFiles,
                                ARRAYSIZE(programFiles));
    }
    std::wstring path = std::wstring(programFiles) + L"\\LGHUB\\lghub.exe";
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
        ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr,
                      SW_SHOWNORMAL);
    }
}

////////////////////////////////////////////////////////////////////////////////
// UI thread: the app icon, and one indicator per device chosen for the tray.

UINT g_taskbarCreatedMsg;
bool g_iconAdded;
HICON g_currentIcon;

// The last readings; nullopt until the worker reports for the first time.
std::optional<std::vector<DeviceReading>> g_devices;
// Last battery level per device key, for alerts.
std::map<std::wstring, int> g_lastBattery;
// Devices pinned to the top of the list, in the order they were pinned.
// Saved across restarts.
std::vector<std::wstring> g_listPins;
// Devices with an indicator in the tray, in the order they were added.
// Saved across restarts.
std::vector<std::wstring> g_trayDevices;

// A list of device keys in the mod's storage, one per line.
std::vector<std::wstring> LoadKeyList(const wchar_t* name) {
    std::vector<std::wstring> keys;
    std::wstring buffer(4096, L'\0');
    size_t len = Wh_GetStringValue(name, buffer.data(), buffer.size());
    buffer.resize(std::min(len, buffer.size()));
    size_t start = 0;
    while (start < buffer.size()) {
        size_t end = buffer.find(L'\n', start);
        if (end == std::wstring::npos) {
            end = buffer.size();
        }
        if (end > start) {
            keys.push_back(buffer.substr(start, end - start));
        }
        start = end + 1;
    }
    return keys;
}

void SaveKeyList(const wchar_t* name, const std::vector<std::wstring>& keys) {
    std::wstring value;
    for (const auto& key : keys) {
        if (!value.empty()) {
            value += L'\n';
        }
        value += key;
    }
    Wh_SetStringValue(name, value.c_str());
}

// Adds `key` at the end of `keys`, or removes it. Returns true if added.
bool ToggleKey(std::vector<std::wstring>& keys, const std::wstring& key) {
    auto it = std::find(keys.begin(), keys.end(), key);
    bool added = it == keys.end();
    if (added) {
        keys.push_back(key);
    } else {
        keys.erase(it);
    }
    return added;
}

// Icons picked for devices in the flyout, by device key. Saved across
// restarts.
std::map<std::wstring, wchar_t> g_deviceIcons;

// The icons a device can be given. Most are glyphs of Segoe Fluent Icons;
// the font has no good AirPods, so those are drawn by the mod: outlines on a
// 20 x 20 grid, in SVG path syntax (absolute M, L, H, V, A and Z only),
// stroked kDrawnIconStroke wide with round caps and joins. Drawn icons get
// code points the font doesn't use, so they are stored and shared with
// Explorer like glyphs.
struct IconChoice {
    wchar_t glyph;
    const wchar_t* name;
    const wchar_t* path = nullptr;  // drawn icons only
};

constexpr float kDrawnIconStroke = 1.25f;
constexpr wchar_t kIconAirPods = 0xF8F0;
constexpr wchar_t kIconAirPodsPro = 0xF8F2;

constexpr IconChoice kIconChoices[] = {
    {0xE962, L"Mouse"},
    {0xEFA5, L"Touchpad"},
    {0xE765, L"Keyboard"},
    {0xE7FC, L"Controller"},
    {0xF67B, L"Pen"},
    {0xE772, L"Devices"},
    {kIconAirPods, L"AirPods",
     L"M8.9 5.6 L8.9 17.15 A1.25 1.25 0 0 1 6.4 17.15 L6.4 8.95 "
     L"A3.5 3.5 0 1 1 8.9 5.6 Z "
     L"M11.1 5.6 L11.1 17.15 A1.25 1.25 0 0 0 13.6 17.15 L13.6 8.95 "
     L"A3.5 3.5 0 1 0 11.1 5.6 Z"},
    {0xF8F1, L"AirPod",
     L"M12.5 5.4 L12.5 17.25 A1.35 1.35 0 0 1 9.8 17.25 L9.8 9.11 "
     L"A3.9 3.9 0 1 1 12.5 5.4 Z"},
    {kIconAirPodsPro, L"AirPods Pro",
     L"M9.2 6 L9.2 16.4 A1.2 1.2 0 0 1 6.8 16.4 L6.8 9.39 "
     L"A3.6 3.6 0 1 1 9.2 6 Z M4.6 7.73 A2 2 0 0 1 4.92 4.12 "
     L"M10.8 6 L10.8 16.4 A1.2 1.2 0 0 0 13.2 16.4 L13.2 9.39 "
     L"A3.6 3.6 0 1 0 10.8 6 Z M15.4 7.73 A2 2 0 0 0 15.08 4.12"},
    {0xF8F3, L"AirPod Pro",
     L"M12.7 5.8 L12.7 16.85 A1.35 1.35 0 0 1 10 16.85 L10 9.65 "
     L"A4.1 4.1 0 1 1 12.7 5.8 Z M7.45 7.79 A2.3 2.3 0 0 1 7.81 3.64"},
    {0xF8F4, L"AirPods case",
     L"M10 2.5 H11.5 A4 4 0 0 1 15.5 6.5 V13.5 A4 4 0 0 1 11.5 17.5 "
     L"H8.5 A4 4 0 0 1 4.5 13.5 V6.5 A4 4 0 0 1 8.5 2.5 Z "
     L"M4.5 7.5 H15.5 M10 11.4 L10 11.6"},
    {0xF8F5, L"AirPods Pro case",
     L"M10 3.5 H14 A4 4 0 0 1 18 7.5 V12.5 A4 4 0 0 1 14 16.5 H6 "
     L"A4 4 0 0 1 2 12.5 V7.5 A4 4 0 0 1 6 3.5 Z "
     L"M2 8.5 H18 M10 12.2 L10 12.4"},
    {0xE7F6, L"Headphones"},
    {0xE95B, L"Headset"},
    {0xE7F5, L"Speaker"},
    {0xE720, L"Microphone"},
    {0xF27F, L"Hearing aid"},
    {0xF270, L"Ear"},
    {0xE8EA, L"Phone"},
    {0xE70A, L"Tablet"},
    {0xE7F8, L"Laptop"},
    {0xF119, L"VR headset"},
    {0xE8B8, L"Webcam"},
    {0xE967, L"Console"},
    {0xEC4F, L"Music"},
    {0xE781, L"Light"},
    {0xE702, L"Bluetooth"},
    {0xEB25, L"Glasses"},
};
constexpr int kIconChoiceCount =
    static_cast<int>(sizeof(kIconChoices) / sizeof(kIconChoices[0]));

// The path data of a drawn icon, or nullptr for a glyph.
const wchar_t* DrawnIconPath(wchar_t glyph) {
    for (const auto& choice : kIconChoices) {
        if (choice.glyph == glyph) {
            return choice.path;
        }
    }
    return nullptr;
}

// Saved as one "key<TAB>glyph in hex" per line.
void LoadDeviceIcons() {
    g_deviceIcons.clear();
    for (const auto& line : LoadKeyList(L"deviceIcons")) {
        size_t tab = line.rfind(L'\t');
        if (tab == std::wstring::npos || tab == 0) {
            continue;
        }
        unsigned long glyph = wcstoul(line.c_str() + tab + 1, nullptr, 16);
        if (glyph >= 0xE000 && glyph <= 0xF8FF) {
            g_deviceIcons[line.substr(0, tab)] = static_cast<wchar_t>(glyph);
        }
    }
}

void SaveDeviceIcons() {
    std::vector<std::wstring> lines;
    for (const auto& [key, glyph] : g_deviceIcons) {
        WCHAR hex[8];
        swprintf_s(hex, L"%04X", static_cast<unsigned>(glyph));
        lines.push_back(key + L"\t" + hex);
    }
    SaveKeyList(L"deviceIcons", lines);
}

// The device's picked icon, or 0 for its default one.
wchar_t PickedIcon(const std::wstring& key) {
    auto it = g_deviceIcons.find(key);
    return it != g_deviceIcons.end() ? it->second : 0;
}

// Gives the device an icon, or its default one back with 0.
void SetDeviceIcon(const std::wstring& key, wchar_t glyph) {
    if (glyph) {
        g_deviceIcons[key] = glyph;
    } else {
        g_deviceIcons.erase(key);
    }
    SaveDeviceIcons();
}

// The icon a device gets by default: by type, but AirPods (not the AirPods
// Max headphones) get AirPods, Pro or not by their name.
wchar_t DefaultDeviceIcon(const DeviceReading& r) {
    if (r.key.starts_with(L"apple:") &&
        r.name.find(L"AirPods") != std::wstring::npos &&
        r.name.find(L"Max") == std::wstring::npos) {
        return r.name.find(L"Pro") != std::wstring::npos ? kIconAirPodsPro
                                                         : kIconAirPods;
    }
    return DeviceGlyph(r.type);
}

wchar_t DeviceIcon(const DeviceReading& r) {
    wchar_t picked = PickedIcon(r.key);
    return picked ? picked : DefaultDeviceIcon(r);
}

void LoadKeyLists() {
    g_listPins = LoadKeyList(L"listPins");
    g_trayDevices = LoadKeyList(L"trayDevices");
    LoadDeviceIcons();
}

bool IsListPinned(const std::wstring& key) {
    return std::find(g_listPins.begin(), g_listPins.end(), key) !=
           g_listPins.end();
}

// Returns true if the device is now pinned.
bool ToggleListPin(const std::wstring& key) {
    bool pinned = ToggleKey(g_listPins, key);
    SaveKeyList(L"listPins", g_listPins);
    return pinned;
}

bool IsInTray(const std::wstring& key) {
    return std::find(g_trayDevices.begin(), g_trayDevices.end(), key) !=
           g_trayDevices.end();
}

// Returns true if the device now has an indicator in the tray.
bool ToggleTrayDevice(const std::wstring& key) {
    bool added = ToggleKey(g_trayDevices, key);
    SaveKeyList(L"trayDevices", g_trayDevices);
    return added;
}

// The app icon: it opens the flyout.
void SetTray(bool visible, HICON icon, const std::wstring& tooltip) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hwnd;
    nid.uID = kTrayIconId;

    if (!visible) {
        if (g_iconAdded) {
            Shell_NotifyIconW(NIM_DELETE, &nid);
            g_iconAdded = false;
        }
        if (icon) {
            DestroyIcon(icon);
        }
        return;
    }

    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    nid.uCallbackMessage = WM_APP_TRAY;
    nid.hIcon = icon;
    wcsncpy_s(nid.szTip, tooltip.c_str(), _TRUNCATE);

    if (g_iconAdded) {
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    } else if (Shell_NotifyIconW(NIM_ADD, &nid)) {
        nid.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &nid);
        g_iconAdded = true;
    }

    // The shell keeps its own copy of the icon.
    if (g_currentIcon) {
        DestroyIcon(g_currentIcon);
    }
    g_currentIcon = icon;
}

bool HasLevel(const DeviceReading& r) {
    return r.kind == ReadingKind::Percent || r.kind == ReadingKind::NamedLevel;
}

bool IsLow(const DeviceReading& r) {
    if (!HasLevel(r) || r.wired || r.charging) {
        return false;
    }
    // Coarse levels: "Low" (and "Empty").
    return r.kind == ReadingKind::Percent ? r.percent <= g_lowThreshold
                                          : r.percent <= 40;
}

bool IsCritical(const DeviceReading& r) {
    return IsLow(r) && r.percent <= 10;
}

std::wstring LevelText(const DeviceReading& r) {
    switch (r.kind) {
        case ReadingKind::Waiting:
            return L"waiting";
        case ReadingKind::WiredNoLevel:
            return L"wired";
        case ReadingKind::Unknown:
            return L"connected, level not reported";
        case ReadingKind::Percent:
            break;
        case ReadingKind::NamedLevel:
            return r.levelName + (r.wired ? L" (wired)" : L"");
    }
    std::wstring text = std::to_wstring(r.percent) + L"%";
    if (r.charging) {
        text += L", charging";
    }
    return text;
}

int CompareNames(const std::wstring& a, const std::wstring& b) {
    int result = CompareStringEx(
        LOCALE_NAME_USER_DEFAULT, NORM_IGNORECASE | SORT_DIGITSASNUMBERS,
        a.c_str(), static_cast<int>(a.size()), b.c_str(),
        static_cast<int>(b.size()), nullptr, nullptr, 0);
    return result ? result - CSTR_EQUAL : a.compare(b);
}

// Pinned devices first, in pin order, then the rest by the Sort devices by
// setting. The worker reports devices in source order, so a stable sort keeps
// that for SortBy::Source.
void OrderDevices(std::vector<DeviceReading>& devices) {
    SortBy sortBy = g_sortBy;
    auto pinIndex = [](const DeviceReading& r) {
        auto it = std::find(g_listPins.begin(), g_listPins.end(), r.key);
        return it == g_listPins.end()
                   ? SIZE_MAX
                   : static_cast<size_t>(it - g_listPins.begin());
    };
    std::stable_sort(
        devices.begin(), devices.end(),
        [&](const DeviceReading& a, const DeviceReading& b) {
            size_t pa = pinIndex(a);
            size_t pb = pinIndex(b);
            if (pa != pb) {
                return pa < pb;
            }
            if (pa != SIZE_MAX) {
                return false;
            }
            switch (sortBy) {
                case SortBy::Source:
                    return false;
                case SortBy::Battery: {
                    bool la = HasLevel(a) && !a.wired;
                    bool lb = HasLevel(b) && !b.wired;
                    if (la != lb) {
                        return la;
                    }
                    if (la && a.percent != b.percent) {
                        return a.percent < b.percent;
                    }
                    break;
                }
                case SortBy::Type:
                    if (a.type != b.type) {
                        return a.type < b.type;
                    }
                    break;
                case SortBy::Name:
                    break;
            }
            int byName = CompareNames(a.name, b.name);
            if (byName != 0) {
                return byName < 0;
            }
            return a.key < b.key;
        });
}

// What a device's indicator shows. The same model drives the taskbar buttons
// (in Explorer) and the notification icons.
struct Indicator {
    std::wstring key;
    wchar_t battery = 0;  // battery glyph, or the plug when wired, no level
    wchar_t device = 0;   // device type glyph
    std::wstring label;   // "72%", "≈70%", "Med", "…" or empty
    std::wstring tooltip;
    int meter = -1;  // the level bar, 0-100, or -1 for none
    Tint tint = Tint::Normal;
    bool charging = false;
    bool dim = false;       // no level yet
    bool logitech = false;  // a click opens G HUB

    bool operator==(const Indicator&) const = default;
};

bool IsLogitech(const DeviceReading& r) {
    return r.viaGhub || r.key.starts_with(L"hidpp:") ||
           r.key.starts_with(L"ghub:");
}

Indicator MakeIndicator(const DeviceReading& r) {
    Indicator ind;
    ind.key = r.key;
    ind.device = DeviceIcon(r);
    ind.logitech = IsLogitech(r);
    ind.tooltip = r.name + L"\n" + LevelText(r);
    if (!r.detail.empty()) {
        ind.tooltip += L"\n" + r.detail;
    }
    switch (r.kind) {
        case ReadingKind::Percent:
        case ReadingKind::NamedLevel: {
            int percent = std::clamp(r.percent, 0, 100);
            ind.charging = r.charging;
            ind.battery = BatteryGlyph(percent, r.charging);
            ind.meter = percent;
            if (r.kind == ReadingKind::NamedLevel) {
                ind.label = r.levelName == L"Medium" ? L"Med" : r.levelName;
            } else {
                ind.label = (r.approximate ? L"≈" : L"") +
                            std::to_wstring(percent) + L"%";
            }
            ind.tint = r.charging     ? Tint::Charging
                       : IsCritical(r) ? Tint::Critical
                       : IsLow(r)      ? Tint::Low
                                       : Tint::Normal;
            break;
        }
        case ReadingKind::Waiting:
        case ReadingKind::Unknown:
            ind.battery = kBatteryGlyphs[0];
            ind.label = L"…";
            ind.dim = true;
            break;
        case ReadingKind::WiredNoLevel:
            ind.battery = kGlyphPlug;
            break;
    }
    return ind;
}

// The connected devices chosen for the tray, in the order they were added.
// A device that isn't connected has no indicator until it's back.
std::vector<Indicator> BuildIndicators(
    const std::vector<DeviceReading>& devices) {
    std::vector<Indicator> indicators;
    for (const auto& key : g_trayDevices) {
        for (const auto& r : devices) {
            if (r.key == key) {
                indicators.push_back(MakeIndicator(r));
                break;
            }
        }
    }
    return indicators;
}

////////////////////////////////////////////////////////////////////////////////
// Shared memory between the tool process and the mod's part in Explorer. The
// tool process writes the indicators and the tray settings; Explorer writes
// whether its taskbar buttons are up. Either side can start first, so both
// create or open the objects.

namespace ipc {

constexpr uint32_t kVersion = 1;
constexpr uint32_t kMaxIndicators = 16;

struct SharedIndicator {
    wchar_t key[128];
    wchar_t label[16];
    wchar_t tooltip[256];
    wchar_t battery;
    wchar_t device;
    int32_t meter;
    uint8_t tint;
    uint8_t charging;
    uint8_t dim;
    uint8_t logitech;
};

struct SharedSettings {
    int32_t display;
    int32_t position;
    int32_t iconStyle;
    int32_t showPercent;
    int32_t batteryBar;
    int32_t buttonWidth;
    int32_t iconSize;
    int32_t openGhub;

    bool operator==(const SharedSettings&) const = default;
};

// The taskbar buttons, as Explorer reports them.
enum class Buttons : int32_t {
    Unknown,      // Explorer hasn't reported yet
    Unsupported,  // the mod can't add buttons to this taskbar
    Detached,     // not shown right now
    Attached,     // shown
};

struct Shared {
    uint32_t version;
    // Written by the tool process.
    uint32_t toolPid;  // 0 when it's gone
    SharedSettings settings;
    uint32_t count;
    SharedIndicator items[kMaxIndicators];
    // Written by Explorer.
    uint32_t explorerPid;
    Buttons buttons;
    uint64_t detachedSince;  // GetTickCount64() when they went away
};

void Write(SharedIndicator& out, const Indicator& in) {
    out = {};
    wcsncpy_s(out.key, in.key.c_str(), _TRUNCATE);
    wcsncpy_s(out.label, in.label.c_str(), _TRUNCATE);
    wcsncpy_s(out.tooltip, in.tooltip.c_str(), _TRUNCATE);
    out.battery = in.battery;
    out.device = in.device;
    out.meter = in.meter;
    out.tint = static_cast<uint8_t>(in.tint);
    out.charging = in.charging;
    out.dim = in.dim;
    out.logitech = in.logitech;
}

Indicator Read(const SharedIndicator& in) {
    auto text = [](const wchar_t* s, size_t max) {
        return std::wstring(s, wcsnlen(s, max));
    };
    Indicator out;
    out.key = text(in.key, ARRAYSIZE(in.key));
    out.label = text(in.label, ARRAYSIZE(in.label));
    out.tooltip = text(in.tooltip, ARRAYSIZE(in.tooltip));
    out.battery = in.battery;
    out.device = in.device;
    out.meter = std::clamp(in.meter, -1, 100);
    out.tint = static_cast<Tint>(std::min<uint8_t>(in.tint, 3));
    out.charging = in.charging;
    out.dim = in.dim;
    out.logitech = in.logitech;
    return out;
}

// Windhawk may run elevated while Explorer doesn't: give this user's
// processes access at any integrity level, and nobody else.
PSECURITY_DESCRIPTOR MakeSecurityDescriptor() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return nullptr;
    }
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size;
    BOOL ok =
        GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size);
    CloseHandle(token);
    LPWSTR sid = nullptr;
    if (!ok || !ConvertSidToStringSidW(
                   reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid, &sid)) {
        return nullptr;
    }
    std::wstring sddl =
        std::wstring(L"D:(A;;GA;;;") + sid + L")(A;;GA;;;SY)S:(ML;;NW;;;LW)";
    LocalFree(sid);
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl.c_str(), SDDL_REVISION_1, &sd, nullptr)) {
        return nullptr;
    }
    return sd;
}

class Channel {
   public:
    bool Open() {
        if (m_view) {
            return true;
        }
        PSECURITY_DESCRIPTOR sd = MakeSecurityDescriptor();
        SECURITY_ATTRIBUTES sa{sizeof(sa), sd, FALSE};
        SECURITY_ATTRIBUTES* psa = sd ? &sa : nullptr;
        auto name = [](const wchar_t* suffix) {
            return std::wstring(L"Local\\windhawk-" WH_MOD_ID L"-tray") +
                   suffix;
        };
        m_mapping =
            CreateFileMappingW(INVALID_HANDLE_VALUE, psa, PAGE_READWRITE, 0,
                               sizeof(Shared), name(L"").c_str());
        m_lock = CreateMutexW(psa, FALSE, name(L"-lock").c_str());
        m_toExplorer =
            CreateEventW(psa, FALSE, FALSE, name(L"-to-explorer").c_str());
        m_toTool = CreateEventW(psa, FALSE, FALSE, name(L"-to-tool").c_str());
        if (sd) {
            LocalFree(sd);
        }
        if (m_mapping) {
            m_view = static_cast<Shared*>(MapViewOfFile(
                m_mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Shared)));
        }
        if (!m_view || !m_lock || !m_toExplorer || !m_toTool) {
            Wh_Log(L"Can't open the tray channel: %u", GetLastError());
            Close();
            return false;
        }
        // A new mapping is all zeros.
        bool compatible = false;
        With([&](Shared& s) {
            if (s.version == 0) {
                s.version = kVersion;
            }
            compatible = s.version == kVersion;
        });
        if (!compatible) {
            Wh_Log(L"The tray channel is from another version of the mod");
            Close();
            return false;
        }
        return true;
    }

    void Close() {
        if (m_view) {
            UnmapViewOfFile(m_view);
            m_view = nullptr;
        }
        for (HANDLE* handle : {&m_mapping, &m_lock, &m_toExplorer, &m_toTool}) {
            if (*handle) {
                CloseHandle(*handle);
                *handle = nullptr;
            }
        }
    }

    // Runs `f` on the shared memory under the lock. False if it can't.
    template <typename F>
    bool With(F&& f) {
        if (!m_view) {
            return false;
        }
        DWORD wait = WaitForSingleObject(m_lock, 2000);
        if (wait != WAIT_OBJECT_0 && wait != WAIT_ABANDONED) {
            return false;
        }
        f(*m_view);
        ReleaseMutex(m_lock);
        return true;
    }

    // Set by the tool process after it writes.
    HANDLE ToExplorer() const { return m_toExplorer; }
    // Set by Explorer after it writes.
    HANDLE ToTool() const { return m_toTool; }

   private:
    HANDLE m_mapping = nullptr;
    HANDLE m_lock = nullptr;
    HANDLE m_toExplorer = nullptr;
    HANDLE m_toTool = nullptr;
    Shared* m_view = nullptr;
};

}  // namespace ipc

ipc::Channel g_ipc;

////////////////////////////////////////////////////////////////////////////////
// UI thread: the indicators, published to Explorer for its taskbar buttons,
// with notification icons standing in while there are no buttons.

// How long the taskbar buttons may be missing before notification icons
// stand in: Explorer may be starting, or the taskbar rebuilding itself.
constexpr ULONGLONG kButtonsGraceMs = 30000;
constexpr UINT_PTR kButtonsTimer = 1;
constexpr UINT kFirstIndicatorIconId = kTrayIconId + 1;

ULONGLONG g_toolStartedAt;
// The Explorer that last reported, while it runs.
DWORD g_explorerPid;
HANDLE g_explorerProcess;
ULONGLONG g_explorerGoneAt;

// What was last published, to skip writes that change nothing.
std::optional<std::pair<ipc::SharedSettings, std::vector<Indicator>>>
    g_published;

struct NotifyIcons {
    // Icon ids by device key, kept until the mod exits. With
    // NOTIFYICON_VERSION_4 the shell reports the id in 16 bits.
    std::vector<std::pair<std::wstring, UINT>> ids;
    std::vector<Indicator> shown;
    int size = 0;
    bool onDark = false;
};
NotifyIcons g_notify;

ipc::SharedSettings CurrentTraySettings() {
    ipc::SharedSettings s{};
    s.display = static_cast<int32_t>(g_trayDisplay.load());
    s.position = static_cast<int32_t>(g_trayPosition.load());
    s.iconStyle = static_cast<int32_t>(g_trayIconStyle.load());
    s.showPercent = g_trayShowPercent;
    s.batteryBar = g_trayBatteryBar;
    s.buttonWidth = g_trayButtonWidth;
    s.iconSize = g_trayIconSize;
    s.openGhub = g_openGhubOnClick;
    return s;
}

void PublishIndicators(const std::vector<Indicator>& indicators) {
    ipc::SharedSettings settings = CurrentTraySettings();
    if (g_published && g_published->first == settings &&
        g_published->second == indicators) {
        return;
    }
    bool written = g_ipc.With([&](ipc::Shared& s) {
        s.toolPid = GetCurrentProcessId();
        s.settings = settings;
        s.count = static_cast<uint32_t>(
            std::min<size_t>(indicators.size(), ipc::kMaxIndicators));
        for (uint32_t i = 0; i < s.count; i++) {
            ipc::Write(s.items[i], indicators[i]);
        }
    });
    if (written) {
        g_published.emplace(settings, indicators);
        SetEvent(g_ipc.ToExplorer());
    }
}

// The tool process is going away: Explorer removes its buttons.
void UnpublishIndicators() {
    if (g_ipc.With([](ipc::Shared& s) {
            s.toolPid = 0;
            s.count = 0;
        })) {
        SetEvent(g_ipc.ToExplorer());
    }
    g_published.reset();
}

// Follows the Explorer that reported last, to notice when it's gone.
void TrackExplorer(DWORD pid) {
    if (pid == g_explorerPid) {
        return;
    }
    if (g_explorerProcess) {
        CloseHandle(g_explorerProcess);
        g_explorerProcess = nullptr;
    }
    g_explorerPid = pid;
    if (pid) {
        g_explorerProcess = OpenProcess(SYNCHRONIZE, FALSE, pid);
        if (g_explorerProcess &&
            WaitForSingleObject(g_explorerProcess, 0) != WAIT_TIMEOUT) {
            CloseHandle(g_explorerProcess);
            g_explorerProcess = nullptr;
        }
    }
}

// The Explorer that reported last exited (UI thread wait).
void OnExplorerExited() {
    if (g_explorerProcess) {
        CloseHandle(g_explorerProcess);
        g_explorerProcess = nullptr;
    }
    g_explorerGoneAt = GetTickCount64();
}

// Whether notification icons stand in for the taskbar buttons. While the
// buttons may still come up, `recheckMs` says when to look again.
bool UseNotificationIcons(DWORD* recheckMs) {
    *recheckMs = 0;
    if (g_trayDisplay == TrayDisplay::NotificationIcons) {
        return true;
    }
    ipc::Buttons buttons = ipc::Buttons::Unknown;
    DWORD pid = 0;
    ULONGLONG detachedSince = 0;
    if (!g_ipc.With([&](ipc::Shared& s) {
            buttons = s.buttons;
            pid = s.explorerPid;
            detachedSince = s.detachedSince;
        })) {
        return true;
    }
    TrackExplorer(pid);

    // Waiting for an Explorer to report (it may be starting) counts from
    // when this process started or the last Explorer exited.
    ULONGLONG since = std::max(g_toolStartedAt, g_explorerGoneAt);
    if (g_explorerProcess) {
        switch (buttons) {
            case ipc::Buttons::Attached:
                return false;
            case ipc::Buttons::Unsupported:
                return true;
            case ipc::Buttons::Detached:
                since = detachedSince;
                break;
            case ipc::Buttons::Unknown:
                break;
        }
    }
    ULONGLONG now = GetTickCount64();
    ULONGLONG elapsed = now > since ? now - since : 0;
    if (elapsed >= kButtonsGraceMs) {
        return true;
    }
    *recheckMs = static_cast<DWORD>(kButtonsGraceMs - elapsed);
    return false;
}

UINT IndicatorIconId(const std::wstring& key) {
    for (const auto& [saved, id] : g_notify.ids) {
        if (saved == key) {
            return id;
        }
    }
    UINT id = kFirstIndicatorIconId + static_cast<UINT>(g_notify.ids.size());
    g_notify.ids.emplace_back(key, id);
    return id;
}

// The indicator shown as notification icon `id`, or nullptr.
const Indicator* IndicatorForIcon(UINT id) {
    for (const auto& [key, savedId] : g_notify.ids) {
        if (savedId == id) {
            for (const auto& ind : g_notify.shown) {
                if (ind.key == key) {
                    return &ind;
                }
            }
        }
    }
    return nullptr;
}

void DeleteNotifyIcon(const std::wstring& key) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hwnd;
    nid.uID = IndicatorIconId(key);
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

void ClearNotifyIcons() {
    for (const auto& ind : g_notify.shown) {
        DeleteNotifyIcon(ind.key);
    }
    g_notify.shown.clear();
}

// One notification icon per indicator: the battery glyph in the level's
// color, the level in the tooltip.
void SyncNotifyIcons(const std::vector<Indicator>& wanted) {
    int size = TrayIconSize();
    bool onDark = IconsOnDark();
    bool restyle = size != g_notify.size || onDark != g_notify.onDark;
    g_notify.size = size;
    g_notify.onDark = onDark;

    std::erase_if(g_notify.shown, [&](const Indicator& old) {
        bool keep = std::any_of(wanted.begin(), wanted.end(),
                                [&](const auto& w) { return w.key == old.key; });
        if (!keep) {
            DeleteNotifyIcon(old.key);
        }
        return !keep;
    });

    for (const auto& ind : wanted) {
        auto it = std::find_if(g_notify.shown.begin(), g_notify.shown.end(),
                               [&](const auto& s) { return s.key == ind.key; });
        bool exists = it != g_notify.shown.end();
        if (exists && !restyle && *it == ind) {
            continue;
        }
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = g_hwnd;
        nid.uID = IndicatorIconId(ind.key);
        nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
        nid.uCallbackMessage = WM_APP_TRAY;
        nid.hIcon = g_iconRenderer.Render(size, ind.battery,
                                          TintRgb(ind.tint, onDark),
                                          ind.dim ? 0.5f : 1.0f);
        wcsncpy_s(nid.szTip, ind.tooltip.c_str(), _TRUNCATE);
        bool ok = exists && Shell_NotifyIconW(NIM_MODIFY, &nid);
        if (!ok && Shell_NotifyIconW(NIM_ADD, &nid)) {
            nid.uVersion = NOTIFYICON_VERSION_4;
            Shell_NotifyIconW(NIM_SETVERSION, &nid);
            ok = true;
        }
        if (nid.hIcon) {
            DestroyIcon(nid.hIcon);
        }
        if (exists) {
            if (ok) {
                *it = ind;
            } else {
                g_notify.shown.erase(it);
            }
        } else if (ok) {
            g_notify.shown.push_back(ind);
        }
    }
}

// A click on a device's notification icon: Logitech devices open G HUB.
void OnIndicatorIconEvent(UINT id, UINT event) {
    if (event != NIN_SELECT && event != NIN_KEYSELECT) {
        return;
    }
    const Indicator* ind = IndicatorForIcon(id);
    if (ind && ind->logitech && g_openGhubOnClick) {
        OpenGhub();
    }
}

void UpdateIndicators() {
    std::vector<Indicator> indicators;
    if (g_devices) {
        indicators = BuildIndicators(*g_devices);
    }
    // Explorer always gets them; it shows no buttons while notification
    // icons are used instead.
    PublishIndicators(indicators);

    DWORD recheckMs;
    if (UseNotificationIcons(&recheckMs)) {
        SyncNotifyIcons(indicators);
    } else {
        ClearNotifyIcons();
    }
    if (recheckMs) {
        SetTimer(g_hwnd, kButtonsTimer, recheckMs + 100, nullptr);
    } else {
        KillTimer(g_hwnd, kButtonsTimer);
    }
}

std::wstring BuildTooltip(const std::vector<DeviceReading>& devices) {
    constexpr size_t kMax = ARRAYSIZE(NOTIFYICONDATAW{}.szTip) - 1;

    // Shorten names until every line fits.
    for (size_t nameMax : {40u, 24u, 16u, 10u}) {
        std::wstring tip;
        for (const auto& r : devices) {
            std::wstring name = r.name.size() > nameMax
                                    ? r.name.substr(0, nameMax - 1) + L"…"
                                    : r.name;
            if (!tip.empty()) {
                tip += L"\n";
            }
            tip += name + L": " + LevelText(r);
        }
        if (tip.size() <= kMax) {
            return tip;
        }
    }

    // Still too long: as many lines as fit.
    std::wstring tip;
    for (const auto& r : devices) {
        std::wstring line = r.name.substr(0, 10) + L": " + LevelText(r);
        if (tip.size() + line.size() + 1 > kMax) {
            break;
        }
        if (!tip.empty()) {
            tip += L"\n";
        }
        tip += line;
    }
    return tip;
}

// A shell notification with a battery in the level's color. It follows the
// system theme, whatever the icon color setting is.
void ShowLowBatteryAlert(const DeviceReading& r, bool critical) {
    if (!g_iconAdded) {
        return;
    }

    std::wstring title = r.name + (critical ? L" is almost out of battery"
                                            : L" is running low");
    std::wstring text;
    if (r.kind == ReadingKind::Percent) {
        text = std::to_wstring(r.percent) + L"% left. ";
    } else {
        text = L"Battery level: " + r.levelName + L". ";
    }
    text += critical ? L"Plug it in now." : L"Charge it soon.";

    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hwnd;
    nid.uID = kTrayIconId;
    nid.uFlags = NIF_INFO;
    nid.dwInfoFlags = NIIF_USER | NIIF_LARGE_ICON | NIIF_RESPECT_QUIET_TIME;
    nid.hBalloonIcon = g_iconRenderer.Render(
        GetSystemMetrics(SM_CXICON), BatteryGlyph(r.percent, false),
        TintRgb(critical ? Tint::Critical : Tint::Low,
                !TaskbarUsesLightTheme()));
    if (!nid.hBalloonIcon) {
        nid.dwInfoFlags = NIIF_WARNING | NIIF_RESPECT_QUIET_TIME;
    }
    wcsncpy_s(nid.szInfoTitle, title.c_str(), _TRUNCATE);
    wcsncpy_s(nid.szInfo, text.c_str(), _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &nid);
    if (nid.hBalloonIcon) {
        DestroyIcon(nid.hBalloonIcon);
    }
}

void CheckAlerts(const std::vector<DeviceReading>& devices) {
    std::map<std::wstring, int> next;
    int threshold = g_lowThreshold;

    for (const auto& r : devices) {
        if (!HasLevel(r) || r.wired || r.charging) {
            // Charging, wired or unknown: re-arm the alerts.
            next[r.key] = 100;
            continue;
        }

        auto it = g_lastBattery.find(r.key);
        int last = it != g_lastBattery.end() ? it->second : 100;
        int now = r.percent;

        bool low;
        if (r.kind == ReadingKind::Percent) {
            low = false;
            for (int t : {threshold, 10, 5}) {
                if (t <= threshold && last > t && now <= t) {
                    low = true;
                }
            }
        } else {
            low = now <= 40 && now < last;
        }

        if (low && g_batteryAlert) {
            ShowLowBatteryAlert(r, now <= 10);
        }
        next[r.key] = now;
    }

    g_lastBattery = std::move(next);
}

// The app icon: the same glyph whatever is connected, dimmed while nothing
// is.
HICON RenderAppIcon(bool dimmed) {
    return g_iconRenderer.Render(TrayIconSize(), kGlyphApp,
                                 TintRgb(Tint::Normal, IconsOnDark()),
                                 dimmed ? 0.5f : 1.0f);
}

// Updates the app icon and the indicators for g_devices. `isNewReading` is
// false when only re-rendering (theme or settings change), so no alert fires
// twice.
void ApplyReadings(bool isNewReading) {
    bool any = g_devices && !g_devices->empty();
    std::wstring tip = any       ? BuildTooltip(*g_devices)
                       : g_devices ? L"Peripheral Battery: no device connected"
                                   : L"Peripheral Battery: looking for devices";
    SetTray(true, RenderAppIcon(!any), tip);
    UpdateIndicators();

    if (isNewReading && any) {
        CheckAlerts(*g_devices);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Settings. They are changed on the flyout's Settings page (as in WinKlok)
// and kept in the mod's storage, since a mod can't write its Windhawk
// settings. The first run of this version copies the values that were set on
// the old Windhawk settings page.

enum Setting {
    kSetIconColor,
    kSetMaterial,
    kSetSortBy,
    kSetBatteryAlert,
    kSetLowThreshold,
    kSetPollInterval,
    kSetSourceBluetooth,
    kSetSourceLogitech,
    kSetSourceApple,
    kSetSourceXInput,
    kSetSourceRk,
    kSetTrayDisplay,
    kSetTrayPosition,
    kSetTrayIconStyle,
    kSetTrayShowPercent,
    kSetTrayBatteryBar,
    kSetTrayButtonWidth,
    kSetTrayIconSize,
    kSetOpenGhubOnClick,
    kSettingCount
};

// Storage keys, in Setting order.
constexpr const wchar_t* kSettingKeys[kSettingCount] = {
    L"iconColor",       L"material",        L"sortBy",
    L"batteryAlert",    L"lowThreshold",    L"pollInterval",
    L"sourceBluetooth", L"sourceLogitech",  L"sourceApple",
    L"sourceXInput",    L"sourceRk",        L"trayDisplay",
    L"trayPosition",    L"trayIconStyle",   L"trayShowPercent",
    L"trayBatteryBar",  L"trayButtonWidth", L"trayIconSize",
    L"openGhubOnClick",
};
constexpr int kSettingsVersion = 1;

bool IsSourceSetting(int setting) {
    return setting >= kSetSourceBluetooth && setting <= kSetSourceRk;
}

int SettingValue(int setting) {
    switch (setting) {
        case kSetIconColor:
            return static_cast<int>(g_iconColor.load());
        case kSetMaterial:
            return g_acrylic ? 0 : 1;
        case kSetSortBy:
            return static_cast<int>(g_sortBy.load());
        case kSetBatteryAlert:
            return g_batteryAlert;
        case kSetLowThreshold:
            return g_lowThreshold;
        case kSetPollInterval:
            return g_pollSeconds;
        case kSetSourceBluetooth:
            return g_sourceBluetooth;
        case kSetSourceLogitech:
            return g_sourceLogitech;
        case kSetSourceApple:
            return g_sourceApple;
        case kSetSourceXInput:
            return g_sourceXInput;
        case kSetSourceRk:
            return g_sourceRk;
        case kSetTrayDisplay:
            return static_cast<int>(g_trayDisplay.load());
        case kSetTrayPosition:
            return static_cast<int>(g_trayPosition.load());
        case kSetTrayIconStyle:
            return static_cast<int>(g_trayIconStyle.load());
        case kSetTrayShowPercent:
            return g_trayShowPercent;
        case kSetTrayBatteryBar:
            return g_trayBatteryBar;
        case kSetTrayButtonWidth:
            return g_trayButtonWidth;
        case kSetTrayIconSize:
            return g_trayIconSize;
        case kSetOpenGhubOnClick:
            return g_openGhubOnClick;
    }
    return 0;
}

// Clamps out-of-range values, so storage edited by hand can't break anything.
void SetSettingValue(int setting, int value) {
    switch (setting) {
        case kSetIconColor:
            g_iconColor = static_cast<IconColor>(std::clamp(value, 0, 2));
            break;
        case kSetMaterial:
            g_acrylic = value == 0;
            break;
        case kSetSortBy:
            g_sortBy = static_cast<SortBy>(std::clamp(value, 0, 3));
            break;
        case kSetBatteryAlert:
            g_batteryAlert = value != 0;
            break;
        case kSetLowThreshold:
            g_lowThreshold = std::clamp(value, 1, 100);
            break;
        case kSetPollInterval:
            g_pollSeconds = std::clamp(value, 5, 600);
            break;
        case kSetSourceBluetooth:
            g_sourceBluetooth = value != 0;
            break;
        case kSetSourceLogitech:
            g_sourceLogitech = value != 0;
            break;
        case kSetSourceApple:
            g_sourceApple = value != 0;
            break;
        case kSetSourceXInput:
            g_sourceXInput = value != 0;
            break;
        case kSetSourceRk:
            g_sourceRk = value != 0;
            break;
        case kSetTrayDisplay:
            g_trayDisplay = static_cast<TrayDisplay>(std::clamp(value, 0, 1));
            break;
        case kSetTrayPosition:
            g_trayPosition =
                static_cast<TrayPosition>(std::clamp(value, 0, 3));
            break;
        case kSetTrayIconStyle:
            g_trayIconStyle =
                static_cast<TrayIconStyle>(std::clamp(value, 0, 2));
            break;
        case kSetTrayShowPercent:
            g_trayShowPercent = value != 0;
            break;
        case kSetTrayBatteryBar:
            g_trayBatteryBar = value != 0;
            break;
        case kSetTrayButtonWidth:
            g_trayButtonWidth = std::clamp(value, 58, 120);
            break;
        case kSetTrayIconSize:
            g_trayIconSize = std::clamp(value, 12, 24);
            break;
        case kSetOpenGhubOnClick:
            g_openGhubOnClick = value != 0;
            break;
    }
}

void SaveSettings() {
    for (int i = 0; i < kSettingCount; i++) {
        Wh_SetIntValue(kSettingKeys[i], SettingValue(i));
    }
    Wh_SetIntValue(L"settingsVersion", kSettingsVersion);
}

// The values from the Windhawk settings page of earlier versions. Windhawk
// keeps them after the page is gone. Nothing stored (a new install) leaves
// the defaults. The tray settings are newer than that page.
void MigrateWindhawkSettings() {
    PCWSTR color = Wh_GetStringSetting(L"iconColor");
    bool stored = color && *color;
    if (stored) {
        SetSettingValue(kSetIconColor, wcscmp(color, L"white") == 0   ? 1
                                       : wcscmp(color, L"black") == 0 ? 2
                                                                      : 0);
    }
    Wh_FreeStringSetting(color);
    if (!stored) {
        return;
    }

    PCWSTR material = Wh_GetStringSetting(L"material");
    SetSettingValue(kSetMaterial, wcscmp(material, L"simple") == 0 ? 1 : 0);
    Wh_FreeStringSetting(material);

    PCWSTR sortBy = Wh_GetStringSetting(L"sortBy");
    SetSettingValue(kSetSortBy, wcscmp(sortBy, L"battery") == 0  ? 1
                                : wcscmp(sortBy, L"type") == 0   ? 2
                                : wcscmp(sortBy, L"source") == 0 ? 3
                                                                 : 0);
    Wh_FreeStringSetting(sortBy);

    for (int i : {kSetBatteryAlert, kSetLowThreshold, kSetPollInterval,
                  kSetSourceBluetooth, kSetSourceLogitech, kSetSourceApple,
                  kSetSourceXInput, kSetSourceRk}) {
        SetSettingValue(i, Wh_GetIntSetting(kSettingKeys[i]));
    }
}

void LoadSettings() {
    if (Wh_GetIntValue(L"settingsVersion", 0) < kSettingsVersion) {
        MigrateWindhawkSettings();
        SaveSettings();
        return;
    }
    for (int i = 0; i < kSettingCount; i++) {
        SetSettingValue(i, Wh_GetIntValue(kSettingKeys[i], SettingValue(i)));
    }
}

////////////////////////////////////////////////////////////////////////////////
// Flyout: the panel that opens when the app icon is clicked, styled after the
// Windows 11 Quick Settings flyout. Drawn with Direct2D and DirectWrite in
// DIPs. The material (acrylic blur, simple transparency or solid) follows the
// Flyout material setting and the Windows Transparency effects switch. Only
// used from the UI thread.

namespace flyout {

// Layout, in DIPs.
constexpr float kWidth = 360;
constexpr float kPad = 16;    // text from the panel edge
constexpr float kInset = 12;  // cards from the panel edge
constexpr float kHeaderHeight = 68;
constexpr float kCardHeight = 72;
constexpr float kCardGap = 4;
constexpr float kListBottom = 12;
constexpr float kFooterHeight = 52;
constexpr float kButton = 32;
constexpr float kEdgeGap = 12;  // from the taskbar and the screen edge
constexpr int kMaxVisibleCards = 6;

// Motion.
constexpr float kOpenRise = 12;
constexpr ULONGLONG kOpenMs = 200;
constexpr ULONGLONG kPinMs = 300;
// A click on the app icon while the flyout is open first closes it by
// deactivation; that same click must not reopen it.
constexpr ULONGLONG kReopenGuardMs = 300;

constexpr UINT_PTR kAnimTimer = 1;
constexpr UINT WM_APP_ACTIVATE = WM_APP + 10;  // from a screen reader

constexpr wchar_t kClassName[] = L"WindhawkPeripheralBatteryFlyout";

// Segoe Fluent Icons (Windows 11) / Segoe MDL2 Assets (Windows 10).
constexpr wchar_t kGlyphDevice = 0xE772;
constexpr wchar_t kGlyphSettings = 0xE713;
constexpr wchar_t kGlyphBluetooth = 0xE702;
constexpr wchar_t kGlyphPin = 0xE718;
constexpr wchar_t kGlyphPinned = 0xE840;
constexpr wchar_t kGlyphCharging = 0xE945;  // LightningBolt
constexpr wchar_t kGlyphBack = 0xE72B;
constexpr wchar_t kGlyphTray = 0xE75B;  // a screen with its taskbar

// Settings page.
constexpr float kSectionHeight = 32;  // a section heading
constexpr float kSectionGap = 8;      // before every heading but the first
constexpr float kSwitchRowHeight = 64;
constexpr float kChoiceRowHeight = 80;
constexpr float kChipHeight = 28;
constexpr float kChipGap = 8;
constexpr float kMaxSettingsHeight = 480;  // then the page scrolls
constexpr ULONGLONG kSwitchMs = 167;

// Icon page.
constexpr int kIconColumns = 6;
constexpr float kIconCellHeight = 48;
constexpr float kIconCellGap = 8;

struct Palette {
    D2D1_COLOR_F background;  // only without a backdrop
    D2D1_COLOR_F text, textSecondary, textTertiary;
    D2D1_COLOR_F cardFill, cardHover, cardPressed, cardStroke;
    D2D1_COLOR_F subtleHover, subtlePressed;
    D2D1_COLOR_F footer, divider, track, skeleton, focus;
    D2D1_COLOR_F accent, onAccent, caution, critical;
};

// A row of the Settings page: a switch, or a choice between up to five
// options shown as chips. Section names start a new group.
struct SettingDef {
    int setting;
    const wchar_t* section;  // or nullptr
    const wchar_t* title;
    const wchar_t* description;  // switches only, or nullptr
    int options;                 // 0 for a switch
    const wchar_t* labels[5];
    int values[5];
};

const SettingDef kSettingDefs[] = {
    {kSetTrayDisplay, L"Tray", L"Show devices as", nullptr, 2,
     {L"Taskbar buttons", L"Notification icons"}, {0, 1}},
    {kSetTrayPosition, nullptr, L"Buttons, next to network and volume",
     nullptr, 4, {L"Far left", L"Before", L"After", L"By clock"},
     {1, 2, 0, 3}},
    {kSetTrayIconStyle, nullptr, L"Button icon: battery, device or both",
     nullptr, 3, {L"Both", L"Battery", L"Device"}, {0, 1, 2}},
    {kSetTrayShowPercent, nullptr, L"Show the level",
     L"Next to the icon on taskbar buttons", 0},
    {kSetTrayBatteryBar, nullptr, L"Level bar",
     L"A thin bar under the icon on taskbar buttons", 0},
    {kSetTrayButtonWidth, nullptr, L"Button width", nullptr, 5,
     {L"58", L"66", L"80", L"100", L"120"}, {58, 66, 80, 100, 120}},
    {kSetTrayIconSize, nullptr, L"Button icon size", nullptr, 5,
     {L"12", L"14", L"16", L"20", L"24"}, {12, 14, 16, 20, 24}},
    {kSetIconColor, nullptr, L"Notification icon color", nullptr, 3,
     {L"Auto", L"White", L"Black"}, {0, 1, 2}},
    {kSetOpenGhubOnClick, nullptr, L"Open G HUB on click",
     L"Clicking a Logitech device's button or icon", 0},
    {kSetMaterial, L"Flyout", L"Material", nullptr, 2,
     {L"Acrylic blur", L"Simple"}, {0, 1}},
    {kSetSortBy, nullptr, L"Sort by", nullptr, 4,
     {L"Name", L"Battery", L"Type", L"Connection"}, {0, 1, 2, 3}},
    {kSetBatteryAlert, L"Alerts", L"Low battery notification",
     L"At your low level, then again at 10% and 5%", 0},
    {kSetLowThreshold, nullptr, L"Low battery level", nullptr, 5,
     {L"10%", L"15%", L"20%", L"25%", L"30%"}, {10, 15, 20, 25, 30}},
    {kSetPollInterval, L"Devices", L"Check levels every", nullptr, 5,
     {L"5 s", L"10 s", L"30 s", L"1 min", L"5 min"}, {5, 10, 30, 60, 300}},
    {kSetSourceBluetooth, nullptr, L"Bluetooth LE",
     L"Mice, keyboards, Xbox controllers and more", 0},
    {kSetSourceLogitech, nullptr, L"Logitech",
     L"G HUB, LIGHTSPEED, Bolt and Unifying receivers", 0},
    {kSetSourceApple, nullptr, L"AirPods and Beats",
     L"Earbuds and case, estimated", 0},
    {kSetSourceXInput, nullptr, L"Xbox controllers",
     L"Xbox Wireless Adapter or USB", 0},
    {kSetSourceRk, nullptr, L"Royal Kludge 2.4G dongles",
     L"Experimental", 0},
};
constexpr int kSettingDefCount =
    static_cast<int>(sizeof(kSettingDefs) / sizeof(kSettingDefs[0]));

enum class Tone { Normal, Caution, Critical };
enum class Bar { None, Level, Segments };

struct Row {
    std::wstring key;
    std::wstring name;
    std::wstring level;  // right-aligned: "64%", "Medium" or empty
    std::wstring state;  // second line
    wchar_t glyph = kGlyphDevice;
    Bar bar = Bar::None;
    float fraction = 0;
    int segments = 0;  // of 3, for coarse levels
    Tone tone = Tone::Normal;
    bool pinned = false;    // pinned to the top of the list
    bool inTray = false;    // has an indicator in the tray
    bool charging = false;  // a bolt before the level
};

// Icons: the icons a device can be given, for the device s_iconKey.
enum class Page { Devices, Settings, Icons };
enum class Body { Looking, Empty, List };
// Switch and Choice are on the Settings page; their `row` is an index into
// kSettingDefs. TrayToggle and CardIcon are buttons on a card (right after
// the card in the targets): the first adds the device to the tray or removes
// it, the second, the card's glyph, opens the Icons page. IconChoice and
// IconReset are on the Icons page; an IconChoice's `row` is an index into
// kIconChoices.
enum class TargetKind {
    Card,
    TrayToggle,
    CardIcon,
    Bluetooth,
    Settings,
    Back,
    Switch,
    Choice,
    IconChoice,
    IconReset
};

struct Target {
    TargetKind kind;
    int row;
    D2D1_RECT_F rect;
    std::wstring tip;
    int option = 0;  // Choice: the chip
};

// The card behind a Choice row of the Settings page (a Switch row's card is
// its target).
struct Panel {
    int def;
    D2D1_RECT_F rect;
};

struct Heading {
    float top;
    const wchar_t* text;
};

struct Layout {
    Body body = Body::Looking;
    std::wstring summary;
    std::wstring emptyText;
    std::vector<Row> rows;
    std::vector<Target> targets;
    std::vector<Panel> panels;
    std::vector<Heading> headings;
    float listTop = 0;
    float listHeight = 0;
    float contentHeight = 0;
    float footerTop = 0;
    float height = 0;
};

winrt::com_ptr<ID2D1Factory> s_d2d;
winrt::com_ptr<IDWriteFactory> s_dwrite;
winrt::com_ptr<IDWriteTextFormat> s_body, s_bodyStrong, s_bodyWrap, s_caption;
winrt::com_ptr<IDWriteTextFormat> s_icon12, s_icon16, s_icon20;
winrt::com_ptr<ID2D1HwndRenderTarget> s_target;

HWND s_hwnd;
HWND s_tooltip;
int s_tooltipTools;
bool s_classRegistered;
// Panel materials, as in WinKlok:
//  Solid: opaque window (high contrast, or Transparency effects off).
//  Simple: layered window at a fixed alpha, no blur.
//  Acrylic: per-pixel-alpha surface over a live blur-behind of the desktop,
//    with the acrylic tint painted by the flyout itself.
//  SystemAcrylic: fallback when the blur-behind API is missing: the DWM
//    transient backdrop (Windows 11 22H2+).
enum class Material { Solid, Simple, Acrylic, SystemAcrylic };
Material s_material = Material::Solid;
bool s_backdrop;  // translucent per pixel (Acrylic, SystemAcrylic)
bool s_highContrast;
bool s_dark = true;
Palette s_pal;
float s_scale = 1;
RECT s_anchor;
float s_maxHeight = 10000;
float s_riseSign = 1;

Layout s_layout;
int s_hover = -1;
int s_pressed = -1;
int s_focus = -1;
bool s_focusVisible;
float s_scroll;

bool s_animate = true;
ULONGLONG s_openedAt;
ULONGLONG s_closedAt;
std::wstring s_pinAnimKey;  // the card whose pin just appeared
ULONGLONG s_pinAnimAt;
Page s_page = Page::Devices;
int s_switchAnimDef = -1;  // the switch that was just flipped
ULONGLONG s_switchAnimAt;
// The device on the Icons page, its name and the icon it has.
std::wstring s_iconKey;
std::wstring s_iconName;
wchar_t s_iconGlyph;

// cubic-bezier(x1, y1, x2, y2) at time t, for 0 <= t <= 1.
float CubicBezier(float x1, float y1, float x2, float y2, float t) {
    auto curve = [](float a, float b, float u) {
        return 3 * a * u * (1 - u) * (1 - u) + 3 * b * u * u * (1 - u) +
               u * u * u;
    };
    float lo = 0, hi = 1, u = t;
    for (int i = 0; i < 20; i++) {
        u = (lo + hi) / 2;
        if (curve(x1, x2, u) < t) {
            lo = u;
        } else {
            hi = u;
        }
    }
    return curve(y1, y2, u);
}

D2D1_COLOR_F Color(uint32_t rgb, float alpha = 1) {
    return D2D1::ColorF(rgb, alpha);
}

uint32_t AccentColor(bool dark) {
    // AccentPalette holds 8 RGBA colors from lightest to darkest. Fluent
    // uses "Light 2" on dark surfaces and "Dark 1" on light ones.
    BYTE palette[32];
    DWORD size = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\"
                     L"Explorer\\Accent",
                     L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                     &size) == ERROR_SUCCESS &&
        size >= 28) {
        const BYTE* c = palette + (dark ? 1 : 4) * 4;
        return (c[0] << 16) | (c[1] << 8) | c[2];
    }
    return dark ? 0x60CDFF : 0x005FB8;
}

// Fluent (WinUI 3) theme resources. acrylic: the flyout paints its own tint
// over the live blur, so the background and cards become translucent.
Palette MakePalette(bool dark, bool acrylic = false) {
    Palette p;
    if (dark) {
        p.background = Color(0x2C2C2C);
        p.text = Color(0xFFFFFF);
        p.textSecondary = Color(0xFFFFFF, 0.786f);
        p.textTertiary = Color(0xFFFFFF, 0.544f);
        p.cardFill = Color(0xFFFFFF, 0.0605f);
        p.cardHover = Color(0xFFFFFF, 0.0837f);
        p.cardPressed = Color(0xFFFFFF, 0.0326f);
        p.cardStroke = Color(0xFFFFFF, 0.0698f);
        p.subtleHover = Color(0xFFFFFF, 0.0605f);
        p.subtlePressed = Color(0xFFFFFF, 0.0419f);
        p.footer = Color(0x000000, 0.14f);
        p.divider = Color(0xFFFFFF, 0.0837f);
        p.track = Color(0xFFFFFF, 0.13f);
        p.skeleton = Color(0xFFFFFF, 0.08f);
        p.focus = Color(0xFFFFFF);
        p.onAccent = Color(0x000000);
        p.caution = Color(0xFCE100);
        p.critical = Color(0xFF99A4);
        if (acrylic) {
            p.background = Color(0x1F1F1F, 0.70f);
            p.cardFill = Color(0xFFFFFF, 0.055f);
            p.cardHover = Color(0xFFFFFF, 0.10f);
            p.cardPressed = Color(0xFFFFFF, 0.04f);
            p.cardStroke = Color(0xFFFFFF, 0.09f);
            p.track = Color(0xFFFFFF, 0.22f);
        }
    } else {
        p.background = Color(0xF3F3F3);
        p.text = Color(0x000000, 0.894f);
        p.textSecondary = Color(0x000000, 0.606f);
        p.textTertiary = Color(0x000000, 0.446f);
        p.cardFill = Color(0xFFFFFF, 0.7f);
        p.cardHover = Color(0xF9F9F9, 0.5f);
        p.cardPressed = Color(0xF9F9F9, 0.3f);
        p.cardStroke = Color(0x000000, 0.0578f);
        p.subtleHover = Color(0x000000, 0.0373f);
        p.subtlePressed = Color(0x000000, 0.0241f);
        p.footer = Color(0x000000, 0.04f);
        p.divider = Color(0x000000, 0.0803f);
        p.track = Color(0x000000, 0.12f);
        p.skeleton = Color(0x000000, 0.07f);
        p.focus = Color(0x000000, 0.896f);
        p.onAccent = Color(0xFFFFFF);
        p.caution = Color(0x9D5D00);
        p.critical = Color(0xC42B1C);
        if (acrylic) {
            p.background = Color(0xF3F3F3, 0.54f);
            p.cardFill = Color(0xFFFFFF, 0.50f);
            p.cardHover = Color(0xFFFFFF, 0.80f);
            p.cardPressed = Color(0xFFFFFF, 0.35f);
            p.cardStroke = Color(0x000000, 0.08f);
            p.track = Color(0x000000, 0.18f);
        }
    }
    p.accent = Color(AccentColor(dark));
    return p;
}

bool HighContrast() {
    HIGHCONTRASTW hc{sizeof(hc)};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON);
}

D2D1_COLOR_F SysColor(int index, float alpha = 1) {
    COLORREF c = GetSysColor(index);
    return D2D1::ColorF(GetRValue(c) / 255.0f, GetGValue(c) / 255.0f,
                        GetBValue(c) / 255.0f, alpha);
}

// High contrast: system colors only, no acrylic. Low and critical levels are
// carried by their label ("Low battery"), not by hue.
Palette HighContrastPalette() {
    Palette p;
    p.background = SysColor(COLOR_WINDOW);
    p.text = p.textSecondary = p.textTertiary = SysColor(COLOR_WINDOWTEXT);
    p.cardFill = p.cardHover = p.cardPressed = SysColor(COLOR_WINDOW);
    p.cardStroke = SysColor(COLOR_WINDOWTEXT);
    p.subtleHover = p.subtlePressed = SysColor(COLOR_WINDOW, 0);
    p.footer = SysColor(COLOR_WINDOW, 0);
    p.divider = SysColor(COLOR_WINDOWTEXT);
    p.track = p.skeleton = SysColor(COLOR_GRAYTEXT);
    p.focus = SysColor(COLOR_WINDOWTEXT);
    p.accent = SysColor(COLOR_HIGHLIGHT);
    p.onAccent = SysColor(COLOR_HIGHLIGHTTEXT);
    p.caution = p.critical = SysColor(COLOR_WINDOWTEXT);
    return p;
}

// The system backdrop on a borderless window needs Windows 11 22H2.
bool BackdropSupported() {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto rtlGetVersion = reinterpret_cast<RtlGetVersion_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW info{sizeof(info)};
    return rtlGetVersion && rtlGetVersion(&info) == 0 &&
           info.dwBuildNumber >= 22621;
}

// Settings > Personalization > Colors > Transparency effects.
bool TransparencyEffectsEnabled() {
    DWORD enabled = 1;
    DWORD size = sizeof(enabled);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &enabled,
                 &size);
    return enabled != 0;
}

// SetWindowCompositionAttribute is undocumented, so it is resolved at runtime.
struct AccentPolicy {
    int state;
    int flags;
    DWORD gradientColor;
    int animationId;
};
struct WindowCompositionAttribData {
    int attribute;
    void* data;
    SIZE_T size;
};
using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, WindowCompositionAttribData*);

SetWindowCompositionAttribute_t CompositionApi() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    return user32 ? reinterpret_cast<SetWindowCompositionAttribute_t>(
                        GetProcAddress(user32, "SetWindowCompositionAttribute"))
                  : nullptr;
}

// Live blur of whatever is behind the window (WinKlok's acrylic). Unlike the
// DWM system backdrop it doesn't depend on the window being active and doesn't
// go flat; the flyout paints the acrylic tint on top of it.
bool SetLiveBlur(HWND hwnd, bool enabled) {
    auto setComposition = CompositionApi();
    if (!setComposition) {
        return false;
    }
    AccentPolicy policy{};
    policy.state = enabled ? 3 : 0;  // ACCENT_ENABLE_BLURBEHIND / DISABLED
    WindowCompositionAttribData data{19, &policy,
                                     sizeof(policy)};  // WCA_ACCENT_POLICY
    return setComposition(hwnd, &data) != FALSE;
}

Material ChooseMaterial() {
    if (s_highContrast || !TransparencyEffectsEnabled()) {
        return Material::Solid;
    }
    if (!g_acrylic) {
        return Material::Simple;
    }
    if (CompositionApi()) {
        return Material::Acrylic;
    }
    return BackdropSupported() ? Material::SystemAcrylic : Material::Simple;
}

// Applies s_material to the window.
void ConfigureComposition(HWND hwnd) {
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (s_backdrop) {
        if (ex & WS_EX_LAYERED) {
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex & ~WS_EX_LAYERED);
        }
        MARGINS margins{-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);
        DWM_SYSTEMBACKDROP_TYPE type = s_material == Material::Acrylic
                                           ? DWMSBT_NONE
                                           : DWMSBT_TRANSIENTWINDOW;
        DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &type,
                              sizeof(type));
        SetLiveBlur(hwnd, s_material == Material::Acrylic);
        return;
    }
    // Undo a backdrop set before (the material changed on the open flyout).
    SetLiveBlur(hwnd, false);
    MARGINS none{};
    DwmExtendFrameIntoClientArea(hwnd, &none);
    DWM_SYSTEMBACKDROP_TYPE type = DWMSBT_NONE;
    DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &type, sizeof(type));
    if (s_material == Material::Simple) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex | WS_EX_LAYERED);
        SetLayeredWindowAttributes(hwnd, 0, 236, LWA_ALPHA);
    } else if (ex & WS_EX_LAYERED) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex & ~WS_EX_LAYERED);
    }
}

bool HasFontFamily(const wchar_t* name) {
    winrt::com_ptr<IDWriteFontCollection> fonts;
    if (FAILED(s_dwrite->GetSystemFontCollection(fonts.put()))) {
        return false;
    }
    UINT32 index;
    BOOL exists = FALSE;
    fonts->FindFamilyName(name, &index, &exists);
    return exists;
}

winrt::com_ptr<IDWriteTextFormat> MakeFormat(const wchar_t* family,
                                             float size,
                                             float lineHeight,
                                             DWRITE_FONT_WEIGHT weight,
                                             bool wrap) {
    winrt::com_ptr<IDWriteTextFormat> format;
    if (FAILED(s_dwrite->CreateTextFormat(
            family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", format.put()))) {
        return nullptr;
    }
    format->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, lineHeight,
                           lineHeight * 0.8f);
    if (wrap) {
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    } else {
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        winrt::com_ptr<IDWriteInlineObject> ellipsis;
        s_dwrite->CreateEllipsisTrimmingSign(format.get(), ellipsis.put());
        format->SetTrimming(&trimming, ellipsis.get());
    }
    return format;
}

bool EnsureResources() {
    if (s_body) {
        return true;
    }
    if (!s_d2d &&
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 __uuidof(ID2D1Factory), nullptr,
                                 s_d2d.put_void()))) {
        Wh_Log(L"D2D1CreateFactory failed");
        return false;
    }
    if (!s_dwrite &&
        FAILED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(s_dwrite.put())))) {
        Wh_Log(L"DWriteCreateFactory failed");
        return false;
    }

    const wchar_t* text = HasFontFamily(L"Segoe UI Variable Text")
                              ? L"Segoe UI Variable Text"
                              : L"Segoe UI";
    const wchar_t* small = HasFontFamily(L"Segoe UI Variable Small")
                               ? L"Segoe UI Variable Small"
                               : L"Segoe UI";
    const wchar_t* icons = HasFontFamily(L"Segoe Fluent Icons")
                               ? L"Segoe Fluent Icons"
                               : L"Segoe MDL2 Assets";

    s_body = MakeFormat(text, 14, 20, DWRITE_FONT_WEIGHT_NORMAL, false);
    s_bodyStrong =
        MakeFormat(text, 14, 20, DWRITE_FONT_WEIGHT_SEMI_BOLD, false);
    s_bodyWrap = MakeFormat(text, 14, 20, DWRITE_FONT_WEIGHT_NORMAL, true);
    s_caption = MakeFormat(small, 12, 16, DWRITE_FONT_WEIGHT_NORMAL, false);
    s_icon12 = MakeFormat(icons, 12, 16, DWRITE_FONT_WEIGHT_NORMAL, false);
    s_icon16 = MakeFormat(icons, 16, 16, DWRITE_FONT_WEIGHT_NORMAL, false);
    s_icon20 = MakeFormat(icons, 20, 20, DWRITE_FONT_WEIGHT_NORMAL, false);
    if (!s_body || !s_bodyStrong || !s_bodyWrap || !s_caption || !s_icon12 ||
        !s_icon16 || !s_icon20) {
        s_body = nullptr;
        return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Model.

const wchar_t* SourceLabel(const DeviceReading& r) {
    if (r.viaGhub) {
        return L"Logitech G HUB";
    }
    if (r.key.starts_with(L"ble:") || r.key.starts_with(L"apple:")) {
        return L"Bluetooth";
    }
    if (r.key.starts_with(L"hidpp:")) {
        return L"Logitech wireless";
    }
    if (r.key.starts_with(L"rk:")) {
        return L"2.4 GHz dongle";
    }
    if (r.key.starts_with(L"xinput:")) {
        return r.wired ? L"USB" : L"Xbox Wireless";
    }
    return L"";
}

Row MakeRow(const DeviceReading& r) {
    Row row;
    row.key = r.key;
    row.name = r.name;
    row.glyph = DeviceIcon(r);
    row.pinned = IsListPinned(r.key);
    row.inTray = IsInTray(r.key);
    row.tone = IsCritical(r) ? Tone::Critical
               : IsLow(r)    ? Tone::Caution
                             : Tone::Normal;

    std::vector<std::wstring> parts;
    switch (r.kind) {
        case ReadingKind::Percent:
            row.level = std::to_wstring(r.percent) + L"%";
            row.bar = Bar::Level;
            row.fraction = std::clamp(r.percent, 0, 100) / 100.0f;
            break;
        case ReadingKind::NamedLevel:
            row.level = r.levelName;
            row.bar = Bar::Segments;
            // Full, Medium, Low, Empty: 3, 2, 1 and 0 segments.
            row.segments = r.percent >= 100 ? 3
                           : r.percent >= 70 ? 2
                           : r.percent >= 40 ? 1
                                             : 0;
            break;
        case ReadingKind::Waiting:
            // No track: an empty bar would read as a dead battery.
            parts.push_back(L"Waiting for battery level");
            break;
        case ReadingKind::Unknown:
            parts.push_back(L"Doesn't report its battery level");
            break;
        case ReadingKind::WiredNoLevel:
            break;
    }

    if (r.charging && HasLevel(r)) {
        row.charging = true;
        parts.push_back(r.full ? L"Fully charged" : L"Charging");
    } else if (row.tone == Tone::Critical) {
        parts.push_back(L"Almost empty");
    } else if (row.tone == Tone::Caution) {
        parts.push_back(L"Low battery");
    }
    if (r.wired) {
        parts.push_back(L"Wired");
    }
    // Being in the tray shows on the level (see PaintTrayToggle), not here.
    if (!r.detail.empty()) {
        parts.push_back(r.detail);
    }
    // Estimated levels say so instead of the transport.
    if (r.approximate && HasLevel(r)) {
        parts.push_back(L"Approximate");
    } else if (*SourceLabel(r)) {
        parts.push_back(SourceLabel(r));
    }

    for (const auto& part : parts) {
        if (!row.state.empty()) {
            row.state += L" · ";
        }
        row.state += part;
    }
    return row;
}

std::wstring Summary(const std::vector<DeviceReading>& devices) {
    const DeviceReading* worst = nullptr;
    int low = 0;
    for (const auto& r : devices) {
        if (IsLow(r)) {
            low++;
            if (!worst || r.percent < worst->percent) {
                worst = &r;
            }
        }
    }
    if (worst) {
        if (low == 1) {
            return worst->name + (IsCritical(*worst) ? L" is almost empty"
                                                     : L" is running low");
        }
        return worst->name + L" and " + std::to_wstring(low - 1) +
               (low == 2 ? L" other are running low"
                         : L" others are running low");
    }
    if (std::any_of(devices.begin(), devices.end(), [](const auto& r) {
            return HasLevel(r) && !r.wired;
        })) {
        return L"Nothing needs charging";
    }
    if (std::any_of(devices.begin(), devices.end(), [](const auto& r) {
            return r.kind == ReadingKind::Waiting;
        })) {
        return L"Waiting for battery levels";
    }
    return devices.size() == 1
               ? L"1 device connected"
               : std::to_wstring(devices.size()) + L" devices connected";
}

bool AnySourceEnabled() {
    return g_sourceBluetooth || g_sourceLogitech || g_sourceXInput ||
           g_sourceRk || g_sourceApple;
}

float MeasureWidth(const std::wstring& text, IDWriteTextFormat* format) {
    winrt::com_ptr<IDWriteTextLayout> layout;
    if (text.empty() ||
        FAILED(s_dwrite->CreateTextLayout(text.c_str(),
                                          static_cast<UINT32>(text.size()),
                                          format, 1000, 100, layout.put()))) {
        return 0;
    }
    DWRITE_TEXT_METRICS metrics{};
    layout->GetMetrics(&metrics);
    return std::ceil(metrics.widthIncludingTrailingWhitespace);
}

// The top of a card's first line, as PaintCard draws it.
float CardNameTop(const Row& row, float cardTop) {
    return row.bar != Bar::None ? cardTop + 12
                                : cardTop + kCardHeight / 2 - 18;
}

// The card's tray button is its level: a 24 DIP pill around the level and a
// tray glyph, with 8 DIPs of padding, so the level's text still ends 16 DIPs
// from the card's edge. The rect always has room for the glyph, which only
// shows while the device is in the tray, or on hover and focus.
D2D1_RECT_F TrayToggleRect(const Row& row, const D2D1_RECT_F& card) {
    float right = card.right - 8;
    float width = 8 + 12 + 8;
    if (!row.level.empty()) {
        width += 6 + MeasureWidth(row.level, s_bodyStrong.get());
    }
    float cy = CardNameTop(row, card.top) + 10;
    return {right - width, cy - 12, right, cy + 12};
}

// The card's icon button: a 36 DIP square around its 20 DIP glyph.
D2D1_RECT_F CardIconRect(const D2D1_RECT_F& card) {
    float cx = card.left + 26;
    float cy = (card.top + card.bottom) / 2;
    return {cx - 18, cy - 18, cx + 18, cy + 18};
}

void BuildDevicesLayout(Layout& l) {
    float bodyHeight;
    if (!g_devices) {
        l.body = Body::Looking;
        l.summary = L"Looking for devices…";
        bodyHeight = 2 * kCardHeight + kCardGap;
    } else if (g_devices->empty()) {
        l.body = Body::Empty;
        l.summary = L"No devices connected";
        l.emptyText =
            AnySourceEnabled()
                ? L"Turn on a wireless mouse, keyboard, headset or "
                  L"controller. It shows up here within a minute."
                : L"Every kind of device is turned off. Turn one on in "
                  L"Settings.";
        bodyHeight = 60;
    } else {
        l.body = Body::List;
        l.summary = Summary(*g_devices);
        for (const auto& r : *g_devices) {
            l.rows.push_back(MakeRow(r));
        }
        int count = static_cast<int>(l.rows.size());
        int fit = static_cast<int>((s_maxHeight - kHeaderHeight -
                                    kListBottom - kFooterHeight + kCardGap) /
                                   (kCardHeight + kCardGap));
        int visible =
            std::clamp(std::min(count, kMaxVisibleCards), 1, std::max(fit, 1));
        bodyHeight = visible * kCardHeight + (visible - 1) * kCardGap;
        l.contentHeight = count * kCardHeight + (count - 1) * kCardGap;
    }

    l.listTop = kHeaderHeight;
    l.listHeight = bodyHeight;
    s_scroll = std::clamp(s_scroll, 0.0f,
                          std::max(0.0f, l.contentHeight - l.listHeight));

    for (int i = 0; i < static_cast<int>(l.rows.size()); i++) {
        const Row& row = l.rows[i];
        float top = l.listTop + i * (kCardHeight + kCardGap) - s_scroll;
        D2D1_RECT_F card{kInset, top, kWidth - kInset, top + kCardHeight};
        l.targets.push_back(
            {TargetKind::Card,
             i,
             card,
             row.pinned
                 ? L"Pinned to the top. Click to unpin, right-click for more."
                 : L"Click to pin to the top, right-click for more."});
        // The icon button: the card's glyph.
        l.targets.push_back(
            {TargetKind::CardIcon, i, CardIconRect(card), L"Change the icon"});
        // The tray button: the card's level.
        l.targets.push_back({TargetKind::TrayToggle,
                             i,
                             TrayToggleRect(row, card),
                             row.inTray ? L"Remove from the tray"
                                        : L"Show in the tray"});
    }

    l.footerTop = l.listTop + l.listHeight + kListBottom;
    l.height = l.footerTop + kFooterHeight;

    float buttonTop = l.footerTop + (kFooterHeight - kButton) / 2;
    float bluetoothWidth =
        12 + 16 + 8 + MeasureWidth(L"Bluetooth settings", s_body.get()) + 12;
    l.targets.push_back({TargetKind::Bluetooth,
                         -1,
                         {kInset - 4, buttonTop, kInset - 4 + bluetoothWidth,
                          buttonTop + kButton},
                         L""});
    l.targets.push_back({TargetKind::Settings,
                         -1,
                         {kWidth - kInset - kButton, buttonTop,
                          kWidth - kInset, buttonTop + kButton},
                         L"Settings"});
}

float SettingRowHeight(const SettingDef& def) {
    return def.options ? kChoiceRowHeight : kSwitchRowHeight;
}

// The chips of a Choice row share its width.
D2D1_RECT_F ChipRect(const D2D1_RECT_F& row, const SettingDef& def, int i) {
    float left = row.left + 16;
    float w = (row.right - 16 - left - (def.options - 1) * kChipGap) /
              def.options;
    float x = left + i * (w + kChipGap);
    float top = row.bottom - 12 - kChipHeight;
    return {x, top, x + w, top + kChipHeight};
}

void BuildSettingsLayout(Layout& l) {
    l.body = Body::List;
    l.summary = L"Settings";
    l.targets.push_back(
        {TargetKind::Back, -1, {kInset, 18, kInset + kButton, 18 + kButton},
         L"Back"});

    // In content coordinates first; moved into place once the scroll is
    // known.
    float y = 0;
    size_t firstScrolled = l.targets.size();
    for (int i = 0; i < kSettingDefCount; i++) {
        const SettingDef& def = kSettingDefs[i];
        if (def.section) {
            if (i > 0) {
                y += kSectionGap - kCardGap;
            }
            l.headings.push_back({y, def.section});
            y += kSectionHeight;
        }
        D2D1_RECT_F r{kInset, y, kWidth - kInset, y + SettingRowHeight(def)};
        if (def.options) {
            l.panels.push_back({i, r});
            for (int j = 0; j < def.options; j++) {
                Target t{TargetKind::Choice, i, ChipRect(r, def, j), L""};
                t.option = j;
                l.targets.push_back(t);
            }
        } else {
            l.targets.push_back({TargetKind::Switch, i, r, L""});
        }
        y = r.bottom + kCardGap;
    }
    l.contentHeight = y - kCardGap;

    l.listTop = kHeaderHeight;
    float room = s_maxHeight - kHeaderHeight - kListBottom;
    l.listHeight = std::max(
        kChoiceRowHeight,
        std::min({l.contentHeight, kMaxSettingsHeight, room}));
    s_scroll = std::clamp(s_scroll, 0.0f,
                          std::max(0.0f, l.contentHeight - l.listHeight));

    float dy = l.listTop - s_scroll;
    for (size_t i = firstScrolled; i < l.targets.size(); i++) {
        D2D1_RECT_F& r = l.targets[i].rect;
        r.top += dy;
        r.bottom += dy;
    }
    for (auto& panel : l.panels) {
        panel.rect.top += dy;
        panel.rect.bottom += dy;
    }
    for (auto& heading : l.headings) {
        heading.top += dy;
    }

    // No footer on this page.
    l.footerTop = l.height = l.listTop + l.listHeight + kListBottom;
}

// The grid of icons for s_iconKey, then a way back to its default icon if
// it has another.
void BuildIconsLayout(Layout& l) {
    l.body = Body::List;
    l.summary =
        s_iconName.empty() ? L"Choose an icon" : L"Icon for " + s_iconName;
    l.targets.push_back(
        {TargetKind::Back, -1, {kInset, 18, kInset + kButton, 18 + kButton},
         L"Back"});

    // In content coordinates first, as on the Settings page.
    size_t firstScrolled = l.targets.size();
    float width = kWidth - 2 * kInset;
    float cell =
        (width - (kIconColumns - 1) * kIconCellGap) / kIconColumns;
    float y = 0;
    for (int i = 0; i < kIconChoiceCount; i++) {
        int column = i % kIconColumns;
        if (i > 0 && column == 0) {
            y += kIconCellHeight + kIconCellGap;
        }
        float x = kInset + column * (cell + kIconCellGap);
        l.targets.push_back({TargetKind::IconChoice,
                             i,
                             {x, y, x + cell, y + kIconCellHeight},
                             kIconChoices[i].name});
    }
    y += kIconCellHeight;
    if (PickedIcon(s_iconKey)) {
        y += kCardGap + kIconCellGap;
        l.targets.push_back({TargetKind::IconReset,
                             -1,
                             {kInset, y, kWidth - kInset, y + kButton + 4},
                             L""});
        y += kButton + 4;
    }
    l.contentHeight = y;

    l.listTop = kHeaderHeight;
    float room = s_maxHeight - kHeaderHeight - kListBottom;
    l.listHeight =
        std::max(kIconCellHeight, std::min(l.contentHeight, room));
    s_scroll = std::clamp(s_scroll, 0.0f,
                          std::max(0.0f, l.contentHeight - l.listHeight));

    float dy = l.listTop - s_scroll;
    for (size_t i = firstScrolled; i < l.targets.size(); i++) {
        D2D1_RECT_F& r = l.targets[i].rect;
        r.top += dy;
        r.bottom += dy;
    }

    // No footer on this page.
    l.footerTop = l.height = l.listTop + l.listHeight + kListBottom;
}

void BuildLayout() {
    Layout l;
    if (s_page == Page::Settings) {
        BuildSettingsLayout(l);
    } else if (s_page == Page::Icons) {
        BuildIconsLayout(l);
    } else {
        BuildDevicesLayout(l);
    }

    s_layout = std::move(l);
    if (s_hwnd) {
        // Read out by screen readers when the flyout opens.
        SetWindowTextW(s_hwnd, s_layout.summary.c_str());
    }
    int count = static_cast<int>(s_layout.targets.size());
    if (s_hover >= count) {
        s_hover = -1;
    }
    if (s_pressed >= count) {
        s_pressed = -1;
    }
    if (s_focus >= count) {
        s_focus = count - 1;
    }
}

// The part of a target that isn't scrolled out of the list.
// Targets that scroll with the list.
bool Scrolls(TargetKind kind) {
    return kind == TargetKind::Card || kind == TargetKind::TrayToggle ||
           kind == TargetKind::CardIcon || kind == TargetKind::Switch ||
           kind == TargetKind::Choice || kind == TargetKind::IconChoice ||
           kind == TargetKind::IconReset;
}

// The card a target belongs to: itself for a card, the card before it for
// the card's buttons, else -1.
int CardOf(int index) {
    if (index < 0 || index >= static_cast<int>(s_layout.targets.size())) {
        return -1;
    }
    for (; index >= 0; index--) {
        TargetKind kind = s_layout.targets[index].kind;
        if (kind == TargetKind::Card) {
            return index;
        }
        if (kind != TargetKind::TrayToggle && kind != TargetKind::CardIcon) {
            return -1;
        }
    }
    return -1;
}

D2D1_RECT_F VisibleRect(const Target& t) {
    D2D1_RECT_F r = t.rect;
    if (Scrolls(t.kind)) {
        r.top = std::max(r.top, s_layout.listTop);
        r.bottom =
            std::min(r.bottom, s_layout.listTop + s_layout.listHeight);
    }
    return r;
}

bool TargetVisible(const Target& t) {
    D2D1_RECT_F r = VisibleRect(t);
    return r.bottom > r.top;
}

// The last target under the point: a card's tray button comes after the
// card and wins over it.
int HitTest(float x, float y) {
    int hit = -1;
    for (int i = 0; i < static_cast<int>(s_layout.targets.size()); i++) {
        D2D1_RECT_F r = VisibleRect(s_layout.targets[i]);
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) {
            hit = i;
        }
    }
    return hit;
}

////////////////////////////////////////////////////////////////////////////////
// Painting.

// A drawn icon's geometry, from its path data (see IconChoice).
winrt::com_ptr<ID2D1PathGeometry> MakeIconGeometry(const wchar_t* data) {
    winrt::com_ptr<ID2D1PathGeometry> geometry;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(s_d2d->CreatePathGeometry(geometry.put())) ||
        FAILED(geometry->Open(sink.put()))) {
        return nullptr;
    }
    const wchar_t* s = data;
    auto number = [&s] {
        wchar_t* end;
        float value = wcstof(s, &end);
        s = end;
        return value;
    };
    bool open = false;
    auto endFigure = [&](D2D1_FIGURE_END end) {
        if (open) {
            sink->EndFigure(end);
            open = false;
        }
    };
    D2D1_POINT_2F pt{};
    while (*s) {
        switch (*s++) {
            case L'M':
                endFigure(D2D1_FIGURE_END_OPEN);
                pt.x = number();
                pt.y = number();
                sink->BeginFigure(pt, D2D1_FIGURE_BEGIN_HOLLOW);
                open = true;
                break;
            case L'L':
                pt.x = number();
                pt.y = number();
                sink->AddLine(pt);
                break;
            case L'H':
                pt.x = number();
                sink->AddLine(pt);
                break;
            case L'V':
                pt.y = number();
                sink->AddLine(pt);
                break;
            case L'A': {
                float rx = number();
                float ry = number();
                float rotation = number();
                bool large = number() != 0;
                bool sweep = number() != 0;
                pt.x = number();
                pt.y = number();
                sink->AddArc({pt, {rx, ry}, rotation,
                              sweep ? D2D1_SWEEP_DIRECTION_CLOCKWISE
                                    : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                              large ? D2D1_ARC_SIZE_LARGE
                                    : D2D1_ARC_SIZE_SMALL});
                break;
            }
            case L'Z':
                endFigure(D2D1_FIGURE_END_CLOSED);
                break;
        }
    }
    endFigure(D2D1_FIGURE_END_OPEN);
    if (FAILED(sink->Close())) {
        return nullptr;
    }
    return geometry;
}

// Drawn icons' geometries by code, and their stroke style, made once.
std::map<wchar_t, winrt::com_ptr<ID2D1PathGeometry>> s_iconGeometries;
winrt::com_ptr<ID2D1StrokeStyle> s_iconStroke;

ID2D1PathGeometry* IconGeometry(wchar_t glyph) {
    const wchar_t* data = DrawnIconPath(glyph);
    if (!data || !s_d2d) {
        return nullptr;
    }
    auto it = s_iconGeometries.find(glyph);
    if (it == s_iconGeometries.end()) {
        it = s_iconGeometries.emplace(glyph, MakeIconGeometry(data)).first;
    }
    return it->second.get();
}

ID2D1StrokeStyle* IconStrokeStyle() {
    if (!s_iconStroke && s_d2d) {
        s_d2d->CreateStrokeStyle(
            D2D1::StrokeStyleProperties(
                D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
            nullptr, 0, s_iconStroke.put());
    }
    return s_iconStroke.get();
}

struct Painter {
    ID2D1RenderTarget* rt;
    ID2D1SolidColorBrush* brush;

    // A device icon, 20 DIPs, centered in `r`: a glyph or a drawn icon.
    void Icon(wchar_t glyph, D2D1_RECT_F r, const D2D1_COLOR_F& color) {
        ID2D1PathGeometry* geometry = IconGeometry(glyph);
        ID2D1StrokeStyle* stroke = IconStrokeStyle();
        if (!geometry || !stroke) {
            Glyph(glyph, s_icon20.get(), r, color);
            return;
        }
        D2D1_MATRIX_3X2_F current;
        rt->GetTransform(&current);
        float cx = (r.left + r.right) / 2;
        float cy = (r.top + r.bottom) / 2;
        rt->SetTransform(D2D1::Matrix3x2F::Translation(cx - 10, cy - 10) *
                         current);
        brush->SetColor(color);
        rt->DrawGeometry(geometry, brush, kDrawnIconStroke, stroke);
        rt->SetTransform(current);
    }

    void Fill(D2D1_RECT_F r, float radius, const D2D1_COLOR_F& color) {
        brush->SetColor(color);
        if (radius > 0) {
            rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius),
                                     brush);
        } else {
            rt->FillRectangle(r, brush);
        }
    }

    // A stroke drawn inside `r`.
    void Stroke(D2D1_RECT_F r,
                float radius,
                const D2D1_COLOR_F& color,
                float width) {
        brush->SetColor(color);
        float half = width / 2;
        D2D1_RECT_F inner{r.left + half, r.top + half, r.right - half,
                          r.bottom - half};
        float innerRadius = std::max(0.0f, radius - half);
        rt->DrawRoundedRectangle(
            D2D1::RoundedRect(inner, innerRadius, innerRadius), brush, width);
    }

    void Text(const std::wstring& text,
              IDWriteTextFormat* format,
              D2D1_RECT_F r,
              const D2D1_COLOR_F& color,
              DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
        winrt::com_ptr<IDWriteTextLayout> layout;
        if (text.empty() || r.right <= r.left ||
            FAILED(s_dwrite->CreateTextLayout(
                text.c_str(), static_cast<UINT32>(text.size()), format,
                r.right - r.left, r.bottom - r.top, layout.put()))) {
            return;
        }
        layout->SetTextAlignment(align);
        brush->SetColor(color);
        rt->DrawTextLayout({r.left, r.top}, layout.get(), brush);
    }

    void Glyph(wchar_t glyph,
               IDWriteTextFormat* format,
               D2D1_RECT_F r,
               const D2D1_COLOR_F& color) {
        Text(std::wstring(1, glyph), format, r, color,
             DWRITE_TEXT_ALIGNMENT_CENTER);
    }
};

D2D1_COLOR_F ToneColor(Tone tone, const D2D1_COLOR_F& normal) {
    switch (tone) {
        case Tone::Caution:
            return s_pal.caution;
        case Tone::Critical:
            return s_pal.critical;
        case Tone::Normal:
            break;
    }
    return normal;
}

void PaintFocus(Painter& p, int index, float radius) {
    if (!s_focusVisible || s_focus != index) {
        return;
    }
    D2D1_RECT_F r = s_layout.targets[index].rect;
    p.Stroke({r.left - 3, r.top - 3, r.right + 3, r.bottom + 3}, radius + 3,
             s_pal.focus, 2);
}

void PaintSubtleBack(Painter& p, int index) {
    const D2D1_RECT_F& r = s_layout.targets[index].rect;
    if (s_highContrast) {
        // Fills don't show in high contrast; outline in the highlight color.
        if (s_hover == index && (s_pressed < 0 || s_pressed == index)) {
            p.Stroke(r, 4, s_pal.accent, s_pressed == index ? 2 : 1);
        }
        return;
    }
    if (s_pressed == index && s_hover == index) {
        p.Fill(r, 4, s_pal.subtlePressed);
    } else if (s_hover == index && s_pressed < 0) {
        p.Fill(r, 4, s_pal.subtleHover);
    }
}

void PaintCard(Painter& p, int index) {
    const Target& t = s_layout.targets[index];
    const Row& row = s_layout.rows[t.row];
    const D2D1_RECT_F& r = t.rect;
    // Hovering the card's buttons counts as hovering the card.
    bool hover = CardOf(s_hover) == index && s_pressed < 0;
    bool pressed = s_pressed == index && s_hover == index;

    p.Fill(r, 4,
           pressed ? s_pal.cardPressed
           : hover ? s_pal.cardHover
                   : s_pal.cardFill);
    if (s_highContrast && (hover || pressed)) {
        p.Stroke(r, 4, s_pal.accent, 2);
    } else {
        p.Stroke(r, 4, s_pal.cardStroke, 1);
    }

    // The glyph is the icon button's, painted by PaintCardIcon.
    float left = r.left + 52;
    float right = r.right - 16;
    bool hasBar = row.bar != Bar::None;
    float nameTop = CardNameTop(row, r.top);
    float stateTop = nameTop + 20;

    // Right side of the first line, from the right: the level, which is the
    // tray button (painted by PaintTrayToggle), then charging. Measured from
    // the button's full rect so nothing moves when its glyph shows.
    float x = TrayToggleRect(row, r).left - 4;
    if (row.charging) {
        p.Glyph(kGlyphCharging, s_icon16.get(),
                {x - 16, nameTop + 2, x, nameTop + 18}, s_pal.accent);
        x -= 16 + 4;
    }
    // The name, then the pin right after it. Room for the pin is always kept
    // so the name doesn't truncate differently on hover.
    float nameRight = x - 4 - 16;
    float nameWidth =
        std::min(MeasureWidth(row.name, s_body.get()), nameRight - left);
    p.Text(row.name, s_body.get(), {left, nameTop, nameRight, nameTop + 20},
           s_pal.text);
    // The pin, or a hint of it on hover and keyboard focus: clicking a card
    // pins it.
    bool focused = s_focusVisible && s_focus == index;
    if (row.pinned || hover || focused) {
        float px = left + nameWidth + 4;
        D2D1_RECT_F box{px, nameTop + 3, px + 16, nameTop + 19};
        D2D1_COLOR_F color = row.pinned ? s_pal.accent : s_pal.textSecondary;
        ULONGLONG elapsed = GetTickCount64() - s_pinAnimAt;
        bool animating = s_animate && row.pinned && row.key == s_pinAnimKey &&
                         elapsed < kPinMs;
        if (animating) {
            // The pin scales up from 0.25 and fades in.
            float e = CubicBezier(0.2f, 0, 0, 1, elapsed / float(kPinMs));
            float scale = 0.25f + 0.75f * e;
            color.a *= e;
            D2D1_MATRIX_3X2_F current;
            p.rt->GetTransform(&current);
            D2D1_POINT_2F c{(box.left + box.right) / 2,
                            (box.top + box.bottom) / 2};
            p.rt->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, c) *
                               current);
            p.Glyph(kGlyphPinned, s_icon12.get(), box, color);
            p.rt->SetTransform(current);
        } else {
            p.Glyph(row.pinned ? kGlyphPinned : kGlyphPin, s_icon12.get(), box,
                    color);
        }
    }

    p.Text(row.state, s_caption.get(), {left, stateTop, right, stateTop + 16},
           s_pal.textSecondary);

    if (hasBar) {
        float top = r.top + 56;
        D2D1_COLOR_F fill = ToneColor(row.tone, s_pal.accent);
        if (row.bar == Bar::Segments) {
            float gap = 4;
            float w = (right - left - 2 * gap) / 3;
            for (int i = 0; i < 3; i++) {
                float sl = left + i * (w + gap);
                p.Fill({sl, top, sl + w, top + 4}, 2,
                       i < row.segments ? fill : s_pal.track);
            }
        } else {
            p.Fill({left, top, right, top + 4}, 2, s_pal.track);
            if (row.fraction > 0) {
                float w = std::max(4.0f, (right - left) * row.fraction);
                p.Fill({left, top, left + w, top + 4}, 2, fill);
            }
        }
    }

    PaintFocus(p, index, 4);
}

// A card's tray button: the level. While the device is in the tray it sits
// in an accent-tinted pill behind a tray glyph, the number the taskbar shows.
// Otherwise it is plain text, and hovering the card or focusing the button
// outlines the pill and shows the glyph as a hint.
void PaintTrayToggle(Painter& p, int index) {
    const Target& t = s_layout.targets[index];
    const Row& row = s_layout.rows[t.row];
    const D2D1_RECT_F& full = t.rect;
    bool cardHover = CardOf(s_hover) == CardOf(index) && s_pressed < 0;
    bool selfHover =
        s_hover == index && (s_pressed < 0 || s_pressed == index);
    bool pressed = s_pressed == index && s_hover == index;
    bool focused = s_focusVisible && s_focus == index;
    bool hint = cardHover || focused || pressed;

    float levelWidth =
        row.level.empty() ? 0 : MeasureWidth(row.level, s_bodyStrong.get());
    bool showGlyph = row.inTray || hint;
    if (!showGlyph && row.level.empty()) {
        return;  // nothing to show
    }
    // Without the glyph the pill hugs the level.
    D2D1_RECT_F pill = full;
    if (!showGlyph) {
        pill.left = full.right - 8 - levelWidth - 8;
    }
    constexpr float kRadius = 12;

    if (s_highContrast) {
        // Fills don't show in high contrast; outline instead.
        if (row.inTray) {
            p.Stroke(pill, kRadius, s_pal.accent, selfHover ? 2 : 1);
        } else if (hint) {
            p.Stroke(pill, kRadius, s_pal.textSecondary, selfHover ? 2 : 1);
        }
    } else if (row.inTray) {
        D2D1_COLOR_F tint = s_pal.accent;
        tint.a = pressed ? 0.10f : selfHover ? 0.22f : 0.16f;
        p.Fill(pill, kRadius, tint);
    } else if (hint) {
        if (pressed) {
            p.Fill(pill, kRadius, s_pal.subtlePressed);
        } else if (selfHover) {
            p.Fill(pill, kRadius, s_pal.subtleHover);
        }
        p.Stroke(pill, kRadius, s_pal.cardStroke, 1);
    }

    float cy = (full.top + full.bottom) / 2;
    if (showGlyph) {
        p.Glyph(kGlyphTray, s_icon12.get(),
                {pill.left + 8, cy - 6, pill.left + 20, cy + 6},
                row.inTray ? s_pal.accent : s_pal.textTertiary);
    }
    if (!row.level.empty()) {
        // A low level keeps its warning color in the tray too.
        D2D1_COLOR_F color =
            row.inTray && row.tone == Tone::Normal
                ? s_pal.accent
                : ToneColor(row.tone, s_pal.text);
        p.Text(row.level, s_bodyStrong.get(),
               {full.right - 8 - levelWidth, cy - 10, full.right - 8, cy + 10},
               color, DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    PaintFocus(p, index, kRadius);
}

// A card's icon button: the device's glyph. Hovering the card or focusing
// the button outlines it as a hint; hovering it fills it.
void PaintCardIcon(Painter& p, int index) {
    const Target& t = s_layout.targets[index];
    const Row& row = s_layout.rows[t.row];
    const D2D1_RECT_F& r = t.rect;
    int card = CardOf(index);
    bool cardHover = CardOf(s_hover) == card && s_pressed < 0;
    bool selfHover =
        s_hover == index && (s_pressed < 0 || s_pressed == index);
    bool pressed = s_pressed == index && s_hover == index;
    bool cardPressed = s_pressed == card && s_hover == card;
    bool focused = s_focusVisible && s_focus == index;

    if (s_highContrast) {
        if (selfHover || focused) {
            p.Stroke(r, 4, s_pal.accent, selfHover ? 2 : 1);
        }
    } else {
        if (pressed) {
            p.Fill(r, 4, s_pal.subtlePressed);
        } else if (selfHover) {
            p.Fill(r, 4, s_pal.subtleHover);
        }
        if (cardHover || focused || pressed) {
            p.Stroke(r, 4, s_pal.cardStroke, 1);
        }
    }

    float cx = (r.left + r.right) / 2;
    float cy = (r.top + r.bottom) / 2;
    p.Icon(row.glyph, {cx - 12, cy - 12, cx + 12, cy + 12},
           pressed || cardPressed ? s_pal.textSecondary : s_pal.text);
    PaintFocus(p, index, 4);
}

// An icon on the Icons page, styled like a Settings chip: the device's
// current icon is accent filled.
void PaintIconChoice(Painter& p, int index) {
    const Target& t = s_layout.targets[index];
    const D2D1_RECT_F& r = t.rect;
    bool selected = kIconChoices[t.row].glyph == s_iconGlyph;
    bool hover = s_hover == index && s_pressed < 0;
    bool pressed = s_pressed == index && s_hover == index;

    if (selected) {
        p.Fill(r, 4, s_pal.accent);
        if ((hover || pressed) && !s_highContrast) {
            p.Fill(r, 4,
                   Color(s_dark ? 0x000000 : 0xFFFFFF, pressed ? 0.2f : 0.1f));
        }
    } else {
        p.Fill(r, 4,
               pressed ? s_pal.subtlePressed
               : hover ? s_pal.track
                       : s_pal.subtleHover);
        p.Stroke(r, 4,
                 s_highContrast && (hover || pressed) ? s_pal.accent
                                                      : s_pal.cardStroke,
                 1);
    }
    float cx = (r.left + r.right) / 2;
    float cy = (r.top + r.bottom) / 2;
    p.Icon(kIconChoices[t.row].glyph, {cx - 12, cy - 12, cx + 12, cy + 12},
           selected  ? s_pal.onAccent
           : pressed ? s_pal.textSecondary
                     : s_pal.text);
    PaintFocus(p, index, 4);
}

void PaintIconReset(Painter& p, int index) {
    const D2D1_RECT_F& r = s_layout.targets[index].rect;
    bool hover = s_hover == index && s_pressed < 0;
    bool pressed = s_pressed == index && s_hover == index;
    p.Fill(r, 4,
           pressed ? s_pal.cardPressed
           : hover ? s_pal.cardHover
                   : s_pal.cardFill);
    p.Stroke(r, 4,
             s_highContrast && (hover || pressed) ? s_pal.accent
                                                  : s_pal.cardStroke,
             s_highContrast && (hover || pressed) ? 2.0f : 1.0f);
    float cy = (r.top + r.bottom) / 2;
    p.Text(L"Use the default icon", s_body.get(),
           {r.left + 16, cy - 10, r.right - 16, cy + 10},
           pressed ? s_pal.textSecondary : s_pal.text,
           DWRITE_TEXT_ALIGNMENT_CENTER);
    PaintFocus(p, index, 4);
}

void PaintIcons(Painter& p) {
    const Layout& l = s_layout;
    for (int i = 0; i < static_cast<int>(l.targets.size()); i++) {
        if (!TargetVisible(l.targets[i])) {
            continue;
        }
        if (l.targets[i].kind == TargetKind::IconChoice) {
            PaintIconChoice(p, i);
        } else if (l.targets[i].kind == TargetKind::IconReset) {
            PaintIconReset(p, i);
        }
    }
}

void PaintSkeleton(Painter& p, float top) {
    D2D1_RECT_F r{kInset, top, kWidth - kInset, top + kCardHeight};
    p.Fill(r, 4, s_pal.cardFill);
    p.Stroke(r, 4, s_pal.cardStroke, 1);
    float cy = top + kCardHeight / 2;
    p.Fill({r.left + 16, cy - 10, r.left + 36, cy + 10}, 4, s_pal.skeleton);
    p.Fill({r.left + 52, top + 16, r.left + 52 + 132, top + 28}, 3,
           s_pal.skeleton);
    p.Fill({r.left + 52, top + 36, r.left + 52 + 84, top + 46}, 3,
           s_pal.skeleton);
    p.Fill({r.left + 52, top + 56, r.right - 16, top + 60}, 2, s_pal.skeleton);
}

// A Fluent toggle switch, 40 x 20, with its right edge at `right`.
void PaintToggle(Painter& p, int def, float right, float cy, bool hover) {
    bool on = SettingValue(kSettingDefs[def].setting) != 0;
    D2D1_RECT_F track{right - 40, cy - 10, right, cy + 10};
    // 0 = off, 1 = on; the knob slides over kSwitchMs after a flip.
    float t = on ? 1.0f : 0.0f;
    ULONGLONG elapsed = GetTickCount64() - s_switchAnimAt;
    if (s_animate && def == s_switchAnimDef && elapsed < kSwitchMs) {
        float e = CubicBezier(0, 0, 0, 1, elapsed / float(kSwitchMs));
        t = on ? e : 1 - e;
    }
    if (on) {
        p.Fill(track, 10, s_pal.accent);
        if (hover && !s_highContrast) {
            p.Fill(track, 10, Color(s_dark ? 0x000000 : 0xFFFFFF, 0.1f));
        }
    } else {
        if (hover) {
            p.Fill(track, 10, s_pal.subtleHover);
        }
        p.Stroke(track, 10, s_pal.textSecondary, 1);
    }
    float radius = hover ? 7 : 6;
    float knobX = track.left + 10 + 20 * t;
    p.brush->SetColor(on ? s_pal.onAccent : s_pal.textSecondary);
    p.rt->FillEllipse(D2D1::Ellipse({knobX, cy}, radius, radius), p.brush);
}

void PaintSwitchRow(Painter& p, int index) {
    const Target& t = s_layout.targets[index];
    const SettingDef& def = kSettingDefs[t.row];
    const D2D1_RECT_F& r = t.rect;
    bool hover = s_hover == index && s_pressed < 0;
    bool pressed = s_pressed == index && s_hover == index;

    p.Fill(r, 4,
           pressed ? s_pal.cardPressed
           : hover ? s_pal.cardHover
                   : s_pal.cardFill);
    if (s_highContrast && (hover || pressed)) {
        p.Stroke(r, 4, s_pal.accent, 2);
    } else {
        p.Stroke(r, 4, s_pal.cardStroke, 1);
    }

    float textRight = r.right - 16 - 40 - 12;
    p.Text(def.title, s_body.get(),
           {r.left + 16, r.top + 12, textRight, r.top + 32}, s_pal.text);
    if (def.description) {
        p.Text(def.description, s_caption.get(),
               {r.left + 16, r.top + 32, textRight, r.top + 48},
               s_pal.textSecondary);
    }
    PaintToggle(p, t.row, r.right - 16, (r.top + r.bottom) / 2,
                hover || pressed);
    PaintFocus(p, index, 4);
}

void PaintChoicePanel(Painter& p, const Panel& panel) {
    const SettingDef& def = kSettingDefs[panel.def];
    const D2D1_RECT_F& r = panel.rect;
    p.Fill(r, 4, s_pal.cardFill);
    p.Stroke(r, 4, s_pal.cardStroke, 1);
    p.Text(def.title, s_body.get(),
           {r.left + 16, r.top + 12, r.right - 16, r.top + 32}, s_pal.text);
}

void PaintChip(Painter& p, int index) {
    const Target& t = s_layout.targets[index];
    const SettingDef& def = kSettingDefs[t.row];
    const D2D1_RECT_F& r = t.rect;
    bool selected = SettingValue(def.setting) == def.values[t.option];
    bool hover = s_hover == index && s_pressed < 0;
    bool pressed = s_pressed == index && s_hover == index;

    if (selected) {
        p.Fill(r, 4, s_pal.accent);
        if ((hover || pressed) && !s_highContrast) {
            p.Fill(r, 4,
                   Color(s_dark ? 0x000000 : 0xFFFFFF, pressed ? 0.2f : 0.1f));
        }
    } else {
        p.Fill(r, 4,
               pressed ? s_pal.subtlePressed
               : hover ? s_pal.track
                       : s_pal.subtleHover);
        p.Stroke(r, 4,
                 s_highContrast && (hover || pressed) ? s_pal.accent
                                                      : s_pal.cardStroke,
                 1);
    }
    p.Text(def.labels[t.option], s_caption.get(),
           {r.left + 4, r.top, r.right - 4, r.bottom},
           selected  ? s_pal.onAccent
           : pressed ? s_pal.textSecondary
                     : s_pal.text,
           DWRITE_TEXT_ALIGNMENT_CENTER);
    PaintFocus(p, index, 4);
}

void PaintSettings(Painter& p) {
    const Layout& l = s_layout;
    for (const auto& heading : l.headings) {
        p.Text(heading.text, s_bodyStrong.get(),
               {kPad, heading.top + 6, kWidth - kPad, heading.top + 26},
               s_pal.text);
    }
    for (const auto& panel : l.panels) {
        PaintChoicePanel(p, panel);
    }
    for (int i = 0; i < static_cast<int>(l.targets.size()); i++) {
        if (!TargetVisible(l.targets[i])) {
            continue;
        }
        if (l.targets[i].kind == TargetKind::Switch) {
            PaintSwitchRow(p, i);
        } else if (l.targets[i].kind == TargetKind::Choice) {
            PaintChip(p, i);
        }
    }
}

void Paint(ID2D1RenderTarget* rt) {
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    rt->Clear(s_backdrop ? D2D1::ColorF(0, 0) : s_pal.background);
    if (s_material == Material::Acrylic) {
        // The acrylic tint, over the live blur.
        D2D1_SIZE_F size = rt->GetSize();
        winrt::com_ptr<ID2D1SolidColorBrush> tint;
        if (SUCCEEDED(rt->CreateSolidColorBrush(s_pal.background,
                                                tint.put()))) {
            rt->FillRectangle({0, 0, size.width, size.height}, tint.get());
        }
    }

    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    winrt::com_ptr<ID2D1Layer> layer;
    if (FAILED(rt->CreateSolidColorBrush(s_pal.text, brush.put())) ||
        FAILED(rt->CreateLayer(nullptr, layer.put()))) {
        return;
    }
    Painter p{rt, brush.get()};
    ULONGLONG now = GetTickCount64();
    const Layout& l = s_layout;

    // The panel's structure stays put while the content animates.
    if (s_page == Page::Devices) {
        p.Fill({0, l.footerTop, kWidth, l.height}, 0, s_pal.footer);
        p.Fill({0, l.footerTop, kWidth, l.footerTop + 1}, 0, s_pal.divider);
    }
    if (!s_backdrop) {
        p.Stroke({0, 0, kWidth, l.height}, 0, s_pal.divider, 1);
    }

    // Content rises and fades in on open (exponential ease-out).
    float t = s_animate ? std::min(1.0f, (now - s_openedAt) /
                                             static_cast<float>(kOpenMs))
                        : 1.0f;
    float eased = t >= 1 ? 1 : 1 - std::pow(2.0f, -10 * t);
    D2D1::Matrix3x2F base = D2D1::Matrix3x2F::Translation(
        0, kOpenRise * (1 - eased) * s_riseSign);
    rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                        D2D1::IdentityMatrix(), eased),
                  layer.get());
    rt->SetTransform(base);

    // Header: the answer to "is anything about to die?".
    if (s_page != Page::Devices) {
        p.Text(l.summary, s_bodyStrong.get(),
               {kInset + kButton + 8, 24, kWidth - kInset - kButton - 8, 44},
               s_pal.text);
    } else {
        p.Text(l.summary, s_bodyStrong.get(), {kPad, 24, kWidth - kPad, 44},
               s_pal.text);
    }

    for (int i = 0; i < static_cast<int>(l.targets.size()); i++) {
        const Target& target = l.targets[i];
        const D2D1_RECT_F& r = target.rect;
        switch (target.kind) {
            case TargetKind::Bluetooth:
                PaintSubtleBack(p, i);
                p.Glyph(kGlyphBluetooth, s_icon16.get(),
                        {r.left + 12, r.top + 8, r.left + 28, r.bottom - 8},
                        s_pal.text);
                p.Text(L"Bluetooth settings", s_body.get(),
                       {r.left + 36, r.top + 6, r.right, r.bottom - 6},
                       s_pal.text);
                PaintFocus(p, i, 4);
                break;
            case TargetKind::Settings:
                PaintSubtleBack(p, i);
                p.Glyph(kGlyphSettings, s_icon16.get(),
                        {r.left + 6, r.top + 8, r.right - 6, r.bottom - 8},
                        s_pal.text);
                PaintFocus(p, i, 4);
                break;
            case TargetKind::Back:
                PaintSubtleBack(p, i);
                p.Glyph(kGlyphBack, s_icon16.get(),
                        {r.left + 6, r.top + 8, r.right - 6, r.bottom - 8},
                        s_pal.text);
                PaintFocus(p, i, 4);
                break;
            case TargetKind::Card:
            case TargetKind::TrayToggle:
            case TargetKind::CardIcon:
            case TargetKind::Switch:
            case TargetKind::Choice:
            case TargetKind::IconChoice:
            case TargetKind::IconReset:
                break;
        }
    }

    // Body, clipped to the list viewport (the focus ring may overhang it).
    rt->PushAxisAlignedClip(
        {0, l.listTop - 4, kWidth, l.listTop + l.listHeight + 4},
        D2D1_ANTIALIAS_MODE_ALIASED);
    if (s_page == Page::Settings) {
        PaintSettings(p);
    } else if (s_page == Page::Icons) {
        PaintIcons(p);
    } else {
        switch (l.body) {
            case Body::Looking:
                PaintSkeleton(p, l.listTop);
                PaintSkeleton(p, l.listTop + kCardHeight + kCardGap);
                break;
            case Body::Empty:
                p.Text(l.emptyText, s_bodyWrap.get(),
                       {kPad, l.listTop, kWidth - kPad,
                        l.listTop + l.listHeight},
                       s_pal.textSecondary);
                break;
            case Body::List:
                for (int i = 0; i < static_cast<int>(l.targets.size());
                     i++) {
                    if (!TargetVisible(l.targets[i])) {
                        continue;
                    }
                    // A card's buttons come after it, over it.
                    if (l.targets[i].kind == TargetKind::Card) {
                        PaintCard(p, i);
                    } else if (l.targets[i].kind == TargetKind::TrayToggle) {
                        PaintTrayToggle(p, i);
                    } else if (l.targets[i].kind == TargetKind::CardIcon) {
                        PaintCardIcon(p, i);
                    }
                }
                break;
        }
    }
    rt->PopAxisAlignedClip();

    // Scroll indicator when not every card fits.
    if (l.contentHeight > l.listHeight) {
        float range = l.contentHeight - l.listHeight;
        float thumb =
            std::max(24.0f, l.listHeight * l.listHeight / l.contentHeight);
        float top = l.listTop + (l.listHeight - thumb) * (s_scroll / range);
        p.Fill({kWidth - 6, top, kWidth - 3, top + thumb}, 1.5f,
               s_pal.textTertiary);
    }

    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    rt->PopLayer();
}

////////////////////////////////////////////////////////////////////////////////
// Window.

void Render() {
    if (!s_hwnd) {
        return;
    }
    if (!s_target) {
        RECT rc;
        GetClientRect(s_hwnd, &rc);
        float dpi = 96 * s_scale;
        auto props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            dpi, dpi);
        auto hwndProps = D2D1::HwndRenderTargetProperties(
            s_hwnd, D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top));
        if (FAILED(s_d2d->CreateHwndRenderTarget(props, hwndProps,
                                                 s_target.put()))) {
            return;
        }
    }
    s_target->BeginDraw();
    Paint(s_target.get());
    if (s_target->EndDraw() == D2DERR_RECREATE_TARGET) {
        s_target = nullptr;
    }
}

void Invalidate() {
    if (s_hwnd) {
        InvalidateRect(s_hwnd, nullptr, FALSE);
    }
}

bool Animating() {
    ULONGLONG now = GetTickCount64();
    return (s_animate && (now - s_openedAt < kOpenMs ||
                          (!s_pinAnimKey.empty() &&
                           now - s_pinAnimAt < kPinMs) ||
                          (s_switchAnimDef >= 0 &&
                           now - s_switchAnimAt < kSwitchMs)));
}

void StartAnimation() {
    if (s_hwnd) {
        SetTimer(s_hwnd, kAnimTimer, 15, nullptr);
    }
}

void SyncTooltips() {
    if (!s_tooltip) {
        return;
    }
    for (int i = 0; i < s_tooltipTools; i++) {
        TOOLINFOW ti{sizeof(ti)};
        ti.hwnd = s_hwnd;
        ti.uId = i;
        SendMessageW(s_tooltip, TTM_DELTOOLW, 0,
                     reinterpret_cast<LPARAM>(&ti));
    }
    s_tooltipTools = static_cast<int>(s_layout.targets.size());
    for (int i = 0; i < s_tooltipTools; i++) {
        const Target& t = s_layout.targets[i];
        D2D1_RECT_F r = VisibleRect(t);
        if (t.tip.empty() || r.bottom <= r.top) {
            continue;
        }
        TOOLINFOW ti{sizeof(ti)};
        ti.uFlags = TTF_SUBCLASS;
        ti.hwnd = s_hwnd;
        ti.uId = i;
        ti.rect = {std::lround(r.left * s_scale), std::lround(r.top * s_scale),
                   std::lround(r.right * s_scale),
                   std::lround(r.bottom * s_scale)};
        ti.lpszText = const_cast<LPWSTR>(t.tip.c_str());
        SendMessageW(s_tooltip, TTM_ADDTOOLW, 0,
                     reinterpret_cast<LPARAM>(&ti));
    }
}

// Sizes the window to the layout and places it by the app icon, on the
// taskbar's side of the screen.
void Place() {
    HMONITOR monitor = MonitorFromRect(&s_anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);
    const RECT& work = mi.rcWork;
    const RECT& full = mi.rcMonitor;

    int gap = static_cast<int>(std::lround(kEdgeGap * s_scale));
    s_maxHeight = (work.bottom - work.top - 2 * gap) / s_scale;
    BuildLayout();

    int w = static_cast<int>(std::lround(kWidth * s_scale));
    int h = static_cast<int>(std::ceil(s_layout.height * s_scale));
    int cx = (s_anchor.left + s_anchor.right) / 2;
    int cy = (s_anchor.top + s_anchor.bottom) / 2;
    int x = cx - w / 2;
    int y;
    s_riseSign = 1;
    if (work.top > full.top) {
        // Taskbar at the top: drop down instead.
        y = work.top + gap;
        s_riseSign = -1;
    } else if (work.left > full.left) {
        x = work.left + gap;
        y = cy - h / 2;
    } else if (work.right < full.right) {
        x = work.right - gap - w;
        y = cy - h / 2;
    } else if (work.bottom < full.bottom ||
               cy > (work.top + work.bottom) / 2) {
        y = work.bottom - gap - h;
    } else {
        y = s_anchor.bottom + gap;
        s_riseSign = -1;
    }
    int minX = work.left + gap;
    int minY = work.top + gap;
    x = std::clamp(x, minX, std::max(minX, static_cast<int>(work.right) - gap - w));
    y = std::clamp(y, minY,
                   std::max(minY, static_cast<int>(work.bottom) - gap - h));

    SetWindowPos(s_hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
    if (s_target) {
        s_target->Resize(D2D1::SizeU(w, h));
    }
    SyncTooltips();
}

void ApplyTheme(bool dark) {
    s_dark = dark;
    s_pal = s_highContrast
                ? HighContrastPalette()
                : MakePalette(dark, s_material == Material::Acrylic);
    if (s_hwnd) {
        BOOL value = dark;
        DwmSetWindowAttribute(s_hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &value,
                              sizeof(value));
        if (s_material == Material::SystemAcrylic) {
            // Set again so the acrylic tint follows the new theme.
            DWM_SYSTEMBACKDROP_TYPE type = DWMSBT_TRANSIENTWINDOW;
            DwmSetWindowAttribute(s_hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &type,
                                  sizeof(type));
        }
        Invalidate();
    }
}

void Close() {
    if (s_hwnd) {
        s_closedAt = GetTickCount64();
        DestroyWindow(s_hwnd);
    }
}

void Launch(const wchar_t* target) {
    ShellExecuteW(nullptr, L"open", target, nullptr, nullptr, SW_SHOWNORMAL);
}

void ScrollIntoView(int index);
void NotifyFocus();

// The target index of the card for `key`, or -1.
int FindCard(const std::wstring& key) {
    for (int i = 0; i < static_cast<int>(s_layout.targets.size()); i++) {
        const Target& t = s_layout.targets[i];
        if (t.kind == TargetKind::Card && s_layout.rows[t.row].key == key) {
            return i;
        }
    }
    return -1;
}

void UpdateHoverFromCursor() {
    POINT pt;
    if (!s_hwnd || !GetCursorPos(&pt) || !ScreenToClient(s_hwnd, &pt)) {
        return;
    }
    RECT rc;
    GetClientRect(s_hwnd, &rc);
    s_hover = PtInRect(&rc, pt) ? HitTest(pt.x / s_scale, pt.y / s_scale) : -1;
}

// Rebuilds the list after it was reordered or a card changed, keeping focus
// on the card for `key` and scrolling it into view as it moves.
void Relayout(const std::wstring& key) {
    ApplyReadings(false);  // the tooltip follows the list order
    BuildLayout();
    int card = FindCard(key);
    if (card >= 0) {
        bool hadFocus = s_focus >= 0;
        s_focus = card;
        ScrollIntoView(card);
        if (hadFocus) {
            NotifyFocus();
        }
    }
    UpdateHoverFromCursor();
    SyncTooltips();
    Invalidate();
}

void ToggleCardPin(const std::wstring& key) {
    if (ToggleListPin(key)) {
        s_pinAnimKey = key;
        s_pinAnimAt = GetTickCount64();
        StartAnimation();
    }
    if (g_devices) {
        OrderDevices(*g_devices);
    }
    Relayout(key);
}

// Adds the card's device to the tray or removes it. `focusButton`: keep the
// keyboard focus on the card's tray button.
void ToggleCardTray(const std::wstring& key, bool focusButton) {
    ToggleTrayDevice(key);
    Relayout(key);
    int card = FindCard(key);
    if (!focusButton || card < 0) {
        return;
    }
    for (int i = card + 1; CardOf(i) == card; i++) {
        if (s_layout.targets[i].kind == TargetKind::TrayToggle) {
            s_focus = i;
            NotifyFocus();
            Invalidate();
            break;
        }
    }
}

bool s_inMenu;  // a card's context menu is open

void ShowIconPage(const Row& row);

// Right-click menu of a card, at `pt` in screen coordinates.
void ShowCardMenu(int index, POINT pt) {
    if (!s_hwnd || index < 0 ||
        index >= static_cast<int>(s_layout.targets.size()) ||
        s_layout.targets[index].kind != TargetKind::Card) {
        return;
    }
    const Row& row = s_layout.rows[s_layout.targets[index].row];
    std::wstring key = row.key;

    // Every item acts on this card.
    constexpr UINT kPin = 1, kTray = 2, kIcon = 3;
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    AppendMenuW(menu, MF_STRING, kPin,
                row.pinned ? L"Unpin from top" : L"Pin to top");
    AppendMenuW(menu, MF_STRING | (row.inTray ? MF_CHECKED : MF_UNCHECKED),
                kTray, L"Show in the tray");
    AppendMenuW(menu, MF_STRING, kIcon, L"Change icon…");

    s_inMenu = true;
    UINT cmd = TrackPopupMenu(menu,
                              TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                              pt.x, pt.y, 0, s_hwnd, nullptr);
    s_inMenu = false;
    DestroyMenu(menu);

    if (!s_hwnd) {
        return;
    }
    // The flyout lost activation while the menu was up (a click elsewhere).
    if (GetForegroundWindow() != s_hwnd) {
        Close();
        return;
    }

    switch (cmd) {
        case kPin:
            ToggleCardPin(key);
            break;
        case kTray:
            ToggleCardTray(key, false);
            break;
        case kIcon: {
            int card = FindCard(key);
            if (card >= 0) {
                Row current = s_layout.rows[s_layout.targets[card].row];
                ShowIconPage(current);
            }
            break;
        }
    }
}

// Applies the material to the open flyout (it changed in Settings).
void ApplyMaterial() {
    s_material = ChooseMaterial();
    s_backdrop = s_material == Material::Acrylic ||
                 s_material == Material::SystemAcrylic;
    s_target = nullptr;
    ConfigureComposition(s_hwnd);
    // Adding or removing WS_EX_LAYERED takes effect on a frame change.
    SetWindowPos(s_hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
    ApplyTheme(s_dark);
}

// Saves a setting changed on the Settings page and applies it everywhere.
void ChangeSetting(int setting, int value) {
    if (SettingValue(setting) == value) {
        return;
    }
    SetSettingValue(setting, value);
    SaveSettings();

    if (setting == kSetPollInterval) {
        WakeWorker(false);  // wait the new interval from now
    } else if (IsSourceSetting(setting)) {
        WakeWorker(true);  // look for devices of the kinds turned on
    }
    // The tray, the tooltips and the order of the list.
    if (g_devices) {
        OrderDevices(*g_devices);
    }
    ApplyReadings(false);
    if (!s_hwnd) {
        return;
    }
    if (ChooseMaterial() != s_material) {
        ApplyMaterial();
    }
    BuildLayout();
    UpdateHoverFromCursor();
    SyncTooltips();
    Invalidate();
}

// Switches between the device list and the Settings page. The content fades
// and rises in as on open.
void ShowPage(Page page) {
    if (!s_hwnd || s_page == page) {
        return;
    }
    Page previous = s_page;
    s_page = page;
    s_scroll = 0;
    s_pressed = -1;
    Place();
    // Focus the way back: Back on Settings, the gear on the device list. On
    // the Icons page, the device's icon; back from it, the card's icon
    // button.
    s_focus = -1;
    for (int i = 0; i < static_cast<int>(s_layout.targets.size()); i++) {
        const Target& t = s_layout.targets[i];
        if (page == Page::Icons) {
            if (t.kind == TargetKind::Back && s_focus < 0) {
                s_focus = i;
            } else if (t.kind == TargetKind::IconChoice &&
                       kIconChoices[t.row].glyph == s_iconGlyph) {
                s_focus = i;
            }
        } else if (page == Page::Devices && previous == Page::Icons) {
            if (t.kind == TargetKind::CardIcon &&
                s_layout.rows[t.row].key == s_iconKey) {
                s_focus = i;
            }
        } else if (t.kind == (page == Page::Settings ? TargetKind::Back
                                                     : TargetKind::Settings)) {
            s_focus = i;
        }
    }
    if (s_focus >= 0) {
        ScrollIntoView(s_focus);
    }
    UpdateHoverFromCursor();
    s_openedAt = GetTickCount64();
    StartAnimation();
    Invalidate();
    NotifyWinEvent(EVENT_OBJECT_NAMECHANGE, s_hwnd, OBJID_CLIENT,
                   CHILDID_SELF);
    NotifyFocus();
}

// Opens the Icons page for the device of the card's row.
void ShowIconPage(const Row& row) {
    s_iconKey = row.key;
    s_iconName = row.name;
    s_iconGlyph = row.glyph;
    ShowPage(Page::Icons);
}

// Gives s_iconKey's device an icon (0: its default one) and goes back to the
// device list.
void ChooseIcon(wchar_t glyph) {
    // Picking the default icon is the same as resetting to it.
    if (g_devices) {
        for (const auto& r : *g_devices) {
            if (r.key == s_iconKey && DefaultDeviceIcon(r) == glyph) {
                glyph = 0;
            }
        }
    }
    SetDeviceIcon(s_iconKey, glyph);
    ApplyReadings(false);  // the tray shows the device's icon too
    ShowPage(Page::Devices);
}

void Activate(int index) {
    if (index < 0 || index >= static_cast<int>(s_layout.targets.size())) {
        return;
    }
    const Target& t = s_layout.targets[index];
    switch (t.kind) {
        case TargetKind::Card: {
            std::wstring key = s_layout.rows[t.row].key;
            ToggleCardPin(key);
            break;
        }
        case TargetKind::TrayToggle: {
            std::wstring key = s_layout.rows[t.row].key;
            ToggleCardTray(key, true);
            break;
        }
        case TargetKind::CardIcon: {
            Row row = s_layout.rows[t.row];
            ShowIconPage(row);
            break;
        }
        case TargetKind::IconChoice:
            ChooseIcon(kIconChoices[t.row].glyph);
            break;
        case TargetKind::IconReset:
            ChooseIcon(0);
            break;
        case TargetKind::Bluetooth:
            Close();
            Launch(L"ms-settings:bluetooth");
            break;
        case TargetKind::Settings:
            ShowPage(Page::Settings);
            break;
        case TargetKind::Back:
            ShowPage(Page::Devices);
            break;
        case TargetKind::Switch: {
            int setting = kSettingDefs[t.row].setting;
            s_switchAnimDef = t.row;
            s_switchAnimAt = GetTickCount64();
            StartAnimation();
            ChangeSetting(setting, SettingValue(setting) ? 0 : 1);
            break;
        }
        case TargetKind::Choice: {
            const SettingDef& def = kSettingDefs[t.row];
            ChangeSetting(def.setting, def.values[t.option]);
            break;
        }
    }
}

void ScrollIntoView(int index) {
    const Target& t = s_layout.targets[index];
    if (!Scrolls(t.kind)) {
        return;
    }
    float top = t.rect.top + s_scroll - s_layout.listTop;
    float bottom = t.rect.bottom + s_scroll - s_layout.listTop;
    if (t.kind == TargetKind::Choice) {
        // The whole row, with its title.
        top -= kChoiceRowHeight - 12 - kChipHeight;
        bottom += 12;
    }
    if (top < s_scroll) {
        s_scroll = top;
    } else if (bottom > s_scroll + s_layout.listHeight) {
        s_scroll = bottom - s_layout.listHeight;
    } else {
        return;
    }
    BuildLayout();
    SyncTooltips();
}

void NotifyFocus();

void MoveFocus(int delta) {
    int count = static_cast<int>(s_layout.targets.size());
    if (!count) {
        return;
    }
    if (s_focus < 0) {
        s_focus = delta > 0 ? 0 : count - 1;
    } else {
        s_focus = (s_focus + delta + count) % count;
    }
    s_focusVisible = true;
    ScrollIntoView(s_focus);
    Invalidate();
    NotifyFocus();
}

////////////////////////////////////////////////////////////////////////////////
// Accessibility: the flyout is custom-drawn, so it describes itself to screen
// readers. Child ids are target indexes + 1.

std::wstring AccessibleName(int index) {
    const Target& t = s_layout.targets[index];
    switch (t.kind) {
        case TargetKind::Bluetooth:
            return L"Bluetooth settings";
        case TargetKind::Settings:
            return L"Settings";
        case TargetKind::Back:
            return L"Back";
        case TargetKind::Switch:
            return kSettingDefs[t.row].title;
        case TargetKind::Choice: {
            const SettingDef& def = kSettingDefs[t.row];
            return std::wstring(def.title) + L": " + def.labels[t.option];
        }
        case TargetKind::TrayToggle:
            return L"Show " + s_layout.rows[t.row].name + L" in the tray";
        case TargetKind::CardIcon:
            return L"Change the icon of " + s_layout.rows[t.row].name;
        case TargetKind::IconChoice:
            return kIconChoices[t.row].name;
        case TargetKind::IconReset:
            return L"Use the default icon";
        case TargetKind::Card:
            break;
    }
    const Row& row = s_layout.rows[t.row];
    std::wstring name = row.name;
    if (!row.level.empty()) {
        name += L", " + row.level;
    }
    if (!row.state.empty()) {
        std::wstring state = row.state;
        for (size_t pos; (pos = state.find(L" · ")) != std::wstring::npos;) {
            state.replace(pos, 3, L", ");
        }
        name += L", " + state;
    }
    if (row.pinned) {
        name += L", pinned to the top";
    }
    return name;
}

class Accessible final : public IAccessible {
   public:
    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** out) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IDispatch) ||
            riid == __uuidof(IAccessible)) {
            *out = static_cast<IAccessible*>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++m_refs; }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG refs = --m_refs;
        if (!refs) {
            delete this;
        }
        return refs;
    }

    // IDispatch
    STDMETHODIMP GetTypeInfoCount(UINT* count) override {
        *count = 0;
        return S_OK;
    }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override {
        return E_NOTIMPL;
    }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override {
        return E_NOTIMPL;
    }
    STDMETHODIMP Invoke(DISPID,
                        REFIID,
                        LCID,
                        WORD,
                        DISPPARAMS*,
                        VARIANT*,
                        EXCEPINFO*,
                        UINT*) override {
        return E_NOTIMPL;
    }

    // IAccessible
    STDMETHODIMP get_accParent(IDispatch** parent) override {
        *parent = nullptr;
        if (!s_hwnd) {
            return E_FAIL;
        }
        return AccessibleObjectFromWindow(s_hwnd, OBJID_WINDOW, __uuidof(IDispatch),
                                          reinterpret_cast<void**>(parent));
    }
    STDMETHODIMP get_accChildCount(long* count) override {
        *count = static_cast<long>(s_layout.targets.size());
        return S_OK;
    }
    STDMETHODIMP get_accChild(VARIANT, IDispatch** child) override {
        // Children are simple elements.
        *child = nullptr;
        return S_FALSE;
    }
    STDMETHODIMP get_accName(VARIANT id, BSTR* name) override {
        *name = nullptr;
        int index;
        if (!Resolve(id, &index)) {
            return E_INVALIDARG;
        }
        *name = SysAllocString(index < 0 ? s_layout.summary.c_str()
                                         : AccessibleName(index).c_str());
        return S_OK;
    }
    STDMETHODIMP get_accValue(VARIANT, BSTR* value) override {
        *value = nullptr;
        return DISP_E_MEMBERNOTFOUND;
    }
    STDMETHODIMP get_accDescription(VARIANT id, BSTR* description) override {
        *description = nullptr;
        int index;
        if (!Resolve(id, &index)) {
            return E_INVALIDARG;
        }
        if (index < 0) {
            return S_FALSE;
        }
        const Target& t = s_layout.targets[index];
        if (t.kind == TargetKind::Switch && kSettingDefs[t.row].description) {
            *description = SysAllocString(kSettingDefs[t.row].description);
            return S_OK;
        }
        const std::wstring& tip = t.tip;
        if (tip.empty()) {
            return S_FALSE;
        }
        *description = SysAllocString(tip.c_str());
        return S_OK;
    }
    STDMETHODIMP get_accRole(VARIANT id, VARIANT* role) override {
        int index;
        if (!Resolve(id, &index)) {
            return E_INVALIDARG;
        }
        role->vt = VT_I4;
        if (index < 0) {
            role->lVal = ROLE_SYSTEM_PANE;
        } else if (s_layout.targets[index].kind == TargetKind::Card) {
            role->lVal = ROLE_SYSTEM_LISTITEM;
        } else if (s_layout.targets[index].kind == TargetKind::Switch ||
                   s_layout.targets[index].kind == TargetKind::TrayToggle) {
            role->lVal = ROLE_SYSTEM_CHECKBUTTON;
        } else if (s_layout.targets[index].kind == TargetKind::Choice ||
                   s_layout.targets[index].kind == TargetKind::IconChoice) {
            role->lVal = ROLE_SYSTEM_RADIOBUTTON;
        } else {
            role->lVal = ROLE_SYSTEM_PUSHBUTTON;
        }
        return S_OK;
    }
    STDMETHODIMP get_accState(VARIANT id, VARIANT* state) override {
        int index;
        if (!Resolve(id, &index)) {
            return E_INVALIDARG;
        }
        state->vt = VT_I4;
        state->lVal = 0;
        if (index >= 0) {
            const Target& t = s_layout.targets[index];
            state->lVal |= STATE_SYSTEM_FOCUSABLE;
            if (s_focus == index) {
                state->lVal |= STATE_SYSTEM_FOCUSED;
            }
            if (!TargetVisible(t)) {
                state->lVal |= STATE_SYSTEM_OFFSCREEN;
            }
            if (t.kind == TargetKind::Card) {
                state->lVal |= STATE_SYSTEM_SELECTABLE;
                if (s_layout.rows[t.row].pinned) {
                    state->lVal |= STATE_SYSTEM_SELECTED;
                }
            }
            if (t.kind == TargetKind::Switch &&
                SettingValue(kSettingDefs[t.row].setting)) {
                state->lVal |= STATE_SYSTEM_CHECKED;
            }
            if (t.kind == TargetKind::TrayToggle &&
                s_layout.rows[t.row].inTray) {
                state->lVal |= STATE_SYSTEM_CHECKED;
            }
            if (t.kind == TargetKind::Choice) {
                const SettingDef& def = kSettingDefs[t.row];
                if (SettingValue(def.setting) == def.values[t.option]) {
                    state->lVal |= STATE_SYSTEM_CHECKED;
                }
            }
            if (t.kind == TargetKind::IconChoice &&
                kIconChoices[t.row].glyph == s_iconGlyph) {
                state->lVal |= STATE_SYSTEM_CHECKED;
            }
        }
        return S_OK;
    }
    STDMETHODIMP get_accHelp(VARIANT, BSTR* help) override {
        *help = nullptr;
        return DISP_E_MEMBERNOTFOUND;
    }
    STDMETHODIMP get_accHelpTopic(BSTR* file, VARIANT, long*) override {
        *file = nullptr;
        return DISP_E_MEMBERNOTFOUND;
    }
    STDMETHODIMP get_accKeyboardShortcut(VARIANT, BSTR* shortcut) override {
        *shortcut = nullptr;
        return DISP_E_MEMBERNOTFOUND;
    }
    STDMETHODIMP get_accFocus(VARIANT* focus) override {
        focus->vt = VT_I4;
        focus->lVal = s_focus >= 0 ? s_focus + 1 : CHILDID_SELF;
        return S_OK;
    }
    STDMETHODIMP get_accSelection(VARIANT* selection) override {
        selection->vt = VT_EMPTY;
        for (int i = 0; i < static_cast<int>(s_layout.targets.size()); i++) {
            const Target& t = s_layout.targets[i];
            if (t.kind == TargetKind::Card && s_layout.rows[t.row].pinned) {
                selection->vt = VT_I4;
                selection->lVal = i + 1;
            }
        }
        return S_OK;
    }
    STDMETHODIMP get_accDefaultAction(VARIANT id, BSTR* action) override {
        *action = nullptr;
        int index;
        if (!Resolve(id, &index)) {
            return E_INVALIDARG;
        }
        if (index < 0) {
            return DISP_E_MEMBERNOTFOUND;
        }
        const Target& t = s_layout.targets[index];
        const wchar_t* text = L"Press";
        if (t.kind == TargetKind::Card) {
            text = s_layout.rows[t.row].pinned ? L"Unpin" : L"Pin to top";
        } else if (t.kind == TargetKind::TrayToggle) {
            text = s_layout.rows[t.row].inTray ? L"Remove from the tray"
                                               : L"Show in the tray";
        } else if (t.kind == TargetKind::Switch) {
            text = SettingValue(kSettingDefs[t.row].setting) ? L"Turn off"
                                                             : L"Turn on";
        } else if (t.kind == TargetKind::Choice ||
                   t.kind == TargetKind::IconChoice) {
            text = L"Select";
        }
        *action = SysAllocString(text);
        return S_OK;
    }
    STDMETHODIMP accSelect(long, VARIANT) override {
        return DISP_E_MEMBERNOTFOUND;
    }
    STDMETHODIMP accLocation(long* x,
                             long* y,
                             long* w,
                             long* h,
                             VARIANT id) override {
        int index;
        if (!s_hwnd || !Resolve(id, &index)) {
            return E_INVALIDARG;
        }
        RECT rc;
        if (index < 0) {
            GetWindowRect(s_hwnd, &rc);
        } else {
            D2D1_RECT_F r = VisibleRect(s_layout.targets[index]);
            POINT topLeft{std::lround(r.left * s_scale),
                          std::lround(r.top * s_scale)};
            POINT bottomRight{std::lround(r.right * s_scale),
                              std::lround(r.bottom * s_scale)};
            ClientToScreen(s_hwnd, &topLeft);
            ClientToScreen(s_hwnd, &bottomRight);
            rc = {topLeft.x, topLeft.y, bottomRight.x, bottomRight.y};
        }
        *x = rc.left;
        *y = rc.top;
        *w = rc.right - rc.left;
        *h = rc.bottom - rc.top;
        return S_OK;
    }
    STDMETHODIMP accNavigate(long direction, VARIANT start, VARIANT* end) override {
        end->vt = VT_EMPTY;
        int index;
        if (!Resolve(start, &index)) {
            return E_INVALIDARG;
        }
        int count = static_cast<int>(s_layout.targets.size());
        int next = -2;
        switch (direction) {
            case NAVDIR_FIRSTCHILD:
                next = index < 0 && count ? 0 : -2;
                break;
            case NAVDIR_LASTCHILD:
                next = index < 0 && count ? count - 1 : -2;
                break;
            case NAVDIR_NEXT:
            case NAVDIR_DOWN:
                next = index >= 0 && index + 1 < count ? index + 1 : -2;
                break;
            case NAVDIR_PREVIOUS:
            case NAVDIR_UP:
                next = index > 0 ? index - 1 : -2;
                break;
        }
        if (next < 0) {
            return S_FALSE;
        }
        end->vt = VT_I4;
        end->lVal = next + 1;
        return S_OK;
    }
    STDMETHODIMP accHitTest(long x, long y, VARIANT* hit) override {
        hit->vt = VT_EMPTY;
        if (!s_hwnd) {
            return E_FAIL;
        }
        POINT pt{x, y};
        ScreenToClient(s_hwnd, &pt);
        RECT rc;
        GetClientRect(s_hwnd, &rc);
        if (!PtInRect(&rc, pt)) {
            return S_FALSE;
        }
        int index = HitTest(pt.x / s_scale, pt.y / s_scale);
        hit->vt = VT_I4;
        hit->lVal = index >= 0 ? index + 1 : CHILDID_SELF;
        return S_OK;
    }
    STDMETHODIMP accDoDefaultAction(VARIANT id) override {
        int index;
        if (!Resolve(id, &index) || index < 0) {
            return DISP_E_MEMBERNOTFOUND;
        }
        PostMessageW(s_hwnd, WM_APP_ACTIVATE, index, 0);
        return S_OK;
    }
    STDMETHODIMP put_accName(VARIANT, BSTR) override { return E_NOTIMPL; }
    STDMETHODIMP put_accValue(VARIANT, BSTR) override { return E_NOTIMPL; }

   private:
    // CHILDID_SELF -> -1, child id n -> target n - 1.
    static bool Resolve(const VARIANT& id, int* index) {
        if (id.vt != VT_I4) {
            return false;
        }
        if (id.lVal == CHILDID_SELF) {
            *index = -1;
            return true;
        }
        if (id.lVal < 1 ||
            id.lVal > static_cast<long>(s_layout.targets.size())) {
            return false;
        }
        *index = id.lVal - 1;
        return true;
    }

    ULONG m_refs = 1;
};

Accessible* s_accessible;

void NotifyFocus() {
    if (s_hwnd && s_focus >= 0) {
        NotifyWinEvent(EVENT_OBJECT_FOCUS, s_hwnd, OBJID_CLIENT, s_focus + 1);
    }
}

int HitTestLParam(LPARAM lParam) {
    return HitTest(GET_X_LPARAM(lParam) / s_scale,
                   GET_Y_LPARAM(lParam) / s_scale);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ACTIVATE:
            // While a card's menu is up, ShowCardMenu decides afterwards.
            if (LOWORD(wParam) == WA_INACTIVE && !s_inMenu) {
                s_closedAt = GetTickCount64();
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;

        case WM_CLOSE:
            Close();
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            Render();
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_TIMER:
            if (wParam == kAnimTimer) {
                if (!Animating()) {
                    KillTimer(hwnd, kAnimTimer);
                }
            }
            Invalidate();
            return 0;

        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            int hit = HitTestLParam(lParam);
            if (hit != s_hover) {
                s_hover = hit;
                Invalidate();
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            if (s_hover >= 0) {
                s_hover = -1;
                Invalidate();
            }
            return 0;

        case WM_LBUTTONDOWN:
            SetCapture(hwnd);
            s_pressed = HitTestLParam(lParam);
            s_focusVisible = false;
            Invalidate();
            return 0;

        case WM_LBUTTONUP: {
            ReleaseCapture();
            int hit = HitTestLParam(lParam);
            int pressed = s_pressed;
            s_pressed = -1;
            if (hit >= 0 && hit == pressed) {
                s_focus = hit;
                Activate(hit);
            }
            Invalidate();
            return 0;
        }

        case WM_RBUTTONUP: {
            // A card's buttons: the card's menu.
            int hit = CardOf(HitTestLParam(lParam));
            if (hit >= 0) {
                s_focus = hit;
                s_focusVisible = false;
                Invalidate();
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hwnd, &pt);
                ShowCardMenu(hit, pt);
            }
            return 0;
        }

        case WM_CONTEXTMENU:
            // From the keyboard (Shift+F10 or the menu key): the focused
            // card, or the card of the focused button.
            if (lParam == -1) {
                int card = CardOf(s_focus);
                if (card < 0) {
                    return 0;
                }
                ScrollIntoView(card);
                D2D1_RECT_F r = VisibleRect(s_layout.targets[card]);
                POINT pt{std::lround((r.left + 16) * s_scale),
                         std::lround(r.bottom * s_scale)};
                ClientToScreen(hwnd, &pt);
                s_focusVisible = true;
                Invalidate();
                ShowCardMenu(card, pt);
            }
            return 0;

        case WM_MOUSEWHEEL:
            if (s_layout.contentHeight > s_layout.listHeight) {
                s_scroll -= GET_WHEEL_DELTA_WPARAM(wParam) / 120.0f *
                            (kCardHeight + kCardGap);
                BuildLayout();
                SyncTooltips();
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                s_hover = HitTest(pt.x / s_scale, pt.y / s_scale);
                Invalidate();
            }
            return 0;

        case WM_KEYDOWN:
            switch (wParam) {
                case VK_ESCAPE:
                    if (s_page != Page::Devices) {
                        s_focusVisible = true;
                        ShowPage(Page::Devices);
                    } else {
                        Close();
                    }
                    break;
                case VK_BACK:
                    s_focusVisible = true;
                    ShowPage(Page::Devices);
                    break;
                case VK_TAB:
                    MoveFocus(GetKeyState(VK_SHIFT) < 0 ? -1 : 1);
                    break;
                case VK_DOWN:
                case VK_RIGHT:
                    MoveFocus(1);
                    break;
                case VK_UP:
                case VK_LEFT:
                    MoveFocus(-1);
                    break;
                case VK_RETURN:
                case VK_SPACE:
                    if (s_focus >= 0) {
                        s_focusVisible = true;
                        Activate(s_focus);
                        Invalidate();
                    }
                    break;
            }
            return 0;

        case WM_GETOBJECT:
            if (static_cast<LONG>(lParam) == OBJID_CLIENT) {
                if (!s_accessible) {
                    s_accessible = new Accessible();
                }
                return LresultFromObject(__uuidof(IAccessible), wParam,
                                         s_accessible);
            }
            break;

        case WM_APP_ACTIVATE:
            Activate(static_cast<int>(wParam));
            Invalidate();
            return 0;

        case WM_DPICHANGED:
            s_scale = HIWORD(wParam) / 96.0f;
            s_target = nullptr;
            Place();
            Invalidate();
            return 0;

        case WM_DESTROY:
            if (s_tooltip) {
                DestroyWindow(s_tooltip);
                s_tooltip = nullptr;
            }
            s_tooltipTools = 0;
            s_target = nullptr;
            if (s_accessible) {
                NotifyWinEvent(EVENT_OBJECT_DESTROY, hwnd, OBJID_CLIENT,
                               CHILDID_SELF);
                s_accessible->Release();
                s_accessible = nullptr;
            }
            s_hwnd = nullptr;
            s_hover = s_pressed = s_focus = -1;
            s_focusVisible = false;
            s_scroll = 0;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Where to open: at the app icon, else at the cursor (the icon may be in
// the overflow area).
RECT TrayAnchor() {
    NOTIFYICONIDENTIFIER id{sizeof(id)};
    id.hWnd = g_hwnd;
    id.uID = kTrayIconId;
    RECT rect;
    if (g_hwnd && SUCCEEDED(Shell_NotifyIconGetRect(&id, &rect)) &&
        rect.right > rect.left) {
        return rect;
    }
    POINT pt;
    GetCursorPos(&pt);
    return {pt.x, pt.y, pt.x + 1, pt.y + 1};
}

// settings: open on the Settings page (from the icon's menu).
void Open(bool fromKeyboard, bool settings = false) {
    if (s_hwnd) {
        if (settings) {
            ShowPage(Page::Settings);
            return;
        }
        Close();
        return;
    }
    if (GetTickCount64() - s_closedAt < kReopenGuardMs) {
        return;
    }
    if (!EnsureResources()) {
        return;
    }

    // Per-monitor DPI for crisp text, for this window only.
    DPI_AWARENESS_CONTEXT previous = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HINSTANCE instance = GetModuleHandleW(nullptr);
    s_highContrast = HighContrast();
    s_material = ChooseMaterial();
    s_backdrop = s_material == Material::Acrylic ||
                 s_material == Material::SystemAcrylic;
    if (!s_classRegistered) {
        WNDCLASSW wc{};
        wc.style = CS_DROPSHADOW;
        wc.lpfnWndProc = WndProc;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kClassName;
        s_classRegistered = RegisterClassW(&wc) != 0;
    }

    s_anchor = TrayAnchor();
    s_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kClassName,
                             L"Peripheral Battery",
                             WS_POPUP,
                             s_anchor.left, s_anchor.top, 1, 1, nullptr,
                             nullptr, instance, nullptr);
    if (!s_hwnd) {
        SetThreadDpiAwarenessContext(previous);
        return;
    }
    s_scale = GetDpiForWindow(s_hwnd) / 96.0f;
    ApplyTheme(!TaskbarUsesLightTheme());

    DWM_WINDOW_CORNER_PREFERENCE corner = DWMWCP_ROUND;
    DwmSetWindowAttribute(s_hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner,
                          sizeof(corner));
    ConfigureComposition(s_hwnd);

    s_tooltip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
                                WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX, 0, 0,
                                0, 0, s_hwnd, nullptr, instance, nullptr);
    if (s_tooltip) {
        SendMessageW(s_tooltip, TTM_SETMAXTIPWIDTH, 0,
                     static_cast<LPARAM>(280 * s_scale));
    }

    BOOL animations = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
    s_animate = animations;

    s_hover = s_pressed = -1;
    s_focus = -1;
    s_focusVisible = false;
    s_scroll = 0;
    s_page = settings ? Page::Settings : Page::Devices;
    Place();
    if (fromKeyboard) {
        // The first card, else Bluetooth settings; Back on Settings.
        s_focus = 0;
        s_focusVisible = true;
    }

    SetThreadDpiAwarenessContext(previous);

    s_openedAt = GetTickCount64();
    ShowWindow(s_hwnd, SW_SHOW);
    if (s_material == Material::Acrylic) {
        // The blur only comes up reliably when set on a window DWM is already
        // composing (as WinKlok found), so set it again once shown.
        SetLiveBlur(s_hwnd, true);
    }
    SetForegroundWindow(s_hwnd);
    SetFocus(s_hwnd);
    NotifyFocus();
    StartAnimation();
}

// New readings arrived.
void OnReadings() {
    if (s_hwnd) {
        float height = s_layout.height;
        BuildLayout();
        if (s_layout.height != height) {
            Place();
        } else {
            SyncTooltips();
        }
        Invalidate();
    }
}

void OnThemeChanged() {
    if (!s_hwnd) {
        return;
    }
    s_highContrast = HighContrast();
    if (ChooseMaterial() != s_material) {
        // The material is chosen when the window is created.
        Close();
        return;
    }
    ApplyTheme(!TaskbarUsesLightTheme());
}

// The low threshold and the sources change what the flyout says.
void OnSettingsChanged() {
    if (!s_hwnd) {
        return;
    }
    if (ChooseMaterial() != s_material) {
        ApplyMaterial();
    }
    Place();
    Invalidate();
}

}  // namespace flyout

void ShowContextMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    HMENU trayMenu = CreatePopupMenu();
    if (!menu || !trayMenu) {
        if (menu) {
            DestroyMenu(menu);
        }
        if (trayMenu) {
            DestroyMenu(trayMenu);
        }
        return;
    }

    // Devices and levels live in the flyout; the menu holds actions.
    std::vector<std::wstring> keys;
    AppendMenuW(menu, MF_STRING, kMenuOpen, L"Show battery levels");
    SetMenuDefaultItem(menu, kMenuOpen, FALSE);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // One check per connected device: any number can be in the tray.
    if (g_devices) {
        for (const auto& r : *g_devices) {
            UINT id = kMenuTrayDeviceBase + static_cast<UINT>(keys.size());
            keys.push_back(r.key);
            AppendMenuW(trayMenu,
                        MF_STRING | (IsInTray(r.key) ? MF_CHECKED
                                                     : MF_UNCHECKED),
                        id, r.name.c_str());
        }
    }
    AppendMenuW(menu,
                MF_POPUP | (g_devices && !g_devices->empty() ? 0 : MF_GRAYED),
                reinterpret_cast<UINT_PTR>(trayMenu), L"Show in the tray");
    AppendMenuW(menu, MF_STRING, kMenuRefresh, L"Refresh now");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kMenuBluetooth, L"Bluetooth settings");
    AppendMenuW(menu, MF_STRING, kMenuSettings, L"Settings");

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, pt.x, pt.y, 0,
        hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);  // also destroys the submenu

    if (cmd == kMenuOpen) {
        flyout::Open(false);
    } else if (cmd == kMenuRefresh) {
        WakeWorker(true);
    } else if (cmd == kMenuBluetooth) {
        flyout::Launch(L"ms-settings:bluetooth");
    } else if (cmd == kMenuSettings) {
        flyout::Open(false, true);
    } else if (cmd >= kMenuTrayDeviceBase &&
               cmd - kMenuTrayDeviceBase < keys.size()) {
        ToggleTrayDevice(keys[cmd - kMenuTrayDeviceBase]);
        ApplyReadings(false);
        flyout::OnReadings();
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_taskbarCreatedMsg && g_taskbarCreatedMsg) {
        // Explorer restarted; the icons are gone and have to be added again.
        g_iconAdded = false;
        g_notify.shown.clear();
        ApplyReadings(false);
        return 0;
    }

    switch (msg) {
        case WM_APP_READING: {
            std::optional<std::vector<DeviceReading>> readings;
            {
                std::lock_guard lock(g_pendingMutex);
                readings = std::move(g_pending);
                g_pending.reset();
            }
            if (readings) {
                g_devices = std::move(readings);
                OrderDevices(*g_devices);
                ApplyReadings(true);
                flyout::OnReadings();
            }
            return 0;
        }

        case WM_APP_SETTINGS:
            if (g_devices) {
                OrderDevices(*g_devices);
            }
            ApplyReadings(false);
            flyout::OnSettingsChanged();
            return 0;

        case WM_APP_TRAY: {
            // NOTIFYICON_VERSION_4: the event, then the icon id.
            UINT event = LOWORD(lParam);
            UINT id = HIWORD(lParam);
            if (id != kTrayIconId) {
                OnIndicatorIconEvent(id, event);
                return 0;
            }
            switch (event) {
                case NIN_SELECT:
                    flyout::Open(false);
                    break;
                case NIN_KEYSELECT:
                    flyout::Open(true);
                    break;
                case WM_CONTEXTMENU:
                    ShowContextMenu(hwnd);
                    break;
            }
            return 0;
        }

        case WM_TIMER:
            if (wParam == kButtonsTimer) {
                // The taskbar buttons had their time to come up.
                KillTimer(hwnd, kButtonsTimer);
                UpdateIndicators();
            }
            return 0;

        case WM_SETTINGCHANGE:
            if (wParam == SPI_SETHIGHCONTRAST) {
                flyout::OnThemeChanged();
            }
            if (lParam &&
                wcscmp(reinterpret_cast<const wchar_t*>(lParam),
                       L"ImmersiveColorSet") == 0) {
                ApplyReadings(false);
                flyout::OnThemeChanged();
            }
            return 0;

        case WM_DISPLAYCHANGE:
            // The taskbar's scale may have changed: redraw the icons.
            ApplyReadings(false);
            return 0;

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            flyout::Close();
            KillTimer(hwnd, kButtonsTimer);
            ClearNotifyIcons();
            UnpublishIndicators();
            SetTray(false, nullptr, L"");
            if (g_currentIcon) {
                DestroyIcon(g_currentIcon);
                g_currentIcon = nullptr;
            }
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Messages, plus Explorer's reports about its taskbar buttons and the exit
// of the Explorer that sent them. Returns at WM_QUIT.
void RunMessageLoop() {
    for (;;) {
        HANDLE handles[2];
        DWORD count = 0;
        if (g_ipc.ToTool()) {
            handles[count++] = g_ipc.ToTool();
        }
        HANDLE explorer = g_explorerProcess;
        if (explorer) {
            handles[count++] = explorer;
        }
        DWORD wait = MsgWaitForMultipleObjectsEx(
            count, handles, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_OBJECT_0 + count) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    return;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else if (wait < WAIT_OBJECT_0 + count) {
            if (handles[wait - WAIT_OBJECT_0] == explorer) {
                OnExplorerExited();
            }
            if (g_hwnd) {
                UpdateIndicators();
            }
        } else {
            // Shouldn't happen; fall back to plain messages.
            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            return;
        }
    }
}

DWORD WINAPI UiThread(void*) {
    // For the flyout's accessibility object.
    HRESULT comInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    constexpr wchar_t kClassName[] = L"WindhawkPeripheralBattery";

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);

    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    // Tooltips in the flyout.
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);

    // A hidden top-level window (not message-only) so that broadcasts such as
    // TaskbarCreated and WM_SETTINGCHANGE arrive.
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kClassName, L"Peripheral Battery",
                             WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                             wc.hInstance, nullptr);
    if (!g_hwnd) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        SetEvent(g_uiReadyEvent);
        if (SUCCEEDED(comInit)) {
            CoUninitialize();
        }
        return 1;
    }

    // Windhawk may run elevated; let Explorer's messages through UIPI.
    ChangeWindowMessageFilterEx(g_hwnd, g_taskbarCreatedMsg, MSGFLT_ALLOW,
                                nullptr);
    ChangeWindowMessageFilterEx(g_hwnd, WM_APP_TRAY, MSGFLT_ALLOW, nullptr);

    ApplyReadings(false);

    SetEvent(g_uiReadyEvent);

    RunMessageLoop();

    g_hwnd = nullptr;
    if (g_explorerProcess) {
        CloseHandle(g_explorerProcess);
        g_explorerProcess = nullptr;
    }
    UnregisterClassW(kClassName, wc.hInstance);
    if (SUCCEEDED(comInit)) {
        CoUninitialize();
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Mod callbacks.

BOOL WhTool_ModInit() {
    LoadSettings();
    LoadKeyLists();
    g_toolStartedAt = GetTickCount64();
    // Without it there are no taskbar buttons, only notification icons.
    g_ipc.Open();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_uiReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent || !g_uiReadyEvent) {
        return FALSE;
    }

    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    if (!g_uiThread) {
        return FALSE;
    }

    WaitForSingleObject(g_uiReadyEvent, INFINITE);
    if (!g_hwnd) {
        return FALSE;
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_APP_SETTINGS, 0, 0);
    }
    WakeWorker(true);
}

void WhTool_ModUninit() {
    SetEvent(g_stopEvent);

    // A Bluetooth call can occasionally hang; the process exits right after
    // this, so don't wait forever.
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
    }

    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 5000);
    }
    g_ipc.Close();
}

////////////////////////////////////////////////////////////////////////////////
// Explorer: one taskbar button per indicator, next to the system icons.
// Adapted from logitech-battery-tray by uMk0 (GPL v3 or later), with the
// XAML root access of Taskbar Folder Menus by sb4ssman. Explorer only draws
// what the tool process publishes; a click on a Logitech device opens G HUB.

namespace taskbar {

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
using winrt::Windows::UI::Color;

using GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using FrameHeight_t = int(WINAPI*)(void*);
using Decref_t = void(WINAPI*)(void*);
GetTaskbarHost_t g_getTaskbarHost;
FrameHeight_t g_frameHeight;
Decref_t g_decref;
void* g_taskBandSiteVtable;
HMODULE g_taskbarModule;
bool g_supported;  // the symbols were found

HANDLE g_stop;
HANDLE g_wake;
HANDLE g_worker;
std::atomic<bool> g_unloading;
std::atomic<HWND> g_taskbar;
UINT g_uiMessage;
UINT_PTR g_timerId;
// A tool process that exited; its indicators are no longer shown.
std::atomic<DWORD> g_toolGonePid;

struct RetryBackoff {
    DWORD initial, delay;
    explicit RetryBackoff(DWORD first) : initial(first), delay(first) {}
    DWORD Failed() {
        DWORD result = delay;
        delay = std::min<DWORD>(delay * 2, 60000);
        return result;
    }
    void Reset() { delay = initial; }
};
RetryBackoff g_uiRetry{5000};
ULONGLONG g_uiRetryAt;

struct View {
    wuxc::Button button{nullptr};
    wuxc::FontIcon icon{nullptr};
    wuxc::FontIcon charging{nullptr};
    wuxc::FontIcon deviceIcon{nullptr};
    // Drawn icons (see IconChoice), standing in for `icon` and `deviceIcon`.
    wuxc::Viewbox iconDrawn{nullptr};
    wuxc::Viewbox deviceDrawn{nullptr};
    wuxc::Grid deviceSlot{nullptr};  // deviceIcon or deviceDrawn
    wuxc::TextBlock percent{nullptr};
    wuxc::TextBlock tooltipText{nullptr};
    wuxc::ToolTip tooltip{nullptr};
    wuxc::Border meter{nullptr};
    wuxc::Border meterTrack{nullptr};
    wuxc::Grid iconContainer{nullptr};
    wuxc::Viewbox contentBox{nullptr};
    winrt::event_token click{};
};

struct Palette {
    wuxm::Brush foreground{nullptr}, transparent{nullptr}, hover{nullptr},
        pressed{nullptr}, green{nullptr}, critical{nullptr}, low{nullptr};
};

// XAML objects belong to the taskbar's UI thread: never destroyed at unload.
[[clang::no_destroy]] std::optional<std::vector<View>> g_views;
[[clang::no_destroy]] wuxc::StackPanel g_group{nullptr};
[[clang::no_destroy]] wuxc::Panel g_parent{nullptr};
[[clang::no_destroy]] wuxc::RowDefinition g_insertedRow{nullptr};
[[clang::no_destroy]] wuxc::ColumnDefinition g_insertedColumn{nullptr};
[[clang::no_destroy]] std::optional<Palette> g_palette;
bool g_verticalLayout;
int g_groupPosition = -1;  // the TrayPosition the group was inserted at
bool g_visualDirty = true;
bool g_attached;
winrt::event_token g_unloadedToken, g_sizeToken, g_themeToken;
// What's drawn, to skip updates that change nothing.
std::vector<Indicator> g_rendered;
ipc::SharedSettings g_renderedSettings{};
double g_renderedWidth = -1, g_renderedHeight = -1;
wux::ElementTheme g_renderedTheme = wux::ElementTheme::Default;
Color g_renderedForeground{};

// Tells the tool process whether the buttons are up.
void ReportButtons(ipc::Buttons state) {
    bool changed = false;
    g_ipc.With([&](ipc::Shared& s) {
        s.explorerPid = GetCurrentProcessId();
        if (s.buttons != state) {
            if (state == ipc::Buttons::Detached) {
                s.detachedSince = GetTickCount64();
            }
            s.buttons = state;
            changed = true;
        }
    });
    if (changed) {
        SetEvent(g_ipc.ToTool());
    }
}

void SetAttached(bool attached) {
    g_attached = attached;
    if (g_supported) {
        ReportButtons(attached ? ipc::Buttons::Attached
                               : ipc::Buttons::Detached);
    }
}

void ReportStage(int stage, PCWSTR message) {
    if (stage != 40) {
        SetAttached(false);
    }
    static int previous = -1;
    if (previous == stage) {
        return;
    }
    previous = stage;
    Wh_Log(L"Taskbar buttons: %s", message);
}

struct Snapshot {
    ipc::SharedSettings settings{};
    std::vector<Indicator> items;
};

Snapshot ReadSnapshot() {
    Snapshot snap;
    DWORD pid = 0;
    g_ipc.With([&](ipc::Shared& s) {
        snap.settings = s.settings;
        pid = s.toolPid;
        uint32_t count = std::min(s.count, ipc::kMaxIndicators);
        for (uint32_t i = 0; i < count; i++) {
            snap.items.push_back(ipc::Read(s.items[i]));
        }
    });
    if (!pid || pid == g_toolGonePid) {
        snap.items.clear();
    }
    return snap;
}

bool ReadableRange(const void* address, size_t length) {
    MEMORY_BASIC_INFORMATION info{};
    if (!address || !VirtualQuery(address, &info, sizeof(info)) ||
        info.State != MEM_COMMIT ||
        (info.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    auto start = reinterpret_cast<uintptr_t>(address);
    auto base = reinterpret_cast<uintptr_t>(info.BaseAddress);
    return start >= base && start - base <= info.RegionSize &&
           length <= info.RegionSize - (start - base);
}

bool DecodeHostOffset(const BYTE* code,
                      size_t length,
                      bool arm64,
                      size_t& offset) {
    if (!arm64) {
        if (length < 8 || code[0] != 0x48 || code[1] != 0x83 ||
            code[2] != 0xEC || code[4] != 0x48 || code[5] != 0x83 ||
            code[6] != 0xC1 || code[7] > 0x7F) {
            return false;
        }
        offset = code[7];
        return true;
    }
    if (length < 16) {
        return false;
    }
    DWORD instructions[4];
    memcpy(instructions, code, sizeof(instructions));
    if (instructions[0] != 0xD503237F ||
        (instructions[1] & 0xFFC07FFF) != 0xA9807BFD ||
        instructions[2] != 0x910003FD ||
        (instructions[3] & 0xFFF00FE0) != 0xF8400C00) {
        return false;
    }
    offset = (instructions[3] >> 12) & 0xFF;
    return true;
}

wux::XamlRoot GetTaskbarXamlRoot(HWND window) {
    auto taskBandWindow =
        reinterpret_cast<HWND>(GetPropW(window, L"TaskbandHWND"));
    if (!taskBandWindow) {
        return nullptr;
    }
    void* taskBand =
        reinterpret_cast<void*>(GetWindowLongPtrW(taskBandWindow, 0));
    if (!taskBand) {
        return nullptr;
    }
    void* site = taskBand;
    for (int i = 0;; ++i) {
        if (!ReadableRange(site, sizeof(void*))) {
            return nullptr;
        }
        if (*static_cast<void**>(site) == g_taskBandSiteVtable) {
            break;
        }
        if (i == 20) {
            return nullptr;
        }
        site = static_cast<void**>(site) + 1;
    }
    void* host[2]{};
    g_getTaskbarHost(site, host);
    struct HostRelease {
        void* control;
        ~HostRelease() {
            if (control) {
                g_decref(control);
            }
        }
    } release{host[1]};
    if (!host[0] || !host[1]) {
        return nullptr;
    }
    // Fail closed on an unrecognized instruction layout after a Windows
    // update.
    auto* code = reinterpret_cast<const BYTE*>(g_frameHeight);
#if defined(_M_ARM64) || defined(__aarch64__)
    constexpr bool arm64 = true;
#else
    constexpr bool arm64 = false;
#endif
    constexpr size_t codeLength = arm64 ? 16 : 8;
    size_t offset = 0;
    if (!ReadableRange(code, codeLength) ||
        !DecodeHostOffset(code, codeLength, arm64, offset)) {
        return nullptr;
    }
    auto field = static_cast<BYTE*>(host[0]) + offset;
    if (!ReadableRange(field, sizeof(IUnknown*))) {
        return nullptr;
    }
    auto* unknown = *reinterpret_cast<IUnknown**>(field);
    wux::FrameworkElement element{nullptr};
    if (unknown) {
        unknown->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                winrt::put_abi(element));
    }
    return element ? element.XamlRoot() : nullptr;
}

wux::FrameworkElement FindChild(
    const wux::FrameworkElement& parent,
    const std::function<bool(const wux::FrameworkElement&)>& match,
    int depth = 24) {
    if (!parent || depth <= 0) {
        return nullptr;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i)
                         .try_as<wux::FrameworkElement>();
        if (!child) {
            continue;
        }
        if (match(child)) {
            return child;
        }
        if (auto found = FindChild(child, match, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

// The primary taskbar, if this Explorer owns it.
HWND FindTaskbar() {
    HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD owner = 0;
    if (window) {
        GetWindowThreadProcessId(window, &owner);
    }
    return owner == GetCurrentProcessId() ? window : nullptr;
}

wuxm::Brush BrushFromColor(BYTE alpha, BYTE red, BYTE green, BYTE blue) {
    return wuxm::SolidColorBrush(Color{alpha, red, green, blue});
}

// The tray's own foreground, which respects Taskbar Styler and themes.
wuxm::Brush NativeForeground(const wuxc::Panel& parent) {
    for (auto child : parent.Children()) {
        auto element = child.try_as<wux::FrameworkElement>();
        if (!element || element == g_group) {
            continue;
        }
        auto label = FindChild(element, [](auto& candidate) {
            return !!candidate.template try_as<wuxc::TextBlock>();
        });
        if (label) {
            auto brush = label.as<wuxc::TextBlock>().Foreground();
            if (brush) {
                return brush;
            }
        }
    }
    return parent.ActualTheme() == wux::ElementTheme::Light
               ? BrushFromColor(255, 26, 26, 26)
               : BrushFromColor(255, 245, 245, 245);
}

void PutBrush(wuxc::Button button, PCWSTR key, wuxm::Brush brush) {
    button.Resources().Insert(winrt::box_value(winrt::hstring(key)), brush);
}

void ClearViews() {
    if (g_views) {
        for (auto& view : *g_views) {
            try {
                view.button.Click(view.click);
                wuxc::ToolTipService::SetToolTip(view.button, nullptr);
                view.tooltip.IsOpen(false);
                view.tooltip.Content(nullptr);
                view.button.Content(nullptr);
            } catch (...) {
            }
        }
    }
    g_views.reset();
    if (g_group) {
        g_group.Children().Clear();
    }
}

int TrayCell(const wux::FrameworkElement& element, bool vertical) {
    return vertical ? wuxc::Grid::GetRow(element)
                    : wuxc::Grid::GetColumn(element);
}

int TraySpan(const wux::FrameworkElement& element, bool vertical) {
    return vertical ? wuxc::Grid::GetRowSpan(element)
                    : wuxc::Grid::GetColumnSpan(element);
}

void SetTrayCell(const wux::FrameworkElement& element,
                 bool vertical,
                 int cell) {
    if (vertical) {
        wuxc::Grid::SetRow(element, cell);
    } else {
        wuxc::Grid::SetColumn(element, cell);
    }
}

void SetTraySpan(const wux::FrameworkElement& element,
                 bool vertical,
                 int span) {
    if (vertical) {
        wuxc::Grid::SetRowSpan(element, span);
    } else {
        wuxc::Grid::SetColumnSpan(element, span);
    }
}

void RemoveGroup() {
    SetAttached(false);
    if (g_unloadedToken.value) {
        g_group.Unloaded(g_unloadedToken);
    }
    if (g_sizeToken.value) {
        g_parent.SizeChanged(g_sizeToken);
    }
    if (g_themeToken.value) {
        g_parent.ActualThemeChanged(g_themeToken);
    }
    g_unloadedToken = g_sizeToken = g_themeToken = {};
    ClearViews();
    if (g_parent) {
        uint32_t index = 0;
        if (g_group && g_parent.Children().IndexOf(g_group, index)) {
            g_parent.Children().RemoveAt(index);
        }
        if (auto grid = g_parent.try_as<wuxc::Grid>()) {
            uint32_t track = 0;
            bool vertical = !!g_insertedRow;
            bool owned =
                vertical ? grid.RowDefinitions().IndexOf(g_insertedRow, track)
                         : g_insertedColumn &&
                               grid.ColumnDefinitions().IndexOf(
                                   g_insertedColumn, track);
            if (owned) {
                if (vertical) {
                    grid.RowDefinitions().RemoveAt(track);
                } else {
                    grid.ColumnDefinitions().RemoveAt(track);
                }
                for (auto child : grid.Children()) {
                    auto element = child.try_as<wux::FrameworkElement>();
                    if (!element) {
                        continue;
                    }
                    int cell = TrayCell(element, vertical);
                    int span = TraySpan(element, vertical);
                    if (cell > static_cast<int>(track)) {
                        SetTrayCell(element, vertical, cell - 1);
                    } else if (cell < static_cast<int>(track) &&
                               cell + span > static_cast<int>(track)) {
                        SetTraySpan(element, vertical, span - 1);
                    }
                }
            }
        }
    }
    g_group = nullptr;
    g_parent = nullptr;
    g_insertedRow = nullptr;
    g_insertedColumn = nullptr;
    g_groupPosition = -1;
    g_palette.reset();
    g_rendered.clear();
    g_visualDirty = true;
}

struct ButtonSize {
    double width, height, contentWidth;
};

ButtonSize SizeButton(bool vertical,
                      double trayWidth,
                      double trayHeight,
                      double naturalWidth,
                      double naturalHeight,
                      double preferredWidth) {
    if (vertical) {
        double width = std::max(1.0, trayWidth - 4);
        double contentWidth = std::max(1.0, width - 8);
        double scale =
            std::min(1.0, contentWidth / std::max(1.0, naturalWidth));
        return {width, std::max(32.0, std::ceil(naturalHeight * scale + 8)),
                contentWidth};
    }
    double width = std::max(preferredWidth, naturalWidth + 12);
    return {width, std::clamp(trayHeight - 8, 24.0, 36.0),
            std::max(1.0, width - 12)};
}

// A box for a drawn icon, `size` DIPs square; ShowDeviceIcon fills it.
wuxc::Viewbox MakeDrawnIcon(double size) {
    winrt::Windows::UI::Xaml::Shapes::Path path;
    path.Width(20);
    path.Height(20);
    path.StrokeThickness(kDrawnIconStroke);
    path.StrokeLineJoin(wuxm::PenLineJoin::Round);
    path.StrokeStartLineCap(wuxm::PenLineCap::Round);
    path.StrokeEndLineCap(wuxm::PenLineCap::Round);
    wuxc::Viewbox box;
    box.Width(size);
    box.Height(size);
    box.Child(path);
    box.Visibility(wux::Visibility::Collapsed);
    return box;
}

// Shows a device icon in `font` if it's a glyph, else in `drawn`.
void ShowDeviceIcon(const wuxc::FontIcon& font,
                    const wuxc::Viewbox& drawn,
                    wchar_t glyph,
                    const wuxm::Brush& brush) {
    const wchar_t* data = DrawnIconPath(glyph);
    if (!data) {
        font.Glyph(std::wstring(1, glyph));
        font.Foreground(brush);
        font.Visibility(wux::Visibility::Visible);
        drawn.Visibility(wux::Visibility::Collapsed);
        return;
    }
    auto path = drawn.Child().as<winrt::Windows::UI::Xaml::Shapes::Path>();
    path.Data(wux::Markup::XamlBindingHelper::ConvertValue(
                  winrt::xaml_typename<wuxm::Geometry>(),
                  winrt::box_value(data))
                  .as<wuxm::Geometry>());
    path.Stroke(brush);
    drawn.Visibility(wux::Visibility::Visible);
    font.Visibility(wux::Visibility::Collapsed);
}

View MakeView(size_t index, int iconSize, bool batteryBar) {
    View view;
    view.button = wuxc::Button();
    view.button.MinWidth(0);
    view.button.MinHeight(0);
    view.button.Padding({6, 0, 6, 0});
    view.button.BorderThickness({0, 0, 0, 0});
    view.button.CornerRadius({4, 4, 4, 4});
    view.button.VerticalAlignment(wux::VerticalAlignment::Center);
    view.button.HorizontalContentAlignment(wux::HorizontalAlignment::Center);
    view.button.VerticalContentAlignment(wux::VerticalAlignment::Center);
    view.button.RequestedTheme(g_parent.ActualTheme());

    wuxc::StackPanel content;
    content.Orientation(g_verticalLayout ? wuxc::Orientation::Vertical
                                         : wuxc::Orientation::Horizontal);
    content.Spacing(g_verticalLayout ? 2 : 5);
    content.VerticalAlignment(wux::VerticalAlignment::Center);
    content.HorizontalAlignment(wux::HorizontalAlignment::Center);
    wuxc::StackPanel symbols;
    symbols.Orientation(wuxc::Orientation::Horizontal);
    symbols.Spacing(5);
    symbols.HorizontalAlignment(wux::HorizontalAlignment::Center);
    if (g_verticalLayout) {
        content.Children().Append(symbols);
    }
    auto iconParent = g_verticalLayout ? symbols : content;

    view.deviceSlot = wuxc::Grid();
    view.deviceSlot.VerticalAlignment(wux::VerticalAlignment::Center);
    view.deviceSlot.Opacity(0.7);
    view.deviceIcon = wuxc::FontIcon();
    view.deviceIcon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    view.deviceIcon.FontSize(12);
    view.deviceIcon.VerticalAlignment(wux::VerticalAlignment::Center);
    view.deviceSlot.Children().Append(view.deviceIcon);
    view.deviceDrawn = MakeDrawnIcon(12);
    view.deviceDrawn.VerticalAlignment(wux::VerticalAlignment::Center);
    view.deviceSlot.Children().Append(view.deviceDrawn);
    iconParent.Children().Append(view.deviceSlot);

    view.iconContainer = wuxc::Grid();
    view.iconContainer.Width(iconSize);
    view.iconContainer.Height(iconSize + (batteryBar ? 5 : 0));
    view.icon = wuxc::FontIcon();
    view.icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    view.icon.FontSize(iconSize);
    view.icon.VerticalAlignment(wux::VerticalAlignment::Top);
    view.iconContainer.Children().Append(view.icon);
    view.iconDrawn = MakeDrawnIcon(iconSize);
    view.iconDrawn.VerticalAlignment(wux::VerticalAlignment::Top);
    view.iconContainer.Children().Append(view.iconDrawn);
    view.meterTrack = wuxc::Border();
    view.meterTrack.Height(2);
    view.meterTrack.CornerRadius({1, 1, 1, 1});
    view.meterTrack.VerticalAlignment(wux::VerticalAlignment::Bottom);
    view.meter = wuxc::Border();
    view.meter.Height(2);
    view.meter.CornerRadius({1, 1, 1, 1});
    view.meter.HorizontalAlignment(wux::HorizontalAlignment::Left);
    view.meter.VerticalAlignment(wux::VerticalAlignment::Bottom);
    view.iconContainer.Children().Append(view.meterTrack);
    view.iconContainer.Children().Append(view.meter);
    iconParent.Children().Append(view.iconContainer);

    view.percent = wuxc::TextBlock();
    view.percent.FontFamily(wuxm::FontFamily(L"Segoe UI"));
    view.percent.FontSize(12);
    view.percent.VerticalAlignment(wux::VerticalAlignment::Center);
    view.percent.HorizontalAlignment(wux::HorizontalAlignment::Center);
    content.Children().Append(view.percent);

    view.charging = wuxc::FontIcon();
    view.charging.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    view.charging.Glyph(std::wstring(1, kGlyphBolt));
    view.charging.FontSize(9);
    view.charging.Margin({-2, 0, 0, 0});
    view.charging.VerticalAlignment(wux::VerticalAlignment::Center);
    iconParent.Children().Append(view.charging);

    view.contentBox = wuxc::Viewbox();
    view.contentBox.Stretch(wuxm::Stretch::Uniform);
    view.contentBox.StretchDirection(wuxc::StretchDirection::DownOnly);
    view.contentBox.Child(content);
    view.button.Content(view.contentBox);

    view.tooltipText = wuxc::TextBlock();
    view.tooltipText.FontFamily(wuxm::FontFamily(L"Segoe UI"));
    view.tooltipText.FontSize(12);
    view.tooltipText.TextWrapping(wux::TextWrapping::Wrap);
    view.tooltipText.MaxWidth(360);
    view.tooltip = wuxc::ToolTip();
    view.tooltip.Content(view.tooltipText);
    view.tooltip.Placement(wuxc::Primitives::PlacementMode::Top);
    wuxc::ToolTipService::SetToolTip(view.button, view.tooltip);

    // Only Logitech devices do something: G HUB opens.
    view.click = view.button.Click([index](auto&&, auto&&) {
        if (g_unloading || index >= g_rendered.size()) {
            return;
        }
        if (g_rendered[index].logitech && g_renderedSettings.openGhub) {
            OpenGhub();
        }
    });
    return view;
}

void UpdateUI() {
    if (g_unloading) {
        return;
    }
    try {
        HWND window = g_taskbar.load();
        if (!window) {
            return;
        }
        Snapshot snap = ReadSnapshot();
        const ipc::SharedSettings& settings = snap.settings;
        if (settings.display ==
            static_cast<int32_t>(TrayDisplay::NotificationIcons)) {
            // The tool process shows notification icons instead.
            if (g_group) {
                RemoveGroup();
            }
            SetAttached(false);
            return;
        }
        auto position =
            static_cast<TrayPosition>(std::clamp(settings.position, 0, 3));
        if (g_group && g_groupPosition != static_cast<int>(position)) {
            RemoveGroup();
        }

        auto root = g_parent ? g_parent.XamlRoot() : GetTaskbarXamlRoot(window);
        if (!root) {
            ReportStage(21, L"Waiting for the taskbar XAML root");
            return;
        }
        auto parent =
            g_parent ? g_parent
                     : FindChild(root.Content().try_as<wux::FrameworkElement>(),
                                 [](auto& element) {
                                     return element.Name() ==
                                            L"SystemTrayFrameGrid";
                                 })
                           .try_as<wuxc::Panel>();
        if (!parent) {
            ReportStage(22, L"SystemTrayFrameGrid was not found as a Panel");
            return;
        }
        auto parentGrid = parent.try_as<wuxc::Grid>();
        auto parentStack = parent.try_as<wuxc::StackPanel>();
        if (!parentGrid && !parentStack) {
            ReportStage(24, L"Unsupported tray container type");
            return;
        }
        if (parent.ActualHeight() < 1) {
            ReportStage(23, L"Waiting for tray layout");
            return;
        }
        RECT taskbarRect{};
        if (!GetWindowRect(window, &taskbarRect)) {
            return;
        }
        bool vertical = taskbarRect.bottom - taskbarRect.top >
                        taskbarRect.right - taskbarRect.left;
        if (parent.ActualWidth() < 1) {
            return;
        }
        if (g_group && g_verticalLayout != vertical) {
            RemoveGroup();
        }
        if (g_parent && g_parent != parent) {
            RemoveGroup();
        }
        uint32_t index = 0;
        if (g_group && !parent.Children().IndexOf(g_group, index)) {
            RemoveGroup();
        }
        if (!g_group) {
            g_verticalLayout = vertical;
            int insertCell = 0;
            uint32_t insertIndex = 0;
            bool after = position == TrayPosition::AfterOmni;
            PCWSTR anchor = position == TrayPosition::BeforeClock
                                ? L"NotificationCenterButton"
                            : position == TrayPosition::BeforeIcons
                                ? nullptr
                                : L"ControlCenterButton";
            PCWSTR findAnchor =
                anchor ? anchor : (parentStack ? L"NotifyIconStack" : nullptr);
            if (findAnchor) {
                bool found = false;
                for (uint32_t i = 0; i < parent.Children().Size(); ++i) {
                    auto element = parent.Children()
                                       .GetAt(i)
                                       .try_as<wux::FrameworkElement>();
                    if (element && element.Name() == findAnchor) {
                        if (parentGrid) {
                            insertCell = TrayCell(element, vertical);
                        }
                        insertIndex = i;
                        if (after) {
                            ++insertIndex;
                            if (parentGrid) {
                                insertCell += TraySpan(element, vertical);
                            }
                        }
                        found = true;
                        break;
                    }
                }
                if (!found && anchor) {
                    ReportStage(25, L"Waiting for the selected tray anchor");
                    return;
                }
            }
            if (parentGrid) {
                if (vertical) {
                    if (static_cast<uint32_t>(insertCell) >
                        parentGrid.RowDefinitions().Size()) {
                        return;
                    }
                    g_insertedRow = wuxc::RowDefinition();
                    g_insertedRow.Height({1, wux::GridUnitType::Auto});
                    parentGrid.RowDefinitions().InsertAt(insertCell,
                                                         g_insertedRow);
                } else {
                    if (static_cast<uint32_t>(insertCell) >
                        parentGrid.ColumnDefinitions().Size()) {
                        return;
                    }
                    g_insertedColumn = wuxc::ColumnDefinition();
                    g_insertedColumn.Width({1, wux::GridUnitType::Auto});
                    parentGrid.ColumnDefinitions().InsertAt(insertCell,
                                                            g_insertedColumn);
                }
                for (auto child : parent.Children()) {
                    auto element = child.try_as<wux::FrameworkElement>();
                    if (!element) {
                        continue;
                    }
                    int cell = TrayCell(element, vertical);
                    int span = TraySpan(element, vertical);
                    if (cell >= insertCell) {
                        SetTrayCell(element, vertical, cell + 1);
                    } else if (cell + span > insertCell) {
                        SetTraySpan(element, vertical, span + 1);
                    }
                }
            }
            g_parent = parent;
            g_groupPosition = static_cast<int>(position);
            g_group = wuxc::StackPanel();
            g_group.Name(L"PeripheralBatteryTray");
            g_group.Orientation(vertical ? wuxc::Orientation::Vertical
                                         : wuxc::Orientation::Horizontal);
            g_group.Spacing(0);
            g_group.Margin(vertical ? wux::Thickness{0, 2, 0, 2}
                                    : wux::Thickness{2, 0, 2, 0});
            g_group.VerticalAlignment(wux::VerticalAlignment::Center);
            g_group.HorizontalAlignment(wux::HorizontalAlignment::Center);
            if (parentGrid) {
                SetTrayCell(g_group, vertical, insertCell);
                parent.Children().Append(g_group);
            } else {
                parent.Children().InsertAt(insertIndex, g_group);
            }
            g_unloadedToken = g_group.Unloaded([](auto&&, auto&&) {
                if (g_unloading) {
                    return;
                }
                SetAttached(false);
                if (HWND hwnd = g_taskbar.load()) {
                    PostMessageW(hwnd, g_uiMessage, 2, 0);
                }
            });
            g_sizeToken = g_parent.SizeChanged([](auto&&, auto&&) {
                if (g_unloading) {
                    return;
                }
                g_visualDirty = true;
                if (HWND hwnd = g_taskbar.load()) {
                    PostMessageW(hwnd, g_uiMessage, 3, 0);
                }
            });
            g_themeToken = g_parent.ActualThemeChanged([](auto&&, auto&&) {
                if (g_unloading) {
                    return;
                }
                g_palette.reset();
                g_visualDirty = true;
                if (HWND hwnd = g_taskbar.load()) {
                    PostMessageW(hwnd, g_uiMessage, 3, 0);
                }
            });
        }

        const std::vector<Indicator>& items = snap.items;
        double trayWidth = std::min(
            parent.ActualWidth(),
            (taskbarRect.right - taskbarRect.left) /
                std::max(0.1, root.RasterizationScale()));
        double layoutHeight = vertical ? 0 : parent.ActualHeight();
        auto theme = parent.ActualTheme();
        if (!g_visualDirty && items == g_rendered &&
            settings == g_renderedSettings && trayWidth == g_renderedWidth &&
            layoutHeight == g_renderedHeight && theme == g_renderedTheme) {
            ReportStage(40, L"Buttons are up to date");
            SetAttached(true);
            return;
        }

        auto style = static_cast<TrayIconStyle>(
            std::clamp(settings.iconStyle, 0, 2));
        int iconSize = std::clamp(settings.iconSize, 12, 24);
        int buttonWidth = std::clamp(settings.buttonWidth, 58, 120);
        bool showPercent = settings.showPercent != 0;
        bool batteryBar = settings.batteryBar != 0;

        g_group.Visibility(items.empty() ? wux::Visibility::Collapsed
                                         : wux::Visibility::Visible);
        // Views are built for an icon size and bar; rebuild when those
        // change.
        if (!g_views || g_views->size() != items.size() ||
            iconSize != g_renderedSettings.iconSize ||
            batteryBar != (g_renderedSettings.batteryBar != 0)) {
            ClearViews();
            g_views.emplace();
            for (size_t i = 0; i < items.size(); ++i) {
                g_views->push_back(MakeView(i, iconSize, batteryBar));
                g_group.Children().Append(g_views->back().button);
            }
        }

        // Stylers can replace or mutate a brush without changing
        // ActualTheme.
        auto currentForeground = NativeForeground(parent);
        auto solid = currentForeground.try_as<wuxm::SolidColorBrush>();
        Color currentColor = solid ? solid.Color() : Color{255, 245, 245, 245};
        if (!g_palette || theme != g_renderedTheme ||
            g_palette->foreground != currentForeground ||
            g_renderedForeground.A != currentColor.A ||
            g_renderedForeground.R != currentColor.R ||
            g_renderedForeground.G != currentColor.G ||
            g_renderedForeground.B != currentColor.B) {
            Palette palette;
            palette.foreground = currentForeground;
            bool dark = int(currentColor.R) + currentColor.G +
                            currentColor.B >
                        384;
            palette.transparent = BrushFromColor(0, 0, 0, 0);
            palette.hover = dark ? BrushFromColor(18, 255, 255, 255)
                                 : BrushFromColor(12, 0, 0, 0);
            palette.pressed = dark ? BrushFromColor(12, 255, 255, 255)
                                   : BrushFromColor(8, 0, 0, 0);
            auto fromRgb = [](uint32_t rgb) {
                return BrushFromColor(255, (rgb >> 16) & 0xFF,
                                      (rgb >> 8) & 0xFF, rgb & 0xFF);
            };
            palette.green = fromRgb(TintRgb(Tint::Charging, dark));
            palette.critical = fromRgb(TintRgb(Tint::Critical, dark));
            palette.low = fromRgb(TintRgb(Tint::Low, dark));
            g_palette = std::move(palette);
            g_renderedForeground = currentColor;
        }
        const Palette& pal = *g_palette;

        auto placement = wuxc::Primitives::PlacementMode::Top;
        if (vertical) {
            MONITORINFO monitor{sizeof(monitor)};
            if (GetMonitorInfoW(
                    MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST),
                    &monitor)) {
                placement = taskbarRect.left < (monitor.rcMonitor.left +
                                                monitor.rcMonitor.right) /
                                                   2
                                ? wuxc::Primitives::PlacementMode::Right
                                : wuxc::Primitives::PlacementMode::Left;
            }
        }

        for (size_t i = 0; i < items.size(); ++i) {
            View& view = (*g_views)[i];
            const Indicator& item = items[i];
            wuxm::Brush level = item.tint == Tint::Low        ? pal.low
                                : item.tint == Tint::Critical ? pal.critical
                                                              : pal.foreground;
            wuxm::Brush iconBrush =
                item.tint == Tint::Charging ? pal.green : level;
            bool batteryStyle = style != TrayIconStyle::Device;
            bool chargingVisible = !batteryStyle && item.charging;
            bool hasLabel = showPercent && !item.label.empty();
            bool hasMeter = batteryBar && item.meter >= 0;

            double iconWidth =
                iconSize +
                (style == TrayIconStyle::BatteryAndDevice ? 17 : 0) +
                (chargingVisible ? 12 : 0);
            double labelWidth =
                hasLabel ? (item.label.size() >= 4 ? 47 : 38) : 0;
            double naturalWidth = vertical ? std::max(iconWidth, labelWidth)
                                           : iconWidth + labelWidth;
            double naturalHeight = iconSize + (batteryBar ? 5 : 0) +
                                   (vertical && hasLabel ? 20 : 0);
            ButtonSize size =
                SizeButton(vertical, trayWidth, parent.ActualHeight(),
                           naturalWidth, naturalHeight,
                           showPercent ? buttonWidth : 0);
            view.button.Width(size.width);
            view.button.Height(size.height);
            view.button.Padding(vertical ? wux::Thickness{4, 4, 4, 4}
                                         : wux::Thickness{6, 0, 6, 0});
            view.contentBox.MaxWidth(size.contentWidth);
            view.tooltip.Placement(placement);
            view.button.Foreground(pal.foreground);
            view.button.Background(pal.transparent);
            PutBrush(view.button, L"ButtonBackground", pal.transparent);
            PutBrush(view.button, L"ButtonBackgroundPointerOver", pal.hover);
            PutBrush(view.button, L"ButtonBackgroundPressed", pal.pressed);
            PutBrush(view.button, L"ButtonBorderBrush", pal.transparent);
            PutBrush(view.button, L"ButtonBorderBrushPointerOver",
                     pal.transparent);
            PutBrush(view.button, L"ButtonBorderBrushPressed",
                     pal.transparent);
            PutBrush(view.button, L"ButtonForeground", pal.foreground);
            PutBrush(view.button, L"ButtonForegroundPointerOver",
                     pal.foreground);
            PutBrush(view.button, L"ButtonForegroundPressed", pal.foreground);
            view.button.RequestedTheme(theme);

            ShowDeviceIcon(view.icon, view.iconDrawn,
                           batteryStyle ? item.battery : item.device,
                           iconBrush);
            view.icon.Opacity(item.dim ? 0.5 : 1.0);
            view.iconDrawn.Opacity(item.dim ? 0.5 : 1.0);
            ShowDeviceIcon(view.deviceIcon, view.deviceDrawn, item.device,
                           pal.foreground);
            view.deviceSlot.Visibility(
                style == TrayIconStyle::BatteryAndDevice
                    ? wux::Visibility::Visible
                    : wux::Visibility::Collapsed);
            view.percent.Text(item.label);
            view.percent.Foreground(level);
            view.percent.Visibility(hasLabel ? wux::Visibility::Visible
                                             : wux::Visibility::Collapsed);
            view.charging.Foreground(pal.green);
            view.charging.Visibility(chargingVisible
                                         ? wux::Visibility::Visible
                                         : wux::Visibility::Collapsed);
            auto meterVisibility = hasMeter ? wux::Visibility::Visible
                                            : wux::Visibility::Collapsed;
            view.meterTrack.Visibility(meterVisibility);
            view.meter.Visibility(meterVisibility);
            view.meterTrack.Background(pal.foreground);
            view.meterTrack.Opacity(0.18);
            view.meter.Background(iconBrush);
            view.meter.Opacity(0.75);
            view.meter.Width(hasMeter ? iconSize * item.meter / 100.0 : 0);
            view.tooltipText.Text(item.tooltip);
            wux::Automation::AutomationProperties::SetName(view.button,
                                                           item.tooltip);
        }

        ReportStage(40, L"Buttons created and updated");
        g_rendered = items;
        g_renderedSettings = settings;
        g_renderedWidth = trayWidth;
        g_renderedHeight = layoutHeight;
        g_renderedTheme = theme;
        g_visualDirty = false;
        SetAttached(true);
    } catch (const winrt::hresult_error& error) {
        try {
            RemoveGroup();
        } catch (...) {
        }
        ReportStage(26, L"XAML operation failed; see the error in the log");
        Wh_Log(L"Tray is not ready: 0x%08X %s",
               static_cast<unsigned>(error.code()), error.message().c_str());
    } catch (...) {
        try {
            RemoveGroup();
        } catch (...) {
        }
        ReportStage(27, L"Tray is not ready");
    }
}

void UpdateUIAndRetry(HWND window, bool immediate = false) {
    if (immediate) {
        g_uiRetry.Reset();
        g_uiRetryAt = 0;
    }
    if (!g_attached && g_timerId && GetTickCount64() < g_uiRetryAt) {
        return;
    }
    UpdateUI();
    if (g_timerId) {
        KillTimer(window, g_timerId);
    }
    g_timerId = 0;
    // Once attached, XAML events and published changes are the only update
    // sources. Notification icons mode needs no retries either.
    bool wanted = ReadSnapshot().settings.display !=
                  static_cast<int32_t>(TrayDisplay::NotificationIcons);
    if (!g_attached && wanted && !g_unloading) {
        DWORD delay = g_uiRetry.Failed();
        g_uiRetryAt = GetTickCount64() + delay;
        g_timerId = SetTimer(window, reinterpret_cast<UINT_PTR>(&g_timerId),
                             delay, nullptr);
    } else {
        g_uiRetry.Reset();
        g_uiRetryAt = 0;
    }
}

// g_uiMessage: wParam 0 = update, 1 = remove (unload), 2 = rebuild,
// 3 = update now (layout or theme changed).
LRESULT CALLBACK TaskbarSubclass(HWND window,
                                 UINT message,
                                 WPARAM wParam,
                                 LPARAM lParam,
                                 DWORD_PTR) {
    if (message == g_uiMessage) {
        if (wParam == 1) {
            if (g_timerId) {
                KillTimer(window, g_timerId);
            }
            g_timerId = 0;
            RemoveGroup();
        } else if (!g_unloading) {
            if (wParam == 2) {
                RemoveGroup();
            }
            UpdateUIAndRetry(window, wParam == 2 || wParam == 3);
        }
        return 0;
    }
    if (message == WM_TIMER && g_timerId && wParam == g_timerId) {
        UpdateUIAndRetry(window);
        return 0;
    }
    if (!g_unloading && (message == WM_SIZE || message == WM_DPICHANGED ||
                         message == WM_THEMECHANGED)) {
        g_visualDirty = true;
        if (message == WM_THEMECHANGED) {
            g_palette.reset();
        }
        PostMessageW(window, g_uiMessage, 3, 0);
    }
    if (message == WM_NCDESTROY) {
        if (g_timerId) {
            KillTimer(window, g_timerId);
        }
        g_timerId = 0;
        RemoveGroup();
        g_taskbar = nullptr;
        if (g_wake) {
            SetEvent(g_wake);
        }
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

// Finds the taskbar, then passes on what the tool process publishes. Also
// watches the tool process, so its buttons go away if it dies.
DWORD WINAPI Worker(void*) {
    HANDLE tool = nullptr;
    DWORD toolPid = 0;
    for (;;) {
        if (!g_taskbar && !g_unloading) {
            HWND window = FindTaskbar();
            if (window && WindhawkUtils::SetWindowSubclassFromAnyThread(
                              window, TaskbarSubclass, 0)) {
                g_taskbar = window;
                PostMessageW(window, g_uiMessage, 0, 0);
            }
        }

        DWORD pid = 0;
        g_ipc.With([&](ipc::Shared& s) { pid = s.toolPid; });
        if (pid != toolPid) {
            if (tool) {
                CloseHandle(tool);
            }
            toolPid = pid;
            tool = pid ? OpenProcess(SYNCHRONIZE, FALSE, pid) : nullptr;
        }

        HANDLE handles[4] = {g_stop, g_wake, g_ipc.ToExplorer()};
        DWORD count = 3;
        if (tool) {
            handles[count++] = tool;
        }
        DWORD wait = WaitForMultipleObjects(count, handles, FALSE,
                                            g_taskbar ? INFINITE : 5000);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) {
            break;
        }
        if (tool && wait == WAIT_OBJECT_0 + 3) {
            g_toolGonePid = toolPid;
            CloseHandle(tool);
            tool = nullptr;
        }
        if (wait != WAIT_TIMEOUT) {
            if (HWND window = g_taskbar.load()) {
                PostMessageW(window, g_uiMessage, 0, 0);
            }
        }
    }
    if (tool) {
        CloseHandle(tool);
    }
    return 0;
}

bool IsExplorerProcess() {
    WCHAR path[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!len || len >= ARRAYSIZE(path)) {
        return false;
    }
    const WCHAR* name = wcsrchr(path, L'\\');
    return _wcsicmp(name ? name + 1 : path, L"explorer.exe") == 0;
}

BOOL Init() {
    // Only the Explorer that owns the taskbar (not a separate folder window
    // process).
    if (HWND existing = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        DWORD owner = 0;
        GetWindowThreadProcessId(existing, &owner);
        if (owner != GetCurrentProcessId()) {
            return FALSE;
        }
    }
    if (!g_ipc.Open()) {
        return FALSE;
    }
    g_uiMessage =
        RegisterWindowMessageW(L"Windhawk_PeripheralBattery_UI_" WH_MOD_ID);

#if defined(_M_IX86) || defined(__i386__)
    g_supported = false;
#else
    g_taskbarModule = LoadLibraryExW(L"taskbar.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_taskbarModule) {
        WindhawkUtils::SYMBOL_HOOK hooks[] = {
            {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
             &g_taskBandSiteVtable},
            {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
             &g_getTaskbarHost},
            {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
             &g_frameHeight},
            {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
             &g_decref},
        };
        g_supported = WindhawkUtils::HookSymbols(g_taskbarModule, hooks,
                                                 ARRAYSIZE(hooks));
        if (!g_supported) {
            Wh_Log(L"Unsupported taskbar: required symbols were not found");
            FreeLibrary(g_taskbarModule);
            g_taskbarModule = nullptr;
        }
    }
#endif
    ReportButtons(g_supported ? ipc::Buttons::Detached
                              : ipc::Buttons::Unsupported);
    return TRUE;
}

void AfterInit() {
    if (!g_supported) {
        return;  // notification icons only
    }
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stop || !g_wake) {
        return;
    }
    HWND window = FindTaskbar();
    if (window && WindhawkUtils::SetWindowSubclassFromAnyThread(
                      window, TaskbarSubclass, 0)) {
        g_taskbar = window;
        SendMessageW(window, g_uiMessage, 0, 0);
    }
    g_worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
}

void Uninit() {
    g_unloading = true;
    if (g_stop) {
        SetEvent(g_stop);
    }
    if (g_worker) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    if (HWND window = g_taskbar.exchange(nullptr)) {
        SendMessageW(window, g_uiMessage, 1, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window,
                                                         TaskbarSubclass);
    }
    if (g_supported) {
        ReportButtons(ipc::Buttons::Detached);
    }
    for (HANDLE* event : {&g_stop, &g_wake}) {
        if (*event) {
            CloseHandle(*event);
            *event = nullptr;
        }
    }
    g_ipc.Close();
    if (g_taskbarModule) {
        FreeLibrary(g_taskbarModule);
        g_taskbarModule = nullptr;
    }
}

}  // namespace taskbar

// clang-format off
////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
bool g_isExplorer;  // the mod's part that draws the taskbar buttons
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    if (taskbar::IsExplorerProcess()) {
        g_isExplorer = true;
        return taskbar::Init();
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_isExplorer) {
        taskbar::AfterInit();
        return;
    }

    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher || g_isExplorer) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        taskbar::Uninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
// clang-format on
