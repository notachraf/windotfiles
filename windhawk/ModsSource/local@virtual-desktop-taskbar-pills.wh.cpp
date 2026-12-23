// ==WindhawkMod==
// @id              virtual-desktop-taskbar-pills
// @name            Virtual Desktop Taskbar Pills
// @description     Clickable workspace pills (1 2 3 4 5) for native virtual desktops, injected into the Windows 11 taskbar
// @version         0.4.0
// @author          notachraf
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lole32 -loleaut32 -lruntimeobject -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Virtual Desktop Taskbar Pills

Ubuntu/YASB-style workspace pills for **native Windows virtual desktops**,
rendered as real XAML elements inside the Windows 11 taskbar.

* Highlights the active desktop; updates instantly on switch and when desktops
  are added/removed (registry change notifications, no polling by default).
* Left-click a pill to switch to that desktop. Mouse wheel over the pills
  (or, optionally, anywhere on the taskbar except the system tray) switches
  to the next/previous desktop.
* Switches use the native slide animation (like Ctrl+Win+Left/Right), or
  can be made instant.
* Right-click the pills to open Task View (the desktops overview), optional.
* Follows the taskbar's dark/light theme; colors, sizes and spacing are
  configurable.
* Primary taskbar always; secondary taskbars optional.

## How it works

* State: `HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\VirtualDesktops`
  (`VirtualDesktopIDs`, `CurrentVirtualDesktop`), watched with
  `RegNotifyChangeKeyValue` on a worker thread.
* Switching: undocumented `IVirtualDesktopManagerInternal` (CLSID_ImmersiveShell
  service). Supported interface versions: 24H2/25H2 (26100/26200) and
  22H2/23H2 (22621/22631). The interface is selected by IID, so on an unknown
  build the pills still display and clicks only log an error.
* UI: a Border/StackPanel is added to `Taskbar.TaskbarFrame > RootGrid`.
  Default position: the Start button's right margin is widened by the pills'
  width so the taskbar's own layout makes room, and the pills track the Start
  button. "Far left" mode shifts `TaskbarFrameRepeater` instead.
* Mouse wheel "anywhere on the taskbar" uses a low-level mouse hook inside
  explorer, because the taskbar's own XAML swallows wheel input over the app
  icons. Only wheel events over this explorer's taskbars (outside the system
  tray) are consumed; everything else passes through untouched.

## Hotkeys

* `Win+1..9`: switch to desktop N. `Win+Shift+1..9`: move the focused window
  to desktop N (and follow it). Missing desktops are created on demand.
* Implemented with a low-level keyboard hook inside explorer, which overrides
  the taskbar's own Win+N "launch pinned app N" shortcut. `Win+Ctrl+N` and
  `Win+Alt+N` are left alone.
* If you previously used PowerToys remaps (Win+N → F13..F21) + AutoHotkey,
  disable those, or both will act on the same keys.
* Hotkeys don't fire while an elevated (admin) window has focus: Windows
  doesn't deliver those keys to a non-elevated explorer.

## Dynamic taskbar opacity

Same behaviour as the old YASB AutoHotkey helper: the taskbar background is
opaque while a window touches the taskbar (or comes within the "near"
distance) or is fullscreen on its monitor, and translucent otherwise.

* Event driven (`SetWinEventHook` on window move/show/hide/minimize/cloak and
  foreground changes, throttled to one check per 30 ms), no polling.
* Windows on other virtual desktops (cloaked), minimized windows, tool
  windows, click-through overlays and shell surfaces (Start, Search, desktop)
  are ignored.
* Changes the opacity of the taskbar's `BackgroundFill` rectangle only, so
  icons and the pills stay fully visible. Conflicts with Taskbar Styler themes
  that also style `BackgroundFill`.
* Applies to the taskbars that have pills (secondary taskbars only when
  "Layout > Show on secondary taskbars" is on).

## Notes

* Horizontal (bottom/top) taskbar only.
* If another mod (e.g. Taskbar Styler) also sets `TaskbarFrameRepeater`'s
  margin, the two will fight; this mod adds its offset to the margin it found
  at injection time.
* Requires symbols for `taskbar.dll` and `Taskbar.View.dll` (downloaded by
  Windhawk on first run).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- layout:
  - position: afterStart
    $name: Position
    $options:
    - afterStart: Between the Start button and the app icons
    - left: Far left edge of the taskbar
  - marginLeft: 8
    $name: Gap before pills (px)
    $description: After the Start button, or from the taskbar's left edge in "Far left" mode
  - gapAfter: 4
    $name: Gap after pills (px)
  - secondaryTaskbars: false
    $name: Show on secondary taskbars
  $name: Layout
  $description: Where the pills go on the taskbar
- appearance:
  - labelStyle: numbers
    $name: Label style
    $options:
    - numbers: Numbers (1 2 3)
    - dots: Dots (GNOME-style, active desktop as a wide capsule)
  - showContainer: true
    $name: Show container outline
    $description: Rounded outline around the group, like YASB's widget-container
  - pill:
    - height: 24
      $name: Height (px)
    - minWidth: 26
      $name: Minimum width (px)
    - paddingX: 8
      $name: Horizontal padding (px)
    - cornerRadius: 4
      $name: Corner radius (px)
      $description: 4 matches the taskbar's own buttons. The container's radius is derived from this so the corners stay concentric.
    - spacing: 2
      $name: Spacing between pills (px)
      $description: Numbers mode only; dots use GNOME's fixed spacing
    $name: Pill size
  - text:
    - fontSize: 12
      $name: Font size
      $description: Windows 11 type ramp sizes are 12 and 14
    - boldActive: true
      $name: Semibold active label
    $name: Text
    $description: Numbers mode only
  - dots:
    - activeWidth: 200
      $name: Active dot width (% of dot size)
      $description: "100 = round, 200 = twice as wide. 0 = GNOME's own widths (362/325/275% for up to 2/5/more desktops)"
    - animMs: 500
      $name: Switch animation duration (ms)
      $description: 0 = switch instantly. GNOME uses 500
    $name: Dots
    $description: Dots mode only
  - colors:
    - activeBackground: ""
      $name: Active pill background
    - activeForeground: ""
      $name: Active pill text color
    - inactiveForeground: ""
      $name: Inactive pill text color
    - hoverBackground: ""
      $name: Hover background
    - containerBorder: ""
      $name: Container outline color
    $name: Colors
    $description: "#RRGGBB or #AARRGGBB. Empty = theme default"
  $name: Appearance
- switching:
  - animate: true
    $name: Animate desktop switches
    $description: Slide animation like Ctrl+Win+Left/Right. Disable for instant switches (snappier with the mouse wheel)
  $name: Desktop switching
- mouse:
  - wheel: true
    $name: Mouse wheel switches desktops
  - wheelArea: pills
    $name: Mouse wheel area
    $options:
    - pills: Over the workspace indicator only
    - taskbar: Anywhere on the taskbar (except the system tray)
  - wheelWrap: false
    $name: Wrap around with mouse wheel
  - rightClickTaskView: true
    $name: Right-click opens Task View
    $description: Right-clicking the workspace indicator opens the desktops overview (Win+Tab) instead of the taskbar context menu
  $name: Mouse
- hotkeys:
  - enabled: true
    $name: Enable hotkeys (Win+1..9 switch, Win+Shift+1..9 move window)
    $description: Disable the PowerToys Win+N remaps / AutoHotkey script if you used them
  - maxDesktop: 9
    $name: Highest hotkey desktop (1-9)
  - moveFollows: true
    $name: Follow the window after Win+Shift+N
  - createMissingDesktops: true
    $name: Create missing desktops on hotkey
    $description: Win+7 with 5 desktops creates desktops 6 and 7
  $name: Hotkeys
- opacity:
  - enabled: true
    $name: Taskbar opacity follows windows
    $description: Opaque taskbar background while a window touches the taskbar or is fullscreen, translucent otherwise
  - nearWindow: 100
    $name: Opacity with a window nearby (%)
  - idle: 50
    $name: Opacity with no window nearby (%)
  - nearMargin: 8
    $name: Near distance (px)
    $description: How close a window's edge must get to the taskbar to count as touching it
  - fadeMs: 150
    $name: Fade duration (ms)
    $description: 0 = switch instantly
  $name: Dynamic taskbar opacity
- advanced:
  - pollIntervalMs: 0
    $name: Fallback poll interval (ms)
    $description: 0 = disabled (registry change notifications only). Use 250+ only if updates are missed.
  $name: Advanced
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <deque>
#include <vector>

#include <commctrl.h>
#include <dwmapi.h>
#include <windowsx.h>
#include <objectarray.h>
#include <servprov.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::Foundation::IInspectable;

// ============================================================================
// Settings
// ============================================================================

struct Settings {
    bool dots;
    int dotActiveWidth;  // percent of dot size; 0 = GNOME auto
    int dotAnimMs;
    int pillHeight;
    int pillMinWidth;
    int pillPaddingX;
    int pillCornerRadius;
    int fontSize;
    bool boldActive;
    int spacing;
    bool showContainer;
    bool afterStart;
    int marginLeft;
    int gapAfter;
    std::wstring activeBackground;
    std::wstring activeForeground;
    std::wstring inactiveForeground;
    std::wstring hoverBackground;
    std::wstring containerBorder;
    bool animateSwitch;
    bool mouseWheel;
    bool wheelWholeTaskbar;
    bool wheelWrap;
    bool rightClickTaskView;
    bool secondaryTaskbars;
    int pollIntervalMs;
    bool hotkeys;
    int hotkeyMaxDesktop;
    bool moveFollows;
    bool createMissingDesktops;
    bool dynamicOpacity;
    int opacityNearWindow;  // percent
    int opacityIdle;        // percent
    int nearMargin;         // px at 96 DPI
    int opacityFadeMs;
} g_settings;

std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

void LoadSettings() {
    g_settings.dots = GetStringSetting(L"appearance.labelStyle") == L"dots";
    g_settings.dotActiveWidth = Wh_GetIntSetting(L"appearance.dots.activeWidth");
    if (g_settings.dotActiveWidth < 0) g_settings.dotActiveWidth = 0;
    if (g_settings.dotActiveWidth > 0 && g_settings.dotActiveWidth < 100) {
        g_settings.dotActiveWidth = 100;
    }
    if (g_settings.dotActiveWidth > 1000) g_settings.dotActiveWidth = 1000;
    g_settings.dotAnimMs = Wh_GetIntSetting(L"appearance.dots.animMs");
    if (g_settings.dotAnimMs < 0) g_settings.dotAnimMs = 0;
    if (g_settings.dotAnimMs > 5000) g_settings.dotAnimMs = 5000;
    g_settings.pillHeight = Wh_GetIntSetting(L"appearance.pill.height");
    g_settings.pillMinWidth = Wh_GetIntSetting(L"appearance.pill.minWidth");
    g_settings.pillPaddingX = Wh_GetIntSetting(L"appearance.pill.paddingX");
    g_settings.pillCornerRadius = Wh_GetIntSetting(L"appearance.pill.cornerRadius");
    g_settings.fontSize = Wh_GetIntSetting(L"appearance.text.fontSize");
    g_settings.boldActive = Wh_GetIntSetting(L"appearance.text.boldActive");
    g_settings.spacing = Wh_GetIntSetting(L"appearance.pill.spacing");
    g_settings.showContainer = Wh_GetIntSetting(L"appearance.showContainer");
    g_settings.afterStart = GetStringSetting(L"layout.position") != L"left";
    g_settings.marginLeft = Wh_GetIntSetting(L"layout.marginLeft");
    g_settings.gapAfter = Wh_GetIntSetting(L"layout.gapAfter");
    g_settings.activeBackground = GetStringSetting(L"appearance.colors.activeBackground");
    g_settings.activeForeground = GetStringSetting(L"appearance.colors.activeForeground");
    g_settings.inactiveForeground = GetStringSetting(L"appearance.colors.inactiveForeground");
    g_settings.hoverBackground = GetStringSetting(L"appearance.colors.hoverBackground");
    g_settings.containerBorder = GetStringSetting(L"appearance.colors.containerBorder");
    g_settings.animateSwitch = Wh_GetIntSetting(L"switching.animate");
    g_settings.mouseWheel = Wh_GetIntSetting(L"mouse.wheel");
    g_settings.wheelWrap = Wh_GetIntSetting(L"mouse.wheelWrap");
    g_settings.rightClickTaskView = Wh_GetIntSetting(L"mouse.rightClickTaskView");
    g_settings.wheelWholeTaskbar =
        GetStringSetting(L"mouse.wheelArea") == L"taskbar";
    g_settings.secondaryTaskbars = Wh_GetIntSetting(L"layout.secondaryTaskbars");
    g_settings.pollIntervalMs = Wh_GetIntSetting(L"advanced.pollIntervalMs");
    g_settings.hotkeys = Wh_GetIntSetting(L"hotkeys.enabled");
    g_settings.hotkeyMaxDesktop = Wh_GetIntSetting(L"hotkeys.maxDesktop");
    g_settings.moveFollows = Wh_GetIntSetting(L"hotkeys.moveFollows");
    g_settings.createMissingDesktops = Wh_GetIntSetting(L"hotkeys.createMissingDesktops");
    g_settings.dynamicOpacity = Wh_GetIntSetting(L"opacity.enabled");
    g_settings.opacityNearWindow = Wh_GetIntSetting(L"opacity.nearWindow");
    g_settings.opacityIdle = Wh_GetIntSetting(L"opacity.idle");
    g_settings.nearMargin = Wh_GetIntSetting(L"opacity.nearMargin");
    g_settings.opacityFadeMs = Wh_GetIntSetting(L"opacity.fadeMs");

    auto clampPct = [](int v) { return v < 0 ? 0 : (v > 100 ? 100 : v); };
    g_settings.opacityNearWindow = clampPct(g_settings.opacityNearWindow);
    g_settings.opacityIdle = clampPct(g_settings.opacityIdle);
    if (g_settings.nearMargin < 0) g_settings.nearMargin = 0;
    if (g_settings.opacityFadeMs < 0) g_settings.opacityFadeMs = 0;

    if (g_settings.pillHeight <= 0) g_settings.pillHeight = 24;
    if (g_settings.pillMinWidth < 0) g_settings.pillMinWidth = 0;
    if (g_settings.fontSize <= 0) g_settings.fontSize = 12;
    if (g_settings.pillCornerRadius < 0) g_settings.pillCornerRadius = 0;
    if (g_settings.pollIntervalMs > 0 && g_settings.pollIntervalMs < 50) {
        g_settings.pollIntervalMs = 50;
    }
}

