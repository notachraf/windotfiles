// ==WindhawkMod==
// @id              phone-link-flyout
// @name            Phone Link Flyout
// @description     Drag files onto a flyout above the Phone Link tray icon to send them to your phone
// @version         1.0.0
// @author          0Allu
// @github          https://github.com/0Allu
// @homepage        https://github.com/0Allu/phone-link-flyout
// @donateUrl       https://ko-fi.com/0allu
// @include         PhoneExperienceHost.exe
// @include         CrossDeviceShareHost.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lshcore -lshlwapi -lshell32 -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Phone Link Flyout

Send files to your phone by dragging them onto a flyout above the Phone Link
tray icon, like the Windows 11 quick settings.

**Requires [Phone Link](https://apps.microsoft.com/detail/9nmpj99vjbwv) with
a phone linked to it.** The mod changes Phone Link's own windows, so it does
nothing unless Phone Link is installed.

Click the Phone Link tray icon to open or close the flyout. It's Phone Link's
own **Send to phone** window, the one its jump list opens, so files dropped on
it are sent by Phone Link, to your phone.

Double-click the tray icon, or right-click it and choose **Open**, to open
Phone Link itself. Phone Link's window stays a normal window.

## Features

* Opens above the tray icon, sliding out from the taskbar and fading in
* Opens by itself when you hold dragged files over the tray icon
* Stays above other windows, and closes when you click somewhere else
* Keeps sending after it closes. Open it again to see how far along it is.
* Moves notifications out of the way while it's open
* Hidden from the taskbar and Alt+Tab

## Sending files

Drag files from File Explorer onto the Phone Link tray icon and hold them
there. The flyout opens: drop them on it.

You can also open the flyout first, then drag files in. It stays open while
you drag and after you drop, until you click somewhere else.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- trayClick: sendFiles
  $name: Clicking the tray icon
  $options:
  - sendFiles: Opens the send files flyout
  - phoneLink: Opens Phone Link
- openOnDragOver: true
  $name: Open when files are held over the tray icon
- closeWhenFocusIsLost: true
  $name: Close when focus is lost
  $description: Close the flyout when you click somewhere else.
- hideFromTaskbar: true
  $name: Hide from the taskbar and Alt+Tab
- moveNotifications: true
  $name: Move notifications out of the way
  $description: Applies to notifications that would cover the open flyout.
- animation: slideAndFade
  $name: Animation
  $description: Used when opening and closing. Turning off animation effects in Windows turns this off too.
  $options:
  - slideAndFade: Slide and fade
  - slide: Slide
  - off: "Off"
*/
// ==/WindhawkModSettings==

// The mod runs in two processes:
//
// * Phone Link (PhoneExperienceHost.exe), which owns the tray icon. A click
//   on it opens ms-phone:filetransfer, Phone Link's send files window,
//   instead of Phone Link's main window.
// * The Windows component Phone Link hands that window to
//   (CrossDeviceShareHost.exe), whose window becomes the flyout. Closing the
//   flyout hides the window, and later clicks show it again directly, which
//   is much quicker than opening it through Phone Link.
//
// The two find each other through window properties, which can be read from
// other processes. Phone Link's own windows are left as they are.

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <string>
#include <vector>

struct {
    bool trayClickSendsFiles;
    bool openOnDragOver;
    bool closeWhenFocusIsLost;
    bool hideFromTaskbar;
    bool moveNotifications;
    bool slide;
    bool fade;
} g_settings;

bool g_inPhoneLink;  // Else in the send files window's process.

// On the flyout, so Phone Link can find it.
constexpr WCHAR kFlyoutProp[] = L"Windhawk_PhoneLinkFlyout";
// On the flyout: when a click on the taskbar closed it.
constexpr WCHAR kClosedByTaskbarProp[] = L"Windhawk_PhoneLinkFlyout_ClosedByTaskbar";
// On Phone Link's tray icon window: where, and when, the flyout was last
// asked for. The window can take a while to appear.
constexpr WCHAR kAnchorProp[] = L"Windhawk_PhoneLinkFlyout_Anchor";
constexpr WCHAR kAnchorTimeProp[] = L"Windhawk_PhoneLinkFlyout_AnchorTime";
// On Phone Link's tray icon window: when the flyout stopped being wanted,
// as the click that asked for it turned out to start a double-click.
constexpr WCHAR kWithdrawnTimeProp[] = L"Windhawk_PhoneLinkFlyout_WithdrawnTime";
constexpr DWORD kAnchorLifetime = 5000;

UINT g_applyMessage;
UINT g_tickMessage;
UINT g_openMessage;
UINT g_closeMessage;  // wParam: 1 to hide at once, without closing.

std::atomic<HWND> g_window;

// Set while the flyout moves, so the frame thread sends a tick every frame.
HANDLE g_frameEvent;
HANDLE g_frameThread;
std::atomic<bool> g_stopFrameThread;
std::atomic<bool> g_tickPending;

// The rest is only used on the window's thread.
bool g_flyout;
bool g_addedToolWindow;
LONG_PTR g_removedBoxes;  // Title bar buttons taken away.
HWND g_taskbar;           // On the flyout's screen.
RECT g_restRect;          // Where the open flyout sits.
POINT g_slideDirection;   // Towards the taskbar.
int g_travel;             // How far the flyout slides to get behind the taskbar.
float g_offset;           // How far the flyout is from its resting place.
float g_motionFrom;
float g_opacity;
float g_opacityFrom;
ULONGLONG g_motionStart;  // 0 while the flyout isn't moving.
bool g_closing;
bool g_revealPending;
bool g_buttonDown;

// What the flyout was opened from, to place it again when its size changes.
struct {
    POINT point;
    bool fromTaskbar;
    HWND overflowMenu;
    HMONITOR monitor;
} g_place;

constexpr DWORD kClickWindow = 800;
constexpr UINT_PTR kRevealTimer = 0x504C464C;
constexpr UINT_PTR kClickTimer = 0x504C464D;
constexpr UINT_PTR kDragTimer = 0x504C464E;
// Time for the window to draw itself after being shown.
constexpr UINT kRevealDelay = 60;

ULONGLONG AnimationClock() {
    static const LONGLONG frequency = [] {
        LARGE_INTEGER value;
        QueryPerformanceFrequency(&value);
        return value.QuadPart;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<ULONGLONG>(counter.QuadPart / frequency * 1000000 +
                                  counter.QuadPart % frequency * 1000000 / frequency);
}

bool IsOwnWindow(HWND hWnd) {
    DWORD processId = 0;
    return hWnd && GetWindowThreadProcessId(hWnd, &processId) && processId == GetCurrentProcessId();
}

bool HasClass(HWND hWnd, PCWSTR name) {
    WCHAR className[64];
    return hWnd && GetClassNameW(hWnd, className, ARRAYSIZE(className)) && wcscmp(className, name) == 0;
}

// A top-level WinUI window of this process.
bool IsWinUIWindow(HWND hWnd) {
    return IsOwnWindow(hWnd) && HasClass(hWnd, L"WinUIDesktopWin32WindowClass") &&
           GetAncestor(hWnd, GA_PARENT) == GetDesktopWindow() && !GetWindow(hWnd, GW_OWNER);
}

bool RootHasClass(HWND hWnd, std::initializer_list<PCWSTR> classNames) {
    HWND root = hWnd ? GetAncestor(hWnd, GA_ROOT) : nullptr;
    WCHAR className[64];
    if (!root || !GetClassNameW(root, className, ARRAYSIZE(className))) return false;
    for (PCWSTR name : classNames) {
        if (wcscmp(className, name) == 0) return true;
    }
    return false;
}

bool IsOverflowMenu(HWND hWnd) {
    return RootHasClass(hWnd, {L"TopLevelWindowForOverflowXamlIsland", L"NotifyIconOverflowWindow"});
}

// The taskbar, or the tray overflow menu.
bool IsTaskbarWindow(HWND hWnd) {
    return RootHasClass(hWnd, {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) || IsOverflowMenu(hWnd);
}

// Dialogs and menus of the flyout's app belong to the flyout.
bool BelongsToFlyout(HWND hWnd, HWND flyout) {
    return hWnd && IsOwnWindow(hWnd) && GetAncestor(hWnd, GA_ROOTOWNER) == flyout;
}

HWND FindTaskbar(HMONITOR monitor) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST) == monitor) return taskbar;
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr))) {
        if (MonitorFromWindow(secondary, MONITOR_DEFAULTTONEAREST) == monitor) return secondary;
    }
    return taskbar;
}

