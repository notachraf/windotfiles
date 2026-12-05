#Requires -Version 7
<#
.SYNOPSIS
    Update every snapshot in this repo: Windhawk (windhawk/), then the app settings (apps/).

.DESCRIPTION
    Runs lib/Backup-Windhawk.ps1 and lib/Backup-Apps.ps1, then shows what changed so you
    know what to commit. If Windhawk isn't installed, that part is skipped and the app
    settings are still saved. No admin rights needed.

    Only what you name is saved: apps with -Only, Windhawk with -Windhawk, or everything
    with -All. So an app, or Windhawk, that was just installed and is still on its defaults
    can't replace its backup unless you ask for it.

    Your PowerShell profile runs lib/Test-Snapshots.ps1, which reminds you to run this
    when the live settings have moved on from the snapshot, naming what changed.

.EXAMPLE
    pwsh lib/Backup-All.ps1 -Windhawk -Only flowlauncher,notepadpp

.EXAMPLE
    pwsh lib/Backup-All.ps1 -All
#>
[CmdletBinding()]
param(
    [string[]]$Only,
    [switch]$Windhawk,
    [switch]$All
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$Only = @($Only -split ',' | ForEach-Object Trim | Where-Object { $_ })

if (-not $Only -and -not $Windhawk -and -not $All) {
    Write-Host 'Say what to back up, so something just installed on this PC does not replace its backup:' -ForegroundColor Yellow
    Write-Host '  pwsh lib/Backup-All.ps1 -Windhawk -Only flowlauncher,notepadpp   # Windhawk and these apps'
    Write-Host '  pwsh lib/Backup-All.ps1 -All                                     # Windhawk and every app'
    exit 1
}

$failed = 0
if ($Windhawk -or $All) {
    Write-Host "`nBackup-Windhawk.ps1" -ForegroundColor Cyan
    try { & (Join-Path $PSScriptRoot 'Backup-Windhawk.ps1') }
    catch { Write-Host "  Backup-Windhawk.ps1 failed: $_" -ForegroundColor Red; $failed++ }
}
if ($Only -or $All) {
    Write-Host "`nBackup-Apps.ps1" -ForegroundColor Cyan
    $pick = if ($All) { @{ All = $true } } else { @{ Only = $Only } }
    try { & (Join-Path $PSScriptRoot 'Backup-Apps.ps1') @pick }
    catch { Write-Host "  Backup-Apps.ps1 failed: $_" -ForegroundColor Red; $failed++ }
}

Write-Host "`nChanged (commit these):" -ForegroundColor Cyan
$changes = git -C $repo status --short -- apps windhawk
if ($changes) { $changes | ForEach-Object { Write-Host "  $_" } }
else { Write-Host '  nothing, the snapshots were already up to date.' -ForegroundColor DarkGray }
if ($changes) { Write-Host "Now commit: git add apps windhawk && git commit -m 'Update settings backups'" -ForegroundColor DarkGray }
if ($failed) { exit 1 }