// ============================================================================
// Globals
// ============================================================================

constexpr WCHAR kPanelName[] = L"WindhawkVirtualDesktopPills";
constexpr UINT_PTR kApplyTimerId = 0x56445031;  // 'VDP1'
constexpr UINT kApplyTimerDelayMs = 250;

enum : WPARAM {
    kActApply = 1,      // scan taskbars, inject where missing
    kActRefresh = 2,    // desktop state changed
    kActRemoveAll = 3,  // uninit
    kActOpacity = 4,    // taskbar opacity state changed
};

std::atomic<bool> g_unloading;
std::atomic<bool> g_taskbarViewDllLoaded;

UINT g_msgAction;                // registered window message
// Sent (synchronously) by the low-level mouse hook to a taskbar window:
// wParam = wheel delta, lParam = screen point. Returns 1 if consumed.
UINT g_msgWheelQuery;
std::atomic<bool> g_mouseHookActive;
std::atomic<HWND> g_hTaskbarWnd;  // subclassed Shell_TrayWnd
bool g_applyTimerPending;        // taskbar thread only

HANDLE g_workerThread;
HANDLE g_stopEvent;
HANDLE g_switchEvent;

// ----------------------------------------------------------------------------
// Desktop state snapshot (written by worker, read by taskbar thread)
// ----------------------------------------------------------------------------

struct DesktopState {
    int count = 1;
    int current = 0;  // -1 = unknown
    std::vector<GUID> ids;

    bool SameAs(const DesktopState& o) const {
        if (count != o.count || current != o.current ||
            ids.size() != o.ids.size()) {
            return false;
        }
        for (size_t i = 0; i < ids.size(); i++) {
            if (!IsEqualGUID(ids[i], o.ids[i])) return false;
        }
        return true;
    }
};

SRWLOCK g_stateLock = SRWLOCK_INIT;
DesktopState g_state;

DesktopState GetStateSnapshot() {
    AcquireSRWLockShared(&g_stateLock);
    DesktopState s = g_state;
    ReleaseSRWLockShared(&g_stateLock);
    return s;
}

// ============================================================================
// Small helpers
// ============================================================================

std::wstring GuidToString(const GUID& g) {
    WCHAR buf[64];
    StringFromGUID2(g, buf, ARRAYSIZE(buf));
    return buf;
}

bool ParseColor(const std::wstring& s, winrt::Windows::UI::Color* out) {
    if (s.size() != 7 && s.size() != 9) return false;
    if (s[0] != L'#') return false;
    WCHAR* end = nullptr;
    unsigned long v = wcstoul(s.c_str() + 1, &end, 16);
    if (!end || *end != L'\0') return false;
    if (s.size() == 7) {
        *out = {0xFF, (uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v};
    } else {
        *out = {(uint8_t)(v >> 24), (uint8_t)(v >> 16), (uint8_t)(v >> 8),
                (uint8_t)v};
    }
    return true;
}

winrt::Windows::UI::Color ColorOr(const std::wstring& s,
                                  winrt::Windows::UI::Color fallback) {
    winrt::Windows::UI::Color c;
    return ParseColor(s, &c) ? c : fallback;
}

struct Palette {
    winrt::Windows::UI::Color activeBg, activeFg, inactiveFg, hoverBg, border;
};

Palette GetPalette(ElementTheme theme) {
    bool light = theme == ElementTheme::Light;
    // ARGB
    Palette p;
    p.activeBg = ColorOr(g_settings.activeBackground,
                         light ? winrt::Windows::UI::Color{0x26, 0, 0, 0}
                               : winrt::Windows::UI::Color{0x40, 0xFF, 0xFF, 0xFF});
    p.activeFg = ColorOr(g_settings.activeForeground,
                         light ? winrt::Windows::UI::Color{0xFF, 0, 0, 0}
                               : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});
    p.inactiveFg = ColorOr(g_settings.inactiveForeground,
                           light ? winrt::Windows::UI::Color{0x99, 0, 0, 0}
                                 : winrt::Windows::UI::Color{0xA6, 0xFF, 0xFF, 0xFF});
    p.hoverBg = ColorOr(g_settings.hoverBackground,
                        light ? winrt::Windows::UI::Color{0x14, 0, 0, 0}
                              : winrt::Windows::UI::Color{0x1A, 0xFF, 0xFF, 0xFF});
    p.border = ColorOr(g_settings.containerBorder,
                       light ? winrt::Windows::UI::Color{0x1F, 0, 0, 0}
                             : winrt::Windows::UI::Color{0x26, 0xFF, 0xFF, 0xFF});
    return p;
}

Media::SolidColorBrush Brush(winrt::Windows::UI::Color c) {
    return Media::SolidColorBrush(c);
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid;
            WCHAR cls[32];
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    const std::function<bool(FrameworkElement)>& cb) {
    int n = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < n; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (child && cb(child)) return child;
    }
    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(
        element, [name](FrameworkElement c) { return c.Name() == name; });
}

FrameworkElement FindChildByClassName(FrameworkElement element, PCWSTR cls) {
    return EnumChildElements(element, [cls](FrameworkElement c) {
        return winrt::get_class_name(c) == cls;
    });
}

// The element itself or a descendant. Breadth-first, so the shallowest match
// wins and we don't walk deep into the taskbar's item subtrees.
// Layouts seen for XamlRoot.Content():
//   up to 26200:        Grid > { Taskbar.TaskbarFrame, SystemTray.SystemTrayFrame }
//   26300.10251 (Dec 2026): Taskbar.TaskbarFrame itself; the tray isn't in
//                       this tree at all (see IsOverSystemTray).
FrameworkElement FindSelfOrDescendantByClassName(FrameworkElement element,
                                                 PCWSTR cls,
                                                 int maxDepth) {
    if (winrt::get_class_name(element) == cls) return element;
    std::vector<FrameworkElement> level{element};
    for (int depth = 0; depth < maxDepth && !level.empty(); depth++) {
        std::vector<FrameworkElement> next;
        for (auto& e : level) {
            int n = Media::VisualTreeHelper::GetChildrenCount(e);
            for (int i = 0; i < n; i++) {
                auto c = Media::VisualTreeHelper::GetChild(e, i)
                             .try_as<FrameworkElement>();
                if (!c) continue;
                if (winrt::get_class_name(c) == cls) return c;
                next.push_back(c);
            }
        }
        level = std::move(next);
    }
    return nullptr;
}

// Diagnostics: logs the top of the visual tree (class#name), to make the next
// taskbar layout change easy to adapt to.
void LogVisualTree(FrameworkElement element, int maxDepth, int depth = 0) {
    if (depth > maxDepth) return;
    std::wstring indent(depth * 2, L' ');
    Wh_Log(L"[ui]   %s%s#%s", indent.c_str(),
           winrt::get_class_name(element).c_str(), element.Name().c_str());
    int n = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < n; i++) {
        if (auto c = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>()) {
            LogVisualTree(c, maxDepth, depth + 1);
        }
    }
}

// ============================================================================
// Virtual desktop operations (worker thread, MTA)
// ============================================================================

const CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
const GUID SID_VirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};
const GUID IID_IApplicationViewCollection_Local = {
    0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}};
// IVirtualDesktop (same IID on 22621..26200). GetId = 4.
const GUID IID_IVirtualDesktop_Local = {
    0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}};

// IVirtualDesktopManagerInternal versions. Common vtable slots:
//   4 MoveViewToDesktop(IApplicationView*, IVirtualDesktop*)
//   7 GetDesktops(IObjectArray**)
//   9 SwitchDesktop(IVirtualDesktop*)
// CreateDesktop(IVirtualDesktop**) and everything after it moved by one in
// 26100 when SwitchDesktopAndMoveForegroundView was inserted at slot 10,
// including SwitchDesktopWithAnimation(IVirtualDesktop*) (21 -> 22).
struct VdmiVersion {
    PCWSTR name;
    GUID iid;
    int vtCreateDesktop;
    int vtSwitchDesktopWithAnimation;
};
const VdmiVersion kVdmiVersions[] = {
    {L"26100+ (24H2/25H2)",
     {0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}},
     11, 22},
    {L"22621/22631 (22H2/23H2)",
     {0xA3175F2D, 0x239C, 0x4BD2, {0x8A, 0xA0, 0xEE, 0xBA, 0x8B, 0x0B, 0x13, 0x8E}},
     10, 21},
};

constexpr int kVt_VDMI_MoveViewToDesktop = 4;
constexpr int kVt_VDMI_GetDesktops = 7;
constexpr int kVt_VDMI_SwitchDesktop = 9;
constexpr int kVt_VD_GetId = 4;
constexpr int kVt_AVC_GetViewForHwnd = 6;

template <typename T>
T VtFn(void* obj, int index) {
    return reinterpret_cast<T>((*reinterpret_cast<void***>(obj))[index]);
}

IServiceProvider* g_serviceProvider;     // worker thread only
IUnknown* g_vdmi;                       // worker thread only
const VdmiVersion* g_vdmiVersion;       // worker thread only
IUnknown* g_viewCollection;             // worker thread only (optional)
bool g_vdmiUnsupported;                 // worker thread only

void ReleaseVdmi() {
    if (g_viewCollection) {
        g_viewCollection->Release();
        g_viewCollection = nullptr;
    }
    if (g_vdmi) {
        g_vdmi->Release();
        g_vdmi = nullptr;
    }
    g_vdmiVersion = nullptr;
    if (g_serviceProvider) {
        g_serviceProvider->Release();
        g_serviceProvider = nullptr;
    }
}

bool EnsureVdmi() {
    if (g_vdmi) return true;
    if (g_vdmiUnsupported) return false;

    HRESULT hr = CoCreateInstance(CLSID_ImmersiveShell, nullptr,
                                  CLSCTX_LOCAL_SERVER,
                                  IID_PPV_ARGS(&g_serviceProvider));
    if (FAILED(hr) || !g_serviceProvider) {
        Wh_Log(L"[vd] CoCreateInstance(ImmersiveShell) failed: 0x%08X", hr);
        g_serviceProvider = nullptr;
        return false;
    }

    for (const auto& v : kVdmiVersions) {
        void* p = nullptr;
        hr = g_serviceProvider->QueryService(SID_VirtualDesktopManagerInternal,
                                             v.iid, &p);
        if (SUCCEEDED(hr) && p) {
            g_vdmi = static_cast<IUnknown*>(p);
            g_vdmiVersion = &v;
            Wh_Log(L"[vd] IVirtualDesktopManagerInternal: %s", v.name);
            break;
        }
        Wh_Log(L"[vd] QueryService %s: 0x%08X", v.name, hr);
    }

    if (!g_vdmi) {
        Wh_Log(L"[vd] Unsupported build: no known IVirtualDesktopManagerInternal "
               L"IID. Pills will display, clicks/hotkeys are disabled.");
        g_vdmiUnsupported = true;
        ReleaseVdmi();
        return false;
    }

    void* p = nullptr;
    hr = g_serviceProvider->QueryService(IID_IApplicationViewCollection_Local,
                                         IID_IApplicationViewCollection_Local,
                                         &p);
    if (SUCCEEDED(hr) && p) {
        g_viewCollection = static_cast<IUnknown*>(p);
    } else {
        Wh_Log(L"[vd] IApplicationViewCollection unavailable (0x%08X): "
               L"moving windows is disabled",
               hr);
    }
    return true;
}

