#Requires -Version 7
<#
.SYNOPSIS
    Restore PowerToys, Flow Launcher, Spicetify, Nilesoft Shell, Claude Code, Notepad++,
    Sublime Text and qBittorrent settings from apps/ in this repo.

.DESCRIPTION
    Shows a checklist of the apps that have a backup and are installed. For each one picked:
    stops the app, copies its settings back, and starts it again.

      Flow Launcher   plugins missing on this PC are downloaded from Flow's plugin store.
      Spicetify       your settings are merged into this PC's config-xpui.ini (its Spotify
                      paths are kept), then Spotify is patched. Spotify has to have been
                      opened once first.
      Nilesoft Shell  its config lives in Program Files, so it's copied in one elevated
                      window (a UAC prompt). Ctrl+right-click in Explorer to reload it.
      Claude Code     a checklist of the missing skills (skill-lock.json and the Skills list),
                      installed with `npx skills`, plus the local ones in apps/claude/skills
                      (design-lead), copied in, and the RepoSkills, downloaded from GitHub
                      (Node.js is installed first if it is missing), the
                      plugins enabled in settings.json with `claude plugin install`.
      qBittorrent     qBittorrent.ini is merged into this PC's, which keeps its own network
                      adapter, Web UI sign-in and window layout.

    Settings files on this PC that aren't in the backup are left alone.

.PARAMETER Only
    Restore just these apps without asking: powertoys, flowlauncher, spicetify, nilesoft,
    claude, notepadpp, sublime, qbittorrent.

.EXAMPLE
    pwsh lib/Restore-Apps.ps1
    pwsh lib/Restore-Apps.ps1 -Only spicetify
#>
[CmdletBinding()]
param(
    [string]$From = (Join-Path $PSScriptRoot '..' 'apps'),
    [string[]]$Only,
    [switch]$Yes,
    [switch]$DryRun,
    [switch]$Elevated   # set on the run in the elevated window, which keeps itself open on errors
)

$ErrorActionPreference = 'Stop'
if ($env:WINDOTFILES_DRYRUN) { $DryRun = $true }
. (Join-Path $PSScriptRoot 'Apps.ps1')
. (Join-Path $PSScriptRoot 'Menu.ps1')

$From = (Resolve-Path $From -ErrorAction SilentlyContinue).Path
$available = @($AppDefinitions | Where-Object { $From -and (Test-Path (Join-Path $From $_.Name)) })
if (-not $available) {
    Write-Host 'No app settings backup in this repo (run lib/Backup-Apps.ps1 on the old PC). Skipping.' -ForegroundColor Yellow
    return
}

# --- Pick -----------------------------------------------------------------------
if ($Only) {
    $picked = @($available | Where-Object Name -in ($Only -split ','))
}
else {
    $items = foreach ($app in $available) {
        $installed = [bool](Find-AppExe $app)
        $count = @(Get-ChildItem (Join-Path $From $app.Name) -Recurse -File).Count
        [pscustomobject]@{
            Label    = $app.Label
            Note     = "$count files"
            Value    = $app
            Checked  = $installed
            Disabled = -not $installed
        }
    }
    $groups = , [pscustomobject]@{ Name = 'Saved settings'; Description = ''; Items = @($items); Collapsed = $false }
    $picked = if ($Yes) { @($items | Where-Object Checked | ForEach-Object Value) }
              else { Show-CheckboxMenu -Title 'App settings to restore' -Groups $groups -DisabledText 'not installed' }
}

if ($null -eq $picked) { Write-Host 'Cancelled, no app settings restored.' -ForegroundColor Yellow; return }
if ($picked.Count -eq 0) { Write-Host 'No app settings selected.' -ForegroundColor Yellow; return }

# Apps whose settings live in Program Files are restored together in one elevated window.
$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
$elevate = @(if (-not $isAdmin) { $picked | Where-Object Admin })
if ($DryRun) {
    $note = if ($elevate) { " ($(($elevate.Label) -join ', ') in an elevated window, one UAC prompt)" }
    Write-Host "Dry run: would restore settings for $(($picked.Label) -join ', ')$note." -ForegroundColor Yellow
    foreach ($app in $picked) {
        $files = @(Get-ChildItem (Join-Path $From $app.Name) -Recurse -File)
        Write-Host "  $($app.Label): $($files.Count) files into $($app.Root)" -ForegroundColor DarkGray
    }
    return
}

