#Requires -Version 7
<#
.SYNOPSIS
    Pick packages from a grouped list and install them with winget, Chocolatey,
    PowerShellGet or dotnet.

.DESCRIPTION
    Reads packages/catalog.json, plus your UniGetUI cloud backup (the gist given with -Gist,
    asked for once by `chezmoi init`) and any local UniGetUI export (*.ubundle) in packages/.

    Packages from a backup that the catalog already lists, or that a catalog entry
    'replaces' (e.g. a scoop app moved to winget), keep their catalog group. Other
    winget, Chocolatey, PowerShell and .NET packages are shown in a "From <backup>" group.
    npm and pip packages are skipped: they aren't managed here.
    Scoop packages without a replacement are reported.

    Packages that are already installed are marked and skipped.

    Packages with "requires" (nvidia-gpu, amd-gpu, amd-cpu) are only pre-checked when
    this PC has that hardware. Driver packages ("driver": true) count as installed
    when that vendor's driver is already in use, so a newer driver is never downgraded.

    Chocolatey is installed through winget if needed. All Chocolatey packages are
    installed in one elevated batch, so there is a single UAC prompt.

.EXAMPLE
    pwsh lib/Install-Packages.ps1
    pwsh lib/Install-Packages.ps1 -DryRun
#>
[CmdletBinding()]
param(
    [string]$Catalog = (Join-Path $PSScriptRoot '..' 'packages' 'catalog.json'),
    [string[]]$Bundle = @(Get-ChildItem (Join-Path $PSScriptRoot '..' 'packages') -Filter '*.ubundle' -ErrorAction SilentlyContinue | ForEach-Object FullName),
    [switch]$Defaults, # skip the menu, install the default selection
    [string]$Gist = $env:UNIGETUI_BACKUP_GIST,   # id of your UniGetUI cloud backup gist (optional)
    [switch]$NoCloud,  # don't fetch the UniGetUI cloud backup gist
    [switch]$DryRun,   # show what would be installed, install nothing
    [switch]$AssumeFresh  # ignore what's installed here, as on a new PC (for rehearsals)
)

$ErrorActionPreference = 'Stop'
if ($env:WINDOTFILES_DRYRUN) { $DryRun = $true }   # lets a whole `chezmoi apply` run as a test
if ($env:WINDOTFILES_FRESH) { $AssumeFresh = $true }
. (Join-Path $PSScriptRoot 'Menu.ps1')

if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
    throw "winget was not found. Update 'App Installer' from the Microsoft Store, then run this again."
}

# Every install needs the network. Offline, stop here instead of failing package by package.
# chezmoi won't rerun this script by itself (it only reruns when the catalog changes).
if (-not $DryRun) {
    $online = $false
    foreach ($h in 'cdn.winget.microsoft.com', 'api.github.com') {
        try { if ([Net.Dns]::GetHostAddresses($h)) { $online = $true; break } } catch {}
    }
    if (-not $online) {
        Write-Warning 'No internet connection (DNS lookups fail), so no packages were installed.'
        Write-Host 'Once you are back online, run: pwsh lib/Install-Packages.ps1' -ForegroundColor Yellow
        return
    }
}

$catalogData = Get-Content $Catalog -Raw | ConvertFrom-Json

function Update-SessionPath {
    $env:Path = (([Environment]::GetEnvironmentVariable('Path', 'Machine'), [Environment]::GetEnvironmentVariable('Path', 'User')) -join ';') -replace '"', ''
}

# One key per package across managers: "manager:id", lower-case.
function Get-PackageKey([string]$Manager, [string]$Id) {
    "${Manager}:$Id".ToLower()
}

function Invoke-Quiet([scriptblock]$Script) {
    try { & $Script 2>$null } catch { $null }
}

