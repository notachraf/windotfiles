#Requires -Version 7
<#
.SYNOPSIS
    Pick Windows tweaks from a grouped list and apply them.

.DESCRIPTION
    Tweaks that are already applied are shown dimmed as "already set" and skipped.
    Tweaks that need admin rights are applied in one elevated window (a single UAC
    prompt). Every tweak is safe to apply again.

.PARAMETER Only
    Apply these tweak ids without showing the menu (used for the elevated run).

.PARAMETER All
    Apply every tweak that is not set yet (except optional ones), without the menu.

.EXAMPLE
    pwsh lib/Set-WindowsTweaks.ps1
#>
[CmdletBinding()]
param(
    [string[]]$Only,
    [switch]$All,
    [switch]$DryRun,   # show what would be applied, change nothing
    [switch]$RestartExplorer   # with -Only: restart Explorer afterwards (used by the sign-in re-apply)
)

$ErrorActionPreference = 'Stop'
if ($env:WINDOTFILES_DRYRUN) { $DryRun = $true }   # lets a whole `chezmoi apply` run as a test
. (Join-Path $PSScriptRoot 'Menu.ps1')

$explorerKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Explorer'
$adv = "$explorerKey\Advanced"
$cdm = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\ContentDeliveryManager'

# Each tweak: Id, Group, Name, Admin, Optional (unchecked by default), and either Reg (list of @(path, name, value))
# or custom Test/Apply script blocks. Restart = Explorer must restart to show it.
$tweaks = @(
    # Explorer basics
    @{ Id = 'explorer.extensions'; Group = 'Explorer basics'; Name = 'Show file extensions'; Restart = $true
        Reg = @(, @($adv, 'HideFileExt', 0)) }
    @{ Id = 'explorer.hidden'; Group = 'Explorer basics'; Name = 'Show hidden and system files'; Restart = $true
        Reg = @(
            @($adv, 'Hidden', 1),
            @($adv, 'ShowSuperHidden', 1)) }
    @{ Id = 'explorer.thispc'; Group = 'Explorer basics'; Name = 'Open Explorer on "This PC"'
        Reg = @(, @($adv, 'LaunchTo', 1)) }
    @{ Id = 'explorer.classicmenu'; Group = 'Explorer basics'; Name = 'Classic right-click menu (Windows 10 style)'; Restart = $true
        # Builds from Nov 2026 on also need the second CLSID (the redesigned menu); older builds ignore it.
        Reg = @(
            @('HKCU:\Software\Classes\CLSID\{86ca1aa0-34aa-4e8b-a509-50c905bae2a2}\InprocServer32', '(default)', ''),
            @('HKCU:\Software\Classes\CLSID\{51668040-5e31-4023-bbe3-149163bd80f1}\InprocServer32', '(default)', '')
        ) }
    # Per-user override of the shell folders' CLSIDs: {031E4825…} is Libraries, {E88865EA…} is Gallery.
    @{ Id = 'explorer.navpane'; Group = 'Explorer basics'; Name = 'Hide Libraries and Gallery from the side panel'; Restart = $true
        Reg = @(
            @('HKCU:\Software\Classes\CLSID\{031E4825-7B94-4dc3-B131-E946B44C8DD5}', 'System.IsPinnedToNameSpaceTree', 0),
            @('HKCU:\Software\Classes\CLSID\{E88865EA-0E1C-4E20-9AA6-EDCD0212C87C}', 'System.IsPinnedToNameSpaceTree', 0)
        ) }

    # Desktop
    @{ Id = 'desktop.hideicons'; Group = 'Desktop'; Name = 'Hide desktop icons'; Restart = $true
        Reg = @(, @($adv, 'HideIcons', 1)) }
    # IconSize: 32 small, 48 medium, 96 large. Mode 1 = icon view.
    @{ Id = 'desktop.smallicons'; Group = 'Desktop'; Name = 'Small desktop icons'; Restart = $true
        Reg = @(
            @('HKCU:\Software\Microsoft\Windows\Shell\Bags\1\Desktop', 'IconSize', 32),
            @('HKCU:\Software\Microsoft\Windows\Shell\Bags\1\Desktop', 'Mode', 1)) }

    # Dark mode
    @{ Id = 'theme.dark'; Group = 'Dark mode'; Name = 'Dark mode for apps and Windows'; Restart = $true
        Reg = @(
            @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize', 'AppsUseLightTheme', 0),
            @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize', 'SystemUsesLightTheme', 0)) }

    # Taskbar
    # Moving the taskbar and the small taskbar came back behind two features that Microsoft rolls
    # out as an experiment: some PCs get them, others (a fresh VM, a new 25H2 laptop) don't, and
    # there TaskbarLocation / TaskbarSize are ignored. Force both on with ViVeTool. Needs a reboot;
    # the layout tweaks below are re-applied once at the next sign-in (see Register-TaskbarReapply).
    # Confirmed working on 25H2 (26200) and on 26300.8493+.
    @{ Id = 'taskbar.features'; Group = 'Taskbar'; Name = 'Turn on taskbar position + small taskbar features (needs reboot)'
        Admin = $true; Reboot = $true; MinBuild = [version]'26200.0'
        Test = { -not @($taskbarFeatures | Where-Object { -not (Test-WindowsFeature $_) }).Count }
        Apply = {
            $vive = Get-ViVeTool -Install
            & $vive /enable "/id:$($taskbarFeatures -join ',')" | Out-Null
            if ($LASTEXITCODE) { throw "ViVeTool exited with code $LASTEXITCODE" }
        } }
    # Newer builds read TaskbarLocation; older ones read byte 12 of the StuckRects3 blobs
    # (0 left, 1 top, 2 right, 3 bottom). Write both. MMStuckRects3 holds the other monitors.
    @{ Id = 'taskbar.top'; Group = 'Taskbar'; Name = 'Taskbar at the top of the screen'; Restart = $true
        Test = {
            $sr = (Get-ItemProperty "$explorerKey\StuckRects3" -ErrorAction SilentlyContinue).Settings
            (Test-RegValue $adv 'TaskbarLocation' 1) -and $sr -and $sr[12] -eq 1
        }
        Apply = {
            Set-RegValue $adv 'TaskbarLocation' 1
            foreach ($key in "$explorerKey\StuckRects3", "$explorerKey\MMStuckRects3") {
                $item = Get-Item $key -ErrorAction SilentlyContinue
                if (-not $item) { continue }
                foreach ($name in $item.Property) {
                    $blob = $item.GetValue($name)
                    if ($blob -is [byte[]] -and $blob.Length -gt 12) {
                        $blob[12] = 1
                        Set-ItemProperty -Path $key -Name $name -Value $blob -Type Binary
                    }
                }
            }
        } }
    # IconSizePreference is Settings' "Show smaller taskbar buttons" toggle.
    @{ Id = 'taskbar.small'; Group = 'Taskbar'; Name = 'Small taskbar'; Restart = $true
        Reg = @(
            @($adv, 'TaskbarSize', 1),
            @($adv, 'IconSizePreference', 1)) }
    @{ Id = 'taskbar.left'; Group = 'Taskbar'; Name = 'Align taskbar icons to the left'; Restart = $true
        Reg = @(, @($adv, 'TaskbarAl', 0)) }
    @{ Id = 'taskbar.search'; Group = 'Taskbar'; Name = 'Hide taskbar search box'; Restart = $true
        Reg = @(, @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Search', 'SearchboxTaskbarMode', 0)) }
    @{ Id = 'taskbar.taskview'; Group = 'Taskbar'; Name = 'Hide Task View button'; Restart = $true
        Reg = @(, @($adv, 'ShowTaskViewButton', 0)) }
    @{ Id = 'taskbar.copilot'; Group = 'Taskbar'; Name = 'Hide Copilot button'; Restart = $true
        Reg = @(, @($adv, 'ShowCopilotButton', 0)) }
    # Windows' UCPD driver blocks scripts from setting the Widgets policy (AllowNewsAndInterests),
    # even as admin, so remove the app behind Widgets instead. Reinstall it from the Store if needed.
    @{ Id = 'taskbar.widgets'; Group = 'Taskbar'; Name = 'Remove Widgets (Windows Web Experience Pack)'; Restart = $true
        Test = { -not (Get-AppxPackage -Name MicrosoftWindows.Client.WebExperience -ErrorAction SilentlyContinue) }
        Apply = { Get-AppxPackage -Name MicrosoftWindows.Client.WebExperience | Remove-AppxPackage -ErrorAction Stop } }
    @{ Id = 'taskbar.seconds'; Group = 'Taskbar'; Name = 'Show seconds in the taskbar clock'; Restart = $true
        Reg = @(, @($adv, 'ShowSecondsInSystemClock', 1)) }
    @{ Id = 'taskbar.endtask'; Group = 'Taskbar'; Name = '"End task" in the taskbar right-click menu'
        Reg = @(, @("$adv\TaskbarDeveloperSettings", 'TaskbarEndTask', 1)) }
    @{ Id = 'taskbar.noflash'; Group = 'Taskbar'; Name = "Don't flash taskbar buttons for attention"; Restart = $true
        Reg = @(, @($adv, 'TaskbarFlashing', 0)) }
    @{ Id = 'taskbar.nocorner'; Group = 'Taskbar'; Name = 'No show-desktop / peek in the far corner'; Restart = $true
        Reg = @(
            @($adv, 'TaskbarSd', 0),
            @($adv, 'DisablePreviewDesktop', 1)) }
    # Admin: users can only read HKCU\Software\Policies.
    @{ Id = 'start.websearch'; Group = 'Taskbar'; Name = 'No Bing web results in Start search'; Admin = $true; Restart = $true
        Reg = @(
            @('HKCU:\Software\Policies\Microsoft\Windows\Explorer', 'DisableSearchBoxSuggestions', 1),
            @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Search', 'BingSearchEnabled', 0)) }

    # Multitasking (Settings > System > Multitasking)
    @{ Id = 'multitask.snap'; Group = 'Multitasking'; Name = 'Snap windows on'
        Reg = @(
            @('HKCU:\Control Panel\Desktop', 'WindowArrangementActive', '1'),
            @('HKCU:\Control Panel\Desktop', 'DockMoving', '1'),
            @('HKCU:\Control Panel\Desktop', 'SnapSizing', '1')) }
    @{ Id = 'multitask.quietsnap'; Group = 'Multitasking'; Name = 'Snap quietly: no suggestions, snap layouts pop-ups or snap groups'; Restart = $true
        Reg = @(
            @($adv, 'SnapAssist', 0),
            @($adv, 'EnableSnapAssistFlyout', 0),
            @($adv, 'EnableSnapBar', 0),
            @($adv, 'EnableTaskGroups', 0)) }
    @{ Id = 'multitask.alttabtabs'; Group = 'Multitasking'; Name = 'Alt+Tab shows the 3 most recent app tabs'
        Reg = @(, @($adv, 'MultiTaskingAltTabFilter', 2)) }
    @{ Id = 'multitask.desktops'; Group = 'Multitasking'; Name = 'Taskbar and Alt+Tab show only the current desktop''s windows'; Restart = $true
        Reg = @(
            @($adv, 'VirtualDesktopTaskbarFilter', 1),
            @($adv, 'VirtualDesktopAltTabFilter', 1)) }
    @{ Id = 'multitask.noshake'; Group = 'Multitasking'; Name = 'No title bar shake to minimise other windows'
        Reg = @(, @($adv, 'DisallowShaking', 1)) }

    # Clipboard (Settings > System > Clipboard). Syncing needs a Microsoft account sign-in.
    @{ Id = 'clipboard.history'; Group = 'Clipboard'; Name = 'Clipboard history (Win+V)'
        Reg = @(, @('HKCU:\Software\Microsoft\Clipboard', 'EnableClipboardHistory', 1)) }
    @{ Id = 'clipboard.sync'; Group = 'Clipboard'; Name = 'Clipboard history across your devices'
        Reg = @(
            @('HKCU:\Software\Microsoft\Clipboard', 'EnableCloudClipboard', 1),
            @('HKCU:\Software\Microsoft\Clipboard', 'CloudClipboardAutomaticUpload', 1)) }

    # Lock screen & Start (Settings > Personalisation)
    @{ Id = 'lock.nowidgets'; Group = 'Lock screen & Start'; Name = 'No widgets on the lock screen'
        Reg = @(, @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Lock Screen', 'LockScreenWidgetsEnabled', 0)) }
    # ShowRecentList is "Show recently added apps"; Start_TrackDocs is "Show recommended files in
    # Start, recent files in File Explorer, and items in Jump Lists".
    @{ Id = 'start.norecent'; Group = 'Lock screen & Start'; Name = 'No recent apps or files in Start, Explorer and Jump Lists'; Restart = $true
        Reg = @(
            @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Start', 'ShowRecentList', 0),
            @($adv, 'Start_TrackDocs', 0)) }

    # Language & keyboard (Settings > Time & language > Language & region)
    # Optional: left unchecked in the menu. Downloads the language pack if missing; takes effect at sign-in.
    @{ Id = 'lang.enus'; Group = 'Language & keyboard'; Name = 'Windows display language: English (United States) (needs sign-out)'
        Admin = $true; Optional = $true
        # The user's display language: the one waiting for sign-in if a change is pending, else the current one.
        # Don't require the MUI\Settings or override values: Windows doesn't write them when English was
        # installed or picked in Settings. Get-SystemPreferredUILanguage can fail under pwsh 7 (RPC_E_CHANGED_MODE).
        Test = {
            $desktop = Get-ItemProperty 'HKCU:\Control Panel\Desktop' -ErrorAction SilentlyContinue
            $lang = @($desktop.PreferredUILanguagesPending)[0]
            if (-not $lang) { $lang = [cultureinfo]::CurrentUICulture.Name }
            $lang -eq 'en-US'
        }
        Apply = {
            # LanguagePackManagement's setters fail with E_ACCESSDENIED under pwsh 7, even elevated,
            # but work in Windows PowerShell 5.1, so run them there.
            if (-not (Get-InstalledLanguage -Language en-US -ErrorAction SilentlyContinue)) {
                Write-Host '  Downloading the English (United States) language pack…' -ForegroundColor DarkGray
            }
            powershell.exe -NoProfile -ExecutionPolicy Bypass -Command @'
$ErrorActionPreference = 'Stop'
if (-not (Get-InstalledLanguage -Language en-US -ErrorAction SilentlyContinue)) { Install-Language en-US | Out-Null }
Set-SystemPreferredUILanguage en-US
'@ | Out-Host
            if ($LASTEXITCODE) { throw "Windows PowerShell could not set the system language (exit $LASTEXITCODE)" }
            Set-WinUILanguageOverride en-US
            # Put en-US first in the preferred languages list, keeping its keyboards.
            $list = Get-WinUserLanguageList
            $us = $list | Where-Object LanguageTag -eq 'en-US'
            if ($us) { [void]$list.Remove($us); $list.Insert(0, $us) } else { $list.Insert(0, 'en-US') }
            Set-WinUserLanguageList $list -Force
        } }
    # 0409:0000040C = the French (Legacy, AZERTY) layout under English (United States), replacing US QWERTY.
    @{ Id = 'lang.azerty'; Group = 'Language & keyboard'; Name = 'Keyboard: French (Legacy, AZERTY), replacing US QWERTY'
        # The cmdlet emits the whole list as one object: store it first so the pipe enumerates it.
        Test = { $list = Get-WinUserLanguageList; ($list | Where-Object LanguageTag -eq 'en-US').InputMethodTips -contains '0409:0000040C' }
        Apply = {
            $list = Get-WinUserLanguageList
            if (-not ($list | Where-Object LanguageTag -eq 'en-US')) { $list.Add('en-US') }
            $us = $list | Where-Object LanguageTag -eq 'en-US'
            $us.InputMethodTips.Clear()
            $us.InputMethodTips.Add('0409:0000040C')
            Set-WinUserLanguageList $list -Force
        } }

    # Preinstalled apps
    # Optional. Files already on this PC stay in the OneDrive folder. Refuses while known folders
    # (Desktop, Documents…) are backed up into OneDrive: they would keep pointing there, and their
    # cloud-only files could no longer be opened.
    @{ Id = 'apps.onedrive'; Group = 'Preinstalled apps'; Name = 'Uninstall OneDrive'; Optional = $true; Restart = $true
        Test = { -not (Get-OneDriveUninstall) }
        Apply = {
            $backedUp = @(Get-OneDriveBackedUpFolders)
            if ($backedUp) { throw "$($backedUp -join ', ') are backed up into OneDrive. Turn off the folder backup in OneDrive's settings first" }
            Get-Process OneDrive -ErrorAction SilentlyContinue | Stop-Process -Force
            foreach ($cmd in Get-OneDriveUninstall) {
                if ($cmd -notmatch '^\s*"([^"]+)"\s*(.*)$') { throw "unexpected uninstall command: $cmd" }
                $proc = Start-Process $Matches[1] -ArgumentList $Matches[2] -Wait -PassThru
                if ($proc.ExitCode) { throw "OneDriveSetup exited with code $($proc.ExitCode)" }
            }
            # Stop it reinstalling itself for this user at the next sign-in.
            Remove-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run' -Name OneDriveSetup -ErrorAction SilentlyContinue
            if (Get-OneDriveUninstall) { throw 'OneDrive is still installed after running its uninstaller' }
        } }

    # Dev settings
    @{ Id = 'dev.devmode'; Group = 'Developer settings'; Name = 'Developer Mode (symlinks without admin)'; Admin = $true
        Reg = @(, @('HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\AppModelUnlock', 'AllowDevelopmentWithoutDevLicense', 1)) }
    @{ Id = 'dev.longpaths'; Group = 'Developer settings'; Name = 'Long path support (>260 chars)'; Admin = $true
        Reg = @(, @('HKLM:\SYSTEM\CurrentControlSet\Control\FileSystem', 'LongPathsEnabled', 1)) }
    @{ Id = 'dev.wsl'; Group = 'Developer settings'; Name = 'Enable WSL + Virtual Machine Platform (needs reboot)'; Admin = $true
        Test = {
            # InstallState 1 = enabled. Readable without admin, unlike dism.
            $f = Get-CimInstance Win32_OptionalFeature -Filter "Name='VirtualMachinePlatform' OR Name='Microsoft-Windows-Subsystem-Linux'"
            @($f | Where-Object InstallState -eq 1).Count -eq 2
        }
        Apply = {
            foreach ($f in 'Microsoft-Windows-Subsystem-Linux', 'VirtualMachinePlatform') {
                dism.exe /Online /Enable-Feature /FeatureName:$f /All /NoRestart | Out-Null
                if ($LASTEXITCODE -notin 0, 3010) { throw "dism failed to enable $f (exit $LASTEXITCODE)" }
            }
        } }
    @{ Id = 'dev.sshagent'; Group = 'Developer settings'; Name = 'Start the OpenSSH agent automatically (git uses it)'; Admin = $true
        Test = {
            $s = Get-Service ssh-agent -ErrorAction SilentlyContinue
            $s -and $s.StartType -eq 'Automatic'
        }
        Apply = {
            Set-Service ssh-agent -StartupType Automatic
            Start-Service ssh-agent
        } }

    # Privacy
    @{ Id = 'privacy.adid'; Group = 'Privacy & suggestions'; Name = 'Turn off advertising ID'
        Reg = @(, @('HKCU:\Software\Microsoft\Windows\CurrentVersion\AdvertisingInfo', 'Enabled', 0)) }
    @{ Id = 'privacy.tailored'; Group = 'Privacy & suggestions'; Name = 'Turn off tailored experiences'
        Reg = @(, @('HKCU:\Software\Microsoft\Windows\CurrentVersion\Privacy', 'TailoredExperiencesWithDiagnosticDataEnabled', 0)) }
    @{ Id = 'privacy.start'; Group = 'Privacy & suggestions'; Name = 'No suggestions or recommendations in Start/Settings'; Restart = $true
        Reg = @(
            @($cdm, 'SystemPaneSuggestionsEnabled', 0),
            @($cdm, 'SubscribedContent-338388Enabled', 0),
            @($cdm, 'SubscribedContent-338393Enabled', 0),
            @($cdm, 'SubscribedContent-353694Enabled', 0),
            @($adv, 'Start_IrisRecommendations', 0)) }
    @{ Id = 'privacy.lockscreen'; Group = 'Privacy & suggestions'; Name = 'No tips or fun facts on the lock screen'
        Reg = @(
            @($cdm, 'RotatingLockScreenOverlayEnabled', 0),
            @($cdm, 'SubscribedContent-338387Enabled', 0)) }
    @{ Id = 'privacy.tips'; Group = 'Privacy & suggestions'; Name = 'No "tips and suggestions" notifications'
        Reg = @(
            @($cdm, 'SubscribedContent-338389Enabled', 0),
            @($cdm, 'SoftLandingEnabled', 0)) }
    @{ Id = 'privacy.telemetry'; Group = 'Privacy & suggestions'; Name = 'Diagnostic data: required only'; Admin = $true
        Reg = @(, @('HKLM:\SOFTWARE\Policies\Microsoft\Windows\DataCollection', 'AllowTelemetry', 1)) }
    # "Turn off saving snapshots for use with Windows" policy, per user and per machine.
    @{ Id = 'privacy.recall'; Group = 'Privacy & suggestions'; Name = 'Turn off Recall snapshots'; Admin = $true
        Reg = @(
            @('HKCU:\Software\Policies\Microsoft\Windows\WindowsAI', 'DisableAIDataAnalysis', 1),
            @('HKLM:\SOFTWARE\Policies\Microsoft\Windows\WindowsAI', 'DisableAIDataAnalysis', 1)
        ) }
) | ForEach-Object { [pscustomobject]$_ }

# Hide tweaks this Windows build can't use.
$cv = Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$osBuild = [version]"$($cv.CurrentBuildNumber).$($cv.UBR)"
$tweaks = @($tweaks | Where-Object { -not $_.MinBuild -or $osBuild -ge $_.MinBuild })

# ViVeTool feature ids: taskbar position (top/left/right), small taskbar.
$taskbarFeatures = 59213768, 61090762

# Where ViVeTool can be: on PATH, where winget puts portable apps (per user, or under Program Files
# when winget runs elevated, as it does in the admin tweaks window), or our own download.
$viveDir = Join-Path $env:LOCALAPPDATA 'windotfiles\ViVeTool'
$viveZip = 'https://github.com/thebookisclosed/ViVe/releases/download/v0.3.4/ViVeTool-v0.3.4-IntelAmd.zip'

function Get-ViVeTool([switch]$Install) {
    $find = {
        (Get-Command vivetool -ErrorAction SilentlyContinue).Source
        foreach ($root in "$env:LOCALAPPDATA\Microsoft\WinGet", "$env:ProgramFiles\WinGet") {
            Get-ChildItem "$root\Links\vivetool.exe" -ErrorAction SilentlyContinue | ForEach-Object FullName
            Get-ChildItem "$root\Packages\thebookisclosed.Vive_*" -Recurse -Filter ViVeTool.exe -ErrorAction SilentlyContinue | ForEach-Object FullName
        }
        Get-ChildItem $viveDir -Recurse -Filter ViVeTool.exe -ErrorAction SilentlyContinue | ForEach-Object FullName
    }
    $exe = & $find | Select-Object -First 1
    if ($exe -or -not $Install) { return $exe }

    Write-Host '  Installing ViVeTool with winget…' -ForegroundColor DarkGray
    winget install -e --id thebookisclosed.Vive --source winget --accept-package-agreements --accept-source-agreements --disable-interactivity | Out-Host
    $wingetCode = $LASTEXITCODE
    $exe = & $find | Select-Object -First 1
    if ($exe) { return $exe }

    # winget missing, broken or installed it somewhere unexpected: fetch the release zip directly.
    Write-Host "  winget did not provide ViVeTool (exit code $wingetCode), downloading it from GitHub…" -ForegroundColor DarkGray
    $zip = Join-Path ([IO.Path]::GetTempPath()) "ViVeTool-$PID.zip"
    try {
        Invoke-WebRequest $viveZip -OutFile $zip -UseBasicParsing
        New-Item -ItemType Directory -Path $viveDir -Force | Out-Null
        Expand-Archive $zip -DestinationPath $viveDir -Force
    }
    finally { Remove-Item $zip -ErrorAction SilentlyContinue }
    $exe = & $find | Select-Object -First 1
    if (-not $exe) { throw "ViVeTool not found: winget exit code $wingetCode, and the GitHub download had no ViVeTool.exe" }
    $exe
}

function Test-WindowsFeature([int]$Id) {
    $vive = Get-ViVeTool
    if (-not $vive) { return $false }
    (& $vive /query "/id:$Id" 2>&1 | Out-String) -match 'State\s*:\s*Enabled'
}

# After the features are turned on, Explorer only honours TaskbarLocation / TaskbarSize once
# they are live, and the old Explorer may rewrite StuckRects3 on shutdown. So re-apply the
# picked taskbar layout tweaks once at the next sign-in.
function Register-TaskbarReapply([string[]]$Ids) {
    if (-not $Ids) { return }
    $cmd = "pwsh -NoProfile -WindowStyle Hidden -ExecutionPolicy Bypass -File `"$PSCommandPath`" -Only $($Ids -join ',') -RestartExplorer"
    Set-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\RunOnce' -Name 'windotfiles-taskbar' -Value $cmd
}

# OneDrive's uninstall commands: per user (HKCU) and per machine (HKLM, adds /allusers).
function Get-OneDriveUninstall {
    foreach ($root in 'HKCU:\Software', 'HKLM:\SOFTWARE', 'HKLM:\SOFTWARE\WOW6432Node') {
        (Get-ItemProperty "$root\Microsoft\Windows\CurrentVersion\Uninstall\OneDriveSetup.exe" -ErrorAction SilentlyContinue).UninstallString |
            Where-Object { $_ }
    }
}

# Known folders (Desktop, Documents…) that OneDrive's folder backup moved into a OneDrive folder.
function Get-OneDriveBackedUpFolders {
    $roots = @($env:OneDrive, $env:OneDriveConsumer, $env:OneDriveCommercial) +
        @(Get-ItemProperty 'HKCU:\Software\Microsoft\OneDrive\Accounts\*' -ErrorAction SilentlyContinue | ForEach-Object UserFolder) |
        Where-Object { $_ } | ForEach-Object { $_.TrimEnd('\') + '\' } | Select-Object -Unique
    $key = Get-Item 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Explorer\User Shell Folders'
    foreach ($name in $key.Property) {
        $path = [Environment]::ExpandEnvironmentVariables([string]$key.GetValue($name, '', 'DoNotExpandEnvironmentNames')).TrimEnd('\') + '\'
        if ($roots | Where-Object { $path.StartsWith($_, [StringComparison]::OrdinalIgnoreCase) }) { $name }
    }
}

function Test-RegValue($Path, $Name, $Value) {
    try { (Get-ItemProperty -Path $Path -Name $Name -ErrorAction Stop).$Name -eq $Value } catch { $false }
}

function Set-RegValue($Path, $Name, $Value) {
    if (-not (Test-Path $Path)) { New-Item -Path $Path -Force | Out-Null }
    if ($Name -eq '(default)') { Set-Item -Path $Path -Value $Value }
    else {
        $type = if ($Value -is [string]) { 'String' } else { 'DWord' }
        New-ItemProperty -Path $Path -Name $Name -Value $Value -PropertyType $type -Force | Out-Null
    }
}

function Test-Tweak($t) {
    if ($t.Test) { return [bool](& $t.Test) }
    foreach ($r in $t.Reg) { if (-not (Test-RegValue @r)) { return $false } }
    $true
}

function Invoke-Tweak($t) {
    if ($t.Apply) { & $t.Apply } else { foreach ($r in $t.Reg) { Set-RegValue @r } }
}

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)

# Nilesoft Shell only replaces the classic menu: with it installed, the classic menu is always applied.
$nilesoft = Test-Path "$env:ProgramFiles\Nilesoft Shell\shell.exe"
$classicMenu = $tweaks | Where-Object Id -eq 'explorer.classicmenu'

# Moving or shrinking the taskbar is ignored until the ViVeTool features are on, so picking
# either layout tweak turns them on too (ViVeTool is installed by that tweak if missing).
$featuresTweak = $tweaks | Where-Object Id -eq 'taskbar.features'
$needsFeatures = 'taskbar.top', 'taskbar.small'
$featuresOn = -not $featuresTweak -or $Only -or (Test-Tweak $featuresTweak)

# --- Pick ---------------------------------------------------------------------
if ($Only) {
    $ids = $Only -split ','
    $picked = @($tweaks | Where-Object Id -in $ids)
}
else {
    $groupNames = $tweaks.Group | Select-Object -Unique   # keep file order (Group-Object sorts)
    $groups = foreach ($groupName in $groupNames) {
        $items = foreach ($t in ($tweaks | Where-Object Group -eq $groupName)) {
            $done = Test-Tweak $t
            [pscustomobject]@{
                Label    = $t.Name
                Note     = @(if ($t.Admin) { 'admin' }
                             if ($nilesoft -and $t -eq $classicMenu -and -not $done) { 'always on: Nilesoft Shell needs it' }
                             if (-not $featuresOn -and $t.Id -in $needsFeatures) { 'turns on the taskbar features too' }) -join ' · '
                Value    = $t
                Checked  = -not $done -and -not $t.Optional
                Disabled = $done
            }
        }
        [pscustomobject]@{ Name = $groupName; Description = ''; Items = @($items); Collapsed = $false }
    }
    # Assign inside the branches: `$x = if …` turns an empty array into $null, which reads as Cancelled.
    if ($All) { $picked = @($groups.Items | Where-Object Checked | ForEach-Object Value) }
    else { $picked = Show-CheckboxMenu -Title 'Windows tweaks to apply' -Groups $groups -DisabledText 'already set' }
}

if ($null -eq $picked) { Write-Host 'Cancelled, no tweaks applied.' -ForegroundColor Yellow; return }
if (-not $Only -and $nilesoft -and $classicMenu -notin $picked -and -not (Test-Tweak $classicMenu)) {
    Write-Host 'Nilesoft Shell is installed, so the classic right-click menu is applied too.' -ForegroundColor DarkGray
    $picked = @($picked) + $classicMenu
}
if (-not $featuresOn -and $featuresTweak -notin $picked -and ($picked | Where-Object Id -in $needsFeatures)) {
    Write-Host 'Moving or shrinking the taskbar needs the taskbar features, so they are turned on too.' -ForegroundColor DarkGray
    $picked = @($picked) + $featuresTweak
}
if ($picked.Count -eq 0) { Write-Host 'No tweaks selected.' -ForegroundColor Yellow; return }
if ($DryRun) {
    Write-Host "Dry run: would apply $($picked.Count) tweak(s):" -ForegroundColor Yellow
    $picked | Format-Table Id, Name, Admin -AutoSize | Out-Host
    return
}

# --- Apply ----------------------------------------------------------------------
$needAdmin = @($picked | Where-Object Admin)
$here = if ($isAdmin) { $picked } else { @($picked | Where-Object { -not $_.Admin }) }

$failures = 0
foreach ($t in $here) {
    try { Invoke-Tweak $t; Write-Host "  ✓ $($t.Name)" -ForegroundColor Green }
    catch { $failures++; Write-Host "  ✗ $($t.Name): $_" -ForegroundColor Red }
}
if ($Only) {
    if ($RestartExplorer) {
        # Hidden sign-in re-apply: nobody can read a prompt, just restart Explorer.
        Stop-Process -Name explorer -Force -ErrorAction SilentlyContinue
        exit [int][bool]$failures
    }
    # Elevated child run: keep the window open on failure so the error is readable.
    if ($failures) { Read-Host 'Some tweaks failed. Press Enter to close'; exit 1 }
    exit 0
}

if ($needAdmin.Count -and -not $isAdmin) {
    Write-Host "`nApplying $($needAdmin.Count) admin tweak(s) in an elevated window (accept the UAC prompt)…" -ForegroundColor Cyan
    try {
        $argList = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', "`"$PSCommandPath`"", '-Only', (($needAdmin.Id) -join ','))
        $proc = Start-Process pwsh -Verb RunAs -Wait -PassThru -ArgumentList $argList
        if ($proc.ExitCode -ne 0) { Write-Host "  The elevated run exited with code $($proc.ExitCode)." -ForegroundColor Red }
        else { $needAdmin | ForEach-Object { Write-Host "  ✓ $($_.Name)" -ForegroundColor Green } }
    }
    catch { Write-Host "  Skipped admin tweaks (UAC declined?): $_" -ForegroundColor Yellow }
}

if (-not $Only -and ($picked | Where-Object Restart)) {
    Write-Host "`nRestarting Explorer so the changes show up…" -ForegroundColor DarkGray
    Stop-Process -Name explorer -Force -ErrorAction SilentlyContinue
}
if ($picked | Where-Object Id -eq 'dev.wsl') {
    Write-Host 'Reboot to finish enabling WSL.' -ForegroundColor Yellow
}
if ($picked | Where-Object Id -eq 'lang.enus') {
    Write-Host 'Sign out and back in to switch the display language.' -ForegroundColor Yellow
}
if (($picked | Where-Object Id -eq 'taskbar.features') -and -not (Test-Tweak ($tweaks | Where-Object Id -eq 'taskbar.features'))) {
    Write-Host 'The taskbar features could not be confirmed as enabled.' -ForegroundColor Red
}
elseif ($picked | Where-Object Id -eq 'taskbar.features') {
    $layout = @($picked | Where-Object { $_.Id -like 'taskbar.*' -and -not $_.Admin } | ForEach-Object Id)
    Register-TaskbarReapply $layout
    Write-Host 'Reboot to turn on the new taskbar options. The taskbar layout is applied again at the next sign-in.' -ForegroundColor Yellow
}