bool CursorOverTaskbar() {
    POINT cursor;
    return GetCursorPos(&cursor) && IsTaskbarWindow(WindowFromPoint(cursor));
}

DWORD PropTime(HWND hWnd, PCWSTR name) {
    return static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(GetPropW(hWnd, name)));
}

// A tick count of 0 would read as no time.
void SetPropTime(HWND hWnd, PCWSTR name, DWORD time) {
    SetPropW(hWnd, name, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(time | 1)));
}

HWND FindTrayIconWindow() {
    return FindWindowW(L"YourPhoneTrayIconWindow", nullptr);
}

// Windows 11's entrance curve, cubic-bezier(0, 0, 0, 1). Its exit curve is
// the same motion run backwards.
float EntranceEase(float progress) {
    float t = std::cbrt(progress);
    return t * t * (3.0f - 2.0f * t);
}

// The tray overflow menu stays above the flyout until the pointer is well
// away from it, so a flyout opened from it goes above it. If the screen is
// too short for that, it goes beside it instead: along the taskbar, to the
// nearer side that has room.
void AvoidOverflowMenu(HWND menu, const RECT& work, int gap) {
    // The menu's window already has a margin around the menu.
    RECT avoid, overlap;
    if (!GetWindowRect(menu, &avoid) || !IntersectRect(&overlap, &g_restRect, &avoid)) return;

    int lift;
    if (g_slideDirection.y > 0) {
        lift = avoid.top - g_restRect.bottom;
    } else if (g_slideDirection.y < 0) {
        lift = avoid.bottom - g_restRect.top;
    } else if (g_slideDirection.x > 0) {
        lift = avoid.left - g_restRect.right;
    } else {
        lift = avoid.right - g_restRect.left;
    }
    RECT lifted = g_restRect;
    OffsetRect(&lifted, g_slideDirection.x ? lift : 0, g_slideDirection.y ? lift : 0);
    if (lifted.left >= work.left + gap && lifted.top >= work.top + gap &&
        lifted.right <= work.right - gap && lifted.bottom <= work.bottom - gap) {
        g_restRect = lifted;
        return;
    }

    bool horizontal = g_slideDirection.y != 0;
    LONG start = horizontal ? g_restRect.left : g_restRect.top;
    LONG size = horizontal ? g_restRect.right - g_restRect.left : g_restRect.bottom - g_restRect.top;
    LONG before = (horizontal ? avoid.left : avoid.top) - size;
    LONG after = horizontal ? avoid.right : avoid.bottom;
    bool beforeFits = before >= (horizontal ? work.left : work.top) + gap;
    bool afterFits = after + size <= (horizontal ? work.right : work.bottom) - gap;
    if (!beforeFits && !afterFits) return;
    LONG to = beforeFits && (!afterFits || start - before <= after - start) ? before : after;
    OffsetRect(&g_restRect, horizontal ? to - start : 0, horizontal ? 0 : to - start);
}

// Where the flyout was asked for: Phone Link's tray icon if it was clicked
// lately, or else wherever the pointer is.
void SamplePlacement() {
    POINT point{};
    GetCursorPos(&point);
    bool fromTray = false;
    if (HWND tray = FindTrayIconWindow()) {
        DWORD time = PropTime(tray, kAnchorTimeProp);
        if (time && GetTickCount() - time < kAnchorLifetime) {
            auto packed = reinterpret_cast<ULONG_PTR>(GetPropW(tray, kAnchorProp));
            point = {static_cast<INT32>(packed >> 32), static_cast<INT32>(packed & 0xFFFFFFFF)};
            fromTray = true;
        }
    }
    HWND pointed = WindowFromPoint(point);
    g_place.point = point;
    g_place.fromTaskbar = fromTray || IsTaskbarWindow(pointed);
    g_place.overflowMenu = IsOverflowMenu(pointed) ? GetAncestor(pointed, GA_ROOT) : nullptr;
    g_place.monitor = MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
}