HRESULT GetDesktopArray(IObjectArray** out, UINT* count) {
    using GetDesktops_t = HRESULT(STDMETHODCALLTYPE*)(void*, IObjectArray**);
    *out = nullptr;
    *count = 0;
    HRESULT hr =
        VtFn<GetDesktops_t>(g_vdmi, kVt_VDMI_GetDesktops)(g_vdmi, out);
    if (FAILED(hr) || !*out) {
        Wh_Log(L"[vd] GetDesktops failed: 0x%08X", hr);
        return FAILED(hr) ? hr : E_FAIL;
    }
    (*out)->GetCount(count);
    return S_OK;
}

int HotkeyMaxDesktop() {
    int n = g_settings.hotkeyMaxDesktop;
    return n < 1 ? 1 : (n > 9 ? 9 : n);
}

// Returns an AddRef'd IVirtualDesktop for `index`, creating desktops up to it
// when allowed. Idempotent, so it's safe to retry after a COM failure.
HRESULT GetDesktopAt(int index,
                     const GUID* preferId,
                     bool allowCreate,
                     IUnknown** out) {
    using CreateDesktop_t = HRESULT(STDMETHODCALLTYPE*)(void*, IUnknown**);
    using GetId_t = HRESULT(STDMETHODCALLTYPE*)(void*, GUID*);
    *out = nullptr;

    IObjectArray* desktops = nullptr;
    UINT count = 0;
    HRESULT hr = GetDesktopArray(&desktops, &count);
    if (FAILED(hr)) return hr;

    if (index >= (int)count) {
        if (!allowCreate) {
            desktops->Release();
            Wh_Log(L"[vd] Desktop %d doesn't exist (count %u)", index + 1, count);
            return E_INVALIDARG;
        }
        desktops->Release();
        desktops = nullptr;
        for (int i = (int)count; i <= index; i++) {
            IUnknown* created = nullptr;
            hr = VtFn<CreateDesktop_t>(g_vdmi, g_vdmiVersion->vtCreateDesktop)(
                g_vdmi, &created);
            if (FAILED(hr)) {
                Wh_Log(L"[vd] CreateDesktop failed: 0x%08X", hr);
                return hr;
            }
            if (created) created->Release();
            Wh_Log(L"[vd] Created desktop %d", i + 1);
        }
        hr = GetDesktopArray(&desktops, &count);
        if (FAILED(hr)) return hr;
        preferId = nullptr;  // registry snapshot is stale now
    }

    IUnknown* target = nullptr;
    if (preferId) {
        for (UINT i = 0; i < count && !target; i++) {
            IUnknown* d = nullptr;
            if (SUCCEEDED(desktops->GetAt(i, IID_IVirtualDesktop_Local,
                                          (void**)&d)) &&
                d) {
                GUID id{};
                if (SUCCEEDED(VtFn<GetId_t>(d, kVt_VD_GetId)(d, &id)) &&
                    IsEqualGUID(id, *preferId)) {
                    target = d;
                    if ((int)i != index) {
                        Wh_Log(L"[vd] GUID found at internal index %u "
                               L"(requested %d)",
                               i, index);
                    }
                } else {
                    d->Release();
                }
            }
        }
    }
    if (!target && index >= 0 && (UINT)index < count) {
        desktops->GetAt(index, IID_IVirtualDesktop_Local, (void**)&target);
    }
    desktops->Release();

    if (!target) {
        Wh_Log(L"[vd] Desktop %d not found (count %u)", index + 1, count);
        return E_INVALIDARG;
    }
    *out = target;
    return S_OK;
}

HRESULT SwitchToDesktopObject(IUnknown* desktop) {
    using SwitchDesktop_t = HRESULT(STDMETHODCALLTYPE*)(void*, IUnknown*);
    int slot = g_settings.animateSwitch
                   ? g_vdmiVersion->vtSwitchDesktopWithAnimation
                   : kVt_VDMI_SwitchDesktop;
    return VtFn<SwitchDesktop_t>(g_vdmi, slot)(g_vdmi, desktop);
}

// ----------------------------------------------------------------------------
// Commands (queued from the UI thread and the keyboard hook thread)
// ----------------------------------------------------------------------------

struct VdCommand {
    enum Type { Switch, Move } type;
    int index;         // 0-based
    HWND hwnd;         // Move only
    bool allowCreate;  // create desktops up to index
};

SRWLOCK g_cmdLock = SRWLOCK_INIT;
std::deque<VdCommand> g_cmds;

void PushCommand(const VdCommand& c) {
    if (g_unloading) return;
    AcquireSRWLockExclusive(&g_cmdLock);
    if (g_cmds.size() >= 16) g_cmds.pop_front();
    g_cmds.push_back(c);
    ReleaseSRWLockExclusive(&g_cmdLock);
    SetEvent(g_switchEvent);
}

bool PopCommand(VdCommand* c) {
    AcquireSRWLockExclusive(&g_cmdLock);
    bool ok = !g_cmds.empty();
    if (ok) {
        *c = g_cmds.front();
        g_cmds.pop_front();
    }
    ReleaseSRWLockExclusive(&g_cmdLock);
    return ok;
}

void RequestSwitch(int index) {
    if (g_unloading) return;
    Wh_Log(L"[ui] Request switch to desktop %d", index + 1);
    PushCommand({VdCommand::Switch, index, nullptr, false});
}

// Runs `op` with a valid g_vdmi; on failure drops the (possibly stale) proxy
// and retries once. `op` must be idempotent.
template <typename Op>
bool RunVdOp(PCWSTR what, Op op) {
    for (int attempt = 0; attempt < 2; attempt++) {
        if (!EnsureVdmi()) return false;
        HRESULT hr = op();
        if (SUCCEEDED(hr)) return true;
        if (hr == E_INVALIDARG) return false;  // logical error, don't retry
        Wh_Log(L"[vd] %s failed: 0x%08X (attempt %d)", what, hr, attempt + 1);
        ReleaseVdmi();
    }
    return false;
}

void DoSwitch(const VdCommand& c) {
    DesktopState s = GetStateSnapshot();
    if (c.index < 0) return;
    if (!c.allowCreate && c.index >= s.count) {
        Wh_Log(L"[vd] Index %d out of range (count %d)", c.index + 1, s.count);
        return;
    }
    if (c.index < s.count && c.index == s.current) {
        Wh_Log(L"[vd] Already on desktop %d", c.index + 1);
        return;
    }
    const GUID* preferId =
        (size_t)c.index < s.ids.size() ? &s.ids[c.index] : nullptr;

    if (RunVdOp(L"Switch", [&]() -> HRESULT {
            IUnknown* d = nullptr;
            HRESULT hr = GetDesktopAt(c.index, preferId, c.allowCreate, &d);
            if (FAILED(hr)) return hr;
            hr = SwitchToDesktopObject(d);
            d->Release();
            return hr;
        })) {
        Wh_Log(L"[vd] Switched to desktop %d", c.index + 1);
    }
}

bool IsMovableWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd) || !IsWindowVisible(hWnd)) return false;
    WCHAR cls[64];
    if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) return false;
    static const PCWSTR kShellClasses[] = {
        L"Shell_TrayWnd",  L"Shell_SecondaryTrayWnd",
        L"Progman",        L"WorkerW",
        L"Windows.UI.Core.CoreWindow",  // Start, Search, flyouts
        L"XamlExplorerHostIslandWindow",
    };
    for (PCWSTR s : kShellClasses) {
        if (_wcsicmp(cls, s) == 0) return false;
    }
    return true;
}

void DoMove(const VdCommand& c) {
    using GetViewForHwnd_t = HRESULT(STDMETHODCALLTYPE*)(void*, HWND, IUnknown**);
    using MoveView_t = HRESULT(STDMETHODCALLTYPE*)(void*, IUnknown*, IUnknown*);

    HWND hWnd = c.hwnd ? GetAncestor(c.hwnd, GA_ROOT) : nullptr;
    if (!IsMovableWindow(hWnd)) {
        Wh_Log(L"[vd] Move: foreground window %p isn't movable, ignored", c.hwnd);
        return;
    }

    bool moved = RunVdOp(L"Move", [&]() -> HRESULT {
        if (!g_viewCollection) return E_NOINTERFACE;
        IUnknown* d = nullptr;
        HRESULT hr = GetDesktopAt(c.index, nullptr, c.allowCreate, &d);
        if (FAILED(hr)) return hr;

        IUnknown* view = nullptr;
        hr = VtFn<GetViewForHwnd_t>(g_viewCollection, kVt_AVC_GetViewForHwnd)(
            g_viewCollection, hWnd, &view);
        if (FAILED(hr) || !view) {
            d->Release();
            Wh_Log(L"[vd] GetViewForHwnd(%p) failed: 0x%08X", hWnd, hr);
            // Not a COM transport error: no retry.
            return E_INVALIDARG;
        }

        hr = VtFn<MoveView_t>(g_vdmi, kVt_VDMI_MoveViewToDesktop)(g_vdmi, view,
                                                                  d);
        view->Release();
        if (SUCCEEDED(hr) && g_settings.moveFollows) {
            HRESULT hrSwitch = SwitchToDesktopObject(d);
            if (FAILED(hrSwitch)) {
                Wh_Log(L"[vd] Follow switch failed: 0x%08X", hrSwitch);
            }
        }
        d->Release();
        return hr;
    });

    if (moved) {
        Wh_Log(L"[vd] Moved window %p to desktop %d%s", hWnd, c.index + 1,
               g_settings.moveFollows ? L" (followed)" : L"");
        if (g_settings.moveFollows && !SetForegroundWindow(hWnd)) {
            Wh_Log(L"[vd] SetForegroundWindow failed");
        }
    }
}

void ExecuteCommand(const VdCommand& c) {
    if (c.type == VdCommand::Move) {
        DoMove(c);
    } else {
        DoSwitch(c);
    }
}

// ============================================================================
// Keyboard hook (dedicated thread): Win+1..9 / Win+Shift+1..9
// ============================================================================

HANDLE g_hookThread;
DWORD g_hookThreadId;
bool g_digitSwallowed[10];  // hook thread only

