#Requires -Version 7
<#
.SYNOPSIS
    Save Windhawk mods, their settings and your local mods into windhawk/ in this repo.

.DESCRIPTION
    Copies from C:\ProgramData\Windhawk:
      ModsSource\*.wh.cpp          every installed mod's source (incl. your local@ mods)
      Engine\ModsWritable\mod-storage   files mods keep for themselves (theme images, ...)
      EditorWorkspace\Drafts       unfinished mods from the Windhawk editor
    and saves the HKLM\SOFTWARE\Windhawk registry tree (which mods are installed or
    enabled, plus every mod's settings) as windhawk/registry.json.

    Skipped: the compiled mod DLLs (Restore-Windhawk.ps1 compiles them from the sources),
    the symbol cache and the editor's UI cache, which Windhawk rebuilds, and the data mods
    collect while they run: the registry's Engine\ModsWritable tree (history, usage stats,
    notification ids) and per-user mod storage (S-1-5-21-... folders: calendars, notes).
    The one exception: mods that save their settings in ModsWritable (winklok) get those
    setting values, and only those, backed up (see $storedSettings).

    Run it whenever you change mods, then commit. No admin rights needed.

    If Windhawk has no mods installed but the backup has some (Windhawk was just installed on
    this PC), it stops instead of replacing the backup with an empty one. -Force saves anyway.

.PARAMETER Force
    Save even when no mods are installed and that would empty a backup that has mods.

.EXAMPLE
    pwsh lib/Backup-Windhawk.ps1
#>
[CmdletBinding()]
param(
    [switch]$Force,
    [string]$Out = (Join-Path $PSScriptRoot '..' 'windhawk')
)

$ErrorActionPreference = 'Stop'
$data = 'C:\ProgramData\Windhawk'
$regPath = 'HKLM:\SOFTWARE\Windhawk'
if (-not (Test-Path $data) -or -not (Test-Path $regPath)) { throw 'Windhawk is not installed on this PC.' }

# Runtime data mods write for themselves, not settings: kept out of the backup.
$skipKeys = , 'Engine\ModsWritable'

function Export-RegTree([string]$Path, [string]$Rel = '') {
    $key = Get-Item -LiteralPath $Path
    $values = [ordered]@{}
    foreach ($name in $key.GetValueNames()) {
        $kind = $key.GetValueKind($name).ToString()
        $value = $key.GetValue($name, $null, 'DoNotExpandEnvironmentNames')
        if ($kind -eq 'Binary') { $value = [Convert]::ToBase64String($value) }
        $values[$name] = [ordered]@{ kind = $kind; data = $value }
    }
    $keys = [ordered]@{}
    foreach ($child in (Get-ChildItem -LiteralPath $Path | Sort-Object PSChildName)) {
        $childRel = if ($Rel) { "$Rel\$($child.PSChildName)" } else { $child.PSChildName }
        if ($childRel -in $skipKeys) { continue }
        $keys[$child.PSChildName] = Export-RegTree $child.PSPath $childRel
    }
    [ordered]@{ values = $values; keys = $keys }
}

# Never put sign-in data in git (e.g. winklok's google_auth.dat holds a Google login).
$secretPatterns = '*auth*', '*token*', '*secret*', '*credential*', '*password*', '*cookie*'