# --- What is already installed? -------------------------------------------
Update-SessionPath
$installed = [Collections.Generic.HashSet[string]]::new()
if ($AssumeFresh) {
    Write-Host 'Treating this PC as a fresh install: nothing counts as installed.' -ForegroundColor DarkGray
}
else {
Write-Host 'Checking installed packages…' -ForegroundColor DarkGray
$exportFile = Join-Path ([IO.Path]::GetTempPath()) "windotfiles-installed-$PID.json"
try {
    winget export --output $exportFile --accept-source-agreements --disable-interactivity *> $null
    if (Test-Path $exportFile) {
        foreach ($src in (Get-Content $exportFile -Raw | ConvertFrom-Json).Sources) {
            foreach ($p in $src.Packages) { [void]$installed.Add((Get-PackageKey winget $p.PackageIdentifier)) }
        }
    }
}
catch { Write-Warning "Could not list installed winget packages: $_" }
finally { Remove-Item $exportFile -ErrorAction SilentlyContinue }

foreach ($m in (Get-Module -ListAvailable).Name) { [void]$installed.Add((Get-PackageKey pwsh $m)) }
if (Get-Command dotnet -ErrorAction SilentlyContinue) {
    $lines = Invoke-Quiet { dotnet tool list -g }
    foreach ($l in ($lines | Select-Object -Skip 2)) { if ($l -match '^(\S+)') { [void]$installed.Add((Get-PackageKey dotnet-tool $Matches[1])) } }
}
# Apps installed outside winget (vendor installers, Store) only show up by name, e.g.
# "Mullvad VPN 2026.3.0". Keep those names, without a trailing version, to match on.
$installedNames = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
function Add-InstalledName([string]$Name) {
    if (-not $Name) { return }
    [void]$installedNames.Add($Name.Trim())   # as is, for names like "Python 3.13"
    [void]$installedNames.Add(($Name -replace '\s+v?\d+(\.\d+)+\S*$', '').Trim())
}
# Windows' own list of installed programs: works offline.
$uninstallKeys = 'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*',
                 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*',
                 'HKCU:\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\*'
foreach ($n in (Get-ItemProperty $uninstallKeys -ErrorAction SilentlyContinue).DisplayName) { Add-InstalledName $n }
# Store apps' display names come from winget, which needs the network.
if (Get-Module -ListAvailable Microsoft.WinGet.Client) {
    try {
        Import-Module Microsoft.WinGet.Client
        foreach ($n in (Get-WinGetPackage).Name) { Add-InstalledName $n }
    }
    catch { Write-Warning "Could not list Store apps by name, some may show as not installed: $_" }
}
if (Get-Command choco -ErrorAction SilentlyContinue) {
    foreach ($l in (Invoke-Quiet { choco list --limit-output })) { if ($l -match '^([^|\s]+)\|') { [void]$installed.Add((Get-PackageKey chocolatey $Matches[1])) } }
}
}   # end installed-package detection

# --- Hardware, for packages with "requires" -------------------------------------
# PCI vendor ids: 10DE = NVIDIA, 1002 = AMD. Counts integrated GPUs too.
$gpus = @(Get-CimInstance Win32_VideoController -ErrorAction SilentlyContinue)
$hardware = @{
    'nvidia-gpu' = [bool]($gpus | Where-Object PNPDeviceID -match 'VEN_10DE')
    'amd-gpu'    = [bool]($gpus | Where-Object PNPDeviceID -match 'VEN_1002')
    'amd-cpu'    = [bool](Get-CimInstance Win32_Processor -ErrorAction SilentlyContinue | Where-Object Manufacturer -eq 'AuthenticAMD')
}
$hardwareLabel = @{ 'nvidia-gpu' = 'NVIDIA GPU'; 'amd-gpu' = 'AMD GPU'; 'amd-cpu' = 'AMD CPU' }
# Display drivers already in use, by provider ("NVIDIA", "Advanced Micro Devices, Inc."), so
# a driver package isn't offered over a driver that's already there (often a newer one).
$gpuDriverInUse = @{
    'nvidia-gpu' = [bool]($gpus | Where-Object { $_.PNPDeviceID -match 'VEN_10DE' -and $_.InstalledDisplayDrivers -and $_.AdapterCompatibility -match 'NVIDIA' })
    'amd-gpu'    = [bool]($gpus | Where-Object { $_.PNPDeviceID -match 'VEN_1002' -and $_.InstalledDisplayDrivers -and $_.AdapterCompatibility -match 'Advanced Micro Devices|AMD' })
}