void SendMenuMaskKey() {
    // Unassigned VK: makes the Win key-up count as a combo so Start doesn't
    // open (same trick as AutoHotkey's #MenuMaskKey).
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8;
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

bool KeyHeld(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION || g_unloading) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
    DWORD vk = kb->vkCode;
    if (vk < '1' || vk > '9' || (kb->flags & LLKHF_INJECTED)) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    int n = (int)(vk - '0');
    bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
    bool up = wParam == WM_KEYUP || wParam == WM_SYSKEYUP;

    if (up) {
        if (g_digitSwallowed[n]) {
            g_digitSwallowed[n] = false;
            return 1;  // swallow the matching key-up, even if Win went first
        }
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    if (down) {
        if (g_digitSwallowed[n]) return 1;  // auto-repeat

        // GetAsyncKeyState reflects all earlier events, so modifier state is
        // reliable here (and can't get stuck like self-tracked state could,
        // e.g. after Win+L).
        bool win = KeyHeld(VK_LWIN) || KeyHeld(VK_RWIN);
        if (win && !KeyHeld(VK_CONTROL) && !KeyHeld(VK_MENU) &&
            n <= HotkeyMaxDesktop()) {
            g_digitSwallowed[n] = true;
            SendMenuMaskKey();

            bool move = KeyHeld(VK_SHIFT);
            VdCommand c{move ? VdCommand::Move : VdCommand::Switch, n - 1,
                        move ? GetForegroundWindow() : nullptr,
                        g_settings.createMissingDesktops};
            PushCommand(c);
            Wh_Log(L"[hotkey] %s %d", move ? L"move" : L"switch", n);
            return 1;
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

bool WholeTaskbarWheel() {
    return g_settings.mouseWheel && g_settings.wheelWholeTaskbar;
}

// "Anywhere on the taskbar" wheel: the taskbar's own XAML consumes wheel
// input over the task buttons, so it never reaches the taskbar window's
// WM_MOUSEWHEEL. Catch it here, before anything else sees it, and let the
// taskbar thread decide (it knows where the system tray is).
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION || wParam != WM_MOUSEWHEEL || g_unloading) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
    HWND root = GetAncestor(WindowFromPoint(ms->pt), GA_ROOT);
    DWORD pid = 0;
    if (root) GetWindowThreadProcessId(root, &pid);
    if (pid != GetCurrentProcessId()) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    WCHAR cls[32];
    if (!GetClassName(root, cls, ARRAYSIZE(cls)) ||
        (wcscmp(cls, L"Shell_TrayWnd") != 0 &&
         wcscmp(cls, L"Shell_SecondaryTrayWnd") != 0)) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    short delta = (short)HIWORD(ms->mouseData);
    DWORD_PTR consumed = 0;
    if (SendMessageTimeout(root, g_msgWheelQuery, (WPARAM)(int)delta,
                           MAKELPARAM(ms->pt.x, ms->pt.y),
                           SMTO_ABORTIFHUNG | SMTO_BLOCK, 100, &consumed) &&
        consumed) {
        return 1;
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

DWORD WINAPI HookThreadProc(LPVOID readyEvent) {
    MSG msg;
    // Make sure the thread has a message queue before signaling ready, so
    // PostThreadMessage(WM_QUIT) from uninit can't be lost.
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    HMODULE self = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      reinterpret_cast<LPCWSTR>(&LowLevelKeyboardProc), &self);
    HHOOK hook = nullptr;
    if (g_settings.hotkeys) {
        hook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, self, 0);
        if (hook) {
            Wh_Log(L"[hotkey] Keyboard hook installed (Win+1..%d, "
                   L"Win+Shift+1..%d)",
                   HotkeyMaxDesktop(), HotkeyMaxDesktop());
        } else {
            Wh_Log(L"[hotkey] SetWindowsHookEx failed: %u", GetLastError());
        }
    }
    HHOOK mouseHook = nullptr;
    if (WholeTaskbarWheel()) {
        mouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, self, 0);
        if (mouseHook) {
            g_mouseHookActive = true;
            Wh_Log(L"[wheel] Mouse hook installed (whole taskbar)");
        } else {
            Wh_Log(L"[wheel] Mouse hook failed: %u", GetLastError());
        }
    }
    SetEvent((HANDLE)readyEvent);

    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (hook) UnhookWindowsHookEx(hook);
    if (mouseHook) {
        UnhookWindowsHookEx(mouseHook);
        g_mouseHookActive = false;
    }
    Wh_Log(L"[hotkey] Hook thread exit");
    return 0;
}

// ============================================================================
// Dynamic opacity: window proximity detection (dedicated thread)
//
// Port of the YASB AutoHotkey helper: a taskbar is "opaque" while any app
// window intersects it (expanded by nearMargin toward the screen) or covers
// its whole monitor. The result is published per taskbar HWND and applied on
// the taskbar thread (kActOpacity).
// ============================================================================

struct TaskbarOpacityState {
    HWND hwnd;
    bool opaque;
};

SRWLOCK g_opacityLock = SRWLOCK_INIT;
std::vector<TaskbarOpacityState> g_opacityState;

HANDLE g_opacityThread;
DWORD g_opacityThreadId;
UINT_PTR g_opacityTimer;  // opacity thread only
constexpr UINT kOpacityThrottleMs = 30;

bool LookupOpaque(HWND hwnd, bool* opaque) {
    bool found = false;
    AcquireSRWLockShared(&g_opacityLock);
    for (const auto& s : g_opacityState) {
        if (s.hwnd == hwnd) {
            *opaque = s.opaque;
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_opacityLock);
    return found;
}

void PublishOpacity(std::vector<TaskbarOpacityState> next) {
    bool changed;
    AcquireSRWLockExclusive(&g_opacityLock);
    changed = next.size() != g_opacityState.size();
    for (size_t i = 0; !changed && i < next.size(); i++) {
        changed = next[i].hwnd != g_opacityState[i].hwnd ||
                  next[i].opaque != g_opacityState[i].opaque;
    }
    if (changed) g_opacityState.swap(next);
    ReleaseSRWLockExclusive(&g_opacityLock);

    if (!changed || g_unloading) return;
    for (const auto& s : g_opacityState) {
        Wh_Log(L"[opacity] taskbar %p -> %s", s.hwnd,
               s.opaque ? L"opaque" : L"translucent");
    }
    HWND hWnd = g_hTaskbarWnd;
    if (hWnd) PostMessage(hWnd, g_msgAction, kActOpacity, 0);
}

bool IsCloakedWindow(HWND hWnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

// Visible frame, without the invisible resize borders GetWindowRect includes.
bool GetVisibleFrame(HWND hWnd, RECT* rc) {
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, rc,
                                        sizeof(*rc)))) {
        return true;
    }
    return GetWindowRect(hWnd, rc);
}

bool IsOpacityCandidate(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || IsIconic(hWnd)) return false;

    LONG_PTR ex = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
    // Tool windows, click-through overlays, non-activatable popups.
    if (ex & (WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE)) {
        return false;
    }

    WCHAR cls[64];
    if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) return false;
    static const PCWSTR kIgnoredClasses[] = {
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Progman",
        L"WorkerW",
        L"Windows.UI.Core.CoreWindow",  // Start, Search, flyouts
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow",
        L"ForegroundStaging",
        L"MultitaskingViewFrame",
    };
    for (PCWSTR s : kIgnoredClasses) {
        if (_wcsicmp(cls, s) == 0) return false;
    }

    // Windows on other virtual desktops (and suspended UWP apps) are visible
    // but cloaked.
    return !IsCloakedWindow(hWnd);
}

bool RectsIntersect(const RECT& a, const RECT& b) {
    return a.left < b.right && a.right > b.left && a.top < b.bottom &&
           a.bottom > b.top;
}

bool RectCovers(const RECT& outer, const RECT& inner) {
    constexpr int tol = 2;
    return outer.left <= inner.left + tol && outer.top <= inner.top + tol &&
           outer.right >= inner.right - tol &&
           outer.bottom >= inner.bottom - tol;
}

struct TaskbarCalc {
    HWND hwnd;
    HMONITOR monitor;
    RECT monitorRect;
    RECT band;  // taskbar rect, expanded toward the screen by nearMargin
    bool opaque;
};

void ComputeOpacity() {
    std::vector<TaskbarCalc> taskbars;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid;
            WCHAR cls[32];
            if (!GetWindowThreadProcessId(hWnd, &pid) ||
                pid != GetCurrentProcessId() ||
                !GetClassName(hWnd, cls, ARRAYSIZE(cls)) ||
                (_wcsicmp(cls, L"Shell_TrayWnd") != 0 &&
                 _wcsicmp(cls, L"Shell_SecondaryTrayWnd") != 0)) {
                return TRUE;
            }

            TaskbarCalc t{};
            t.hwnd = hWnd;
            RECT rc;
            if (!GetWindowRect(hWnd, &rc)) return TRUE;
            t.monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFO mi{sizeof(mi)};
            if (!GetMonitorInfo(t.monitor, &mi)) return TRUE;
            t.monitorRect = mi.rcMonitor;

            UINT dpi = GetDpiForWindow(hWnd);
            int margin = MulDiv(g_settings.nearMargin, dpi ? dpi : 96, 96);
            t.band = rc;
            constexpr int tol = 4;
            if (abs(rc.bottom - mi.rcMonitor.bottom) <= tol) {
                t.band.top -= margin;  // bottom taskbar
            } else if (abs(rc.top - mi.rcMonitor.top) <= tol) {
                t.band.bottom += margin;  // top taskbar
            } else {
                t.band.top -= margin;
                t.band.bottom += margin;
            }
            reinterpret_cast<std::vector<TaskbarCalc>*>(lParam)->push_back(t);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&taskbars));

    if (!taskbars.empty()) {
        EnumWindows(
            [](HWND hWnd, LPARAM lParam) -> BOOL {
                auto& tbs = *reinterpret_cast<std::vector<TaskbarCalc>*>(lParam);
                if (!IsOpacityCandidate(hWnd)) return TRUE;

                RECT frame, wr;
                if (!GetVisibleFrame(hWnd, &frame) || !GetWindowRect(hWnd, &wr)) {
                    return TRUE;
                }
                if (frame.right - frame.left < 100 ||
                    frame.bottom - frame.top < 80) {
                    return TRUE;
                }
                HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);

                bool allOpaque = true;
                for (auto& t : tbs) {
                    if (!t.opaque) {
                        if ((mon == t.monitor && RectCovers(wr, t.monitorRect)) ||
                            RectsIntersect(frame, t.band)) {
                            t.opaque = true;
                        }
                    }
                    allOpaque = allOpaque && t.opaque;
                }
                return !allOpaque;  // stop early once every taskbar is opaque
            },
            reinterpret_cast<LPARAM>(&taskbars));
    }

    std::vector<TaskbarOpacityState> next;
    next.reserve(taskbars.size());
    for (const auto& t : taskbars) next.push_back({t.hwnd, t.opaque});
    PublishOpacity(std::move(next));
}

void CALLBACK OpacityTimerProc(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    g_opacityTimer = 0;
    if (!g_unloading) ComputeOpacity();
}

// Throttle: at most one recompute per kOpacityThrottleMs, so a window drag
// (dozens of location events per second) stays cheap.
void ScheduleOpacityCompute() {
    if (!g_opacityTimer && !g_unloading) {
        g_opacityTimer = SetTimer(nullptr, 0, kOpacityThrottleMs, OpacityTimerProc);
    }
}

void CALLBACK OpacityWinEventProc(HWINEVENTHOOK,
                                  DWORD event,
                                  HWND hWnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD,
                                  DWORD) {
    if (event != EVENT_SYSTEM_FOREGROUND) {
        // Only whole windows (not carets, cursors, controls...).
        if (!hWnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
        if (event == EVENT_OBJECT_LOCATIONCHANGE &&
            GetAncestor(hWnd, GA_ROOT) != hWnd) {
            return;
        }
    }
    ScheduleOpacityCompute();
}

DWORD WINAPI OpacityThreadProc(LPVOID readyEvent) {
    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    const struct {
        DWORD min, max;
    } kRanges[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},  // destroy, show, hide
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},  // desktop switches
    };
    HWINEVENTHOOK hooks[ARRAYSIZE(kRanges)]{};
    int installed = 0;
    for (size_t i = 0; i < ARRAYSIZE(kRanges); i++) {
        hooks[i] = SetWinEventHook(kRanges[i].min, kRanges[i].max, nullptr,
                                   OpacityWinEventProc, 0, 0,
                                   WINEVENT_OUTOFCONTEXT);
        if (hooks[i]) installed++;
    }
    Wh_Log(L"[opacity] %d/%d event hooks installed", installed,
           (int)ARRAYSIZE(kRanges));
    SetEvent((HANDLE)readyEvent);

    ComputeOpacity();

    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // Out-of-context hooks must be removed by the thread that set them.
    for (HWINEVENTHOOK h : hooks) {
        if (h) UnhookWinEvent(h);
    }
    if (g_opacityTimer) {
        KillTimer(nullptr, g_opacityTimer);
        g_opacityTimer = 0;
    }
    Wh_Log(L"[opacity] thread exit");
    return 0;
}

// ============================================================================
// Desktop state (worker thread)
// ============================================================================

constexpr WCHAR kExplorerKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer";
constexpr WCHAR kVdKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops";

DesktopState ReadDesktopState(HKEY key) {
    DesktopState s;
    if (key) {
        DWORD type = 0, size = 0;
        if (RegQueryValueEx(key, L"VirtualDesktopIDs", nullptr, &type, nullptr,
                            &size) == ERROR_SUCCESS &&
            type == REG_BINARY && size >= sizeof(GUID)) {
            std::vector<BYTE> buf(size);
            if (RegQueryValueEx(key, L"VirtualDesktopIDs", nullptr, &type,
                                buf.data(), &size) == ERROR_SUCCESS) {
                size_t n = size / sizeof(GUID);
                s.ids.resize(n);
                memcpy(s.ids.data(), buf.data(), n * sizeof(GUID));
            }
        }

        GUID cur{};
        DWORD curSize = sizeof(cur);
        bool haveCur =
            RegQueryValueEx(key, L"CurrentVirtualDesktop", nullptr, &type,
                            (BYTE*)&cur, &curSize) == ERROR_SUCCESS &&
            type == REG_BINARY && curSize == sizeof(GUID);

        s.current = -1;
        if (haveCur) {
            for (size_t i = 0; i < s.ids.size(); i++) {
                if (IsEqualGUID(s.ids[i], cur)) {
                    s.current = (int)i;
                    break;
                }
            }
        }
    }

    if (s.ids.empty()) {
        // Single desktop: Windows may not have written the IDs yet.
        s.count = 1;
        s.current = 0;
    } else {
        s.count = (int)s.ids.size();
    }
    return s;
}