// Places a flyout of the size the app wants, as far as the screen allows.
void LayoutFlyout(int width, int height) {
    g_taskbar = FindTaskbar(g_place.monitor);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    GetMonitorInfoW(g_place.monitor, &info);
    UINT dpiX = USER_DEFAULT_SCREEN_DPI, dpiY = USER_DEFAULT_SCREEN_DPI;
    GetDpiForMonitor(g_place.monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);

    const RECT& work = info.rcWork;
    const RECT& screen = info.rcMonitor;
    // Windows 11 flyouts keep the same gap from the taskbar as from the
    // screen's edge.
    int gap = MulDiv(12, dpiX, USER_DEFAULT_SCREEN_DPI);
    width = std::max(1, std::min<int>(width, work.right - work.left - 2 * gap));
    height = std::max(1, std::min<int>(height, work.bottom - work.top - 2 * gap));

    // The taskbar is where the work area stops short of the screen. An
    // auto-hiding taskbar is assumed to be at the bottom.
    if (work.top > screen.top) {
        g_slideDirection = {0, -1};
    } else if (work.left > screen.left) {
        g_slideDirection = {-1, 0};
    } else if (work.right < screen.right) {
        g_slideDirection = {1, 0};
    } else {
        g_slideDirection = {0, 1};
    }

    // Centered on the tray icon, or else at the tray's end of the taskbar.
    const POINT& point = g_place.point;
    int x, y;
    if (g_slideDirection.y) {
        x = g_place.fromTaskbar ? point.x - width / 2 : work.right - width - gap;
        y = g_slideDirection.y > 0 ? work.bottom - height - gap : work.top + gap;
    } else {
        x = g_slideDirection.x > 0 ? work.right - width - gap : work.left + gap;
        y = g_place.fromTaskbar ? point.y - height / 2 : work.bottom - height - gap;
    }
    x = std::clamp<int>(x, work.left + gap, std::max<int>(work.left + gap, work.right - width - gap));
    y = std::clamp<int>(y, work.top + gap, std::max<int>(work.top + gap, work.bottom - height - gap));
    g_restRect = {x, y, x + width, y + height};
    if (IsWindow(g_place.overflowMenu)) AvoidOverflowMenu(g_place.overflowMenu, work, gap);

    // Far enough to start out of sight behind the taskbar.
    if (g_slideDirection.y > 0) {
        g_travel = work.bottom - g_restRect.top;
    } else if (g_slideDirection.y < 0) {
        g_travel = g_restRect.bottom - work.top;
    } else if (g_slideDirection.x > 0) {
        g_travel = work.right - g_restRect.left;
    } else {
        g_travel = g_restRect.right - work.left;
    }
}

POINT FlyoutPosition() {
    int shift = static_cast<int>(std::lround(g_offset));
    return {g_restRect.left + g_slideDirection.x * shift, g_restRect.top + g_slideDirection.y * shift};
}

void MoveFlyout(HWND hWnd) {
    POINT position = FlyoutPosition();
    SetWindowPos(hWnd, nullptr, position.x, position.y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
}

// Waits for each frame of the compositor here rather than on the window's
// thread, which the app needs to draw while the flyout moves.
DWORD WINAPI FrameThread(LPVOID) {
    while (WaitForSingleObject(g_frameEvent, INFINITE) == WAIT_OBJECT_0 && !g_stopFrameThread) {
        if (FAILED(DwmFlush())) Sleep(10);
        HWND hWnd = g_window;
        if (hWnd && !g_tickPending.exchange(true) && !PostMessageW(hWnd, g_tickMessage, 0, 0)) {
            g_tickPending = false;
        }
    }
    return 0;
}

bool MotionEnabled() {
    BOOL enabled = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
    if (!g_settings.slide || !enabled) return false;
    // Started on first use rather than as the mod loads: Phone Link starts
    // short-lived copies of itself for background work.
    if (!g_frameThread) g_frameThread = CreateThread(nullptr, 0, FrameThread, nullptr, 0, nullptr);
    return g_frameThread != nullptr;
}

void StartMotion() {
    g_motionFrom = g_offset;
    g_opacityFrom = g_opacity;
    g_motionStart = AnimationClock();
    SetEvent(g_frameEvent);
}

void StopMotion() {
    g_motionStart = 0;
    ResetEvent(g_frameEvent);
}

void Cloak(HWND hWnd, bool cloak) {
    BOOL value = cloak;
    DwmSetWindowAttribute(hWnd, DWMWA_CLOAK, &value, sizeof(value));
}

// Layered only while fading, as Windows can let clicks through layered windows.
void SetOpacity(HWND hWnd, float opacity) {
    g_opacity = opacity;
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    bool layered = opacity < 1.0f;
    if (layered != ((exStyle & WS_EX_LAYERED) != 0)) {
        SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle ^ WS_EX_LAYERED);
    }
    if (layered) {
        SetLayeredWindowAttributes(hWnd, 0, static_cast<BYTE>(std::lround(opacity * 255.0f)), LWA_ALPHA);
    }
}

// Ends opening or closing where it would end.
void SettleFlyout(HWND hWnd) {
    bool closing = g_closing;
    StopMotion();
    if (g_revealPending) KillTimer(hWnd, kRevealTimer);
    g_revealPending = false;
    g_closing = false;
    g_offset = 0.0f;
    if (closing) ShowWindow(hWnd, SW_HIDE);
    SetOpacity(hWnd, 1.0f);
    Cloak(hWnd, false);
}

