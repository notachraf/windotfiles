#Requires -Version 7
<#
.SYNOPSIS
    Restore Windhawk mods and settings from windhawk/ in this repo.

.DESCRIPTION
    Installs Windhawk with winget if it's missing (after the pick). First shows a checklist of
    the backed-up mods with a short description of each, split into the ones that were
    enabled in the backup (checked) and the ones that were disabled (unchecked). Only
    the mods you check are restored, and they are restored enabled.

    Then, in one elevated window: stops the Windhawk service, copies the picked mods'
    sources and storage (plus editor drafts) into C:\ProgramData\Windhawk, writes their
    saved registry keys back to HKLM\SOFTWARE\Windhawk, compiles each one's DLL from its
    source with Windhawk's bundled compiler (under the file name the registry points
    at), and starts the service again. DLLs that already exist are not rebuilt.

    Mods that exist on this PC but are not picked are left alone.

.PARAMETER Yes
    Don't show the checklist: restore every mod, enabled or disabled as in the backup.

.PARAMETER Only
    Comma-separated mod ids to restore (enabled), without the checklist.

.EXAMPLE
    pwsh lib/Restore-Windhawk.ps1

.EXAMPLE
    pwsh lib/Restore-Windhawk.ps1 -Only taskbar-icon-size,start-everything
#>
[CmdletBinding()]
param(
    [string]$From = (Join-Path $PSScriptRoot '..' 'windhawk'),
    [switch]$Yes,
    [string]$Only,
    [switch]$DryRun,
    # The signed-in user, passed through to the elevated window (which may run as another account).
    [string]$UserSid = [Security.Principal.WindowsIdentity]::GetCurrent().User.Value,
    # Set by the non-elevated run: the elevated window also writes its progress here,
    # and the window you started from prints it as it comes.
    [string]$LogFile
)

$ErrorActionPreference = 'Stop'
if ($env:WINDOTFILES_DRYRUN) { $DryRun = $true }
$From = (Resolve-Path $From -ErrorAction SilentlyContinue).Path
$data = 'C:\ProgramData\Windhawk'

if (-not $From -or -not (Test-Path "$From\registry.json")) {
    Write-Host 'No Windhawk backup in this repo (run lib/Backup-Windhawk.ps1 on the old PC). Skipping.' -ForegroundColor Yellow
    return
}
$windhawkExe = 'C:\Program Files\Windhawk\windhawk.exe'

$registry = Get-Content "$From\registry.json" -Raw | ConvertFrom-Json -AsHashtable
$mods = $registry.keys.Engine.keys.Mods.keys
$isEnabled = { param($id) -not $mods[$id].values['Disabled'].data }

# Display name and one-line description from the mod source's header (// @name, // @description).
function Get-ModInfo([string]$Id) {
    $src = Join-Path $From "ModsSource\$Id.wh.cpp"
    $head = if (Test-Path -LiteralPath $src) { (Get-Content -LiteralPath $src -TotalCount 80) -join "`n" } else { '' }
    $tag = { param($n) $m = [regex]::Match($head, "(?m)^//[ \t]+@$n[ \t]+(.+?)\s*$"); if ($m.Success) { $m.Groups[1].Value } }
    [pscustomobject]@{ Name = (& $tag 'name') ?? $Id; Description = & $tag 'description' }
}