void PublishState(const DesktopState& s, bool force) {
    bool changed;
    AcquireSRWLockExclusive(&g_stateLock);
    changed = !g_state.SameAs(s);
    if (changed) g_state = s;
    ReleaseSRWLockExclusive(&g_stateLock);

    if (changed || force) {
        Wh_Log(L"[state] count=%d current=%d", s.count, s.current + 1);
        HWND hWnd = g_hTaskbarWnd;
        if (hWnd) PostMessage(hWnd, g_msgAction, kActRefresh, 0);
    }
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    Wh_Log(L"[worker] start");
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    HANDLE regEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    HKEY vdKey = nullptr;      // VirtualDesktops key, when it exists
    HKEY parentKey = nullptr;  // Explorer key, watched until it exists
    bool armed = false;

    auto openKeys = [&]() {
        if (!vdKey &&
            RegOpenKeyEx(HKEY_CURRENT_USER, kVdKey, 0, KEY_READ | KEY_NOTIFY,
                         &vdKey) != ERROR_SUCCESS) {
            vdKey = nullptr;
        }
        if (vdKey && parentKey) {
            RegCloseKey(parentKey);
            parentKey = nullptr;
            armed = false;
        }
        if (!vdKey && !parentKey) {
            Wh_Log(L"[worker] VirtualDesktops key missing, watching parent");
            if (RegOpenKeyEx(HKEY_CURRENT_USER, kExplorerKey, 0, KEY_NOTIFY,
                             &parentKey) != ERROR_SUCCESS) {
                parentKey = nullptr;
            }
        }
    };

    openKeys();
    PublishState(ReadDesktopState(vdKey), true);

    for (;;) {
        if (!armed && regEvent) {
            HKEY watch = vdKey ? vdKey : parentKey;
            if (watch) {
                DWORD filter = vdKey ? (REG_NOTIFY_CHANGE_LAST_SET |
                                        REG_NOTIFY_CHANGE_NAME)
                                     : REG_NOTIFY_CHANGE_NAME;
                LSTATUS st = RegNotifyChangeKeyValue(
                    watch, FALSE, filter | REG_NOTIFY_THREAD_AGNOSTIC,
                    regEvent, TRUE);
                armed = st == ERROR_SUCCESS;
                if (!armed) {
                    Wh_Log(L"[worker] RegNotifyChangeKeyValue failed: %ld", st);
                }
            }
        }

        DWORD timeout = g_settings.pollIntervalMs > 0
                            ? (DWORD)g_settings.pollIntervalMs
                            : (armed ? INFINITE : 1000);
        HANDLE handles[] = {g_stopEvent, g_switchEvent, regEvent};
        DWORD r = WaitForMultipleObjects(regEvent ? 3 : 2, handles, FALSE,
                                         timeout);

        if (r == WAIT_OBJECT_0) {
            break;
        } else if (r == WAIT_OBJECT_0 + 1) {
            VdCommand c;
            while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0 &&
                   PopCommand(&c)) {
                ExecuteCommand(c);
            }
        } else if (r == WAIT_OBJECT_0 + 2) {
            armed = false;
            if (!vdKey) openKeys();
            PublishState(ReadDesktopState(vdKey), false);
        } else if (r == WAIT_TIMEOUT) {
            if (!vdKey) openKeys();
            PublishState(ReadDesktopState(vdKey), false);
        } else {
            Wh_Log(L"[worker] WaitForMultipleObjects: %u / %u", r,
                   GetLastError());
            if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) break;
        }
    }

    ReleaseVdmi();
    if (vdKey) RegCloseKey(vdKey);  // also cancels pending notification
    if (parentKey) RegCloseKey(parentKey);
    if (regEvent) CloseHandle(regEvent);
    if (SUCCEEDED(hrCom)) CoUninitialize();
    Wh_Log(L"[worker] exit");
    return 0;
}

