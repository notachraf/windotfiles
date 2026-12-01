# windotfiles bootstrap. Works in the built-in Windows PowerShell 5.1.
#
#   irm https://raw.githubusercontent.com/notachraf/windotfiles/main/bootstrap.ps1 | iex
#
# Installs PowerShell 7, Git and chezmoi with winget, then runs `chezmoi init --apply`.
# Using a fork? Set $env:WINDOTFILES_REPO to its clone URL first.

$ErrorActionPreference = 'Stop'
$repo = if ($env:WINDOTFILES_REPO) { $env:WINDOTFILES_REPO } else { 'https://github.com/notachraf/windotfiles.git' }

if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
    throw "winget not found. Open the Microsoft Store, update 'App Installer', then run this again."
}

# Windows PowerShell blocks all scripts by default. Allow local ones for this user, so setup
# scripts and the PowerShell profile can run (downloaded scripts still need a signature).
try { Set-ExecutionPolicy RemoteSigned -Scope CurrentUser -Force -ErrorAction Stop }
catch { Write-Warning "Couldn't set the execution policy (set by Group Policy?): $($_.Exception.Message)" }

# Read PATH fresh from the registry, so tools installed since this terminal opened are found.
function Update-SessionPath {
    $env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
}

Update-SessionPath
# Skip what's already installed: winget's "no upgrade found" output for each is just noise.
$tools = [ordered]@{ 'Microsoft.PowerShell' = 'pwsh'; 'Git.Git' = 'git'; 'twpayne.chezmoi' = 'chezmoi' }
foreach ($id in $tools.Keys) {
    if (Get-Command $tools[$id] -ErrorAction SilentlyContinue) { continue }
    Write-Host "Installing $id..." -ForegroundColor Cyan
    winget install --id $id --exact --source winget --silent --accept-package-agreements --accept-source-agreements
}

# Pick up the new PATH entries without reopening the terminal.
Update-SessionPath

# chezmoi asks for your git name and email, then shows the package picker and the tweaks menu.
# On a PC that was set up before, `chezmoi init <repo>` doesn't clone again (or pull), so update
# the existing clone first.
$source = "$HOME\.local\share\chezmoi"
if (Test-Path "$source\.git") {
    Write-Host "Updating the existing clone in $source..." -ForegroundColor Cyan
    git -C $source pull --ff-only
    if ($LASTEXITCODE) { throw "git pull failed in $source. Fix or delete that folder, then run this again." }
    chezmoi init --apply
}
else {
    chezmoi init --apply $repo
}