function Copy-Folder([string]$From, [string]$To, [string]$Filter = '*', [string[]]$SkipDirs = @()) {
    if (-not (Test-Path $From)) { return 0 }
    $count = 0
    foreach ($f in (Get-ChildItem -LiteralPath $From -Recurse -File -Filter $Filter)) {
        $rel = $f.FullName.Substring($From.Length).TrimStart('\')
        if ($SkipDirs | Where-Object { $rel -like "$_\*" }) { continue }
        if ($rel -match '(^|\\)S-1-5-21-[\d-]+\\') { continue }   # per-user data (calendars, notes, accounts)
        if ($Filter -eq '*' -and ($secretPatterns | Where-Object { $f.Name -like $_ })) {
            Write-Host "  Not backed up (looks like sign-in data): $rel" -ForegroundColor DarkYellow
            continue
        }
        $dest = Join-Path $To $rel
        New-Item -ItemType Directory -Path (Split-Path $dest) -Force | Out-Null
        try { Copy-Item -LiteralPath $f.FullName -Destination $dest -Force; $count++ }
        catch { Write-Warning "Skipped (in use?): $rel" }
    }
    $count
}

# A fresh Windhawk with no mods would replace a good backup with an empty one.
$mods = @(Get-ChildItem "$regPath\Engine\Mods" -ErrorAction SilentlyContinue)
$backedUp = @(Get-ChildItem "$Out\ModsSource" -Filter '*.wh.cpp' -File -ErrorAction SilentlyContinue).Count
if (-not $mods.Count -and $backedUp -and -not $Force) {
    throw "Windhawk has no mods installed on this PC, but the backup has $backedUp. Not replacing it (restore it with lib/Restore-Windhawk.ps1, or run this with -Force to empty it)."
}

# Start clean so mods you removed don't linger in the backup.
if (Test-Path $Out) { Remove-Item $Out -Recurse -Force }
New-Item -ItemType Directory -Path $Out -Force | Out-Null

$sources = Copy-Folder "$data\ModsSource" "$Out\ModsSource" '*.wh.cpp'
# explorer-steam-games rebuilds its storage from the Steam games installed on each PC.
$storage = Copy-Folder "$data\Engine\ModsWritable\mod-storage" "$Out\mod-storage" -SkipDirs 'explorer-steam-games'
$drafts = Copy-Folder "$data\EditorWorkspace\Drafts" "$Out\Drafts"

$tree = Export-RegTree $regPath

# Some mods save their settings with Wh_SetIntValue, which lands in ModsWritable\<mod>\LocalStorage
# next to their runtime data (notes, todos, state), not in the Settings key. Keep only these values.
# winklok: what its Settings::Save() writes plus tabOrder, without panelX (pixels, depends on the screen).
$storedSettings = @{
    'local@winklok' = 'showPreviews', 'stacked', 'showBell', 'bellSide', 'bellSize', 'bellDnd',
                      'codeOffer', 'codePos', 'codeKey', 'showWeeks',
                      'showSeconds', 'hour24', 'acrylic', 'timerSound', 'alarmSound', 'alarmSnooze', 'notifMode',
                      'tabMask', 'tabOrder'
}
$writable = [ordered]@{ values = [ordered]@{}; keys = [ordered]@{} }
foreach ($id in $storedSettings.Keys | Sort-Object) {
    $key = Get-Item -LiteralPath "$regPath\Engine\ModsWritable\$id\LocalStorage" -ErrorAction SilentlyContinue
    if (-not $key) { continue }
    $values = [ordered]@{}
    foreach ($name in $storedSettings[$id] | Where-Object { $_ -in $key.GetValueNames() }) {
        $values[$name] = [ordered]@{ kind = $key.GetValueKind($name).ToString(); data = $key.GetValue($name) }
    }
    if ($values.Count) {
        $writable.keys[$id] = [ordered]@{ values = [ordered]@{}; keys = [ordered]@{ LocalStorage = [ordered]@{ values = $values; keys = [ordered]@{} } } }
    }
}
if ($writable.keys.Count) { $tree.keys.Engine.keys['ModsWritable'] = $writable }

$tree | ConvertTo-Json -Depth 50 | Set-Content "$Out\registry.json" -Encoding utf8

# A sorted list of every file with its hash: chezmoi watches this to know when to offer a restore.
Get-ChildItem $Out -Recurse -File | Where-Object Name -ne 'manifest.txt' | Sort-Object FullName | ForEach-Object {
    '{0}  {1}' -f (Get-FileHash $_.FullName -Algorithm SHA256).Hash.ToLower(), $_.FullName.Substring((Resolve-Path $Out).Path.Length + 1).Replace('\', '/')
} | Set-Content "$Out\manifest.txt" -Encoding utf8

$enabled = @($mods | Where-Object { -not $_.GetValue('Disabled') }).Count
$size = (Get-ChildItem $Out -Recurse -File | Measure-Object Length -Sum).Sum / 1MB
Write-Host ("Backed up {0} mods ({1} enabled): {2} sources, {3} mod-storage files, {4} drafts, {5:N1} MB." -f `
        $mods.Count, $enabled, $sources, $storage, $drafts, $size) -ForegroundColor Green
Write-Host "Now commit: git add windhawk && git commit -m 'Update Windhawk backup'" -ForegroundColor DarkGray
