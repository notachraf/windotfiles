#Requires -Version 7
<#
.SYNOPSIS
    Update every snapshot in this repo: Windhawk (windhawk/), then the app settings (apps/).

.DESCRIPTION
    Runs lib/Backup-Windhawk.ps1 and lib/Backup-Apps.ps1, then shows what changed so you
    know what to commit. If Windhawk isn't installed, that part is skipped and the app
    settings are still saved. No admin rights needed.

    Your PowerShell profile runs lib/Test-Snapshots.ps1, which reminds you to run this
    when the live settings have moved on from the snapshot.

.EXAMPLE
    pwsh lib/Backup-All.ps1
#>
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path

$failed = 0
foreach ($script in 'Backup-Windhawk.ps1', 'Backup-Apps.ps1') {
    Write-Host "`n$script" -ForegroundColor Cyan
    try { & (Join-Path $PSScriptRoot $script) }
    catch { Write-Host "  $script failed: $_" -ForegroundColor Red; $failed++ }
}

Write-Host "`nChanged (commit these):" -ForegroundColor Cyan
$changes = git -C $repo status --short -- apps windhawk
if ($changes) { $changes | ForEach-Object { Write-Host "  $_" } }
else { Write-Host '  nothing, the snapshots were already up to date.' -ForegroundColor DarkGray }
if ($changes) { Write-Host "Now commit: git add apps windhawk && git commit -m 'Update settings backups'" -ForegroundColor DarkGray }
if ($failed) { exit 1 }