// ============================================================================
// Taskbar XAML access (from taskbar-start-button-position by m417z)
// ============================================================================

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight prologue");
        }
    }

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) return nullptr;

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* site = taskBand;
    for (int i = 0; *(void**)site != CTaskBand_ITaskListWndSite_vftable; i++) {
        if (i == 20) return nullptr;
        site = (void**)site + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(site, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) return nullptr;

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* site = taskBand;
    for (int i = 0;
         *(void**)site != CSecondaryTaskBand_ITaskListWndSite_vftable; i++) {
        if (i == 20) return nullptr;
        site = (void**)site + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(site, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

// ============================================================================
// Pills UI (taskbar thread only)
// ============================================================================

struct PillRevokers {
    UIElement::Tapped_revoker tapped;
    UIElement::PointerEntered_revoker entered;
    UIElement::PointerExited_revoker exited;
};

struct PillHost {
    bool primary = false;
    // Taskbar window hosting this XAML tree; wheel messages arrive here.
    HWND hwnd = nullptr;
    bool wheelSubclassed = false;
    Controls::Grid rootGrid{nullptr};
    winrt::weak_ref<FrameworkElement> repeater;
    Thickness originalMargin{};
    bool marginApplied = false;

    // "afterStart" mode: the Start button's right margin is widened by the
    // pills' width, so the taskbar layout itself makes room (works with left
    // and centered alignment, and keeps item bounds/thumbnails correct).
    winrt::weak_ref<FrameworkElement> startButton;
    Thickness startOriginalMargin{};
    bool startMarginApplied = false;

    Controls::Border container{nullptr};
    Controls::StackPanel stack{nullptr};
    std::vector<Controls::Border> pills;
    std::vector<PillRevokers> pillRevokers;
    // Dots mode: per-dot GNOME "expansion" (0 = inactive, 1 = active) and
    // the storyboard animating towards it.
    struct DotState {
        double expansion = -1;  // -1 = not styled yet (no animation)
        Media::Animation::Storyboard storyboard{nullptr};
    };
    std::vector<DotState> dots;
    int builtCount = -1;

    // Dynamic opacity: the taskbar's BackgroundFill (or TaskbarBackground).
    winrt::weak_ref<FrameworkElement> bgTarget;
    IInspectable bgOriginalOpacity{nullptr};  // local value before we touched it
    bool bgOpacityApplied = false;
    bool bgMissingLogged = false;
    double bgOpacity = -1;
    Media::Animation::Storyboard bgStoryboard{nullptr};

    FrameworkElement::SizeChanged_revoker sizeChanged;
    FrameworkElement::ActualThemeChanged_revoker themeChanged;
    FrameworkElement::LayoutUpdated_revoker layoutUpdated;
    UIElement::PointerWheelChanged_revoker wheel;
    UIElement::RightTapped_revoker rightTapped;
    UIElement::ContextRequested_revoker contextRequested;
};

std::vector<std::unique_ptr<PillHost>> g_hosts;
int g_wheelAccum;
// Message time of the last wheel event handled via XAML, so the same notch
// isn't handled again if the message also bubbles up to the taskbar window.
LONG g_lastXamlWheelTime = -1;

LRESULT CALLBACK WheelSubclassProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

std::wstring PillLabel(int index) {
    return std::to_wstring(index + 1);
}

// Windows 11 UI font (the type ramp is defined for it); Segoe UI on older
// systems. Active label uses Semibold, the Fluent emphasis weight.
constexpr WCHAR kFontFamily[] = L"Segoe UI Variable Text, Segoe UI";
constexpr uint16_t kWeightRegular = 400;
constexpr uint16_t kWeightSemibold = 600;

// Container geometry. Its corner radius is derived from the pill radius so the
// rounded corners are concentric: outer = inner + padding + border.
constexpr double kContainerPadding = 2;
constexpr double kContainerBorder = 1;

double ContainerCornerRadius() {
    return g_settings.pillCornerRadius + kContainerPadding + kContainerBorder;
}

// ---- Dots mode: GNOME Shell 45+ workspace indicator ----------------------
// Values from gnome-shell js/ui/panel.js (WorkspaceDot / WorkspaceIndicators)
// and _panel.scss (.workspace-dot: 0.5 * icon size, panel spacing 5px).
// Every dot has the foreground color; inactive dots are shrunk and dimmed,
// and the active one is stretched into a capsule. Shapes, not ●/○ glyphs,
// so they're perfectly centered.
constexpr double kDotInactiveScale = 0.75;
constexpr double kDotInactiveOpacity = 0.50;
constexpr double kDotHoverOpacity = 0.80;  // not in GNOME (no per-dot hover)
constexpr double kDotSpacing = 5;

// GNOME: 8px dots with a 16px icon size; scaled from the font size here so
// the font size setting still sizes everything (12 -> 8).
double DotSize() {
    double d = g_settings.fontSize * 2.0 / 3.0;
    return d < 4 ? 4 : (double)(int)(d + 0.5);
}

double DotWidthMultiplier(int count) {
    if (g_settings.dotActiveWidth > 0) return g_settings.dotActiveWidth / 100.0;
    // GNOME's widths, by number of desktops.
    if (count <= 2) return 3.625;
    if (count <= 5) return 3.25;
    return 2.75;
}

// Each dot gets an invisible hit target split evenly from the GNOME gap.
double DotPadX() { return kDotSpacing / 2; }

// Total width of the dots row. Constant during a switch animation (one dot
// shrinks while the other grows), so pinning the stack to it keeps the
// container, and therefore the taskbar icons next to it, from jittering.
double DotsRowWidth(int count) {
    if (count <= 0) return 0;
    double d = DotSize();
    return count * (d + 2 * DotPadX()) + d * (DotWidthMultiplier(count) - 1);
}

void StopDotAnimation(PillHost::DotState& ds) {
    if (ds.storyboard) {
        ds.storyboard.Stop();
        ds.storyboard = nullptr;
    }
}

void StyleDot(PillHost& h, int index, bool active, bool hovered, bool animate) {
    auto pill = h.pills[index];
    auto dot = pill.Child().try_as<Controls::Border>();
    if (!dot) return;
    auto scale = dot.RenderTransform().try_as<Media::ScaleTransform>();
    if (!scale) return;
    auto& ds = h.dots[index];

    Palette p = GetPalette(pill.ActualTheme());
    dot.Background(Brush(p.activeFg));

    double e = active ? 1.0 : 0.0;
    double d = DotSize();
    double width = d * (1 + (DotWidthMultiplier(h.builtCount) - 1) * e);
    double s = kDotInactiveScale + (1 - kDotInactiveScale) * e;
    double opacity = active    ? 1.0
                     : hovered ? kDotHoverOpacity
                               : kDotInactiveOpacity;

    bool expansionChanged = ds.expansion != e;
    bool runAnim = animate && expansionChanged && ds.expansion >= 0 &&
                   g_settings.dotAnimMs > 0;
    ds.expansion = e;

    if (!expansionChanged) {
        // Hover only. A running switch animation overrides this until it
        // ends (FillBehavior Stop), then the base value shows.
        dot.Opacity(opacity);
        return;
    }

    // Current (possibly mid-animation) values, read before stopping.
    double fromW = dot.Width();
    double fromS = scale.ScaleX();
    double fromO = dot.Opacity();
    StopDotAnimation(ds);

    // Base values; the animation runs on top of them.
    dot.Width(width);
    scale.ScaleX(s);
    scale.ScaleY(s);
    dot.Opacity(opacity);
    if (!runAnim) return;

    namespace Anim = Media::Animation;
    auto duration =
        DurationHelper::FromTimeSpan(std::chrono::milliseconds(g_settings.dotAnimMs));
    Anim::CubicEase ease;
    ease.EasingMode(Anim::EasingMode::EaseOut);

    Anim::Storyboard sb;
    sb.FillBehavior(Anim::FillBehavior::Stop);
    auto add = [&](DependencyObject const& target, PCWSTR prop, double from,
                   double to, bool dependent) {
        Anim::DoubleAnimation a;
        a.From(from);
        a.To(to);
        a.Duration(duration);
        a.EasingFunction(ease);
        a.EnableDependentAnimation(dependent);  // Width affects layout
        Anim::Storyboard::SetTarget(a, target);
        Anim::Storyboard::SetTargetProperty(a, prop);
        sb.Children().Append(a);
    };
    add(dot, L"Width", fromW, width, true);
    add(scale, L"ScaleX", fromS, s, false);
    add(scale, L"ScaleY", fromS, s, false);
    add(dot, L"Opacity", fromO, opacity, false);
    sb.Begin();
    ds.storyboard = sb;
}

void StylePill(PillHost& h, int index, int current, bool hovered, bool animate) {
    if (index < 0 || index >= (int)h.pills.size()) return;
    bool active = index == current;

    if (g_settings.dots) {
        StyleDot(h, index, active, hovered, animate);
        return;
    }

    auto pill = h.pills[index];
    Palette p = GetPalette(pill.ActualTheme());
    winrt::Windows::UI::Color transparent{0, 0, 0, 0};
    pill.Background(Brush(active    ? p.activeBg
                          : hovered ? p.hoverBg
                                    : transparent));

    auto text = pill.Child().try_as<Controls::TextBlock>();
    if (text) {
        std::wstring label = PillLabel(index);
        if (text.Text() != label) text.Text(label);
        text.Foreground(Brush(active ? p.activeFg : p.inactiveFg));
        text.FontWeight(winrt::Windows::UI::Text::FontWeight{
            active && g_settings.boldActive ? kWeightSemibold
                                            : kWeightRegular});
    }
}

void UpdateRepeaterMargin(PillHost& h) {
    auto rep = h.repeater.get();
    if (!rep || !h.container) return;
    double w = h.container.ActualWidth();
    if (w <= 0) return;

    Thickness m = h.originalMargin;
    m.Left += g_settings.marginLeft + w + g_settings.gapAfter;
    Thickness cur = rep.Margin();
    if (cur.Left != m.Left || cur.Top != m.Top || cur.Right != m.Right ||
        cur.Bottom != m.Bottom) {
        Wh_Log(L"[ui] %s taskbar: pills width %.1f, repeater left margin "
               L"%.1f -> %.1f",
               h.primary ? L"primary" : L"secondary", w, cur.Left, m.Left);
        rep.Margin(m);
    }
    h.marginApplied = true;
}

bool ThicknessEq(Thickness const& a, Thickness const& b) {
    auto eq = [](double x, double y) { return x - y < 0.5 && y - x < 0.5; };
    return eq(a.Left, b.Left) && eq(a.Top, b.Top) && eq(a.Right, b.Right) &&
           eq(a.Bottom, b.Bottom);
}

FrameworkElement FindStartButton(FrameworkElement repeater) {
    return EnumChildElements(repeater, [](FrameworkElement c) {
        return winrt::get_class_name(c) == L"Taskbar.ExperienceToggleButton" &&
               Automation::AutomationProperties::GetAutomationId(c) ==
                   L"StartButton";
    });
}

// Runs on every layout pass (LayoutUpdated); idempotent so it settles after
// one extra pass.
void UpdateAfterStartLayout(PillHost& h) {
    auto rep = h.repeater.get();
    if (!rep || !h.container || !h.rootGrid) return;

    auto start = h.startButton.get();
    if (!start || !Media::VisualTreeHelper::GetParent(start)) {
        // First time, or the repeater recycled the element.
        start = FindStartButton(rep);
        if (!start) return;
        h.startButton = winrt::make_weak(start);
        h.startOriginalMargin = start.Margin();
        h.startMarginApplied = false;
        Wh_Log(L"[ui] Found Start button (margin right %.1f)",
               h.startOriginalMargin.Right);
    }

    double w = h.container.ActualWidth();
    if (w <= 0) return;

    Thickness m = h.startOriginalMargin;
    m.Right += g_settings.marginLeft + w + g_settings.gapAfter;
    if (!ThicknessEq(start.Margin(), m)) {
        Wh_Log(L"[ui] %s taskbar: pills width %.1f, Start margin right -> %.1f",
               h.primary ? L"primary" : L"secondary", w, m.Right);
        start.Margin(m);
    }
    h.startMarginApplied = true;

    // Place the pills right after the Start button's own (original) extent.
    auto pt = start.TransformToVisual(h.rootGrid)
                  .TransformPoint(winrt::Windows::Foundation::Point{0, 0});
    double x = pt.X + start.ActualWidth() + h.startOriginalMargin.Right +
               g_settings.marginLeft;
    Thickness cm{x, 0, 0, 0};
    if (!ThicknessEq(h.container.Margin(), cm)) h.container.Margin(cm);
    if (h.container.Opacity() != 1) h.container.Opacity(1);
}

void UpdatePosition(PillHost& h) {
    if (g_unloading) return;
    try {
        if (g_settings.afterStart) {
            UpdateAfterStartLayout(h);
        } else {
            UpdateRepeaterMargin(h);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"[ui] UpdatePosition error 0x%08X", ex.code().value);
    }
}

void RebuildPills(PillHost& h, const DesktopState& s) {
    h.pillRevokers.clear();  // revoke before releasing elements
    for (auto& ds : h.dots) StopDotAnimation(ds);
    h.dots.clear();
    h.pills.clear();
    h.stack.Children().Clear();

    if (g_settings.dots) {
        h.dots.resize(s.count);
        h.stack.Width(DotsRowWidth(s.count));
    }

    for (int i = 0; i < s.count; i++) {
        UIElement child{nullptr};
        if (g_settings.dots) {
            double d = DotSize();
            Controls::Border dot;
            dot.Width(d);
            dot.Height(d);
            dot.CornerRadius(CornerRadius{d / 2, d / 2, d / 2, d / 2});
            dot.HorizontalAlignment(HorizontalAlignment::Center);
            dot.VerticalAlignment(VerticalAlignment::Center);
            dot.RenderTransform(Media::ScaleTransform());
            dot.RenderTransformOrigin(winrt::Windows::Foundation::Point{0.5f, 0.5f});
            dot.IsHitTestVisible(false);
            child = dot;
        } else {
            Controls::TextBlock text;
            text.FontFamily(Media::FontFamily(kFontFamily));
            text.FontSize(g_settings.fontSize);
            text.TextAlignment(TextAlignment::Center);
            text.HorizontalAlignment(HorizontalAlignment::Center);
            text.VerticalAlignment(VerticalAlignment::Center);
            text.IsHitTestVisible(false);
            child = text;
        }

        Controls::Border pill;
        pill.Height(g_settings.pillHeight);
        if (g_settings.dots) {
            // Invisible hit target around the dot; the padding forms GNOME's
            // 5px gap. Non-null background so the whole slot is clickable.
            double padX = DotPadX();
            pill.Padding(Thickness{padX, 0, padX, 0});
            pill.Background(Brush({0, 0, 0, 0}));
        } else {
            double padX = g_settings.pillPaddingX;
            pill.MinWidth(g_settings.pillMinWidth);
            pill.Padding(Thickness{padX, 0, padX, 0});
            double r = g_settings.pillCornerRadius;
            pill.CornerRadius(CornerRadius{r, r, r, r});
        }
        pill.VerticalAlignment(VerticalAlignment::Center);
        pill.Child(child);
        Automation::AutomationProperties::SetName(
            pill, L"Desktop " + std::to_wstring(i + 1));

        PillHost* hp = &h;  // revokers live in h, so h outlives the handlers
        PillRevokers rv;
        rv.tapped = pill.Tapped(
            winrt::auto_revoke,
            [i](IInspectable const&, Input::TappedRoutedEventArgs const& e) {
                e.Handled(true);
                RequestSwitch(i);
            });
        rv.entered = pill.PointerEntered(
            winrt::auto_revoke,
            [hp, i](IInspectable const&, Input::PointerRoutedEventArgs const&) {
                StylePill(*hp, i, GetStateSnapshot().current, true, false);
            });
        rv.exited = pill.PointerExited(
            winrt::auto_revoke,
            [hp, i](IInspectable const&, Input::PointerRoutedEventArgs const&) {
                StylePill(*hp, i, GetStateSnapshot().current, false, false);
            });

        h.stack.Children().Append(pill);
        h.pills.push_back(pill);
        h.pillRevokers.push_back(std::move(rv));
    }

    h.builtCount = s.count;
    Wh_Log(L"[ui] Built %d pills (%s taskbar)", s.count,
           h.primary ? L"primary" : L"secondary");
}

FrameworkElement FindDescendantByName(FrameworkElement element,
                                      PCWSTR name,
                                      int depth) {
    if (depth < 0) return nullptr;
    FrameworkElement found{nullptr};
    EnumChildElements(element, [&](FrameworkElement c) {
        if (c.Name() == name) {
            found = c;
        } else {
            found = FindDescendantByName(c, name, depth - 1);
        }
        return (bool)found;
    });
    return found;
}

// Taskbar.TaskbarFrame > RootGrid > Taskbar.TaskbarBackground > Grid >
// Rectangle#BackgroundFill. Fading only the fill keeps the top stroke, icons
// and pills intact; falls back to the whole TaskbarBackground.
FrameworkElement FindBackgroundElement(Controls::Grid const& rootGrid) {
    auto bg = FindChildByClassName(rootGrid, L"Taskbar.TaskbarBackground");
    if (!bg) return nullptr;
    if (auto fill = FindDescendantByName(bg, L"BackgroundFill", 4)) return fill;
    return bg;
}

void StopBackgroundAnimation(PillHost& h) {
    if (h.bgStoryboard) {
        h.bgStoryboard.Stop();
        h.bgStoryboard = nullptr;
    }
}

void ApplyBackgroundOpacity(PillHost& h, bool animate) {
    if (!g_settings.dynamicOpacity || g_unloading || !h.rootGrid) return;

    bool opaque;
    if (!LookupOpaque(h.hwnd, &opaque)) return;  // not computed yet
    double target =
        (opaque ? g_settings.opacityNearWindow : g_settings.opacityIdle) / 100.0;

    auto el = h.bgTarget.get();
    if (!el || !Media::VisualTreeHelper::GetParent(el)) {
        // First time, or the taskbar re-created its background.
        StopBackgroundAnimation(h);
        el = FindBackgroundElement(h.rootGrid);
        if (!el) {
            if (!h.bgMissingLogged) {
                Wh_Log(L"[opacity] TaskbarBackground not found");
                h.bgMissingLogged = true;
            }
            return;
        }
        Wh_Log(L"[opacity] Using %s (%s taskbar)", el.Name().c_str(),
               h.primary ? L"primary" : L"secondary");
        h.bgTarget = winrt::make_weak(el);
        h.bgOriginalOpacity = el.ReadLocalValue(UIElement::OpacityProperty());
        h.bgOpacityApplied = true;
        h.bgOpacity = -1;
        animate = false;
    }

    if (h.bgOpacity == target) return;

    double from = el.Opacity();  // current animated value, if mid-fade
    StopBackgroundAnimation(h);
    el.Opacity(target);  // base value; the animation runs on top of it

    if (animate && g_settings.opacityFadeMs > 0 && from != target) {
        Media::Animation::DoubleAnimation anim;
        anim.From(from);
        anim.To(target);
        anim.Duration(DurationHelper::FromTimeSpan(
            std::chrono::milliseconds(g_settings.opacityFadeMs)));
        Media::Animation::QuadraticEase ease;
        ease.EasingMode(Media::Animation::EasingMode::EaseOut);
        anim.EasingFunction(ease);
        Media::Animation::Storyboard::SetTarget(anim, el);
        Media::Animation::Storyboard::SetTargetProperty(anim, L"Opacity");

        Media::Animation::Storyboard sb;
        sb.Children().Append(anim);
        sb.Begin();
        h.bgStoryboard = sb;
    }
    h.bgOpacity = target;
}

void RestoreBackgroundOpacity(PillHost& h) {
    StopBackgroundAnimation(h);
    if (!h.bgOpacityApplied) return;
    h.bgOpacityApplied = false;
    if (auto el = h.bgTarget.get()) {
        if (!h.bgOriginalOpacity ||
            h.bgOriginalOpacity == DependencyProperty::UnsetValue()) {
            el.ClearValue(UIElement::OpacityProperty());
        } else {
            el.SetValue(UIElement::OpacityProperty(), h.bgOriginalOpacity);
        }
        Wh_Log(L"[opacity] Restored taskbar background opacity");
    }
    h.bgTarget = nullptr;
    h.bgOriginalOpacity = nullptr;
}

// animate: desktop switches animate (dots mode); theme changes and the first
// build apply instantly.
void RefreshHost(PillHost& h, bool animate = false) {
    if (!h.container) return;
    DesktopState s = GetStateSnapshot();
    if (h.builtCount != s.count) RebuildPills(h, s);

    Palette p = GetPalette(h.container.ActualTheme());
    h.container.BorderBrush(Brush(p.border));

    for (int i = 0; i < (int)h.pills.size(); i++) {
        StylePill(h, i, s.current, false, animate);
    }

    ApplyBackgroundOpacity(h, false);
}

void TeardownHost(PillHost& h, bool restoreMargin) {
    // Revoke every delegate (their code lives in this DLL) before dropping
    // references to the elements.
    h.sizeChanged.revoke();
    h.layoutUpdated.revoke();
    h.themeChanged.revoke();
    h.wheel.revoke();
    h.rightTapped.revoke();
    h.contextRequested.revoke();
    h.pillRevokers.clear();
    for (auto& ds : h.dots) StopDotAnimation(ds);
    h.dots.clear();

    if (h.wheelSubclassed) {
        if (IsWindow(h.hwnd)) RemoveWindowSubclass(h.hwnd, WheelSubclassProc, 0);
        h.wheelSubclassed = false;
    }

    try {
        if (h.stack) h.stack.Children().Clear();

        if (h.rootGrid && h.container) {
            uint32_t idx;
            if (h.rootGrid.Children().IndexOf(h.container, idx)) {
                h.rootGrid.Children().RemoveAt(idx);
            }
        }

        if (restoreMargin) RestoreBackgroundOpacity(h);

        if (restoreMargin && h.startMarginApplied) {
            if (auto start = h.startButton.get()) {
                start.Margin(h.startOriginalMargin);
                Wh_Log(L"[ui] Restored Start button margin (right %.1f)",
                       h.startOriginalMargin.Right);
            }
        }

        if (restoreMargin && h.marginApplied) {
            if (auto rep = h.repeater.get()) {
                rep.Margin(h.originalMargin);
                Wh_Log(L"[ui] Restored repeater margin (left %.1f)",
                       h.originalMargin.Left);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"[ui] Teardown error 0x%08X: %s", ex.code().value,
               ex.message().c_str());
    }

    h.pills.clear();
    h.stack = nullptr;
    h.container = nullptr;
    h.rootGrid = nullptr;
    h.repeater = nullptr;
}

void HandleWheelDelta(int delta) {
    g_wheelAccum += delta;
    int steps = g_wheelAccum / WHEEL_DELTA;
    if (steps == 0) return;
    g_wheelAccum -= steps * WHEEL_DELTA;

    DesktopState s = GetStateSnapshot();
    if (s.count <= 1) return;
    int cur = s.current < 0 ? 0 : s.current;
    // Wheel up (positive) = previous desktop.
    int target = cur - steps;
    if (g_settings.wheelWrap) {
        target = ((target % s.count) + s.count) % s.count;
    } else {
        target = target < 0 ? 0 : (target >= s.count ? s.count - 1 : target);
    }
    if (target != cur) RequestSwitch(target);
}

// XAML path (fires only if the taskbar routes wheel input to XAML).
void OnWheel(IInspectable const& sender,
             Input::PointerRoutedEventArgs const& e) {
    if (!g_settings.mouseWheel) return;
    auto el = sender.try_as<UIElement>();
    if (!el) return;
    auto props = e.GetCurrentPoint(el).Properties();
    if (props.IsHorizontalMouseWheel()) return;
    e.Handled(true);
    g_lastXamlWheelTime = GetMessageTime();
    HandleWheelDelta(props.MouseWheelDelta());
}

// Opens Task View (the virtual desktops overview) by injecting Win+Tab.
// Both the XAML RightTapped path and the Win32 WM_CONTEXTMENU path may fire
// for the same click, so ignore repeats within a short window.
void OpenTaskView() {
    static DWORD lastTick;
    DWORD now = GetTickCount();
    if (lastTick && now - lastTick < 500) return;
    lastTick = now;
    Wh_Log(L"[ui] Opening Task View");
    INPUT in[4] = {};
    for (auto& i : in) i.type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_LWIN;
    in[1].ki.wVk = VK_TAB;
    in[2].ki.wVk = VK_TAB;
    in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].ki.wVk = VK_LWIN;
    in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    if (SendInput(4, in, sizeof(INPUT)) != 4) {
        Wh_Log(L"[ui] SendInput (Win+Tab) failed: %u", GetLastError());
    }
}

// Is the screen point (physical pixels) over this host's pills container?
bool IsOverPills(PillHost& h, POINT screenPt) {
    if (!h.container || !h.hwnd) return false;
    auto xamlRoot = h.container.XamlRoot();
    if (!xamlRoot) return false;
    double scale = xamlRoot.RasterizationScale();
    if (scale <= 0) scale = 1;

    POINT pt = screenPt;
    if (!ScreenToClient(h.hwnd, &pt)) return false;
    double x = pt.x / scale, y = pt.y / scale;

    auto origin = h.container.TransformToVisual(nullptr).TransformPoint(
        winrt::Windows::Foundation::Point{0, 0});
    // Accept the full taskbar height over the pills' horizontal extent, so the
    // wheel works anywhere in that column of the taskbar.
    double w = h.container.ActualWidth();
    return x >= origin.X && x < origin.X + w && y >= 0;
}

// Is the screen point (physical pixels) inside the element's bounds?
bool IsOverElement(FrameworkElement const& el, HWND hwnd, POINT screenPt) {
    auto xamlRoot = el.XamlRoot();
    if (!xamlRoot) return false;
    double scale = xamlRoot.RasterizationScale();
    if (scale <= 0) scale = 1;

    POINT pt = screenPt;
    if (!ScreenToClient(hwnd, &pt)) return false;
    double x = pt.x / scale, y = pt.y / scale;

    auto origin = el.TransformToVisual(nullptr).TransformPoint(
        winrt::Windows::Foundation::Point{0, 0});
    return x >= origin.X && x < origin.X + el.ActualWidth() &&
           y >= origin.Y && y < origin.Y + el.ActualHeight();
}

// "Anywhere on the taskbar" mode: everything except the system tray, so the
// tray keeps its own wheel behaviour (e.g. volume on the speaker icon).
bool IsOverSystemTray(PillHost& h, POINT screenPt) {
    auto xamlRoot = h.rootGrid.XamlRoot();
    if (!xamlRoot) return false;
    if (auto content = xamlRoot.Content().try_as<FrameworkElement>()) {
        if (auto tray = FindSelfOrDescendantByClassName(
                content, L"SystemTray.SystemTrayFrame", 6)) {
            return IsOverElement(tray, h.hwnd, screenPt);
        }
    }
    // 26300+: the tray isn't in the taskbar's XAML tree. On the primary
    // taskbar, the legacy TrayNotifyWnd child still covers the tray area.
    if (HWND tray = FindWindowEx(h.hwnd, nullptr, L"TrayNotifyWnd", nullptr)) {
        RECT rc;
        if (IsWindowVisible(tray) && GetWindowRect(tray, &rc) &&
            PtInRect(&rc, screenPt)) {
            return true;
        }
    }
    return false;
}

bool IsOverTaskbarArea(PillHost& h, POINT screenPt) {
    if (!h.rootGrid) return false;
    return !IsOverSystemTray(h, screenPt);
}

// Win32 path: on the Windows 11 taskbar, WM_MOUSEWHEEL is delivered to the
// taskbar window rather than to XAML, so PointerWheelChanged never fires.
LRESULT CALLBACK WheelSubclassProc(HWND hWnd,
                                   UINT uMsg,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   UINT_PTR,
                                   DWORD_PTR) {
    if (uMsg == g_msgWheelQuery && g_msgWheelQuery) {
        if (g_unloading || !g_settings.mouseWheel) return 0;
        try {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            for (auto& h : g_hosts) {
                if (h->hwnd != hWnd || !IsOverTaskbarArea(*h, pt)) continue;
                HandleWheelDelta((int)wParam);
                return 1;
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"[ui] Wheel query error 0x%08X", ex.code().value);
        }
        return 0;
    }
    if (uMsg == WM_MOUSEWHEEL && g_settings.mouseWheel && !g_unloading) {
        try {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            for (auto& h : g_hosts) {
                if (h->hwnd != hWnd) continue;
                // With the mouse hook active it handles the whole taskbar,
                // so only the pills column is left for this path.
                bool over = g_settings.wheelWholeTaskbar && !g_mouseHookActive
                                ? IsOverTaskbarArea(*h, pt)
                                : IsOverPills(*h, pt);
                if (!over) continue;
                if (GetMessageTime() != g_lastXamlWheelTime) {
                    HandleWheelDelta(GET_WHEEL_DELTA_WPARAM(wParam));
                }
                return 0;
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"[ui] Wheel error 0x%08X", ex.code().value);
        }
    } else if (uMsg == WM_CONTEXTMENU && g_settings.rightClickTaskView &&
               !g_unloading && lParam != -1) {
        // Right-click over the pills: Task View instead of the taskbar menu.
        try {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            for (auto& h : g_hosts) {
                if (h->hwnd != hWnd || !IsOverPills(*h, pt)) continue;
                OpenTaskView();
                return 0;
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"[ui] Context menu error 0x%08X", ex.code().value);
        }
    } else if (uMsg == WM_NCDESTROY) {
        RemoveWindowSubclass(hWnd, WheelSubclassProc, 0);
        for (auto& h : g_hosts) {
            if (h->hwnd == hWnd) h->wheelSubclassed = false;
        }
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

bool InjectIntoXamlRoot(XamlRoot xamlRoot, bool primary, HWND hWnd) {
    auto content = xamlRoot.Content().try_as<FrameworkElement>();
    if (!content) return false;

    FrameworkElement frame =
        FindSelfOrDescendantByClassName(content, L"Taskbar.TaskbarFrame", 6);
    if (!frame) {
        Wh_Log(L"[ui] TaskbarFrame not found. Visual tree:");
        LogVisualTree(content, 4);
        return false;
    }
    auto rootGrid = FindChildByName(frame, L"RootGrid").try_as<Controls::Grid>();
    if (!rootGrid) {
        Wh_Log(L"[ui] RootGrid not found");
        return false;
    }
    FrameworkElement repeater = FindChildByName(rootGrid, L"TaskbarFrameRepeater");
    if (!repeater) {
        Wh_Log(L"[ui] TaskbarFrameRepeater not found");
        return false;
    }

    // Already ours?
    // Don't touch elements here: rescans are triggered by layout passes, and
    // state updates arrive via kActRefresh.
    for (auto& h : g_hosts) {
        if (h->rootGrid == rootGrid) return true;
    }

    // A leftover panel we don't own (shouldn't happen) -> remove it.
    if (auto stale = FindChildByName(rootGrid, kPanelName)) {
        Wh_Log(L"[ui] Removing stale pills panel");
        uint32_t idx;
        if (rootGrid.Children().IndexOf(stale, idx)) {
            rootGrid.Children().RemoveAt(idx);
        }
    }

    Wh_Log(L"[ui] Injecting into %s taskbar (RootGrid rows=%d cols=%d, "
           L"repeater margin left=%.1f)",
           primary ? L"primary" : L"secondary",
           (int)rootGrid.RowDefinitions().Size(),
           (int)rootGrid.ColumnDefinitions().Size(), repeater.Margin().Left);

    auto h = std::make_unique<PillHost>();
    h->primary = primary;
    h->rootGrid = rootGrid;
    h->repeater = winrt::make_weak(repeater);
    h->originalMargin = repeater.Margin();

    h->stack = Controls::StackPanel();
    h->stack.Orientation(Controls::Orientation::Horizontal);
    // Dots: the gap is built into each dot's hit target (see DotPadX).
    h->stack.Spacing(g_settings.dots ? 0 : g_settings.spacing);
    h->stack.VerticalAlignment(VerticalAlignment::Center);

    h->container = Controls::Border();
    h->container.Name(kPanelName);
    // Non-null background so the gaps are hit-testable for the wheel.
    h->container.Background(Brush({0, 0, 0, 0}));
    double bw = g_settings.showContainer ? kContainerBorder : 0;
    double pad = g_settings.showContainer ? kContainerPadding : 0;
    h->container.BorderThickness(Thickness{bw, bw, bw, bw});
    double cr = ContainerCornerRadius();
    h->container.CornerRadius(CornerRadius{cr, cr, cr, cr});
    h->container.Padding(Thickness{pad, pad, pad, pad});
    h->container.HorizontalAlignment(HorizontalAlignment::Left);
    h->container.VerticalAlignment(VerticalAlignment::Center);
    // afterStart: real X is set by UpdateAfterStartLayout once Start is laid
    // out; hide until then to avoid a one-frame flash at x=0.
    h->container.Margin(Thickness{(double)g_settings.marginLeft, 0, 0, 0});
    if (g_settings.afterStart) h->container.Opacity(0);
    h->container.Child(h->stack);
    Automation::AutomationProperties::SetName(h->container, L"Virtual desktops");

    // Occupy the repeater's grid cell.
    Controls::Grid::SetRow(h->container, Controls::Grid::GetRow(repeater));
    Controls::Grid::SetRowSpan(h->container, Controls::Grid::GetRowSpan(repeater));
    Controls::Grid::SetColumn(h->container, Controls::Grid::GetColumn(repeater));
    Controls::Grid::SetColumnSpan(h->container,
                                  Controls::Grid::GetColumnSpan(repeater));

    PillHost* raw = h.get();
    h->sizeChanged = h->container.SizeChanged(
        winrt::auto_revoke,
        [raw](IInspectable const&, SizeChangedEventArgs const&) {
            UpdatePosition(*raw);
        });
    if (g_settings.afterStart) {
        // Follows the Start button when alignment / layout changes.
        h->layoutUpdated = h->container.LayoutUpdated(
            winrt::auto_revoke, [raw](IInspectable const&, IInspectable const&) {
                UpdatePosition(*raw);
            });
    }
    h->themeChanged = h->container.ActualThemeChanged(
        winrt::auto_revoke, [raw](FrameworkElement const&, IInspectable const&) {
            if (g_unloading) return;
            Wh_Log(L"[ui] Theme changed");
            RefreshHost(*raw);
        });
    h->wheel = h->container.PointerWheelChanged(winrt::auto_revoke, OnWheel);
    h->rightTapped = h->container.RightTapped(
        winrt::auto_revoke,
        [](IInspectable const&, Input::RightTappedRoutedEventArgs const& e) {
            if (!g_settings.rightClickTaskView || g_unloading) return;
            e.Handled(true);
            OpenTaskView();
        });
    // Keep the taskbar's own context menu from opening over the pills.
    h->contextRequested = h->container.ContextRequested(
        winrt::auto_revoke,
        [](UIElement const&, Input::ContextRequestedEventArgs const& e) {
            if (g_settings.rightClickTaskView && !g_unloading) e.Handled(true);
        });
    h->hwnd = hWnd;
    // We're on the taskbar thread here, so a plain subclass is fine.
    h->wheelSubclassed = SetWindowSubclass(hWnd, WheelSubclassProc, 0, 0);
    if (!h->wheelSubclassed) Wh_Log(L"[ui] Wheel subclass failed");

    rootGrid.Children().Append(h->container);
    RefreshHost(*h);
    g_hosts.push_back(std::move(h));
    return true;
}

void PruneHosts() {
    for (auto it = g_hosts.begin(); it != g_hosts.end();) {
        PillHost& h = **it;
        bool alive = h.container && h.repeater.get() &&
                     Media::VisualTreeHelper::GetParent(h.container);
        if (!alive) {
            Wh_Log(L"[ui] Pruning detached host (%s)",
                   h.primary ? L"primary" : L"secondary");
            TeardownHost(h, true);
            it = g_hosts.erase(it);
        } else {
            ++it;
        }
    }
}

void ApplyAll() {
    if (g_unloading) return;
    try {
        PruneHosts();

        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hWnd, LPARAM) -> BOOL {
                WCHAR cls[32];
                if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) return TRUE;

                bool primary = _wcsicmp(cls, L"Shell_TrayWnd") == 0;
                bool secondary = _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
                if (!primary && !(secondary && g_settings.secondaryTaskbars)) {
                    return TRUE;
                }

                XamlRoot root = primary ? GetTaskbarXamlRoot(hWnd)
                                        : GetSecondaryTaskbarXamlRoot(hWnd);
                if (!root) {
                    Wh_Log(L"[ui] XamlRoot not available yet for %s", cls);
                    return TRUE;
                }
                if (!InjectIntoXamlRoot(root, primary, hWnd)) {
                    Wh_Log(L"[ui] Injection failed for %s", cls);
                }
                return TRUE;
            },
            0);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"[ui] ApplyAll error 0x%08X: %s", ex.code().value,
               ex.message().c_str());
    }
}

void RefreshAll() {
    try {
        PruneHosts();
        for (auto& h : g_hosts) RefreshHost(*h, true);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"[ui] RefreshAll error 0x%08X: %s", ex.code().value,
               ex.message().c_str());
    }
}