function New-PackageItem($Id, $Name, $Manager, $Source, [bool]$Checked, $Requires = $null, [bool]$Driver = $false, $Installer = $null) {
    $isInstalled = $installed.Contains((Get-PackageKey $Manager $Id))
    # Also match by display name, ignoring a "(note)" in the label: "MagicPods (AirPods)" -> "MagicPods".
    if (-not $isInstalled -and -not $Driver -and $installedNames -and $installedNames.Contains(($Name -replace '\s*\(.*\)$', '').Trim())) { $isInstalled = $true }
    if ($Driver -and $Requires -and -not $AssumeFresh -and $gpuDriverInUse[$Requires]) { $isInstalled = $true }
    $note = if ($isInstalled) { 'installed' } elseif ($Manager -eq 'winget') { $Id } else { $Manager }
    if ($Requires -and -not $hardware[$Requires]) {
        $Checked = $false
        $note = "no $($hardwareLabel[$Requires]) here"
    }
    [pscustomobject]@{
        Label    = $Name
        Note     = $note
        Value    = [pscustomobject]@{ Id = $Id; Name = $Name; Manager = $Manager; Source = $Source; Installer = $Installer }
        Checked  = $Checked -and -not $isInstalled
        Disabled = $isInstalled
    }
}

# --- Build the groups ---------------------------------------------------------
$known = [Collections.Generic.HashSet[string]]::new()
$groups = [Collections.Generic.List[object]]::new()
$exclude = @($catalogData.exclude | ForEach-Object { if ($_ -match ':') { $_.ToLower() } else { "winget:$_".ToLower() } })

foreach ($g in $catalogData.groups) {
    $items = foreach ($p in $g.packages) {
        $manager = $p.manager ?? 'winget'
        [void]$known.Add((Get-PackageKey $manager $p.id))
        foreach ($r in $p.replaces) { [void]$known.Add($r.ToLower()) }
        if ($p.requires -and -not $hardwareLabel.ContainsKey($p.requires)) { Write-Warning "$($p.name): unknown requires '$($p.requires)'" }
        New-PackageItem $p.id $p.name $manager ($p.source ?? 'winget') ([bool]$g.default) $p.requires ([bool]$p.driver) $p.installer
    }
    $groups.Add([pscustomobject]@{ Name = $g.name; Description = $g.description; Items = @($items); Collapsed = $false })
}