void AdvanceMotion(HWND hWnd) {
    if (!g_motionStart) return;
    if (!IsWindowVisible(hWnd)) {
        SettleFlyout(hWnd);
        return;
    }
    float elapsed = static_cast<float>(AnimationClock() - g_motionStart);
    float duration = g_closing ? 167000.0f : 250000.0f;
    float progress = std::min(1.0f, elapsed / duration);
    float target = g_closing ? static_cast<float>(g_travel) : 0.0f;
    float eased = g_closing ? 1.0f - EntranceEase(1.0f - progress) : EntranceEase(progress);
    g_offset = g_motionFrom + (target - g_motionFrom) * eased;
    // Fades in before the slide, which crawls at the end, has stopped.
    float faded = g_closing ? progress : std::min(1.0f, elapsed / 150000.0f);
    float opacity = g_closing && g_settings.fade ? 0.0f : 1.0f;
    SetOpacity(hWnd, g_opacityFrom + (opacity - g_opacityFrom) * faded);
    MoveFlyout(hWnd);
    if (progress < 1.0f) return;
    if (g_closing) {
        SettleFlyout(hWnd);
    } else {
        StopMotion();
    }
}

// Windows shows notifications in a layer above every window but its own, so
// they would cover the flyout. While the flyout is open, a notification over
// it is moved off screen, and moved back once the flyout has closed.
//
// Windows reuses a notification's window: it places it for each new
// notification, and shrinks it away when one ends. One that Windows has
// placed again in the meantime is left where Windows put it.
constexpr int kNotificationAway = -32000;

struct MovedNotification {
    HWND window;
    POINT home;
};
[[clang::no_destroy]] std::vector<MovedNotification> g_movedNotifications;
HWINEVENTHOOK g_notificationHook;
DWORD g_notificationProcessId;  // ShellExperienceHost of this session.

// The title Windows gives a notification's window, in the display language.
// Other windows of the process, such as Quick Settings and the clock, open
// in the same corner and must stay where they are.
const std::wstring& NotificationTitle() {
    [[clang::no_destroy]] static const std::wstring title = [] {
        WCHAR windows[MAX_PATH] = {};
        GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
        std::wstring source = L"@{" + std::wstring(windows) +
            L"\\SystemResources\\Windows.UI.ShellCommon\\Windows.UI.ShellCommon.pri"
            L"? ms-resource:///ActionCenter/AC_ToastCenter_Title}";
        WCHAR text[256] = {};
        if (SUCCEEDED(SHLoadIndirectString(source.c_str(), text, ARRAYSIZE(text), nullptr)) &&
            text[0]) {
            return std::wstring(text);
        }
        return std::wstring(L"New notification");
    }();
    return title;
}

bool IsNotificationWindow(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (!processId || processId != g_notificationProcessId) return false;
    if (!HasClass(window, L"Windows.UI.Core.CoreWindow")) return false;
    // Reads the title without sending a message, which could wait on a busy
    // process.
    WCHAR title[128] = {};
    InternalGetWindowText(window, title, ARRAYSIZE(title));
    return NotificationTitle() == title;
}

DWORD FindNotificationProcess() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) return 0;
    DWORD found = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Process32FirstW(snapshot, &entry); more && !found;
         more = Process32NextW(snapshot, &entry)) {
        DWORD processSession = 0;
        if (_wcsicmp(entry.szExeFile, L"ShellExperienceHost.exe") == 0 &&
            ProcessIdToSessionId(entry.th32ProcessID, &processSession) &&
            processSession == session) {
            found = entry.th32ProcessID;
        }
    }
    CloseHandle(snapshot);
    return found;
}

// Moves another process's window without waiting for it, so a busy shell
// can't hold up the flyout.
constexpr UINT kNotificationMoveFlags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                                        SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS;

void KeepNotificationAway(HWND window) {
    RECT rect;
    if (!IsWindowVisible(window) || !GetWindowRect(window, &rect)) return;
    auto moved = std::find_if(g_movedNotifications.begin(), g_movedNotifications.end(),
                              [&](const MovedNotification& item) { return item.window == window; });
    if (moved != g_movedNotifications.end()) {
        if (rect.left == kNotificationAway && rect.top == kNotificationAway) return;
        g_movedNotifications.erase(moved);  // Windows has placed it again.
    }
    RECT overlap;
    if (!IntersectRect(&overlap, &rect, &g_restRect) || !IsNotificationWindow(window)) return;
    if (SetWindowPos(window, nullptr, kNotificationAway, kNotificationAway, 0, 0,
                     kNotificationMoveFlags)) {
        g_movedNotifications.push_back({window, {rect.left, rect.top}});
    }
}

void CALLBACK NotificationEvent(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child,
                                DWORD, DWORD) {
    if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_LOCATIONCHANGE) && window &&
        object == OBJID_WINDOW && child == CHILDID_SELF && GetAncestor(window, GA_ROOT) == window) {
        KeepNotificationAway(window);
    }
}

void KeepNotificationsAway(HWND hWnd) {
    if (!g_settings.moveNotifications) return;
    // Only the notifications' own process is watched: watching every process
    // would also report each move of the pointer.
    if (!g_notificationHook) {
        g_notificationProcessId = FindNotificationProcess();
        if (!g_notificationProcessId) return;
        g_notificationHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                             NotificationEvent, g_notificationProcessId, 0,
                                             WINEVENT_OUTOFCONTEXT);
    }
    // Notifications showing already. They are not listed with other windows,
    // but can be found under the flyout.
    constexpr int step = 40;
    for (int y = g_restRect.top + step / 2; y < g_restRect.bottom; y += step) {
        for (int x = g_restRect.left + step / 2; x < g_restRect.right; x += step) {
            HWND window = GetAncestor(WindowFromPoint({x, y}), GA_ROOT);
            if (window && window != hWnd) KeepNotificationAway(window);
        }
    }
}

void ReturnNotifications() {
    if (g_notificationHook) {
        UnhookWinEvent(g_notificationHook);
        g_notificationHook = nullptr;
    }
    for (const MovedNotification& moved : g_movedNotifications) {
        RECT rect;
        if (IsWindow(moved.window) && GetWindowRect(moved.window, &rect) &&
            rect.left == kNotificationAway && rect.top == kNotificationAway) {
            SetWindowPos(moved.window, nullptr, moved.home.x, moved.home.y, 0, 0,
                         kNotificationMoveFlags);
        }
    }
    g_movedNotifications.clear();
}