# --- Pick ---------------------------------------------------------------------
# $enablePicked: picked mods are switched on. Off only for -Yes, which keeps the backup as is.
$enablePicked = $true
if ($Only) {
    $wanted = @($Only -split ',' | ForEach-Object Trim | Where-Object { $_ })
    $picked = @($wanted | Where-Object { $mods.ContainsKey($_) })
    $unknown = @($wanted | Where-Object { $_ -notin $picked })
    if ($unknown) { Write-Host "Not in the backup, skipped: $($unknown -join ', ')" -ForegroundColor Yellow }
}
elseif ($Yes -or [Console]::IsInputRedirected -or [Console]::IsOutputRedirected) {
    $picked = @($mods.Keys)
    $enablePicked = $false
}
else {
    . (Join-Path $PSScriptRoot 'Menu.ps1')
    $items = foreach ($id in $mods.Keys) {
        $info = Get-ModInfo $id
        [pscustomobject]@{
            Label    = $info.Name
            Note     = @(if ($id -like 'local@*') { 'local mod' }
                         if (Test-Path "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$id") { 'on this PC, settings get replaced' }) -join ' · '
            Detail   = $info.Description ?? '(no description)'
            Value    = $id
            Checked  = [bool](& $isEnabled $id)
            Disabled = $false
        }
    }
    $items = @($items | Sort-Object Label)
    $groups = @(
        [pscustomobject]@{ Name = 'Enabled in the backup'; Description = 'restored by default'; Items = @($items | Where-Object Checked); Collapsed = $false }
        [pscustomobject]@{ Name = 'Disabled in the backup'; Description = 'check to restore them, enabled'; Items = @($items | Where-Object { -not $_.Checked }); Collapsed = $false }
    ) | Where-Object { $_.Items.Count }
    $picked = Show-CheckboxMenu -Title 'Windhawk mods to restore' -Groups $groups
    if ($null -eq $picked) { Write-Host 'Cancelled, no Windhawk mods restored.' -ForegroundColor Yellow; return }
}
if ($picked.Count -eq 0) { Write-Host 'No Windhawk mods selected.' -ForegroundColor Yellow; return }

# Keep only the picked mods in the tree that gets written to the registry and compiled.
foreach ($id in @($mods.Keys)) {
    if ($id -notin $picked) { $mods.Remove($id) }
    elseif ($enablePicked) { $mods[$id].values['Disabled'] = @{ kind = 'DWord'; data = 0 } }
}
# Settings some mods keep in ModsWritable (see Backup-Windhawk.ps1): restore them for picked mods only.
$writable = $registry.keys.Engine.keys['ModsWritable']
if ($writable) { foreach ($id in @($writable.keys.Keys)) { if ($id -notin $picked) { $writable.keys.Remove($id) } } }
$modNames = @($mods.Keys)
$enabledCount = @($modNames | Where-Object { & $isEnabled $_ }).Count

if ($DryRun) {
    if (-not (Test-Path $windhawkExe)) { Write-Host 'Dry run: would install Windhawk (RamenSoftware.Windhawk) with winget first.' -ForegroundColor Yellow }
    Write-Host "Dry run: would restore $($modNames.Count) Windhawk mods ($enabledCount enabled) from $From and compile their DLLs:" -ForegroundColor Yellow
    foreach ($id in $modNames | Sort-Object) { Write-Host "  $id$(if (-not (& $isEnabled $id)) { ' (disabled)' })" }
    return
}

# Installed only now, once there is something to restore (not for a cancelled pick or a dry run).
if (-not (Test-Path $windhawkExe)) {
    Write-Host 'Windhawk is not installed, installing it with winget (accept the UAC prompt)…' -ForegroundColor Cyan
    winget install --id RamenSoftware.Windhawk --exact --source winget --silent `
        --accept-package-agreements --accept-source-agreements --disable-interactivity | Out-Host
    if (-not (Test-Path $windhawkExe)) {
        Write-Host "Windhawk could not be installed (winget exit code $LASTEXITCODE). Install it, then run lib/Restore-Windhawk.ps1." -ForegroundColor Red
        exit 1
    }
}

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
if (-not $isAdmin) {
    Write-Host 'Restoring in an elevated window (accept the UAC prompt)…' -ForegroundColor Cyan
    $log = Join-Path ([IO.Path]::GetTempPath()) "windhawk-restore-$PID.log"
    Set-Content -LiteralPath $log -Value $null
    # Hand the pick to the elevated window: -Only for a checklist pick, -Yes for "everything as is".
    $pick = if ($enablePicked) { '-Only', "`"$($modNames -join ',')`"" } else { , '-Yes' }
    try {
        $proc = Start-Process pwsh -Verb RunAs -PassThru -ArgumentList (@(
            '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', "`"$PSCommandPath`"", '-From', "`"$From`"", '-UserSid', $UserSid, '-LogFile', "`"$log`"") + $pick)
    }
    catch {
        Remove-Item -LiteralPath $log -ErrorAction SilentlyContinue
        Write-Host 'Windhawk restore skipped: the UAC prompt was declined. Run lib/Restore-Windhawk.ps1 to try again.' -ForegroundColor Yellow
        return
    }
    # Echo the elevated window's progress here. Not Start-Process -Wait: that waits for the
    # whole process tree, and the log has to be read while it runs.
    $stream = [IO.FileStream]::new($log, 'Open', 'Read', 'ReadWrite, Delete')
    $reader = [IO.StreamReader]::new($stream)
    try {
        do {
            $exited = $proc.WaitForExit(250)
            while ($null -ne ($line = $reader.ReadLine())) { Write-Host "  $line" }
        } until ($exited)
    }
    finally { $reader.Dispose(); Remove-Item -LiteralPath $log -ErrorAction SilentlyContinue }
    if ($proc.ExitCode -eq 0) { Write-Host "Windhawk restored: $($modNames.Count) mods." -ForegroundColor Green }
    else { Write-Host "Windhawk restore failed (exit code $($proc.ExitCode))." -ForegroundColor Red }
    return
}

