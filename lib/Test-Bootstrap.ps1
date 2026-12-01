#Requires -Version 7
<#
.SYNOPSIS
    Rehearse a new-PC setup on this PC without changing anything.

.DESCRIPTION
    Clones the repo into a temporary folder and runs `chezmoi init --apply` against it,
    exactly like a new PC would, except that:
      - files are written to a fake home folder in the temp folder, not your real one;
      - chezmoi uses its own config and state there, so your real chezmoi state is untouched
        (run_once / run_onchange scripts will still run next time for real);
      - WINDOTFILES_DRYRUN is set, so the package picker and tweaks menu are shown
        but nothing is installed or changed;
      - WINDOTFILES_FRESH is set, so the picker ignores what's installed on this PC and
        every package is selectable, as on a new PC (use -CheckInstalled to turn this off).

.PARAMETER Repo
    What to clone. Defaults to GitHub; pass the local repo folder to test commits you haven't pushed.

.PARAMETER Keep
    Keep the temp folder afterwards so you can look at the generated files.

.EXAMPLE
    pwsh lib/Test-Bootstrap.ps1
    pwsh lib/Test-Bootstrap.ps1 -Repo . -Keep
#>
[CmdletBinding()]
param(
    [string]$Repo = 'https://github.com/notachraf/windotfiles.git',
    [switch]$Keep,
    [switch]$CheckInstalled   # mark apps installed on this PC (by default the picker acts like a new PC)
)

$ErrorActionPreference = 'Stop'
$env:Path = $env:Path -replace '"', ''   # a stray quote in PATH hides git from chezmoi
if (Test-Path $Repo) { $Repo = 'file:///' + ((Resolve-Path $Repo).Path -replace '\\', '/') }   # local clone (committed work only)

$root = Join-Path ([IO.Path]::GetTempPath()) "windotfiles-test-$(Get-Date -Format yyyyMMdd-HHmmss)"
$common = @(
    '--source', "$root\source",
    '--config', "$root\chezmoi.toml",
    '--persistent-state', "$root\chezmoistate.boltdb",
    '--destination', "$root\home"
)
New-Item -ItemType Directory -Path "$root\home" -Force | Out-Null

$env:WINDOTFILES_DRYRUN = '1'
if (-not $CheckInstalled) { $env:WINDOTFILES_FRESH = '1' }   # picker acts like a new PC
try {
    Write-Host "Test folder: $root" -ForegroundColor Cyan
    Write-Host "Cloning $Repo and applying (dry run)…`n" -ForegroundColor Cyan
    chezmoi init --apply $Repo @common `
        --promptString 'Git user name=Test User' --promptString 'Git email=test@example.com' `
        --promptString 'UniGetUI cloud backup gist id or URL (optional, Enter to skip)='
    if ($LASTEXITCODE -ne 0) { throw "chezmoi exited with code $LASTEXITCODE" }

    Write-Host "`nFiles chezmoi wrote to the fake home folder:" -ForegroundColor Cyan
    Get-ChildItem "$root\home" -Recurse -File -Force | ForEach-Object { '  ' + $_.FullName.Substring("$root\home\".Length) }

    Write-Host "`nRendered .gitconfig:" -ForegroundColor Cyan
    Get-Content "$root\home\.gitconfig" | ForEach-Object { "  $_" }
    Write-Host "`nTest passed." -ForegroundColor Green
}
finally {
    Remove-Item Env:WINDOTFILES_DRYRUN, Env:WINDOTFILES_FRESH -ErrorAction SilentlyContinue
    if ($Keep) { Write-Host "Kept: $root" -ForegroundColor DarkGray }
    else { Remove-Item $root -Recurse -Force -ErrorAction SilentlyContinue }
}