// Whether a mouse button is down. Also adds to `pressed` whether one was
// pressed since the last call, to catch clicks between two calls.
bool MouseButtonDown(bool* pressed = nullptr) {
    bool down = false;
    for (int button : {VK_LBUTTON, VK_RBUTTON}) {
        SHORT state = GetAsyncKeyState(button);
        down |= state < 0;
        if (pressed) *pressed |= state & 1;
    }
    return down;
}

bool CursorOverFlyout(HWND hWnd) {
    POINT cursor;
    return GetCursorPos(&cursor) && GetAncestor(WindowFromPoint(cursor), GA_ROOT) == hWnd;
}

// Watches for a click outside the flyout while another window has the
// focus. See CheckClicks.
void WatchClicks(HWND hWnd) {
    if (!g_settings.closeWhenFocusIsLost) return;
    g_buttonDown = MouseButtonDown();
    SetTimer(hWnd, kClickTimer, 16, nullptr);
}

// Whether the click on the tray icon that asked for the flyout turned out to
// start a double-click, which opens Phone Link instead.
bool FlyoutWithdrawn() {
    HWND tray = FindTrayIconWindow();
    if (!tray) return false;
    DWORD asked = PropTime(tray, kAnchorTimeProp);
    DWORD withdrawn = PropTime(tray, kWithdrawnTimeProp);
    return asked && withdrawn && static_cast<int>(withdrawn - asked) >= 0 &&
           GetTickCount() - asked < kAnchorLifetime;
}

// Called while the window is being shown. Parts of the window that are off
// the screen when the app draws stay empty, so it stays hidden where the
// whole of it is on the screen until the app has drawn it.
void OpenFlyout(HWND hWnd, int width, int height) {
    SamplePlacement();
    LayoutFlyout(width, height);
    if (FlyoutWithdrawn()) {
        // Shown out of sight, as it's too late to stop it, and hidden again.
        Cloak(hWnd, true);
        PostMessageW(hWnd, g_closeMessage, 1, 0);
        return;
    }
    KeepNotificationsAway(hWnd);
    StopMotion();
    g_closing = false;
    g_offset = 0.0f;
    SetOpacity(hWnd, 1.0f);
    RemovePropW(hWnd, kClosedByTaskbarProp);
    Cloak(hWnd, true);
    g_revealPending = SetTimer(hWnd, kRevealTimer, kRevealDelay, nullptr) != 0;
    if (!g_revealPending) Cloak(hWnd, false);
}

void RevealFlyout(HWND hWnd) {
    KillTimer(hWnd, kRevealTimer);
    g_revealPending = false;
    if (IsWindowVisible(hWnd) && MotionEnabled()) {
        g_offset = static_cast<float>(g_travel);
        if (g_settings.fade) SetOpacity(hWnd, 0.0f);
        MoveFlyout(hWnd);
        StartMotion();
    }
    Cloak(hWnd, false);
    // Opened while files are dragged onto the tray icon, Windows doesn't let
    // the flyout take the focus from the window they're dragged from. It
    // closes on a click elsewhere all the same.
    if (IsWindowVisible(hWnd) && !BelongsToFlyout(GetForegroundWindow(), hWnd)) WatchClicks(hWnd);
}

void CloseFlyout(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || g_closing) return;
    g_closing = true;
    if (MotionEnabled() && !g_revealPending) {
        StartMotion();
    } else {
        SettleFlyout(hWnd);
    }
}

void ReopenFlyout() {
    g_closing = false;
    StartMotion();
}

void CloseOnClickAway(HWND hWnd, HWND clicked) {
    // Clicking the tray icon moves focus to the taskbar first. Phone Link
    // reads this, so that the click doesn't open the flyout again.
    if (IsTaskbarWindow(clicked) || CursorOverTaskbar()) {
        SetPropTime(hWnd, kClosedByTaskbarProp, GetTickCount());
    }
    CloseFlyout(hWnd);
}

void OnFocusLost(HWND hWnd, HWND next) {
    if (!next) next = GetForegroundWindow();
    // The app's dialogs and menus keep the flyout open.
    if (BelongsToFlyout(next, hWnd)) return;
    if (!g_settings.closeWhenFocusIsLost || !IsWindowVisible(hWnd) || g_closing) return;
    // Pressing on files in another window, to drag them onto the flyout,
    // takes the focus away. See where they are let go of, in CheckClicks.
    if (!IsTaskbarWindow(next) && MouseButtonDown()) {
        WatchClicks(hWnd);
        return;
    }
    CloseOnClickAway(hWnd, next);
}

// Runs while the flyout is open but another window has the focus, like after
// files were dropped on it. Letting go of a click outside the flyout closes
// it.
void CheckClicks(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || g_closing || BelongsToFlyout(GetForegroundWindow(), hWnd)) {
        KillTimer(hWnd, kClickTimer);
        return;
    }
    bool pressed = false;
    bool down = MouseButtonDown(&pressed);
    bool released = !down && (g_buttonDown || pressed);
    g_buttonDown = down;
    if (!released || CursorOverFlyout(hWnd)) return;
    KillTimer(hWnd, kClickTimer);
    CloseOnClickAway(hWnd, GetForegroundWindow());
}