# Write-Host, plus a copy in -LogFile for the window that started this one.
function Write-Log([string]$Message, [string]$Color) {
    if ($Color) { Write-Host $Message -ForegroundColor $Color } else { Write-Host $Message }
    if ($LogFile) { Add-Content -LiteralPath $LogFile -Value $Message }
}

function Import-RegTree([Microsoft.Win32.RegistryKey]$Parent, [string]$Name, $Node) {
    $key = $Parent.CreateSubKey($Name)
    try {
        foreach ($v in $Node.values.GetEnumerator()) {
            $kind = [Microsoft.Win32.RegistryValueKind]$v.Value.kind
            # Plain if/else: a switch would unroll byte[] / string[] into object[].
            $d = $v.Value.data
            if ($kind -eq 'Binary') { $key.SetValue($v.Key, [byte[]][Convert]::FromBase64String("$d"), $kind) }
            elseif ($kind -eq 'DWord') { $key.SetValue($v.Key, [int]$d, $kind) }
            elseif ($kind -eq 'QWord') { $key.SetValue($v.Key, [long]$d, $kind) }
            elseif ($kind -eq 'MultiString') { $key.SetValue($v.Key, [string[]]@($d), $kind) }
            else { $key.SetValue($v.Key, [string]$d, $kind) }
        }
        foreach ($k in $Node.keys.GetEnumerator()) { Import-RegTree $key $k.Key $k.Value }
    }
    finally { $key.Close() }
}

function Copy-Folder([string]$Src, [string]$Dest) {
    if (-not (Test-Path $Src)) { return }
    New-Item -ItemType Directory -Path $Dest -Force | Out-Null
    Copy-Item -Path "$Src\*" -Destination $Dest -Recurse -Force
}

# Some mods (winklok) keep their data in a folder named after the Windows user's SID.
# A new PC gives you a new SID, so the backed-up SID folder is copied under this user's SID.
function Copy-ModStorage([string]$Src, [string]$Dest, [string]$Sid, [string[]]$Ids) {
    if (-not (Test-Path $Src)) { return }
    foreach ($mod in Get-ChildItem -LiteralPath $Src -Directory | Where-Object Name -In $Ids) {
        $target = Join-Path $Dest $mod.Name
        New-Item -ItemType Directory -Path $target -Force | Out-Null
        $sidDirs = @(Get-ChildItem -LiteralPath $mod.FullName -Directory | Where-Object Name -Match '^S-1-5-21-[\d-]+$')
        foreach ($item in Get-ChildItem -LiteralPath $mod.FullName) {
            if ($sidDirs.Count -eq 1 -and $item.FullName -eq $sidDirs[0].FullName) {
                Copy-Folder $item.FullName (Join-Path $target $Sid)
            }
            else {
                Copy-Item -LiteralPath $item.FullName -Destination $target -Recurse -Force
            }
        }
        if ($sidDirs.Count -gt 1) {
            Write-Log "  $($mod.Name): backup has data for $($sidDirs.Count) users, copied as is." Yellow
        }
    }
}