void RemoveAll() {
    Wh_Log(L"[ui] Removing %d host(s)", (int)g_hosts.size());
    for (auto& h : g_hosts) TeardownHost(*h, true);
    g_hosts.clear();
}

// ============================================================================
// Taskbar window subclass: the only entry point onto the taskbar thread.
// Posted messages/timers die with the subclass, so nothing of ours can run
// after unload (unlike queued dispatcher lambdas).
// ============================================================================

LRESULT CALLBACK TaskbarSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     DWORD_PTR) {
    if (uMsg == g_msgAction && g_msgAction) {
        switch (wParam) {
            case kActApply:
                ApplyAll();
                break;
            case kActRefresh:
                if (!g_unloading) RefreshAll();
                break;
            case kActOpacity:
                if (!g_unloading) {
                    try {
                        for (auto& h : g_hosts) ApplyBackgroundOpacity(*h, true);
                    } catch (winrt::hresult_error const& ex) {
                        Wh_Log(L"[opacity] Apply error 0x%08X", ex.code().value);
                    }
                }
                break;
            case kActRemoveAll:
                KillTimer(hWnd, kApplyTimerId);
                g_applyTimerPending = false;
                RemoveAll();
                break;
        }
        return 0;
    }

    switch (uMsg) {
        case WM_TIMER:
            if (wParam == kApplyTimerId) {
                KillTimer(hWnd, kApplyTimerId);
                g_applyTimerPending = false;
                ApplyAll();
                return 0;
            }
            break;

        case WM_NCDESTROY:
            Wh_Log(L"[ui] Shell_TrayWnd destroyed");
            KillTimer(hWnd, kApplyTimerId);
            g_applyTimerPending = false;
            RemoveAll();
            g_hTaskbarWnd = nullptr;
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

bool EnsureTaskbarSubclass(HWND hWnd) {
    if (!hWnd) return false;
    if (g_hTaskbarWnd == hWnd && IsWindow(hWnd)) return true;

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, TaskbarSubclassProc,
                                                       0)) {
        Wh_Log(L"[ui] Subclassing Shell_TrayWnd failed");
        return false;
    }
    Wh_Log(L"[ui] Subclassed Shell_TrayWnd %p", hWnd);
    g_hTaskbarWnd = hWnd;
    return true;
}