void ApplyFlyout(HWND hWnd, bool enable) {
    SettleFlyout(hWnd);
    KillTimer(hWnd, kClickTimer);
    g_flyout = enable;

    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    bool toolWindow = enable && g_settings.hideFromTaskbar;
    if (toolWindow && !(exStyle & WS_EX_TOOLWINDOW)) {
        SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle | WS_EX_TOOLWINDOW);
        g_addedToolWindow = true;
    } else if (!toolWindow && g_addedToolWindow) {
        SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle & ~WS_EX_TOOLWINDOW);
        g_addedToolWindow = false;
    }

    // Leaves only the close button on the title bar the app draws.
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    constexpr LONG_PTR boxes = WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
    if (enable) {
        g_removedBoxes |= style & boxes;
        SetWindowLongPtrW(hWnd, GWL_STYLE, style & ~boxes);
    } else if (g_removedBoxes) {
        SetWindowLongPtrW(hWnd, GWL_STYLE, style | g_removedBoxes);
        g_removedBoxes = 0;
    }

    // The flyout slides in by itself.
    BOOL noTransitions = enable;
    DwmSetWindowAttribute(hWnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));
    DWM_WINDOW_CORNER_PREFERENCE corner = enable ? DWMWCP_ROUND : DWMWCP_DEFAULT;
    DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    RECT rect{};
    GetWindowRect(hWnd, &rect);
    if (enable && IsWindowVisible(hWnd)) {
        if (!g_place.monitor) SamplePlacement();
        LayoutFlyout(rect.right - rect.left, rect.bottom - rect.top);
        KeepNotificationsAway(hWnd);
    }
    if (!enable || !g_settings.moveNotifications) ReturnNotifications();
    if (enable) {
        // Moves an open flyout into place too, see WM_WINDOWPOSCHANGING.
        SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
        return;
    }

    // The closed flyout is left behind the taskbar, so the window goes back
    // to the middle of the screen.
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    GetMonitorInfoW(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST), &info);
    const RECT& work = info.rcWork;
    int width = std::min<int>(rect.right - rect.left, work.right - work.left);
    int height = std::min<int>(rect.bottom - rect.top, work.bottom - work.top);
    SetWindowPos(hWnd, HWND_NOTOPMOST, work.left + (work.right - work.left - width) / 2,
                 work.top + (work.bottom - work.top - height) / 2, width, height,
                 SWP_FRAMECHANGED | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
}

LRESULT CALLBACK FlyoutSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == g_applyMessage) {
        ApplyFlyout(hWnd, wParam != 0);
        return 0;
    }
    if (uMsg == g_tickMessage) {
        g_tickPending = false;
        if (g_flyout) AdvanceMotion(hWnd);
        return 0;
    }
    if (uMsg == g_openMessage) {
        // Asked for from Phone Link's tray icon.
        if (!g_flyout) return 0;
        if (!IsWindowVisible(hWnd)) {
            ShowWindow(hWnd, SW_SHOW);
        } else if (g_closing) {
            ReopenFlyout();
        }
        SetForegroundWindow(hWnd);
        return 0;
    }
    if (uMsg == g_closeMessage) {
        if (!g_flyout) return 0;
        if (wParam == 1) {
            ShowWindow(hWnd, SW_HIDE);  // While still cloaked.
            SettleFlyout(hWnd);
        } else {
            CloseFlyout(hWnd);
        }
        return 0;
    }
    if (uMsg == WM_TIMER && wParam == kRevealTimer) {
        RevealFlyout(hWnd);
        return 0;
    }
    if (uMsg == WM_TIMER && wParam == kClickTimer) {
        CheckClicks(hWnd);
        return 0;
    }
    if (uMsg == WM_NCDESTROY) {
        StopMotion();
        ReturnNotifications();
        RemovePropW(hWnd, kFlyoutProp);
        RemovePropW(hWnd, kClosedByTaskbarProp);
        g_window = nullptr;
        g_flyout = false;
    }
    if (!g_flyout) return DefSubclassProc(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_NCCALCSIZE:
            // The client area covers the whole window, so there are no
            // invisible resizing borders around the flyout. Windows still
            // rounds the corners and draws the shadow, and the app draws its
            // own title bar.
            if (wParam) return 0;
            break;

        case WM_NCHITTEST: {
            // The flyout can't be resized or dragged.
            LRESULT hit = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (hit >= HTLEFT && hit <= HTBOTTOMRIGHT) return HTBORDER;
            return hit == HTCAPTION ? HTCLIENT : hit;
        }

        case WM_WINDOWPOSCHANGING: {
            auto* position = reinterpret_cast<WINDOWPOS*>(lParam);
            if (position->flags & SWP_HIDEWINDOW) {
                ReturnNotifications();
                break;
            }
            bool showing = !IsWindowVisible(hWnd);
            // While hidden, the app sizes its window as it likes.
            if (showing && !(position->flags & SWP_SHOWWINDOW)) break;
            // The flyout keeps the size the app wants, such as taller to show
            // an error.
            RECT current{};
            GetWindowRect(hWnd, &current);
            bool sized = !(position->flags & SWP_NOSIZE);
            int width = sized ? position->cx : current.right - current.left;
            int height = sized ? position->cy : current.bottom - current.top;
            if (showing) {
                OpenFlyout(hWnd, width, height);
            } else if (width != g_restRect.right - g_restRect.left ||
                       height != g_restRect.bottom - g_restRect.top) {
                LayoutFlyout(width, height);
            }
            // Right below the taskbar: other windows can't cover the flyout
            // while files are dragged onto it, and it slides out from behind
            // the taskbar.
            if (showing || !(position->flags & SWP_NOZORDER)) {
                position->hwndInsertAfter = IsWindow(g_taskbar) ? g_taskbar : HWND_TOPMOST;
                position->flags &= ~SWP_NOZORDER;
            }
            POINT topLeft = FlyoutPosition();
            position->x = topLeft.x;
            position->y = topLeft.y;
            position->cx = g_restRect.right - g_restRect.left;
            position->cy = g_restRect.bottom - g_restRect.top;
            position->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
            break;
        }

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                OnFocusLost(hWnd, reinterpret_cast<HWND>(lParam));
            } else if (g_closing && IsWindowVisible(hWnd)) {
                // Asked for again while closing.
                ReopenFlyout();
            }
            break;

        case WM_SYSCOMMAND:
            switch (wParam & 0xFFF0) {
                // Hidden rather than closed, so a transfer goes on, and the
                // flyout opens again quickly.
                case SC_CLOSE:
                case SC_MINIMIZE:
                    CloseFlyout(hWnd);
                    return 0;
                case SC_MAXIMIZE:
                case SC_MOVE:
                case SC_SIZE:
                    return 0;
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void AttachFlyout(HWND hWnd) {
    HWND expected = nullptr;
    if (!g_window.compare_exchange_strong(expected, hWnd)) return;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, FlyoutSubclassProc, 0)) {
        Wh_Log(L"Failed to subclass the send files window");
        g_window = nullptr;
        return;
    }
    SetPropW(hWnd, kFlyoutProp, reinterpret_cast<HANDLE>(1));
    SendMessageW(hWnd, g_applyMessage, TRUE, 0);
}