# --- Helpers --------------------------------------------------------------------
function Stop-App($App) {
    foreach ($pattern in $App.Process) {
        $procs = @(Get-Process -Name $pattern -ErrorAction SilentlyContinue)
        if (-not $procs) { continue }
        $procs | Stop-Process -Force -ErrorAction SilentlyContinue
        $procs | Wait-Process -Timeout 15 -ErrorAction SilentlyContinue
        if (Get-Process -Name $pattern -ErrorAction SilentlyContinue) {
            throw "$($App.Label) is still running (it may run as admin). Quit it from the tray and try again."
        }
    }
}

function Copy-Snapshot([string]$Src, [string]$Dest, [string[]]$Skip) {
    $count = 0
    foreach ($f in Get-ChildItem -LiteralPath $Src -Recurse -File) {
        $rel = $f.FullName.Substring($Src.Length + 1)
        if ($rel -in $Skip) { continue }
        $target = Join-Path $Dest $rel
        New-Item -ItemType Directory -Path (Split-Path $target) -Force | Out-Null
        # Backup-Apps.ps1 saves paths into the user folder as %USERPROFILE%: put this PC's back.
        $text = if ($f.Extension -in '.json', '.ini', '.xml', '.sublime-settings') { Get-Content -LiteralPath $f.FullName -Raw }
        if ($text -and $text.Contains('%USERPROFILE%')) {
            $homePath = if ($f.Extension -eq '.json') { $HOME.Replace('\', '\\') } else { $HOME }
            [IO.File]::WriteAllText($target, $text.Replace('%USERPROFILE%', $homePath))   # UTF-8, no BOM
        }
        else { Copy-Item -LiteralPath $f.FullName -Destination $target -Force }
        $count++
    }
    $count
}

# Download the Flow Launcher plugins in plugins.json that this PC doesn't have yet.
function Install-FlowPlugins([string]$ListFile, [string]$PluginDir) {
    if (-not (Test-Path $ListFile)) { return }
    $want = @(Get-Content $ListFile -Raw | ConvertFrom-Json)
    $have = @(Get-ChildItem "$PluginDir\*\plugin.json" -ErrorAction SilentlyContinue |
        ForEach-Object { (Get-Content $_.FullName -Raw | ConvertFrom-Json).ID })
    $missing = @($want | Where-Object ID -notin $have)
    if (-not $missing) { return }

    # Flow's plugin store lags behind and lacks some plugins, so first look for the exact
    # version you had among the GitHub releases of the plugin's website.
    $store = $null
    foreach ($p in $missing) {
        $url = $null; $version = $p.Version
        if ($p.Website -match 'github\.com/([^/]+)/([^/#?]+)') {
            try {
                $releases = Invoke-RestMethod "https://api.github.com/repos/$($Matches[1])/$($Matches[2] -replace '\.git$')/releases?per_page=100" -Headers @{ 'User-Agent' = 'windotfiles' }
                $release = $releases | Where-Object { ($_.tag_name -replace '^v') -eq $p.Version } | Select-Object -First 1
                $url = ($release.assets | Where-Object name -like '*.zip' | Select-Object -First 1).browser_download_url
            }
            catch { }
        }
        if (-not $url) {
            $store ??= Invoke-RestMethod 'https://raw.githubusercontent.com/Flow-Launcher/Flow.Launcher.PluginsManifest/plugin_api_v2/plugins.json'
            $entry = $store | Where-Object ID -eq $p.ID | Select-Object -First 1
            if ($entry) { $url = $entry.UrlDownload; $version = $entry.Version }
        }
        if (-not $url) { Write-Host "  Couldn't find a download for plugin '$($p.Name)', install it by hand: $($p.Website)" -ForegroundColor Yellow; continue }

        $tmp = Join-Path ([IO.Path]::GetTempPath()) "flow-plugin-$([guid]::NewGuid())"
        try {
            New-Item -ItemType Directory -Path "$tmp\x" -Force | Out-Null
            Invoke-WebRequest $url -OutFile "$tmp\plugin.zip"
            Expand-Archive "$tmp\plugin.zip" "$tmp\x"
            $manifest = Get-ChildItem "$tmp\x" -Recurse -Filter plugin.json | Sort-Object { $_.FullName.Length } | Select-Object -First 1
            if (-not $manifest) { throw 'no plugin.json in the download' }
            New-Item -ItemType Directory -Path $PluginDir -Force | Out-Null
            Move-Item $manifest.DirectoryName (Join-Path $PluginDir "$($p.Name)-$version")
            $note = if ($version -ne $p.Version) { " (you had $($p.Version), the plugin store only has $version)" }
            Write-Host "  Installed plugin $($p.Name) $version$note"
        }
        catch { Write-Host "  Couldn't install plugin '$($p.Name)': $_" -ForegroundColor Yellow }
        finally { Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue }
    }
}

# Copy the settings from one ini file into another, except the sections/keys in $Keep
# ('Section' or 'Section.key', wildcards allowed), which stay as they are in $Into.
# $Separator is what goes between key and value on the lines it writes.
function Merge-Ini([string]$From, [string]$Into, [string[]]$Keep, [string]$Separator = ' = ') {
    $want = [ordered]@{}
    $section = ''
    foreach ($line in Get-Content $From) {
        if ($line -match '^\s*\[(.+)\]\s*$') { $section = $Matches[1]; if (-not $want.Contains($section)) { $want[$section] = [ordered]@{} } }
        elseif ($section -and $line -match '^\s*([^;\s][^=]*?)\s*=\s*(.*?)\s*$') { $want[$section][$Matches[1]] = $Matches[2] }
    }
    $kept = { param($s, $k) [bool]($Keep | Where-Object { $s -like $_ -or "$s.$k" -like $_ }) }

    $out = [Collections.Generic.List[string]]::new()
    $seen = @{}
    $flush = {
        if (-not $section -or -not $want.Contains($section)) { return }
        $at = $out.Count
        while ($at -gt 0 -and $out[$at - 1] -match '^\s*(;.*)?$') { $at-- }   # before the blank and comment lines that lead into the next section
        foreach ($k in $want[$section].Keys) {
            if (-not $seen["$section.$k"] -and -not (& $kept $section $k)) { $out.Insert($at++, "$k$Separator$($want[$section][$k])") }
        }
    }
    $section = ''
    foreach ($line in Get-Content $Into) {
        if ($line -match '^\s*\[(.+)\]\s*$') {
            $next = $Matches[1]   # before $flush, whose -match overwrites $Matches
            . $flush
            $section = $next; $seen["[$section]"] = $true
            $out.Add($line)
        }
        elseif ($section -and $line -match '^\s*([^;\s][^=]*?)\s*=' -and $want.Contains($section) -and $want[$section].Contains($Matches[1]) -and -not (& $kept $section $Matches[1])) {
            $k = $Matches[1]; $seen["$section.$k"] = $true
            $out.Add("$k$Separator$($want[$section][$k])")
        }
        else { $out.Add($line) }
    }
    . $flush
    foreach ($s in $want.Keys) {
        if ($seen["[$s]"] -or ($Keep | Where-Object { $s -like $_ })) { continue }
        $out.Add(''); $out.Add("[$s]")
        foreach ($k in $want[$s].Keys) { $out.Add("$k$Separator$($want[$s][$k])") }
    }
    Set-Content $Into $out -Encoding utf8NoBOM
}

# qBittorrent: merge the backup's qBittorrent.ini into this PC's, keeping this PC's values
# for the per-PC settings in Strip. On a PC where it has never run, the file is just copied.
function Restore-StrippedIni($App, [string]$Src) {
    foreach ($ini in Get-ChildItem -LiteralPath $Src -Filter *.ini -File) {
        $target = Join-Path $App.Root $ini.Name
        if (Test-Path -LiteralPath $target) { Merge-Ini $ini.FullName $target -Keep $App.Strip -Separator '=' }
        else { Copy-Item -LiteralPath $ini.FullName -Destination $target -Force }
    }
}

# Claude Code: install the skills (skill-lock.json plus the Skills list in lib/Apps.ps1) that this
# PC doesn't have yet with `npx skills add`, the local skills kept in apps/claude/skills (copied),
# and the plugins enabled in settings.json.
function Restore-ClaudeExtras($App, [string]$Src) {
    $have = @(Get-ChildItem "$HOME\.agents\skills", "$HOME\.claude\skills" -Directory -ErrorAction SilentlyContinue |
        Where-Object { Test-Path -LiteralPath "$($_.FullName)\SKILL.md" } | ForEach-Object Name)   # not broken links
    $localSource = 'Local (apps/claude/skills)'
    $local = @(Get-ChildItem -LiteralPath "$Src\skills" -Directory -ErrorAction SilentlyContinue |
        Where-Object { (Test-Path -LiteralPath "$($_.FullName)\SKILL.md") -and $_.Name -notin $App.RepoSkills.Keys } |   # routers: with their bundle
        ForEach-Object { [pscustomobject]@{ Name = $_.Name; Source = $localSource; Folders = , $_.Name; Path = $_.FullName } })
    # Local skills are always listed (installed ones get updated from the repo); npx ones only when missing.
    $missing = @(@(Get-ClaudeSkills $App (Join-Path $Src 'skill-lock.json') |
            Where-Object { -not ($_.Folders | Where-Object { $_ -in $have }) }) + @($local))
    if ($missing -and -not $Yes) {
        # Ask which ones: one group per source repo, everything checked.
        $sources = @($missing | Group-Object Source | Sort-Object Name)
        $groups = foreach ($g in $sources) {
            [pscustomobject]@{
                Name        = $g.Name
                Description = ''
                Items       = @($g.Group | Sort-Object Name | ForEach-Object { [pscustomobject]@{ Label = $_.Name; Note = ($_.Path -and $_.Name -in $have) ? 'update' : ''; Value = $_; Checked = $true; Disabled = $false } })
                Collapsed   = $missing.Count -gt 20   # long list: fold the repos (→ unfolds one)
            }
        }
        $picked = Show-CheckboxMenu -Title 'Claude Code skills to install' -Groups @($groups)
        if ($null -eq $picked) { Write-Host '  Skills: cancelled, none installed.' -ForegroundColor Yellow }
        $missing = @($picked)
    }
    foreach ($s in $missing | Where-Object Source -eq $localSource) {
        Copy-Snapshot $s.Path "$($App.Root)\skills\$($s.Name)" | Out-Null
        Write-Host "  $(($s.Name -in $have) ? 'Updated' : 'Installed') local skill $($s.Name)"
    }
    $missing = @($missing | Where-Object Source -ne $localSource)
    # Skills npx can't install: download the repo and copy the skill (or a router plus its bundle).
    foreach ($s in $missing | Where-Object Download) {
        $tmp = Join-Path ([IO.Path]::GetTempPath()) "skill-$($s.Name)-$(Get-Random)"
        try {
            New-Item -ItemType Directory -Path $tmp -Force | Out-Null
            Invoke-WebRequest "https://github.com/$($s.Source)/archive/HEAD.zip" -OutFile "$tmp\repo.zip"
            Expand-Archive "$tmp\repo.zip" "$tmp\x"
            $repo = (Get-ChildItem "$tmp\x" -Directory | Select-Object -First 1).FullName
            $target = "$HOME\.agents\skills\$($s.Name)"
            if (Test-Path -LiteralPath $target) { Remove-Item -LiteralPath $target -Recurse -Force }
            if ($s.Download.Bundle) {
                Copy-Snapshot "$Src\skills\$($s.Name)" $target | Out-Null   # the router SKILL.md
                foreach ($b in $s.Download.Bundle) { Copy-Snapshot "$repo\skills\$b" "$target\$b" | Out-Null }
            }
            else { Copy-Snapshot $repo $target | Out-Null }
            $link = "$HOME\.claude\skills\$($s.Name)"
            if (-not (Test-Path -LiteralPath $link)) {
                New-Item -ItemType Directory -Path (Split-Path $link) -Force | Out-Null
                New-Item -ItemType Junction -Path $link -Target $target | Out-Null
            }
            Write-Host "  Installed $($s.Name) from github.com/$($s.Source)"
        }
        catch { Write-Host "  Couldn't install $($s.Name) from github.com/$($s.Source): $_" -ForegroundColor Yellow }
        finally { Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue }
    }
    $missing = @($missing | Where-Object { -not $_.Download })
    $refreshPath = {
        $env:Path = (([Environment]::GetEnvironmentVariable('Path', 'Machine'), [Environment]::GetEnvironmentVariable('Path', 'User'), $env:Path) -join ';' -split ';' |
            Where-Object { $_ } | Select-Object -Unique) -join ';'
    }
    if ($missing) {
        . $refreshPath   # Node.js may have been installed earlier in this run (the package picker)
        if (-not (Get-Command npx -ErrorAction SilentlyContinue)) {
            # The skills need npx: install Node.js (LTS, as in packages/catalog.json) first.
            Write-Host '  Installing Node.js (LTS) for npx…'
            winget install --id OpenJS.NodeJS.LTS --exact --source winget --silent `
                --accept-package-agreements --accept-source-agreements --disable-interactivity | Out-Null
            . $refreshPath
        }
    }
    if (-not $missing) { }
    elseif (-not (Get-Command npx -ErrorAction SilentlyContinue)) {
        Write-Host "  $($missing.Count) skills to install, but Node.js couldn't be installed (winget exit code $LASTEXITCODE). Install it, then run: pwsh lib/Restore-Apps.ps1 -Only claude" -ForegroundColor Yellow
    }
    else {
        foreach ($group in $missing | Group-Object Source) {
            Write-Host "  Installing $($group.Count) skills from $($group.Name)…"
            $skillArgs = foreach ($n in $group.Group.Name) { '--skill', $n }
            & npx -y skills add $group.Name -g -y -a claude-code @skillArgs *> $null
            if ($LASTEXITCODE) { Write-Host "  Couldn't install skills from $($group.Name): $(($group.Group.Name) -join ', ')" -ForegroundColor Yellow }
        }
    }

    $settingsFile = "$HOME\.claude\settings.json"
    if (-not (Test-Path -LiteralPath $settingsFile)) { return }
    $settings = Get-Content -LiteralPath $settingsFile -Raw | ConvertFrom-Json
    $enabled = @($settings.enabledPlugins.PSObject.Properties | Where-Object Value -eq $true | ForEach-Object Name)
    if (-not $enabled) { return }
    $installed = @(try { (claude plugin list --json 2>$null | ConvertFrom-Json) | ForEach-Object { $_.id ?? $_.name } } catch { })
    $markets = @(try { (claude plugin marketplace list --json 2>$null | ConvertFrom-Json) | ForEach-Object name } catch { })
    foreach ($id in $enabled | Where-Object { $_ -notin $installed }) {
        $market = ($id -split '@', 2)[1]
        $repo = $settings.extraKnownMarketplaces.$market.source.repo
        if ($market -and $market -notin $markets -and $repo) {
            claude plugin marketplace add $repo *> $null
            $markets += $market
        }
        claude plugin install $id --scope user *> $null
        if ($LASTEXITCODE) { Write-Host "  Couldn't install Claude Code plugin $id, run: claude plugin install $id" -ForegroundColor Yellow }
        else { Write-Host "  Installed Claude Code plugin $id" }
    }
}

function Restore-Spicetify($App, [string]$Src, [string]$Exe) {
    $ini = Join-Path $App.Root 'config-xpui.ini'
    if (-not (Test-Path $ini)) { & $Exe config | Out-Null }   # writes a default config with this PC's Spotify paths
    if (Test-Path "$Src\config-xpui.ini") {
        Merge-Ini "$Src\config-xpui.ini" $ini -Keep 'Backup', 'Setting.spotify_path', 'Setting.prefs_path'
    }
    # Turn off custom apps and extensions this PC doesn't have, or `spicetify apply` fails on them
    # (some came bundled with older Spicetify versions). Spicetify looks next to its config and
    # next to spicetify.exe.
    $exeDir = Split-Path ((Get-Item -LiteralPath $Exe).ResolvedTarget ?? $Exe)   # WinGet's link points to the real exe
    $dirs = $App.Root, $exeDir, "$env:LOCALAPPDATA\spicetify" | Select-Object -Unique
    $text = Get-Content $ini -Raw
    foreach ($kind in @{ Key = 'custom_apps'; Dir = 'CustomApps' }, @{ Key = 'extensions'; Dir = 'Extensions' }) {
        # [^\r\n]: the config has CRLF line endings, and a stray \r would stick to the last name.
        if ($text -notmatch "(?m)^([ \t]*$($kind.Key)[ \t]*=[ \t]*)([^\r\n]*?)[ \t]*\r?$") { continue }
        $prefix = $Matches[1]
        $names = @($Matches[2] -split '\|' | Where-Object { $_ })
        $gone = @($names | Where-Object { $n = $_; -not ($dirs | Where-Object { Test-Path -LiteralPath (Join-Path $_ $kind.Dir $n) }) })
        if (-not $gone) { continue }
        $line = $prefix + (($names | Where-Object { $_ -notin $gone }) -join '|')
        $text = $text -replace "(?m)^[ \t]*$($kind.Key)[ \t]*=[^\r\n]*", $line.Replace('$', '$$')
        Write-Host "  Turned off $($kind.Key -replace '_', ' ') this PC doesn't have: $($gone -join ', ')" -ForegroundColor Yellow
        Set-Content $ini $text -NoNewline -Encoding utf8NoBOM
    }
    $prefs = if ($text -match '(?m)^\s*prefs_path\s*=\s*(.+?)\s*$') { $Matches[1] }
    if (-not $prefs -or -not (Test-Path $prefs)) {
        Write-Host '  Settings copied. Open Spotify once (sign in, then close it) and run: pwsh lib/Restore-Apps.ps1 -Only spicetify' -ForegroundColor Yellow
        return
    }
    # Marketplace keeps its theme and extensions in Spotify's localStorage, which only code running
    # inside Spotify can write. A small extension loads the backed-up export there once (per export)
    # and reloads Spotify, so Marketplace's own Back up dialog isn't needed.
    $market = Join-Path $App.Root 'marketplace-settings.json'
    if ((Test-Path $market) -and (Get-Item $market).Length) {
        $json = Get-Content $market -Raw
        $hash = (Get-FileHash $market -Algorithm SHA256).Hash.Substring(0, 16)
        New-Item -ItemType Directory -Force "$($App.Root)\Extensions" | Out-Null
        @"
// Written by windotfiles (lib/Restore-Apps.ps1): loads the Marketplace backup into Spotify once.
(function () {
  const flag = "windotfiles:marketplace-imported";
  if (localStorage.getItem(flag) === "$hash") return;
  const data = $json;
  for (const [key, value] of Object.entries(data)) localStorage.setItem(key, value);
  localStorage.setItem(flag, "$hash");
  location.reload();
})();
"@ | Set-Content "$($App.Root)\Extensions\marketplace-import.js" -Encoding utf8NoBOM
        if ($text -match '(?m)^([ \t]*extensions[ \t]*=[ \t]*)([^\r\n]*?)[ \t]*\r?$' -and ($Matches[2] -split '\|') -notcontains 'marketplace-import.js') {
            $line = $Matches[1] + ((@($Matches[2] -split '\|' | Where-Object { $_ }) + 'marketplace-import.js') -join '|')
            $text = $text -replace '(?m)^[ \t]*extensions[ \t]*=[^\r\n]*', $line.Replace('$', '$$')
            Set-Content $ini $text -NoNewline -Encoding utf8NoBOM
        }
        Write-Host '  Marketplace theme and extensions load the next time Spotify starts (it reloads once).'
    }
    # Spotify has to be closed: a running copy makes the relaunch after patching report
    # "The Spotify application is not responding", and keeps Spotify.exe locked.
    Get-Process Spotify -ErrorAction SilentlyContinue | Stop-Process -Force
    Wait-Process Spotify -Timeout 15 -ErrorAction SilentlyContinue
    # Spotify.exe can stay locked for a few seconds after Spotify exits (antivirus scans, a
    # just-finished install), and `spotify-updates block` has to write to it.
    $spotifyDir = if ($text -match '(?m)^[ \t]*spotify_path[ \t]*=[ \t]*([^\r\n]*?)[ \t]*\r?$') { $Matches[1] } else { Split-Path $prefs }
    $spotifyExe = Join-Path $spotifyDir 'Spotify.exe'
    foreach ($try in 1..15) {
        try { [IO.File]::Open($spotifyExe, 'Open', 'ReadWrite', 'None').Dispose(); break }
        catch { Start-Sleep 2 }
    }
    # Stop Spotify from updating itself past the version Spicetify is set up for (see catalog.json).
    if (Test-Path $spotifyExe) { & $Exe spotify-updates block }
    # Plain `apply` only works on the Spotify version that was backed up. After Spotify is
    # (re)installed it's a different or unpatched copy, and `backup apply` clears the old backup,
    # backs up this one and patches it.
    $backupVersion = if ($text -match '(?m)^[ \t]*version[ \t]*=[ \t]*([^\r\n]*?)[ \t]*\r?$') { $Matches[1] }
    $spotifyVersion = if ((Get-Content $prefs -Raw) -match 'app\.last-launched-version="([^"]+)"') { $Matches[1] }
    if ($backupVersion -and $backupVersion -eq $spotifyVersion) { & $Exe apply } else { & $Exe backup apply }
    if ($LASTEXITCODE) { Write-Host "  spicetify exited with code $LASTEXITCODE." -ForegroundColor Yellow }
}

# --- Restore --------------------------------------------------------------------
$failed = 0
foreach ($app in $picked | Where-Object { $_ -notin $elevate }) {
    Write-Host "Restoring $($app.Label)…" -ForegroundColor Cyan
    try {
        $exe = Find-AppExe $app
        if (-not $exe) { throw "$($app.Label) isn't installed." }
        $src = Join-Path $From $app.Name
        Stop-App $app

        $skip = @('plugins.json', 'config-xpui.ini', 'skill-lock.json'
            if ($app.Strip) { Get-ChildItem -LiteralPath $src -Filter *.ini -File | ForEach-Object Name }   # merged below
            if ($app.Name -eq 'claude') {   # local skills: picked in the skills checklist below
                Get-ChildItem -LiteralPath "$src\skills" -Recurse -File -ErrorAction SilentlyContinue |
                    ForEach-Object { $_.FullName.Substring($src.Length + 1) }
            })
        $count = Copy-Snapshot $src $app.Root -Skip $skip
        Write-Host "  Copied $count files."
        if ($app.Strip) { Restore-StrippedIni $app $src }
        switch ($app.Name) {
            'flowlauncher' { Install-FlowPlugins "$src\plugins.json" "$($app.Root)\Plugins" }
            'spicetify' { Restore-Spicetify $app $src $exe }
            'claude' { Restore-ClaudeExtras $app $src }
            'sublime' { Write-Host '  Package Control installs your packages the next time Sublime Text starts.' }
            'nilesoft' {
                # Nilesoft only replaces the classic (Win32) menus: register it, and -treat turns off the
                # Windows 11 menu so desktop/file/folder menus use it too (taskbar works either way).
                # No -restart here: Explorer started from this elevated window would run elevated.
                # shell.exe exits with 1 even when shell.log says "Register completed successfully",
                # so check that its COM class points at shell.dll instead of trusting the exit code.
                $p = Start-Process $exe -ArgumentList '-register', '-treat' -Wait -PassThru
                $dll = Join-Path (Split-Path $exe) 'shell.dll'
                $clsidKey = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Classes\CLSID\{BAE3934B-8A6A-4BFB-81BD-3FC599A1BAF1}\InprocServer32'
                $registered = (Get-ItemProperty $clsidKey -ErrorAction SilentlyContinue).'(default)'
                if ($registered -ne $dll) { throw "shell.exe -register exited with $($p.ExitCode) and shell.dll is not registered (see shell.log)." }
                # -treat only sets the old CLSID; builds from Nov 2026 on also need the second one.
                foreach ($clsid in '{86ca1aa0-34aa-4e8b-a509-50c905bae2a2}', '{51668040-5e31-4023-bbe3-149163bd80f1}') {
                    $key = "HKCU:\Software\Classes\CLSID\$clsid\InprocServer32"
                    New-Item -Path $key -Force | Out-Null
                    Set-ItemProperty -LiteralPath $key -Name '(default)' -Value ''
                }
                Write-Host '  Registered. Sign out, or restart Explorer, for the desktop and file menus to switch over.'
            }
        }
        if ($app.Process) { Start-Process $exe }
        Write-Host "  Done." -ForegroundColor Green
    }
    catch {
        Write-Host "  $($app.Label) restore failed: $_" -ForegroundColor Red
        $failed++
    }
}

if ($elevate) {
    Write-Host "Restoring $(($elevate.Label) -join ', ') in an elevated window (accept the UAC prompt)…" -ForegroundColor Cyan
    try {
        $proc = Start-Process pwsh -Verb RunAs -Wait -PassThru -ArgumentList @(
            '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', "`"$PSCommandPath`"", '-From', "`"$From`"",
            '-Only', ($elevate.Name -join ','), '-Elevated')
        if ($proc.ExitCode -eq 0) { Write-Host "  $(($elevate.Label) -join ', ') restored. Ctrl+right-click in Explorer to reload the menu." -ForegroundColor Green }
        else { Write-Host "  The elevated restore failed (exit code $($proc.ExitCode))." -ForegroundColor Red; $failed++ }
    }
    catch {
        Write-Host "  Couldn't start the elevated window (UAC declined?): $_" -ForegroundColor Red
        $failed++
    }
}

if ($failed) {
    if ($Elevated) { Read-Host 'Press Enter to close' }
    exit 1
}