# Bundles to merge in: the UniGetUI cloud backup (one file per machine), then any local *.ubundle.
$bundles = [Collections.Generic.List[object]]::new()
# Run by hand (not from chezmoi), take the gist `chezmoi init` asked for.
if (-not $Gist -and -not $NoCloud -and (Get-Command chezmoi -ErrorAction SilentlyContinue)) {
    $Gist = try { (chezmoi data --format json 2>$null | ConvertFrom-Json).unigetuiGist } catch { $null }
}
# Either the id or the gist's URL (https://gist.github.com/<user>/<id>).
$gistId = if ($Gist -match '([0-9a-f]{20,})/?(\.git)?\s*$') { $Matches[1] } else { $Gist }
if (-not $gistId -and -not $NoCloud) {
    Write-Host 'No UniGetUI cloud backup gist set (add one with `chezmoi init`, or pass -Gist).' -ForegroundColor DarkGray
}
if ($gistId -and -not $NoCloud) {
    Write-Host 'Fetching UniGetUI cloud backup…' -ForegroundColor DarkGray
    try {
        # Secret gists can be read without signing in, as long as you know the id.
        $headers = @{ 'User-Agent' = 'windotfiles' }
        # Not $gist: variable names ignore case, and $Gist is the [string] parameter.
        $gistData = Invoke-RestMethod "https://api.github.com/gists/$gistId" -Headers $headers
        foreach ($f in $gistData.files.PSObject.Properties.Value) {
            if ($f.filename -notlike '@`[PACKAGES`]*') { continue }
            $content = if ($f.truncated) { Invoke-RestMethod $f.raw_url -Headers $headers } else { $f.content }
            if ($content -is [string]) { $content = $content | ConvertFrom-Json }
            $machine = $f.filename -replace '^@\[PACKAGES\]\s*', ''
            $bundles.Add([pscustomobject]@{ Label = "cloud backup ($machine)"; Data = $content })
        }
        if (-not $bundles.Count) { Write-Warning "Gist $gistId has no UniGetUI package backups." }
    }
    catch { Write-Warning "Could not fetch the UniGetUI cloud backup, continuing with catalog.json only: $($_.Exception.Message)" }
}
foreach ($file in $Bundle) {
    $bundles.Add([pscustomobject]@{ Label = (Split-Path $file -Leaf); Data = (Get-Content $file -Raw | ConvertFrom-Json) })
}