void DetachFlyout() {
    if (HWND hWnd = g_window.exchange(nullptr)) {
        SendMessageW(hWnd, g_applyMessage, FALSE, 0);
        RemovePropW(hWnd, kFlyoutProp);
        RemovePropW(hWnd, kClosedByTaskbarProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, FlyoutSubclassProc);
    }
}

// ---------------------------------------------------------------------------
// Phone Link's tray icon.

// From Phone Link's SystemTrayIcon.
constexpr UINT kTrayCallbackMessage = 0x800;
constexpr GUID kTrayIconGuid = {0x6CDEC4D3, 0x9697, 0x40DF, {0xB6, 0xC2, 0x96, 0xE9, 0xED, 0x84, 0x2C, 0x0C}};

std::atomic<HWND> g_trayWindow;
bool g_trayDoubleClick;
HANDLE g_launchThread;

struct {
    bool down;
    bool startedOnIcon;
    bool opened;
    DWORD hoverStart;
} g_drag;
constexpr DWORD kDragHoverDelay = 500;

bool GetTrayIconRect(HWND tray, RECT* rect) {
    NOTIFYICONIDENTIFIER icon{};
    icon.cbSize = sizeof(icon);
    icon.hWnd = tray;
    icon.guidItem = kTrayIconGuid;
    return SUCCEEDED(Shell_NotifyIconGetRect(&icon, rect));
}

BOOL CALLBACK FindFlyoutProc(HWND hWnd, LPARAM lParam) {
    if (!GetPropW(hWnd, kFlyoutProp)) return TRUE;
    *reinterpret_cast<HWND*>(lParam) = hWnd;
    return FALSE;
}

HWND FindFlyout() {
    HWND found = nullptr;
    EnumWindows(FindFlyoutProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

DWORD WINAPI LaunchSendWindow(LPVOID) {
    HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    // Phone Link's send files window, as its jump list opens it.
    ShellExecuteW(nullptr, nullptr, L"ms-phone:filetransfer", nullptr, nullptr, SW_SHOWNORMAL);
    if (SUCCEEDED(init)) CoUninitialize();
    return 0;
}

void OpenSendFlyout(HWND tray, POINT anchor) {
    ULONG_PTR packed = static_cast<ULONG_PTR>(static_cast<UINT32>(anchor.x)) << 32 |
                       static_cast<UINT32>(anchor.y);
    SetPropW(tray, kAnchorProp, reinterpret_cast<HANDLE>(packed));
    SetPropTime(tray, kAnchorTimeProp, GetTickCount());
    // As Phone Link does for a click on its icon, which Windows allows. The
    // window that opens can then come to the front.
    SetForegroundWindow(tray);

    // The flyout's window stays around, hidden, once it has been opened. It's
    // shown again directly.
    if (HWND flyout = FindFlyout()) {
        DWORD processId = 0;
        GetWindowThreadProcessId(flyout, &processId);
        AllowSetForegroundWindow(processId);
        PostMessageW(flyout, g_openMessage, 0, 0);
        return;
    }

    if (g_launchThread) {
        if (WaitForSingleObject(g_launchThread, 0) != WAIT_OBJECT_0) return;  // Still asking.
        CloseHandle(g_launchThread);
        g_launchThread = nullptr;
    }
    g_launchThread = CreateThread(nullptr, 0, LaunchSendWindow, nullptr, 0, nullptr);
}

// The click that opened the flyout started a double-click, which opens
// Phone Link.
void WithdrawSendFlyout(HWND tray) {
    SetPropTime(tray, kWithdrawnTimeProp, GetTickCount());
    HWND flyout = FindFlyout();
    if (flyout && IsWindowVisible(flyout)) PostMessageW(flyout, g_closeMessage, 0, 0);
}

POINT TrayAnchor(HWND tray) {
    RECT icon;
    POINT anchor{};
    if (GetTrayIconRect(tray, &icon)) {
        anchor = {icon.left + (icon.right - icon.left) / 2, icon.top + (icon.bottom - icon.top) / 2};
    } else {
        GetCursorPos(&anchor);
    }
    return anchor;
}

void ToggleSendFlyout(HWND tray, DWORD clickTime) {
    if (HWND flyout = FindFlyout()) {
        // Pressing on the icon closed the open flyout, a moment before the
        // click.
        DWORD closed = PropTime(flyout, kClosedByTaskbarProp);
        int sinceClosed = static_cast<int>(clickTime - closed);
        if (closed && sinceClosed > -100 && sinceClosed < static_cast<int>(kClickWindow)) return;
        if (IsWindowVisible(flyout)) {
            PostMessageW(flyout, g_closeMessage, 0, 0);
            return;
        }
    }
    OpenSendFlyout(tray, TrayAnchor(tray));
}

bool CursorOverTrayIcon(HWND tray) {
    POINT cursor;
    RECT icon;
    return GetCursorPos(&cursor) && IsTaskbarWindow(WindowFromPoint(cursor)) &&
           GetTrayIconRect(tray, &icon) && PtInRect(&icon, cursor);
}

// Files dragged from elsewhere and held over the icon open the flyout to drop
// them on. Dragging the icon itself, to move it, doesn't.
void CheckDragOverTrayIcon(HWND tray) {
    int button = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
    if (GetAsyncKeyState(button) >= 0) {
        g_drag = {};
        return;
    }
    if (!g_drag.down) {
        g_drag = {true, CursorOverTrayIcon(tray), false, 0};
        return;
    }
    if (g_drag.startedOnIcon || g_drag.opened) return;
    if (!CursorOverTrayIcon(tray)) {
        g_drag.hoverStart = 0;
        return;
    }
    DWORD now = GetTickCount();
    if (!g_drag.hoverStart) {
        g_drag.hoverStart = now | 1;
        return;
    }
    if (now - g_drag.hoverStart < kDragHoverDelay) return;
    g_drag.opened = true;
    HWND flyout = FindFlyout();
    if (!flyout || !IsWindowVisible(flyout)) OpenSendFlyout(tray, TrayAnchor(tray));
}

void ApplyTray(HWND tray) {
    g_drag = {};
    if (g_settings.openOnDragOver) {
        SetTimer(tray, kDragTimer, 100, nullptr);
    } else {
        KillTimer(tray, kDragTimer);
    }
}

LRESULT CALLBACK TraySubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == g_applyMessage) {
        if (wParam) {
            ApplyTray(hWnd);
        } else {
            KillTimer(hWnd, kDragTimer);
        }
        return 0;
    }
    if (uMsg == WM_TIMER && wParam == kDragTimer) {
        CheckDragOverTrayIcon(hWnd);
        return 0;
    }
    if (uMsg == WM_NCDESTROY) {
        KillTimer(hWnd, kDragTimer);
        RemovePropW(hWnd, kAnchorProp);
        RemovePropW(hWnd, kAnchorTimeProp);
        RemovePropW(hWnd, kWithdrawnTimeProp);
        g_trayWindow = nullptr;
    }
    // Phone Link opens itself on a left click (button up) or a double click,
    // and skips the button up that ends a double click. Windows reports the
    // first click of a double click as a click too, so the flyout it opened
    // is withdrawn when the double click comes.
    if (uMsg == kTrayCallbackMessage && g_settings.trayClickSendsFiles) {
        switch (LOWORD(lParam)) {
            case WM_LBUTTONDBLCLK:
                WithdrawSendFlyout(hWnd);
                g_trayDoubleClick = true;
                break;
            case WM_LBUTTONUP:
                if (g_trayDoubleClick) {
                    g_trayDoubleClick = false;
                    break;
                }
                ToggleSendFlyout(hWnd, GetTickCount());
                return 0;
        }
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void AttachTray(HWND hWnd) {
    HWND expected = nullptr;
    if (!g_trayWindow.compare_exchange_strong(expected, hWnd)) return;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, TraySubclassProc, 0)) {
        Wh_Log(L"Failed to subclass Phone Link's tray icon window");
        g_trayWindow = nullptr;
        return;
    }
    SendMessageW(hWnd, g_applyMessage, TRUE, 0);
}

