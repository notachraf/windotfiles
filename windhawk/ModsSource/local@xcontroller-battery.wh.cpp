// ==WindhawkMod==
// @id              xcontroller-battery
// @name            XController Battery
// @description     Shows the battery level of Bluetooth and Xbox game controllers as a tray icon (port of XBatteryStatus)
// @version         1.0.0
// @author          notachraf
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -lgdi32 -ladvapi32
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# XController Battery

A clean, lightweight tray icon that shows the battery level of your game
controller. This is a Windhawk port of
[XBatteryStatus](https://github.com/tommaier123/XBatteryStatus) by
tommaier123, with the same icons and behavior, and no separate app or .NET
runtime to install.

## Features

* Battery level as a dynamic tray icon (bar or two-digit number)
* Battery percentage and controller name when hovering over the icon
* Low battery notification at 15%, 10% and 5%
* Works with any Bluetooth controller that uses the standard BLE battery
  service (tested upstream with the Xbox Series X|S controller)
* Falls back to XInput for Xbox controllers on the Xbox Wireless Adapter or
  USB (reported as Full / Medium / Low / Empty)
* Supports several paired controllers (one connected at a time)
* Option to hide the icon while no controller is connected
* Icon color follows the taskbar's light or dark theme

## Icon states

| Icon | Meaning |
| --- | --- |
| Bar or number | Battery level |
| Dimmed controller | No controller connected (hover for details) |
| `?` | Controller connected, waiting for it to report a level |
| Plug | Wired controller without a battery level |

Left-click the icon to refresh immediately. Right-click for a menu.

## How it works

The mod runs in its own `windhawk.exe` process (a Windhawk "tool mod"), so it
does not inject into Explorer or any other program.

## Credits and license

Based on [XBatteryStatus](https://github.com/tommaier123/XBatteryStatus)
by tommaier123, licensed under the GNU GPL v3. This port is licensed under
the GNU GPL v3 as well. The self-updater, onboarding window and log file of
the original app are not included; Windhawk handles updates and logging.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- iconColor: auto
  $name: Icon color
  $description: Auto uses white icons on a dark taskbar and black icons on a light taskbar
  $options:
  - auto: Auto (match taskbar theme)
  - white: Always white
  - black: Always black
- numeric: false
  $name: Numeric
  $description: Show the battery level as a number instead of a bar (only for controllers that report an exact percentage)
- hideWhenNoController: false
  $name: Hide when no controller is connected
  $description: Remove the tray icon while no controller is connected. It comes back as soon as one connects.
- batteryAlert: true
  $name: Battery alert
  $description: Show a notification when the battery is low
- pollInterval: 10
  $name: Refresh interval (seconds)
  $description: How often the battery level is read (5 to 600)
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <shellapi.h>
#include <xinput.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>

namespace wf = winrt::Windows::Foundation;
using namespace winrt::Windows::Devices::Bluetooth;
using namespace winrt::Windows::Devices::Bluetooth::GenericAttributeProfile;
using namespace winrt::Windows::Devices::Enumeration;
using namespace winrt::Windows::Devices::Radios;
using namespace winrt::Windows::Storage::Streams;

////////////////////////////////////////////////////////////////////////////////
// Icon artwork, converted from the original XBatteryStatus PNG resources.
// Every pixel is either fully transparent or fully opaque; bit set = opaque,
// most significant bit = leftmost pixel.

// Controller with an empty battery outline, 32x32.
constexpr uint32_t kBaseIcon[32] = {
    0x00000000, 0x000007E0, 0x000007E0, 0x0000FFFF,
    0x0000FFFF, 0x0000C003, 0x0000C003, 0x0000C003,
    0x0000C003, 0x03C0C003, 0x07FFC003, 0x0FFBC003,
    0x1FF1C003, 0x1FF1C003, 0x3FFBC003, 0x3FFFC003,
    0x7FFFC003, 0x7FFFC003, 0x7FFFC003, 0xFFFFC003,
    0xFFFFC003, 0xFFFFC003, 0xFFFFC003, 0xFF80C003,
    0xFE00C003, 0xFC00C003, 0xF800C003, 0x7000C003,
    0x0000C003, 0x0000FFFF, 0x0000FFFF, 0x00000000,
};

// Digits 0-9, 6x10.
constexpr uint8_t kDigits[10][10] = {
    {0x3F, 0x3F, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x3F, 0x3F},
    {0x07, 0x0F, 0x1F, 0x3B, 0x33, 0x03, 0x03, 0x03, 0x03, 0x03},
    {0x1E, 0x3F, 0x33, 0x03, 0x07, 0x0E, 0x1C, 0x38, 0x3F, 0x3F},
    {0x3E, 0x3F, 0x03, 0x03, 0x3F, 0x3F, 0x03, 0x03, 0x3F, 0x3E},
    {0x30, 0x36, 0x36, 0x36, 0x3F, 0x3F, 0x06, 0x06, 0x06, 0x06},
    {0x3F, 0x3F, 0x30, 0x30, 0x3E, 0x1F, 0x03, 0x33, 0x3F, 0x1E},
    {0x1E, 0x3F, 0x30, 0x30, 0x3E, 0x3F, 0x33, 0x33, 0x3F, 0x1E},
    {0x3F, 0x3F, 0x03, 0x03, 0x06, 0x06, 0x0C, 0x0C, 0x18, 0x18},
    {0x1E, 0x3F, 0x33, 0x33, 0x1E, 0x1E, 0x33, 0x33, 0x3F, 0x1E},
    {0x1E, 0x3F, 0x33, 0x33, 0x3F, 0x1F, 0x03, 0x03, 0x3F, 0x1E},
};

// Status symbols drawn inside the battery outline, 10x22.
constexpr uint16_t kSymbolQuestion[22] = {
    0x000, 0x000, 0x0FC, 0x1FE, 0x387, 0x303, 0x303, 0x003,
    0x007, 0x00E, 0x01C, 0x038, 0x030, 0x030, 0x030, 0x000,
    0x000, 0x030, 0x030, 0x000, 0x000, 0x000,
};
constexpr uint16_t kSymbolWired[22] = {
    0x000, 0x000, 0x0CC, 0x0CC, 0x0CC, 0x1FE, 0x1FE, 0x1FE,
    0x1FE, 0x0FC, 0x030, 0x030, 0x030, 0x030, 0x030, 0x030,
    0x030, 0x030, 0x030, 0x030, 0x030, 0x000,
};

////////////////////////////////////////////////////////////////////////////////
// Shared state.

enum class IconColor { Auto, White, Black };

std::atomic<IconColor> g_iconColor{IconColor::Auto};
std::atomic<bool> g_numeric{false};
std::atomic<bool> g_hideWhenNoController{false};
std::atomic<bool> g_batteryAlert{true};
std::atomic<int> g_pollSeconds{10};

enum class ReadingKind {
    Unavailable,   // no controller; `status` says why
    Waiting,       // wireless controller that hasn't reported a level yet
    WiredNoLevel,  // wired controller without a battery level
    Percent,       // exact percentage (BLE battery service)
    NamedLevel,    // coarse level (XInput: Empty / Low / Medium / Full)
};

struct Reading {
    ReadingKind kind = ReadingKind::Unavailable;
    int percent = 0;
    std::wstring levelName;
    bool wired = false;
    std::wstring name;
    std::wstring status;
};

constexpr UINT WM_APP_TRAY = WM_APP + 1;
constexpr UINT WM_APP_READING = WM_APP + 2;
constexpr UINT WM_APP_SETTINGS = WM_APP + 3;
constexpr UINT kTrayIconId = 1;
constexpr ULONGLONG kDiscoverIntervalMs = 60000;
constexpr UINT kMenuRefresh = 1;

HANDLE g_stopEvent;
HANDLE g_wakeEvent;
HANDLE g_uiReadyEvent;
HANDLE g_uiThread;
HANDLE g_workerThread;
HWND g_hwnd;

// Set from WinRT event handlers, consumed by the worker thread.
std::atomic<bool> g_rediscover{false};
std::atomic<bool> g_connectionChanged{false};
// Battery level pushed by the controller (GATT notification), -1 if none.
std::atomic<int> g_notifiedLevel{-1};

// How long readings right after a connect are treated as provisional, and
// how often to poll meanwhile.
constexpr ULONGLONG kSettleMs = 15000;
constexpr DWORD kSettlePollMs = 2000;

std::mutex g_pendingMutex;
std::optional<Reading> g_pending;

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

////////////////////////////////////////////////////////////////////////////////
// Bluetooth LE battery service. Only used from the worker thread.

class BleBattery {
   public:
    std::wstring status = L"Looking for paired controller";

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
    }

    void Discover() {
        if (!m_radio) {
            status = L"No Bluetooth adapter found";
            return;
        }

        if (!RadioOn()) {
            status = L"Bluetooth is turned off";
            Release();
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

        std::vector<Pad> previous = std::move(m_pads);
        std::vector<Pad> found;

        for (const auto& info : devices) {
            std::wstring id{info.Id()};

            auto known = std::find_if(
                previous.begin(), previous.end(),
                [&](const Pad& pad) { return pad.device && pad.id == id; });
            if (known != previous.end()) {
                found.push_back(std::move(*known));
                known->device = nullptr;
                continue;
            }

            BluetoothLEDevice device{nullptr};
            try {
                device = BluetoothLEDevice::FromIdAsync(id).get();
                if (!device || device.Appearance().SubCategory() !=
                                   BluetoothLEAppearanceSubcategories::Gamepad()) {
                    if (device) {
                        device.Close();
                    }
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

                Pad pad;
                pad.id = std::move(id);
                pad.device = device;
                pad.token = device.ConnectionStatusChanged(
                    [](const BluetoothLEDevice&, const wf::IInspectable&) {
                        g_connectionChanged = true;
                        WakeWorker(false);
                    });
                Wh_Log(L"Found controller: %s", device.Name().c_str());
                found.push_back(std::move(pad));
            } catch (...) {
                LogWinrtError(L"Inspecting device");
                if (device) {
                    device.Close();
                }
            }
        }

        // Whatever is left in `previous` is no longer paired.
        for (auto& pad : previous) {
            if (pad.device) {
                ClosePad(pad);
            }
        }

        m_pads = std::move(found);

        if (m_pads.empty()) {
            status = L"No paired controller with battery service found";
            return;
        }

        EnsureConnected();
    }

    std::optional<Reading> Read() {
        if (g_connectionChanged.exchange(false) || !Connected()) {
            EnsureConnected();
        }

        if (!RadioOn() || !Connected()) {
            return std::nullopt;
        }

        // A value the controller pushed itself is always current. Otherwise
        // read from the device; never from Windows' cache, which can hold a
        // stale or default value right after connecting.
        int level = g_notifiedLevel.exchange(-1);
        bool pushed = level >= 0;
        if (!pushed) {
            try {
                GattReadResult result =
                    m_characteristic.ReadValueAsync(BluetoothCacheMode::Uncached)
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

        Reading reading;
        reading.name = m_connected.Name();
        if (reading.name.empty()) {
            reading.name = L"Bluetooth controller";
        }
        status.clear();

        // Right after connecting, some controllers report a placeholder
        // level until their fuel gauge settles. Show "waiting" until the
        // controller pushes a value, the value changes, or kSettleMs passes.
        if (m_settling) {
            ULONGLONG elapsed = GetTickCount64() - m_connectedAt;
            if (pushed || (m_firstLevel >= 0 && level != m_firstLevel) ||
                elapsed >= kSettleMs) {
                m_settling = false;
                Wh_Log(L"Level settled at %d%% after %llu ms (%s)", level,
                       elapsed, pushed ? L"pushed" : L"read");
            } else {
                if (m_firstLevel < 0) {
                    m_firstLevel = level;
                }
                Wh_Log(L"Provisional level %d%% after %llu ms", level,
                       elapsed);
                reading.kind = ReadingKind::Waiting;
                return reading;
            }
        }

        reading.kind = ReadingKind::Percent;
        reading.percent = level;
        return reading;
    }

    // While settling, the worker polls faster so the real level shows soon.
    bool Settling() { return m_settling && Connected(); }

    bool Connected() {
        try {
            return m_connected && m_characteristic &&
                   m_connected.ConnectionStatus() ==
                       BluetoothConnectionStatus::Connected;
        } catch (...) {
            return false;
        }
    }

    void Shutdown() {
        Release();
        for (auto& pad : m_pads) {
            ClosePad(pad);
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
        BluetoothLEDevice device{nullptr};
        winrt::event_token token{};
    };

    Radio m_radio{nullptr};
    winrt::event_token m_radioToken{};
    std::vector<Pad> m_pads;
    BluetoothLEDevice m_connected{nullptr};
    GattDeviceService m_service{nullptr};
    GattCharacteristic m_characteristic{nullptr};
    winrt::event_token m_valueToken{};
    ULONGLONG m_connectedAt = 0;
    bool m_settling = false;
    int m_firstLevel = -1;

    bool RadioOn() {
        try {
            return m_radio && m_radio.State() == RadioState::On;
        } catch (...) {
            return false;
        }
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

    void ClosePad(Pad& pad) {
        if (pad.device == m_connected) {
            Release();
        }
        try {
            pad.device.ConnectionStatusChanged(pad.token);
            pad.device.Close();
        } catch (...) {
        }
        pad.device = nullptr;
    }

    void Release() {
        if (m_characteristic && m_valueToken) {
            try {
                m_characteristic.ValueChanged(m_valueToken);
            } catch (...) {
            }
        }
        m_valueToken = {};
        if (m_service) {
            try {
                m_service.Close();
            } catch (...) {
            }
        }
        m_service = nullptr;
        m_characteristic = nullptr;
        m_connected = nullptr;
    }

    // Asks the controller to push its level whenever it changes. Optional:
    // polling still works if the controller doesn't support it.
    void SubscribeToLevelChanges() {
        try {
            m_valueToken = m_characteristic.ValueChanged(
                [](const GattCharacteristic&,
                   const GattValueChangedEventArgs& args) {
                    try {
                        DataReader reader =
                            DataReader::FromBuffer(args.CharacteristicValue());
                        if (reader.UnconsumedBufferLength() >= 1) {
                            g_notifiedLevel = reader.ReadByte();
                            WakeWorker(false);
                        }
                    } catch (...) {
                    }
                });

            GattCommunicationStatus result =
                m_characteristic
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

    // Keeps the current controller if it's still connected, otherwise picks
    // the first connected paired controller.
    void EnsureConnected() {
        if (Connected()) {
            return;
        }

        Release();

        for (const auto& pad : m_pads) {
            try {
                if (pad.device.ConnectionStatus() !=
                    BluetoothConnectionStatus::Connected) {
                    continue;
                }

                GattDeviceService service{nullptr};
                GattCharacteristic characteristic = FindBatteryCharacteristic(
                    pad.device, BluetoothCacheMode::Cached, service);
                if (!characteristic) {
                    characteristic = FindBatteryCharacteristic(
                        pad.device, BluetoothCacheMode::Uncached, service);
                }
                if (!characteristic) {
                    continue;
                }

                m_connected = pad.device;
                m_service = service;
                m_characteristic = characteristic;
                m_connectedAt = GetTickCount64();
                m_settling = true;
                m_firstLevel = -1;
                g_notifiedLevel = -1;
                status.clear();
                Wh_Log(L"Connected to %s", pad.device.Name().c_str());
                SubscribeToLevelChanges();
                return;
            } catch (...) {
                LogWinrtError(L"Connecting");
            }
        }

        if (!m_pads.empty()) {
            status = L"No controller is connected";
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// XInput fallback (Xbox Wireless Adapter, USB). Only used from the worker
// thread.

class XInputBattery {
   public:
    XInputBattery() {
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

    ~XInputBattery() {
        if (m_module) {
            FreeLibrary(m_module);
        }
    }

    XInputBattery(const XInputBattery&) = delete;
    XInputBattery& operator=(const XInputBattery&) = delete;

    std::optional<Reading> Read() {
        if (!m_getBattery || !m_getCapabilities) {
            return std::nullopt;
        }

        std::optional<Reading> result;
        int candidate = -1;
        bool candidateWireless = false;

        for (DWORD i = 0; i < XUSER_MAX_COUNT; i++) {
            XINPUT_BATTERY_INFORMATION battery{};
            if (m_getBattery(i, BATTERY_DEVTYPE_GAMEPAD, &battery) !=
                ERROR_SUCCESS) {
                continue;
            }

            bool hasLevel = battery.BatteryType != BATTERY_TYPE_DISCONNECTED &&
                            battery.BatteryType != BATTERY_TYPE_WIRED &&
                            battery.BatteryLevel != BATTERY_LEVEL_EMPTY;

            XINPUT_CAPABILITIES caps{};
            bool wireless =
                m_getCapabilities(i, XINPUT_FLAG_GAMEPAD, &caps) ==
                    ERROR_SUCCESS &&
                (caps.Flags & XINPUT_CAPS_WIRELESS);

            if (hasLevel) {
                if (!result) {
                    Reading reading;
                    reading.kind = ReadingKind::NamedLevel;
                    reading.percent = LevelToPercent(battery.BatteryLevel);
                    reading.levelName = LevelToName(battery.BatteryLevel);
                    reading.wired = !wireless;
                    reading.name = L"Controller " + std::to_wstring(i + 1);
                    result = std::move(reading);
                }
            } else if (candidate < 0) {
                candidate = static_cast<int>(i);
                candidateWireless = wireless;
            }
        }

        // A wireless controller can't run without a battery, so no level
        // means it hasn't been reported yet.
        if (!result && candidate >= 0) {
            Reading reading;
            reading.kind = candidateWireless ? ReadingKind::Waiting
                                             : ReadingKind::WiredNoLevel;
            reading.wired = !candidateWireless;
            reading.name = L"Controller " + std::to_wstring(candidate + 1);
            result = std::move(reading);
        }

        return result;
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

void PublishReading(Reading reading) {
    {
        std::lock_guard lock(g_pendingMutex);
        g_pending = std::move(reading);
    }
    PostMessageW(g_hwnd, WM_APP_READING, 0, 0);
}

void PollOnce(BleBattery& ble, XInputBattery& xinput) {
    std::optional<Reading> reading = ble.Read();

    if (!reading) {
        if (ble.Connected()) {
            // Connected but the read failed; keep showing the last level.
            return;
        }
        reading = xinput.Read();
    }

    if (!reading) {
        Reading unavailable;
        unavailable.status =
            ble.status.empty() ? L"No controller connected" : ble.status;
        reading = std::move(unavailable);
    }

    PublishReading(std::move(*reading));
}

DWORD WINAPI WorkerThread(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    {
        BleBattery ble;
        XInputBattery xinput;
        ble.Init();

        ULONGLONG lastDiscover = 0;
        bool firstRun = true;

        while (true) {
            ULONGLONG now = GetTickCount64();
            if (firstRun || g_rediscover.exchange(false) ||
                now - lastDiscover >= kDiscoverIntervalMs) {
                firstRun = false;
                lastDiscover = now;
                ble.Discover();
            }

            PollOnce(ble, xinput);

            HANDLE handles[] = {g_stopEvent, g_wakeEvent};
            DWORD timeout = static_cast<DWORD>(g_pollSeconds.load()) * 1000;
            if (ble.Settling()) {
                timeout = std::min<DWORD>(timeout, kSettlePollMs);
            }
            if (WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE,
                                       timeout) == WAIT_OBJECT_0) {
                break;
            }
        }

        ble.Shutdown();
    }

    winrt::uninit_apartment();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Icon rendering.

// NoController draws a full, dimmed controller without the battery outline.
enum class Symbol { None, NoController, Question, Wired };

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

// percent >= 0 draws a level, otherwise `symbol` is drawn.
HICON RenderIcon(int percent, Symbol symbol, bool allowNumeric) {
    constexpr int kSize = 32;
    bool mask[kSize][kSize] = {};
    bool dimmed = false;

    if (percent < 0 && symbol == Symbol::NoController) {
        // The base artwork is the controller's left half joined to the
        // battery. Mirror that half into a whole controller and move it up
        // to center it vertically.
        constexpr int kShiftUp = 3;
        for (int y = kShiftUp; y < kSize; y++) {
            for (int x = 0; x < kSize / 2; x++) {
                bool on = (kBaseIcon[y] >> (kSize - 1 - x)) & 1;
                mask[y - kShiftUp][x] = on;
                mask[y - kShiftUp][kSize - 1 - x] = on;
            }
        }
        dimmed = true;
        symbol = Symbol::None;
    } else {
        for (int y = 0; y < kSize; y++) {
            for (int x = 0; x < kSize; x++) {
                mask[y][x] = (kBaseIcon[y] >> (kSize - 1 - x)) & 1;
            }
        }
    }

    auto blitDigit = [&](int digit, int top) {
        for (int y = 0; y < 10; y++) {
            for (int x = 0; x < 6; x++) {
                if ((kDigits[digit][y] >> (5 - x)) & 1) {
                    mask[top + y][21 + x] = true;
                }
            }
        }
    };

    if (percent >= 0) {
        int value = std::clamp(percent, 0, 100);
        if (allowNumeric && g_numeric) {
            value = std::min(value, 99);
            blitDigit(value / 10, 6);
            blitDigit(value % 10, 17);
        } else {
            int top = 7 + static_cast<int>((100 - value) / 5.0 + 0.5);
            for (int y = top; y < 27; y++) {
                for (int x = 20; x < 28; x++) {
                    mask[y][x] = true;
                }
            }
        }
    } else {
        const uint16_t* rows = nullptr;
        switch (symbol) {
            case Symbol::Question:
                rows = kSymbolQuestion;
                break;
            case Symbol::Wired:
                rows = kSymbolWired;
                break;
            case Symbol::None:
            case Symbol::NoController:
                break;
        }
        if (rows) {
            for (int y = 0; y < 22; y++) {
                for (int x = 0; x < 10; x++) {
                    if ((rows[y] >> (9 - x)) & 1) {
                        mask[6 + y][19 + x] = true;
                    }
                }
            }
        }
    }

    bool black;
    switch (g_iconColor.load()) {
        case IconColor::White:
            black = false;
            break;
        case IconColor::Black:
            black = true;
            break;
        default:
            black = TaskbarUsesLightTheme();
            break;
    }
    // Icon pixels use straight (not premultiplied) alpha.
    const uint32_t alpha = dimmed ? 0x80000000 : 0xFF000000;
    const uint32_t opaque = alpha | (black ? 0x000000 : 0xFFFFFF);

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = kSize;
    bmi.bmiHeader.biHeight = -kSize;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP color =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!color) {
        return nullptr;
    }

    auto* pixels = static_cast<uint32_t*>(bits);
    for (int y = 0; y < kSize; y++) {
        for (int x = 0; x < kSize; x++) {
            pixels[y * kSize + x] = mask[y][x] ? opaque : 0;
        }
    }

    // Ignored for 32-bit icons with alpha, but required.
    HBITMAP monochrome = CreateBitmap(kSize, kSize, 1, 1, nullptr);

    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmMask = monochrome;
    iconInfo.hbmColor = color;
    HICON icon = CreateIconIndirect(&iconInfo);

    DeleteObject(color);
    if (monochrome) {
        DeleteObject(monochrome);
    }
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// UI thread: tray icon.

UINT g_taskbarCreatedMsg;
bool g_iconAdded;
HICON g_currentIcon;
std::wstring g_tooltip;

// The last reading; nullopt until the worker reports for the first time.
std::optional<Reading> g_current;
std::wstring g_lastName;
int g_lastBattery = 100;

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

    g_tooltip = tooltip;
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

void ShowLowBatteryAlert(const std::wstring& text) {
    if (!g_iconAdded) {
        return;
    }

    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hwnd;
    nid.uID = kTrayIconId;
    nid.uFlags = NIF_INFO;
    nid.dwInfoFlags = NIIF_WARNING | NIIF_RESPECT_QUIET_TIME;
    wcsncpy_s(nid.szInfoTitle, L"Low Battery", _TRUNCATE);
    wcsncpy_s(nid.szInfo, text.c_str(), _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &nid);
}

// Draws the tray icon for g_current. `isNewReading` is false when only
// re-rendering (theme or settings change), so no alert fires twice.
void ApplyReading(bool isNewReading) {
    if (!g_current) {
        SetTray(!g_hideWhenNoController,
                RenderIcon(-1, Symbol::NoController, false),
                L"Controller battery: Looking for paired controller");
        return;
    }

    const Reading& info = *g_current;

    if (info.kind == ReadingKind::Unavailable) {
        SetTray(!g_hideWhenNoController,
                RenderIcon(-1, Symbol::NoController, false),
                L"Controller battery: " + info.status);
        return;
    }

    if (info.name != g_lastName) {
        g_lastName = info.name;
        g_lastBattery = 100;
    }

    if (info.kind == ReadingKind::Waiting) {
        SetTray(true, RenderIcon(-1, Symbol::Question, false),
                L"Waiting - " + info.name);
        g_lastBattery = 100;
        return;
    }

    if (info.kind == ReadingKind::WiredNoLevel) {
        SetTray(true, RenderIcon(-1, Symbol::Wired, false),
                L"Wired - " + info.name);
        g_lastBattery = 100;
        return;
    }

    bool exact = info.kind == ReadingKind::Percent;
    std::wstring level =
        exact ? std::to_wstring(info.percent) + L"%" : info.levelName;
    std::wstring text = level + L" - " + info.name;
    if (info.wired) {
        text += L" (wired)";
    }

    SetTray(true, RenderIcon(info.percent, Symbol::None, exact), text);

    if (!isNewReading) {
        return;
    }

    if (info.wired) {
        g_lastBattery = 100;
        return;
    }

    int last = g_lastBattery;
    int now = info.percent;
    bool low = exact ? (last > 15 && now <= 15) || (last > 10 && now <= 10) ||
                           (last > 5 && now <= 5)
                     : now <= 40 && now < last;

    if (low && g_batteryAlert) {
        ShowLowBatteryAlert(text);
    }

    g_lastBattery = now;
}

void ShowContextMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }

    std::wstring status = g_tooltip;
    AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, status.c_str());
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kMenuRefresh, L"Refresh now");

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, pt.x, pt.y, 0,
        hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (cmd == kMenuRefresh) {
        WakeWorker(true);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_taskbarCreatedMsg && g_taskbarCreatedMsg) {
        // Explorer restarted; the icon is gone and has to be added again.
        g_iconAdded = false;
        ApplyReading(false);
        return 0;
    }

    switch (msg) {
        case WM_APP_READING: {
            std::optional<Reading> reading;
            {
                std::lock_guard lock(g_pendingMutex);
                reading = std::move(g_pending);
                g_pending.reset();
            }
            if (reading) {
                g_current = std::move(reading);
                ApplyReading(true);
            }
            return 0;
        }

        case WM_APP_SETTINGS:
            ApplyReading(false);
            return 0;

        case WM_APP_TRAY:
            switch (LOWORD(lParam)) {
                case NIN_SELECT:
                case NIN_KEYSELECT:
                    WakeWorker(true);
                    break;
                case WM_CONTEXTMENU:
                    ShowContextMenu(hwnd);
                    break;
            }
            return 0;

        case WM_SETTINGCHANGE:
            if (lParam &&
                wcscmp(reinterpret_cast<const wchar_t*>(lParam),
                       L"ImmersiveColorSet") == 0) {
                ApplyReading(false);
            }
            return 0;

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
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

DWORD WINAPI UiThread(void*) {
    constexpr wchar_t kClassName[] = L"WindhawkXControllerBattery";

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);

    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    // A hidden top-level window (not message-only) so that broadcasts such as
    // TaskbarCreated and WM_SETTINGCHANGE arrive.
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kClassName, L"XController Battery",
                             WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                             wc.hInstance, nullptr);
    if (!g_hwnd) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        SetEvent(g_uiReadyEvent);
        return 1;
    }

    // Windhawk may run elevated; let Explorer's messages through UIPI.
    ChangeWindowMessageFilterEx(g_hwnd, g_taskbarCreatedMsg, MSGFLT_ALLOW,
                                nullptr);
    ChangeWindowMessageFilterEx(g_hwnd, WM_APP_TRAY, MSGFLT_ALLOW, nullptr);

    ApplyReading(false);

    SetEvent(g_uiReadyEvent);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_hwnd = nullptr;
    UnregisterClassW(kClassName, wc.hInstance);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Mod callbacks.

void LoadSettings() {
    PCWSTR color = Wh_GetStringSetting(L"iconColor");
    if (wcscmp(color, L"white") == 0) {
        g_iconColor = IconColor::White;
    } else if (wcscmp(color, L"black") == 0) {
        g_iconColor = IconColor::Black;
    } else {
        g_iconColor = IconColor::Auto;
    }
    Wh_FreeStringSetting(color);

    g_numeric = Wh_GetIntSetting(L"numeric") != 0;
    g_hideWhenNoController = Wh_GetIntSetting(L"hideWhenNoController") != 0;
    g_batteryAlert = Wh_GetIntSetting(L"batteryAlert") != 0;
    g_pollSeconds = std::clamp(Wh_GetIntSetting(L"pollInterval"), 5, 600);
}

BOOL WhTool_ModInit() {
    LoadSettings();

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
    SetEvent(g_wakeEvent);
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
}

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
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
// clang-format on