# The repo keeps mod sources, not DLLs. Build each mod the way Windhawk's editor does
# (CompilerUtils.compileModInternal in Windhawk's VS Code extension): same clang flags,
# source on stdin, written to Engine\Mods\<32|64>\<LibraryFileName> so the registry finds it.
function Get-CompilerOptions([string]$Source) {
    $line = [regex]::Match($Source, '(?m)^//[ \t]+@compilerOptions[ \t]+(.*?)\s*$')
    if (-not $line.Success) { return @() }
    @([regex]::Matches($line.Groups[1].Value, '"[^"]*"|''[^'']*''|\S+') | ForEach-Object { $_.Value.Trim('"', "'") })
}

function Build-WindhawkMod([string]$ModId, [string]$Version, [string]$Source, [string]$Target, [string]$OutDll) {
    $install = 'C:\Program Files\Windhawk'
    $engine = (Get-Content "$install\windhawk.ini" | Where-Object { $_ -match '^EnginePath=' }) -replace '^EnginePath=', ''
    $sub = @{ 'i686-w64-mingw32' = '32'; 'x86_64-w64-mingw32' = '64' }[$Target]
    $quotedId = $ModId.Replace('"', '\"')
    $quotedVersion = $Version.Replace('"', '\"')
    $psi = [Diagnostics.ProcessStartInfo]::new("$install\Compiler\bin\clang++.exe")
    foreach ($a in @(
            '-std=c++23', '-O2', '-shared', '-DUNICODE', '-D_UNICODE',
            '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-D_WIN32_IE=0x0A00', '-DNTDDI_VERSION=0x0A000008',
            '-D__USE_MINGW_ANSI_STDIO=0', '-DWH_MOD', "-DWH_MOD_ID=L`"$quotedId`"", "-DWH_MOD_VERSION=L`"$quotedVersion`"",
            "$install\$engine\$sub\windhawk.lib", '-x', 'c++', '-', '-include', 'windhawk_api.h',
            '-target', $Target, '-Wl,--export-all-symbols', '-o', $OutDll) + (Get-CompilerOptions $Source)) {
        $psi.ArgumentList.Add($a)
    }
    $psi.WorkingDirectory = "$install\Compiler"
    $psi.RedirectStandardInput = $psi.RedirectStandardOutput = $psi.RedirectStandardError = $true
    $psi.StandardInputEncoding = [Text.UTF8Encoding]::new($false)
    $psi.UseShellExecute = $false
    $psi.CreateNoWindow = $true
    New-Item -ItemType Directory -Path (Split-Path $OutDll) -Force | Out-Null
    $p = [Diagnostics.Process]::Start($psi)
    $stderr = $p.StandardError.ReadToEndAsync()
    $null = $p.StandardOutput.ReadToEndAsync()
    $p.StandardInput.Write($Source)
    $p.StandardInput.Close()
    $p.WaitForExit()
    if ($p.ExitCode -ne 0) {
        $errors = ($stderr.Result -split '\r?\n' | Select-Object -First 5) -join ' '
        throw "clang exit code $($p.ExitCode): $errors"
    }
}

# Every compile target the backed-up mods need whose DLL isn't on this PC yet.
function Get-ModBuilds($Mods) {
    foreach ($id in $Mods.Keys) {
        $v = $Mods[$id].values
        $lib = $v['LibraryFileName'].data
        if (-not $lib) { continue }
        $archs = @("$($v['Architecture'].data)".Split('|') | Where-Object { $_ })
        if (-not $archs) { $archs = 'x86', 'x86-64' }
        foreach ($arch in $archs) {
            $target = @{ 'x86' = 'i686-w64-mingw32'; 'x86-64' = 'x86_64-w64-mingw32'; 'amd64' = 'x86_64-w64-mingw32' }[$arch]
            if (-not $target) { continue }
            $sub = if ($target -like 'i686*') { '32' } else { '64' }
            [pscustomobject]@{ Id = $id; Version = "$($v['Version'].data)"; Target = $target; Dll = "$data\Engine\Mods\$sub\$lib" }
        }
    }
}