$supported = 'winget', 'chocolatey', 'pwsh', 'dotnet-tool'
$unmanaged = 'npm', 'pip'
foreach ($b in $bundles) {
    $extra = [Collections.Generic.List[object]]::new()
    $noReplacement = [Collections.Generic.List[string]]::new()
    $skipped = 0
    foreach ($p in $b.Data.packages) {
        $id = "$($p.Id)"
        $manager = "$($p.ManagerName ?? $p.Manager)".ToLower()
        if (-not $id -or -not $manager) { continue }
        $key = Get-PackageKey $manager $id
        if ($exclude | Where-Object { $key -like $_ }) { continue }
        if (-not $known.Add($key)) { continue }   # in the catalog, replaced, or a duplicate
        if ($manager -in $supported) {
            $source = if ("$($p.Source)" -match 'msstore') { 'msstore' } else { 'winget' }
            $extra.Add((New-PackageItem $id ($p.Name ?? $id) $manager $source $true))
        }
        elseif ($manager -in $unmanaged) { $skipped++ }
        else { $noReplacement.Add("$id [$manager]") }
    }
    if ($extra.Count) {
        $groups.Add([pscustomobject]@{ Name = "From $($b.Label)"; Description = 'Not in catalog.json yet'; Items = @($extra); Collapsed = $false })
    }
    if ($skipped) {
        Write-Host "  Skipped $skipped npm/pip packages from the $($b.Label) (not managed here)." -ForegroundColor DarkGray
    }
    if ($noReplacement.Count) {
        Write-Warning "No winget replacement in catalog.json for: $($noReplacement -join ', '). Add one with `"replaces`" or exclude them."
    }
}

# --- UniGetUI: ignore updates ---------------------------------------------------
# Catalog packages with "ignoreUpdates" go into UniGetUI's ignore list ("*" = every version),
# whether or not they're picked below, so UniGetUI never offers to update them.
$ignore = @($catalogData.groups.packages | Where-Object { $_.ignoreUpdates -and ($_.manager ?? 'winget') -eq 'winget' })
if ($ignore -and -not $DryRun) {
    $ignoreFile = "$env:LOCALAPPDATA\UniGetUI\Configuration\IgnoredPackageUpdates.json"
    try {
        $list = if (Test-Path $ignoreFile) { Get-Content $ignoreFile -Raw | ConvertFrom-Json -AsHashtable } else { @{} }
        $list ??= @{}
        foreach ($p in $ignore) { $list["winget\$($p.id)"] = '*' }
        New-Item -ItemType Directory -Force (Split-Path $ignoreFile) | Out-Null
        $list | ConvertTo-Json | Set-Content $ignoreFile -Encoding utf8NoBOM
    }
    catch { Write-Warning "Could not update UniGetUI's ignored updates: $_" }
}

# --- Pick -----------------------------------------------------------------------
if ($Defaults) {
    $picked = @($groups.Items | Where-Object { $_.Checked -and -not $_.Disabled } | ForEach-Object Value)
}
else {
    $picked = Show-CheckboxMenu -Title 'Packages to install' -Groups $groups
}

if ($null -eq $picked) { Write-Host 'Cancelled, nothing installed.' -ForegroundColor Yellow; return }
if ($picked.Count -eq 0) { Write-Host 'Nothing selected.' -ForegroundColor Yellow; return }
if ($DryRun) {
    Write-Host "Dry run: would install $($picked.Count) package(s):" -ForegroundColor Yellow
    $picked | Format-Table Name, Id, Manager, Source -AutoSize | Out-Host
    return
}

# --- Install --------------------------------------------------------------------
$failed = [Collections.Generic.List[object]]::new()
function Add-Failure($p, $reason) { $failed.Add([pscustomobject]@{ Name = $p.Name; Manager = $p.Manager; Id = $p.Id; Reason = $reason }) }
function Write-Step($text) { Write-Host "`n$text" -ForegroundColor Cyan }

# winget first: it may install the .NET SDK that dotnet tools need.
$wingetPicks = @($picked | Where-Object Manager -eq 'winget')
$okCodes = @(0, -1978335135, -1978335189)   # success / already installed / no newer version

# A package pinned to one version ("installer" in the catalog): download that installer, check
# its hash, run it, then pin it in winget so `winget upgrade --all` leaves it alone.
function Install-PinnedVersion($p) {
    $i = $p.Installer
    $file = Join-Path ([IO.Path]::GetTempPath()) "windotfiles-$($p.Id)-$($i.version).exe"
    try {
        Write-Host "  Downloading version $($i.version)…"
        $ProgressPreference = 'SilentlyContinue'   # the progress bar makes big downloads crawl
        Invoke-WebRequest $i.url -OutFile $file -UseBasicParsing
        if ((Get-FileHash $file -Algorithm SHA256).Hash -ne $i.sha256) { throw "download doesn't match the catalog's sha256" }
        # Not Start-Process -Wait: it waits for child processes too, and some installers launch the app.
        $proc = Start-Process $file -ArgumentList $i.args -PassThru
        $proc.WaitForExit()
        if ($proc.ExitCode) { throw "installer exit code $($proc.ExitCode)" }
        winget pin add --id $p.Id --exact --blocking --force --accept-source-agreements --disable-interactivity *> $null
    }
    catch { Add-Failure $p $_.Exception.Message }
    finally { Remove-Item $file -ErrorAction SilentlyContinue }
}

$n = 0
foreach ($p in $wingetPicks) {
    $n++
    Write-Step "[winget $n/$($wingetPicks.Count)] $($p.Name)  ($($p.Id))"
    if ($p.Installer) { Install-PinnedVersion $p; continue }
    winget install --id $p.Id --exact --source $p.Source --silent `
        --accept-package-agreements --accept-source-agreements --disable-interactivity
    if ($LASTEXITCODE -notin $okCodes) { Add-Failure $p "winget exit code $LASTEXITCODE" }
}
Update-SessionPath

# Chocolatey needs admin: install every choco pick in one elevated run (one UAC prompt).
$chocoPicks = @($picked | Where-Object Manager -eq 'chocolatey')
if ($chocoPicks.Count) {
    Write-Step "[chocolatey] $($chocoPicks.Count) package(s): $($chocoPicks.Name -join ', ')"
    if (-not (Get-Command choco -ErrorAction SilentlyContinue)) {
        winget install --id Chocolatey.Chocolatey --exact --source winget --silent `
            --accept-package-agreements --accept-source-agreements --disable-interactivity
        Update-SessionPath
    }
    $choco = (Get-Command choco -ErrorAction SilentlyContinue).Source ?? "$env:ProgramData\chocolatey\bin\choco.exe"
    if (-not (Test-Path $choco)) {
        foreach ($p in $chocoPicks) { Add-Failure $p 'Chocolatey could not be installed' }
    }
    else {
        $resultFile = Join-Path ([IO.Path]::GetTempPath()) "windotfiles-choco-$PID.json"
        $script = Join-Path ([IO.Path]::GetTempPath()) "windotfiles-choco-$PID.ps1"
        # Runs elevated: install each package, record its exit code for this (non-elevated) process.
        @"
`$results = @{}
foreach (`$id in @($(($chocoPicks.Id | ForEach-Object { "'$_'" }) -join ', '))) {
    Write-Host "``n[chocolatey] `$id" -ForegroundColor Cyan
    & '$choco' install `$id --yes --no-progress
    `$results[`$id] = `$LASTEXITCODE
}
`$results | ConvertTo-Json | Set-Content '$resultFile'
"@ | Set-Content $script
        $isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
        try {
            if ($isAdmin) { & $script }
            else { Start-Process pwsh -Verb RunAs -Wait -ArgumentList '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', $script }
        }
        catch { Write-Warning "Chocolatey run was cancelled or failed: $($_.Exception.Message)" }
        $codes = if (Test-Path $resultFile) { Get-Content $resultFile -Raw | ConvertFrom-Json -AsHashtable } else { @{} }
        foreach ($p in $chocoPicks) {
            $code = $codes[$p.Id]
            if ($null -eq $code) { Add-Failure $p 'not run (UAC prompt declined?)' }
            elseif ($code -notin 0, 1641, 3010) { Add-Failure $p "choco exit code $code" }   # 1641/3010: reboot needed
        }
        Remove-Item $script, $resultFile -ErrorAction SilentlyContinue
    }
    Update-SessionPath
}

foreach ($p in @($picked | Where-Object Manager -eq 'pwsh')) {
    Write-Step "[PowerShell module] $($p.Name)  ($($p.Id))"
    try {
        # Name the gallery: newer PSResourceGet also searches Microsoft's registry (MAR) first,
        # which answers "Not Found" for community modules instead of falling back.
        if (Get-Command Install-PSResource -ErrorAction SilentlyContinue) {
            Install-PSResource -Name $p.Id -Repository PSGallery -Scope CurrentUser -TrustRepository -Quiet
        }
        else {
            Install-Module -Name $p.Id -Repository PSGallery -Scope CurrentUser -Force -AllowClobber
        }
    }
    catch { Add-Failure $p $_.Exception.Message }
}

$dotnetPicks = @($picked | Where-Object Manager -eq 'dotnet-tool')
if ($dotnetPicks.Count -and -not (Get-Command dotnet -ErrorAction SilentlyContinue)) {
    Write-Step '[winget] .NET SDK 8 (needed for the dotnet tools)'
    winget install --id Microsoft.DotNet.SDK.8 --exact --source winget --silent `
        --accept-package-agreements --accept-source-agreements --disable-interactivity
    Update-SessionPath
}
foreach ($p in $dotnetPicks) {
    Write-Step "[dotnet tool] $($p.Name)"
    if (-not (Get-Command dotnet -ErrorAction SilentlyContinue)) { Add-Failure $p 'dotnet not found (install the .NET SDK)'; continue }
    dotnet tool install --global $p.Id
    if ($LASTEXITCODE -ne 0) { Add-Failure $p "dotnet exit code $LASTEXITCODE" }
}

Write-Host "`nInstalled $($picked.Count - $failed.Count) of $($picked.Count) packages." -ForegroundColor Green
if ($failed.Count) {
    Write-Host 'These failed (retry by running lib/Install-Packages.ps1 again):' -ForegroundColor Red
    $failed | Format-Table -AutoSize -Wrap | Out-Host
}
Write-Host 'Some apps (Docker, WSL, fonts) only work fully after you sign out or reboot.' -ForegroundColor DarkGray
