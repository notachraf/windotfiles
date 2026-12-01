<#
.SYNOPSIS
    Set up just the terminal: Windows Terminal, PowerShell 7, starship, eza, zoxide,
    fastfetch, Terminal-Icons and the JetBrainsMono Nerd Font, with this repo's configs.

.DESCRIPTION
    For people who want the shell and terminal without the rest of windotfiles (no chezmoi,
    package picker, Windows tweaks, git/SSH configs or app restores).

      1. Installs the tools with winget (and Terminal-Icons from the PowerShell Gallery).
         Tools already on PATH are skipped.
      2. Copies the configs into your user folder:
           ~\.config\starship.toml
           ~\.config\fastfetch\config.jsonc and presets\
           Documents\PowerShell\Microsoft.PowerShell_profile.ps1 (+ powershell.config.json)
           Windows Terminal settings.json
         A file that would change is backed up first as <name>.bak-<timestamp>.

    Run from a clone, it uses that clone's files. Run through `irm | iex`, it downloads them
    from GitHub (set $env:WINDOTFILES_RAW to use a fork, e.g.
    https://raw.githubusercontent.com/<you>/windotfiles/main).

    Works in Windows PowerShell 5.1 and PowerShell 7.

.PARAMETER SkipPackages
    Only copy the configs, install nothing.

.PARAMETER SkipTerminalSettings
    Leave your Windows Terminal settings.json alone. Pick the font and color scheme yourself:
    JetBrainsMono Nerd Font Mono and One Half Dark.

.PARAMETER Sandbox
    Write the configs under this folder instead of your user folder (for rehearsals).

.EXAMPLE
    irm https://raw.githubusercontent.com/notachraf/windotfiles/main/lib/Install-Terminal.ps1 | iex
    pwsh lib/Install-Terminal.ps1 -DryRun
    & ([scriptblock]::Create((irm https://raw.githubusercontent.com/notachraf/windotfiles/main/lib/Install-Terminal.ps1))) -SkipTerminalSettings
#>
[CmdletBinding()]
param(
    [switch]$SkipPackages,
    [switch]$SkipTerminalSettings,
    [switch]$DryRun,   # show what would be installed and copied, change nothing
    [string]$Sandbox
)

$ErrorActionPreference = 'Stop'
if ($env:WINDOTFILES_DRYRUN) { $DryRun = $true }
$raw = if ($env:WINDOTFILES_RAW) { $env:WINDOTFILES_RAW.TrimEnd('/') } else { 'https://raw.githubusercontent.com/notachraf/windotfiles/main' }

function Update-SessionPath {
    $env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
}

function Test-NerdFont {
    $dirs = @("$env:WINDIR\Fonts", "$env:LOCALAPPDATA\Microsoft\Windows\Fonts")
    foreach ($d in $dirs) {
        if (Get-ChildItem -Path $d -Filter 'JetBrainsMonoNerdFont*' -ErrorAction SilentlyContinue | Select-Object -First 1) { return $true }
    }
    $false
}

# --- 1. Packages -----------------------------------------------------------------
if (-not $SkipPackages) {
    if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
        throw "winget not found. Open the Microsoft Store, update 'App Installer', then run this again."
    }
    Update-SessionPath

    # winget id -> how to tell it's already installed
    $packages = @(
        @{ Id = 'Microsoft.PowerShell';          Name = 'PowerShell 7';            Test = { Get-Command pwsh -ErrorAction SilentlyContinue } }
        @{ Id = 'Microsoft.WindowsTerminal';     Name = 'Windows Terminal';        Test = { Get-Command wt -ErrorAction SilentlyContinue } }
        @{ Id = 'Starship.Starship';             Name = 'starship';                Test = { Get-Command starship -ErrorAction SilentlyContinue } }
        @{ Id = 'DEVCOM.JetBrainsMonoNerdFont';  Name = 'JetBrainsMono Nerd Font'; Test = { Test-NerdFont } }
        @{ Id = 'eza-community.eza';             Name = 'eza';                     Test = { Get-Command eza -ErrorAction SilentlyContinue } }
        @{ Id = 'ajeetdsouza.zoxide';            Name = 'zoxide';                  Test = { Get-Command zoxide -ErrorAction SilentlyContinue } }
        @{ Id = 'Fastfetch-cli.Fastfetch';       Name = 'fastfetch';               Test = { Get-Command fastfetch -ErrorAction SilentlyContinue } }
    )

    foreach ($p in $packages) {
        if (& $p.Test) { Write-Host "  [ok] $($p.Name)" -ForegroundColor DarkGray; continue }
        if ($DryRun) { Write-Host "  would install $($p.Name) ($($p.Id))" -ForegroundColor Cyan; continue }
        Write-Host "Installing $($p.Name)..." -ForegroundColor Cyan
        winget install --id $p.Id --exact --source winget --silent --accept-package-agreements --accept-source-agreements
        if ($LASTEXITCODE) { Write-Warning "winget couldn't install $($p.Id) (exit code $LASTEXITCODE)." }
    }
    Update-SessionPath

    # Terminal-Icons goes into PowerShell 7's module folder, since that's where the profile runs.
    if (Get-Command pwsh -ErrorAction SilentlyContinue) {
        $hasIcons = pwsh -NoProfile -NoLogo -Command "[bool](Get-Module -ListAvailable -Name Terminal-Icons)"
        if ($hasIcons -eq 'True') { Write-Host '  [ok] Terminal-Icons' -ForegroundColor DarkGray }
        elseif ($DryRun) { Write-Host '  would install Terminal-Icons (PowerShell Gallery)' -ForegroundColor Cyan }
        else {
            Write-Host 'Installing Terminal-Icons...' -ForegroundColor Cyan
            pwsh -NoProfile -NoLogo -Command "Install-Module -Name Terminal-Icons -Repository PSGallery -Scope CurrentUser -Force"
            if ($LASTEXITCODE) { Write-Warning "Couldn't install Terminal-Icons (exit code $LASTEXITCODE)." }
        }
    }
    elseif (-not $DryRun) { Write-Warning 'PowerShell 7 is not installed, so Terminal-Icons was skipped.' }
}

# --- 2. Configs: where they come from --------------------------------------------
$repoRoot = $null
if ($PSScriptRoot) {
    $candidate = Split-Path -Parent $PSScriptRoot
    if (Test-Path -LiteralPath (Join-Path $candidate 'home\dot_config\starship.toml')) { $repoRoot = $candidate }
}

$sources = @(
    'home/dot_config/starship.toml'
    'home/dot_config/fastfetch/config.jsonc'
    'home/Documents/PowerShell/Microsoft.PowerShell_profile.ps1.tmpl'
    'home/Documents/PowerShell/powershell.config.json'
)
if ($repoRoot) {
    $sources += Get-ChildItem -LiteralPath (Join-Path $repoRoot 'home\dot_config\fastfetch\presets') -Filter '*.jsonc' |
        ForEach-Object { "home/dot_config/fastfetch/presets/$($_.Name)" }
}
else {
    $sources += 2..32 | ForEach-Object { "home/dot_config/fastfetch/presets/$_.jsonc" }
}
if (-not $SkipTerminalSettings) {
    $sources += 'home/AppData/Local/Packages/Microsoft.WindowsTerminal_8wekyb3d8bbwe/LocalState/settings.json'
}

# Stage every file in a temp folder, so a failed download changes nothing.
$stage = Join-Path ([IO.Path]::GetTempPath()) ("windotfiles-terminal-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $stage -Force | Out-Null
try {
    if ($repoRoot) { Write-Host "Using configs from $repoRoot" -ForegroundColor Cyan }
    else {
        Write-Host "Downloading configs from $raw" -ForegroundColor Cyan
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
    }
    foreach ($rel in $sources) {
        $staged = Join-Path $stage ($rel -replace '/', '\')
        New-Item -ItemType Directory -Path (Split-Path -Parent $staged) -Force | Out-Null
        if ($repoRoot) { Copy-Item -LiteralPath (Join-Path $repoRoot ($rel -replace '/', '\')) -Destination $staged }
        else { Invoke-WebRequest -Uri "$raw/$rel" -OutFile $staged -UseBasicParsing }
    }

    # The profile is a chezmoi template. Its only template part is the backup-age check, which
    # needs the full repo, so drop that block and save the rest as a plain profile.
    $tmpl = Join-Path $stage 'home\Documents\PowerShell\Microsoft.PowerShell_profile.ps1.tmpl'
    $utf8 = New-Object System.Text.UTF8Encoding $false
    $text = [IO.File]::ReadAllText($tmpl, $utf8)
    $text = [regex]::Replace($text, '(?ms)^# Warn when the app and Windhawk backups.*?^Remove-Variable snapshotCheck[ \t]*\r?\n', '')
    $text = [regex]::Replace($text, '(\r?\n)(\r?\n)(\r?\n)+', '$1$2')
    if ($text.Contains('{{')) { throw 'The PowerShell profile has template parts this script does not know how to fill in. Please open an issue.' }
    $profileFile = Join-Path (Split-Path -Parent $tmpl) 'Microsoft.PowerShell_profile.ps1'
    [IO.File]::WriteAllText($profileFile, $text, $utf8)
    Remove-Item -LiteralPath $tmpl

    # --- 3. Configs: where they go ---------------------------------------------------
    if ($Sandbox) {
        $homeDir = Join-Path $Sandbox 'home'
        $docsDir = Join-Path $Sandbox 'Documents'
        $localAppData = Join-Path $Sandbox 'AppData\Local'
    }
    else {
        $homeDir = $HOME
        $docsDir = [Environment]::GetFolderPath('MyDocuments')   # follows OneDrive folder redirection
        $localAppData = $env:LOCALAPPDATA
    }

    $targets = New-Object System.Collections.Generic.List[object]
    foreach ($f in Get-ChildItem -LiteralPath (Join-Path $stage 'home') -Recurse -File) {
        $rel = $f.FullName.Substring((Join-Path $stage 'home').Length + 1)
        $dest = if ($rel -like 'dot_config\*') { Join-Path $homeDir ('.config\' + $rel.Substring('dot_config\'.Length)) }
                elseif ($rel -like 'Documents\*') { Join-Path $docsDir $rel.Substring('Documents\'.Length) }
                elseif ($rel -like 'AppData\Local\*') { Join-Path $localAppData $rel.Substring('AppData\Local\'.Length) }
                else { throw "Don't know where $rel goes." }
        $targets.Add([pscustomobject]@{ Source = $f.FullName; Dest = $dest })
    }

    $stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
    $written = 0
    foreach ($t in $targets) {
        $exists = Test-Path -LiteralPath $t.Dest
        if ($exists -and (Get-FileHash -LiteralPath $t.Dest).Hash -eq (Get-FileHash -LiteralPath $t.Source).Hash) {
            Write-Verbose "unchanged: $($t.Dest)"
            continue
        }
        $written++
        if ($DryRun) {
            if ($exists) { Write-Host "  would replace $($t.Dest) (backup: .bak-$stamp)" -ForegroundColor Cyan }
            else { Write-Host "  would create  $($t.Dest)" -ForegroundColor Cyan }
            continue
        }
        New-Item -ItemType Directory -Path (Split-Path -Parent $t.Dest) -Force | Out-Null
        if ($exists) {
            Copy-Item -LiteralPath $t.Dest -Destination "$($t.Dest).bak-$stamp"
            Write-Host "  replaced $($t.Dest) (old one saved as .bak-$stamp)"
        }
        else { Write-Host "  created  $($t.Dest)" }
        Copy-Item -LiteralPath $t.Source -Destination $t.Dest -Force
    }
    if ($written -eq 0) { Write-Host '  configs already up to date' -ForegroundColor DarkGray }
}
finally {
    Remove-Item -LiteralPath $stage -Recurse -Force -ErrorAction SilentlyContinue
}

if ($DryRun) { Write-Host 'Dry run: nothing was installed or changed.' -ForegroundColor Yellow }
else { Write-Host 'Done. Open a new Windows Terminal tab to see it.' -ForegroundColor Green }