// Called on the taskbar thread whenever the taskbar's item layout arranges.
// Debounced rescan: this is how new/re-created taskbars (monitor changes,
// explorer start) get their pills.
void OnTaskbarLayout() {
    if (g_unloading) return;

    HWND hWnd = g_hTaskbarWnd;
    if (!hWnd || !IsWindow(hWnd)) {
        hWnd = FindCurrentProcessTaskbarWnd();
        if (!hWnd ||
            GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId() ||
            !EnsureTaskbarSubclass(hWnd)) {
            return;
        }
    }

    if (!g_applyTimerPending &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        if (SetTimer(hWnd, kApplyTimerId, kApplyTimerDelayMs, nullptr)) {
            g_applyTimerPending = true;
        }
    }
}

// ============================================================================
// Hooks
// ============================================================================

using TaskbarCollapsibleLayout_ArrangeOverride_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* context,
                     winrt::Windows::Foundation::Size size,
                     winrt::Windows::Foundation::Size* resultSize);
TaskbarCollapsibleLayout_ArrangeOverride_t
    TaskbarCollapsibleLayout_ArrangeOverride_Original;
HRESULT WINAPI TaskbarCollapsibleLayout_ArrangeOverride_Hook(
    void* pThis,
    void* context,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    HRESULT ret = TaskbarCollapsibleLayout_ArrangeOverride_Original(
        pThis, context, size, resultSize);
    OnTaskbarLayout();
    return ret;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarCollapsibleLayout_ArrangeOverride_Original,
            TaskbarCollapsibleLayout_ArrangeOverride_Hook,
        },
    };

    return WindhawkUtils::HookSymbols(module, symbolHooks,
                                      ARRAYSIZE(symbolHooks));
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) module = GetModuleHandle(L"ExplorerExtensions.dll");
    return module;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR name) {
    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", name);
        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        } else {
            Wh_Log(L"Hooking Taskbar.View.dll failed: new taskbars won't get "
                   L"pills until the mod is toggled");
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_unloading) {
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
    }
    return module;
}

// ============================================================================
// Mod lifecycle
// ============================================================================

void LogBuild() {
    WCHAR build[32] = L"?";
    DWORD size = sizeof(build);
    DWORD ubr = 0, ubrSize = sizeof(ubr);
    RegGetValue(HKEY_LOCAL_MACHINE,
                L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                L"CurrentBuild", RRF_RT_REG_SZ, nullptr, build, &size);
    RegGetValue(HKEY_LOCAL_MACHINE,
                L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR",
                RRF_RT_REG_DWORD, nullptr, &ubr, &ubrSize);
    Wh_Log(L"Windows build %s.%u", build, ubr);
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LogBuild();
    LoadSettings();

    g_msgAction = RegisterWindowMessage(L"Windhawk_VDPills_" WH_MOD_ID);
    g_msgWheelQuery =
        RegisterWindowMessage(L"Windhawk_VDPills_Wheel_" WH_MOD_ID);
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_switchEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_msgAction || !g_stopEvent || !g_switchEvent) {
        Wh_Log(L"Init: failed to create message/events");
        return FALSE;
    }

    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"Init: taskbar.dll symbols not found, aborting");
        return FALSE;
    }

    if (HMODULE m = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(m)) {
            Wh_Log(L"Init: Taskbar.View.dll hook failed (new taskbars won't "
                   L"be detected automatically)");
        }
    } else {
        Wh_Log(L"Init: Taskbar.View.dll not loaded yet, waiting");
        HMODULE kb = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW =
            (LoadLibraryExW_t)GetProcAddress(kb, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_taskbarViewDllLoaded) {
        if (HMODULE m = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                if (HookTaskbarViewDllSymbols(m)) Wh_ApplyHookOperations();
            }
        }
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"Failed to start worker thread: %u", GetLastError());
    }

    if ((g_settings.hotkeys || WholeTaskbarWheel()) && g_workerThread) {
        HANDLE ready = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_hookThread = CreateThread(nullptr, 0, HookThreadProc, ready, 0,
                                    &g_hookThreadId);
        if (g_hookThread) {
            // Wait until its message queue exists (so WM_QUIT can't be lost).
            HANDLE wait[] = {ready, g_hookThread};
            WaitForMultipleObjects(2, wait, FALSE, INFINITE);
        } else {
            Wh_Log(L"Failed to start hook thread: %u", GetLastError());
        }
        if (ready) CloseHandle(ready);
    }

    if (g_settings.dynamicOpacity) {
        HANDLE ready = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_opacityThread = CreateThread(nullptr, 0, OpacityThreadProc, ready, 0,
                                       &g_opacityThreadId);
        if (g_opacityThread) {
            HANDLE wait[] = {ready, g_opacityThread};
            WaitForMultipleObjects(2, wait, FALSE, INFINITE);
        } else {
            Wh_Log(L"Failed to start opacity thread: %u", GetLastError());
        }
        if (ready) CloseHandle(ready);
    }

    HWND hWnd = FindCurrentProcessTaskbarWnd();
    if (hWnd) {
        if (EnsureTaskbarSubclass(hWnd)) {
            PostMessage(hWnd, g_msgAction, kActApply, 0);
        }
    } else {
        Wh_Log(L"Taskbar not created yet; will inject on first layout");
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;

    // 1. Stop the keyboard/mouse hook thread (it unhooks itself before exiting).
    if (g_hookThread) {
        PostThreadMessage(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }

    // 1b. Stop the opacity thread (it removes its WinEvent hooks itself).
    if (g_opacityThread) {
        PostThreadMessage(g_opacityThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_opacityThread, INFINITE);
        CloseHandle(g_opacityThread);
        g_opacityThread = nullptr;
    }

    // 2. Stop the worker and wait for it unconditionally: it only blocks on
    //    WaitForMultipleObjects or a COM call into the shell.
    if (g_workerThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    // 3. Remove UI on the taskbar thread (synchronous), then the subclass.
    HWND hWnd = g_hTaskbarWnd.exchange(nullptr);
    if (hWnd && IsWindow(hWnd)) {
        SendMessage(hWnd, g_msgAction, kActRemoveAll, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd,
                                                         TaskbarSubclassProc);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_switchEvent) {
        CloseHandle(g_switchEvent);
        g_switchEvent = nullptr;
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");
    // Full unload/reload: simplest way to rebuild every element cleanly.
    *bReload = TRUE;
    return TRUE;
}