function Build-AllMods($Mods) {
    if ([Runtime.InteropServices.RuntimeInformation]::OSArchitecture -eq 'Arm64') {
        Write-Log '  ARM64 PC: mods are not compiled here. In Windhawk, open each mod and update or recompile it.' Yellow
        return
    }
    # What Windhawk's editor copies next to the mods when it starts (CompilerUtils.copyCompilerLibs).
    foreach ($t in @{ '32' = 'i686-w64-mingw32'; '64' = 'x86_64-w64-mingw32' }.GetEnumerator()) {
        $bin = "C:\Program Files\Windhawk\Compiler\$($t.Value)\bin"
        New-Item -ItemType Directory -Path "$data\Engine\Mods\$($t.Key)" -Force | Out-Null
        foreach ($pair in ('libc++.dll', 'libc++.whl'), ('libunwind.dll', 'libunwind.whl'), ('windhawk-mod-shim.dll', 'windhawk-mod-shim.dll')) {
            $dest = "$data\Engine\Mods\$($t.Key)\$($pair[1])"
            if (-not (Test-Path $dest)) { Copy-Item "$bin\$($pair[0])" $dest }
        }
    }

    $builds = @(Get-ModBuilds $Mods | Where-Object { -not (Test-Path -LiteralPath $_.Dll) })
    if (-not $builds) { Write-Log 'All mod DLLs are already compiled.'; return }
    Write-Log "Compiling $($builds.Count) mod DLLs with Windhawk's compiler (a few minutes)…"
    $getOptions = ${function:Get-CompilerOptions}.ToString()
    $build = ${function:Build-WindhawkMod}.ToString()
    $sources = "$data\ModsSource"
    # Each job returns its result, and this loop prints it as soon as that job finishes
    # (Write-Log isn't defined inside the parallel runspaces).
    $done = 0
    $failed = [Collections.Generic.List[string]]::new()
    $builds | ForEach-Object -ThrottleLimit ([Environment]::ProcessorCount) -Parallel {
        ${function:Get-CompilerOptions} = $using:getOptions
        ${function:Build-WindhawkMod} = $using:build
        $b = $_
        $src = Join-Path $using:sources "$($b.Id).wh.cpp"
        $name = "$($b.Id) ($($b.Target))"
        try {
            if (-not (Test-Path -LiteralPath $src)) { throw 'no source in the backup' }
            Build-WindhawkMod $b.Id $b.Version (Get-Content -LiteralPath $src -Raw) $b.Target $b.Dll
            [pscustomobject]@{ Name = $name; Error = $null }
        }
        catch { [pscustomobject]@{ Name = $name; Error = $_.Exception.Message } }
    } | ForEach-Object {
        $done++
        if ($_.Error) { $failed.Add("$($_.Name): $($_.Error)"); Write-Log "  [$done/$($builds.Count)] $($_.Name): failed" Yellow }
        else { Write-Log "  [$done/$($builds.Count)] $($_.Name)" }
    }
    foreach ($f in $failed) { Write-Log "  Could not compile $f" Yellow }
    if ($failed) { Write-Log '  Open those mods in Windhawk and update or recompile them.' Yellow }
}

try {
    Write-Log 'Stopping Windhawk…'
    Stop-Service Windhawk -Force -ErrorAction SilentlyContinue
    Get-Process windhawk -ErrorAction SilentlyContinue | Stop-Process -Force

    Write-Log 'Copying mods…'
    New-Item -ItemType Directory -Path "$data\ModsSource" -Force | Out-Null
    foreach ($id in $modNames) {
        $src = "$From\ModsSource\$id.wh.cpp"
        if (Test-Path -LiteralPath $src) { Copy-Item -LiteralPath $src -Destination "$data\ModsSource" -Force }
    }
    Copy-ModStorage "$From\mod-storage" "$data\Engine\ModsWritable\mod-storage" $UserSid $modNames
    Copy-Folder "$From\Drafts" "$data\EditorWorkspace\Drafts"

    Write-Log 'Restoring settings…'
    # Open only Windhawk's own key for writing, not all of HKLM\SOFTWARE.
    Import-RegTree ([Microsoft.Win32.Registry]::LocalMachine) 'SOFTWARE\Windhawk' $registry

    Build-AllMods $registry.keys.Engine.keys.Mods.keys

    Write-Log 'Starting Windhawk…'
    Start-Service Windhawk
    Write-Log "Restored $($modNames.Count) mods ($enabledCount enabled). Restart Explorer or sign out if a taskbar mod doesn't show up." Green
}
catch {
    Write-Log "Restore failed: $_" Red
    Start-Service Windhawk -ErrorAction SilentlyContinue
    Read-Host 'Press Enter to close'
    exit 1
}