void DetachTray() {
    if (HWND hWnd = g_trayWindow.exchange(nullptr)) {
        SendMessageW(hWnd, g_applyMessage, FALSE, 0);
        RemovePropW(hWnd, kAnchorProp);
        RemovePropW(hWnd, kAnchorTimeProp);
        RemovePropW(hWnd, kWithdrawnTimeProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TraySubclassProc);
    }
}

// ---------------------------------------------------------------------------

void AttachIfWanted(HWND hWnd) {
    if (g_inPhoneLink) {
        // Only the tray icon. Phone Link's windows are left as they are.
        if (!g_trayWindow && IsOwnWindow(hWnd) && HasClass(hWnd, L"YourPhoneTrayIconWindow")) {
            AttachTray(hWnd);
        }
    } else if (!g_window && IsWinUIWindow(hWnd)) {
        // The process shows nothing but send files windows.
        AttachFlyout(hWnd);
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName,
                                 DWORD dwStyle, int X, int Y, int nWidth, int nHeight,
                                 HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth,
                                         nHeight, hWndParent, hMenu, hInstance, lpParam);
    if (hWnd && !hWndParent) AttachIfWanted(hWnd);
    return hWnd;
}

void LoadSettings() {
    WindhawkUtils::StringSetting trayClick = WindhawkUtils::StringSetting::make(L"trayClick");
    g_settings.trayClickSendsFiles = wcscmp(trayClick.get(), L"phoneLink") != 0;
    g_settings.openOnDragOver = Wh_GetIntSetting(L"openOnDragOver");
    g_settings.closeWhenFocusIsLost = Wh_GetIntSetting(L"closeWhenFocusIsLost");
    g_settings.hideFromTaskbar = Wh_GetIntSetting(L"hideFromTaskbar");
    g_settings.moveNotifications = Wh_GetIntSetting(L"moveNotifications");
    WindhawkUtils::StringSetting animation = WindhawkUtils::StringSetting::make(L"animation");
    g_settings.slide = wcscmp(animation.get(), L"off") != 0;
    g_settings.fade = g_settings.slide && wcscmp(animation.get(), L"slide") != 0;
}

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    g_inPhoneLink = _wcsicmp(PathFindFileNameW(path), L"PhoneExperienceHost.exe") == 0;

    LoadSettings();
    g_applyMessage = RegisterWindowMessageW(L"Windhawk_PhoneLinkFlyout_Apply");
    g_tickMessage = RegisterWindowMessageW(L"Windhawk_PhoneLinkFlyout_Tick");
    g_openMessage = RegisterWindowMessageW(L"Windhawk_PhoneLinkFlyout_Open");
    g_closeMessage = RegisterWindowMessageW(L"Windhawk_PhoneLinkFlyout_Close");
    g_frameEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_frameEvent) return FALSE;
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    return TRUE;
}

BOOL CALLBACK AttachToExistingWindow(HWND hWnd, LPARAM) {
    if (g_inPhoneLink) {
        if (!g_trayWindow && IsOwnWindow(hWnd) && HasClass(hWnd, L"YourPhoneTrayIconWindow")) {
            AttachTray(hWnd);
        }
        return !g_trayWindow;
    }
    if (!g_window && IsWinUIWindow(hWnd)) AttachFlyout(hWnd);
    return !g_window;
}

void Wh_ModAfterInit() {
    // The windows may have been made before the mod loaded.
    EnumWindows(AttachToExistingWindow, 0);
}

void Wh_ModUninit() {
    DetachTray();
    DetachFlyout();
    if (g_launchThread) {
        WaitForSingleObject(g_launchThread, INFINITE);
        CloseHandle(g_launchThread);
    }
    if (g_frameThread) {
        g_stopFrameThread = true;
        SetEvent(g_frameEvent);
        WaitForSingleObject(g_frameThread, INFINITE);
        CloseHandle(g_frameThread);
    }
    CloseHandle(g_frameEvent);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (HWND hWnd = g_window) SendMessageW(hWnd, g_applyMessage, TRUE, 0);
    if (HWND hWnd = g_trayWindow) SendMessageW(hWnd, g_applyMessage, TRUE, 0);
}
