#Requires -Version 7
<#
.SYNOPSIS
    Save PowerToys, Flow Launcher, Spicetify, Nilesoft Shell, Claude Code, Notepad++,
    Sublime Text and qBittorrent settings into apps/ in this repo.

.DESCRIPTION
    Copies the settings files listed in lib/Apps.ps1, leaving out history, caches, window
    positions and per-PC data. Flow Launcher plugins aren't copied: their names and IDs go
    into apps/flowlauncher/plugins.json and lib/Restore-Apps.ps1 downloads them again.
    Likewise, Claude Code skills installed with `npx skills` are listed by copying
    ~\.agents\.skill-lock.json into apps/claude/skill-lock.json.

    Files that look like they hold a password, token or key are not backed up. For .ini files
    of an app with a Strip list (qBittorrent), those settings are cut out first, and the rest
    of the file is saved.

    Nilesoft Shell keeps its config (shell.nss and the .nss files it imports) next to the app
    in Program Files. Only those .nss files are copied, not the program.

    Run it whenever you change an app's settings, naming that app, then commit. No admin
    rights needed.

    You have to say which apps to save (-Only or -All). An app that was just installed and
    has no settings yet would otherwise replace its good backup with defaults.

.PARAMETER Only
    The apps to save, by name (powertoys, flowlauncher, spicetify, nilesoft, claude,
    notepadpp, sublime, qbittorrent). The other apps' backups are left as they are.

.PARAMETER All
    Save every app that's set up on this PC.

.EXAMPLE
    pwsh lib/Backup-Apps.ps1 -Only flowlauncher,notepadpp

.EXAMPLE
    pwsh lib/Backup-Apps.ps1 -All
#>
[CmdletBinding()]
param(
    [string[]]$Only,
    [switch]$All,
    [string]$Out = (Join-Path $PSScriptRoot '..' 'apps')
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'Apps.ps1')

# pwsh -File passes "a,b" as one string, so split on commas here.
$Only = @($Only -split ',' | ForEach-Object Trim | Where-Object { $_ })
if (-not $Only -and -not $All) {
    Write-Host 'Say which apps to back up, so an app with no settings yet on this PC does not replace its backup:' -ForegroundColor Yellow
    Write-Host "  pwsh lib/Backup-Apps.ps1 -Only $($AppDefinitions.Name -join ',')"
    Write-Host '  pwsh lib/Backup-Apps.ps1 -All'
    exit 1
}
$unknown = @($Only | Where-Object { $_ -notin $AppDefinitions.Name })
if ($unknown) { throw "Unknown app: $($unknown -join ', '). The apps are: $($AppDefinitions.Name -join ', ')." }
$selected = if ($All) { $AppDefinitions } else { $AppDefinitions | Where-Object Name -in $Only }

# Never put sign-in data in git.
$secretNames = '*auth*', '*token*', '*secret*', '*credential*', '*password*', '*cookie*'
# A setting whose name says it's secret, with a non-empty value:
# JSON "ApiToken": "abc" or "SecurityKey": {"value": "abc"} (null and "" are fine), or ini api_key = abc.
$secretName = '\w*(?:token|secret|password|passwd|securitykey|apikey|api_key)\w*'
$secretValue = "(?im)`"($secretName)`"\s*:\s*(?:\{\s*`"value`"\s*:\s*)?`"[^`"]+`"|^\s*($secretName)\s*=\s*\S"

# Text settings files whose paths into $HOME are replaced with %USERPROFILE%: C:\Users\me,
# JSON's C:\\Users\\me and C:/Users/me, in any letter case.
$homeFiles = '\.(json|ini|xml|sublime-settings)$'
$homePattern = '(?i)' + (($HOME -split '\\' | ForEach-Object { [regex]::Escape($_) }) -join '(?:\\\\|\\|/)') + '(?![\w.-])'

# The ini text without the settings whose 'Section.Key' matches one of $Patterns.
# Line endings are kept as they are.
function Remove-IniKeys([string]$Text, [string[]]$Patterns) {
    $section = ''
    $kept = foreach ($line in $Text -split '(?<=\n)') {
        if ($line -match '^\s*\[(.+)\]\s*$') { $section = $Matches[1] }
        elseif ($section -and $line -match '^\s*([^;#\s][^=]*?)\s*=') {
            $key = "$section.$($Matches[1])"
            if ($Patterns | Where-Object { $key -like $_ }) { continue }
        }
        $line
    }
    -join $kept
}

New-Item -ItemType Directory -Path $Out -Force | Out-Null

# Spicetify Marketplace keeps what it installed (theme, extensions, snippets) inside Spotify, not
# in files. Its Settings → Back up → Export copies them to the clipboard (or saves
# marketplace-settings-<date>.json, which comes out empty on older Spotify). Keep that export
# next to the Spicetify config, where it's backed up below.
$spicetifyRoot = ($selected | Where-Object Name -eq 'spicetify').Root
$kept = "$spicetifyRoot\marketplace-settings.json"
if ($spicetifyRoot -and (Test-Path -LiteralPath $spicetifyRoot)) {
    if ((Test-Path $kept) -and (Get-Item $kept).Length -eq 0) { Remove-Item $kept }   # an earlier empty export
    $clip = Get-Clipboard -Raw -ErrorAction SilentlyContinue
    $fromClip = try { $clip -and @(($clip | ConvertFrom-Json -AsHashtable).Keys | Where-Object { $_ -like 'marketplace:*' }).Count } catch { $false }
    $export = Get-ChildItem "$HOME\Downloads" -Filter 'marketplace-settings*.json' -File -ErrorAction SilentlyContinue |
        Where-Object Length -gt 0 | Sort-Object LastWriteTime | Select-Object -Last 1
    if ($fromClip) {
        Set-Content $kept $clip -NoNewline -Encoding utf8NoBOM
        Write-Host 'Spicetify Marketplace: saved the export from the clipboard.' -ForegroundColor DarkGray
    }
    elseif ($export -and (-not (Test-Path $kept) -or $export.LastWriteTime -gt (Get-Item $kept).LastWriteTime)) {
        Copy-Item -LiteralPath $export.FullName -Destination $kept -Force
        Write-Host "Spicetify Marketplace: using $($export.Name)." -ForegroundColor DarkGray
    }
    elseif (-not (Test-Path $kept)) {
        Write-Host 'Spicetify Marketplace: no export found. In Spotify: Marketplace → Settings → Back up → Export (to the clipboard), then run this again.' -ForegroundColor DarkYellow
    }
}

foreach ($app in $selected) {
    $dest = Join-Path $Out $app.Name
    # An app that isn't on this PC keeps the backup made on another one.
    if (-not (Test-Path -LiteralPath $app.Root)) {
        $note = if (Test-Path -LiteralPath $dest) { 'kept its earlier backup' } else { 'skipped' }
        Write-Host "$($app.Label): not set up on this PC, $note." -ForegroundColor DarkGray
        continue
    }
    # Start this app clean so settings you removed don't linger in its backup.
    if (Test-Path -LiteralPath $dest) { Remove-Item -LiteralPath $dest -Recurse -Force }
    $count = 0
    foreach ($rel in Get-AppFiles $app $app.Root) {
        $src = Join-Path $app.Root $rel
        $name = Split-Path $rel -Leaf
        # .ini files of an app with a Strip list are saved without those settings.
        $stripped = if ($app.Strip -and $name -like '*.ini') { Remove-IniKeys (Get-Content -LiteralPath $src -Raw) $app.Strip }
        # Paths into your user folder are saved as %USERPROFILE%, so no user name ends up in git.
        # Restore-Apps.ps1 puts the new PC's folder back in their place.
        if ($name -match $homeFiles) {
            $text = $stripped ?? (Get-Content -LiteralPath $src -Raw)
            $tokenized = $text -replace $homePattern, '%USERPROFILE%'
            if ($tokenized -cne $text) { $stripped = $tokenized }
        }
        # Scrub: empty the listed JSON objects (the pattern skips braces inside quoted keys).
        foreach ($file in @($app.Scrub.Keys) | Where-Object { $rel -like $_ }) {
            $text = $stripped ?? (Get-Content -LiteralPath $src -Raw)
            foreach ($prop in $app.Scrub[$file]) {
                $text = $text -replace ('"' + [regex]::Escape($prop) + '"\s*:\s*\{(?:[^{}"]|"(?:[^"\\]|\\.)*")*\}'), ('"' + $prop + '": {}')
            }
            $stripped = $text
        }
        $why = if ($name -notlike '*.md' -and ($secretNames | Where-Object { $name -like $_ })) { 'file name' }   # .md: docs (skills)
        elseif ($name -match '\.(json|ini)$' -and ($stripped ?? (Get-Content -LiteralPath $src -Raw)) -match $secretValue) { "setting $($Matches[1] ?? $Matches[2])" }
        if ($why) {
            Write-Host "  Not backed up (looks like a secret, $why): $($app.Label)\$rel" -ForegroundColor DarkYellow
            continue
        }
        $target = Join-Path $dest $rel
        New-Item -ItemType Directory -Path (Split-Path $target) -Force | Out-Null
        try {
            if ($null -ne $stripped) { [IO.File]::WriteAllText($target, $stripped) }   # UTF-8, no BOM
            else { Copy-Item -LiteralPath $src -Destination $target -Force }
            $count++
        }
        catch { Write-Warning "Skipped (in use?): $($app.Label)\$rel" }
    }

    $extra = ''
    if ($app.Name -eq 'flowlauncher') {
        $plugins = @(Get-ChildItem "$($app.Root)\Plugins\*\plugin.json" -ErrorAction SilentlyContinue | ForEach-Object {
                $p = Get-Content $_.FullName -Raw | ConvertFrom-Json
                [ordered]@{ ID = $p.ID; Name = $p.Name; Version = $p.Version; Website = $p.Website }
            } | Sort-Object { $_.Name })
        New-Item -ItemType Directory -Path $dest -Force | Out-Null
        ConvertTo-Json -InputObject $plugins -Depth 3 | Set-Content "$dest\plugins.json" -Encoding utf8
        $extra = ", $($plugins.Count) plugins listed"
    }
    if ($app.Name -eq 'claude') {
        $lock = "$HOME\.agents\.skill-lock.json"
        if (Test-Path -LiteralPath $lock) {
            New-Item -ItemType Directory -Path $dest -Force | Out-Null
            Copy-Item -LiteralPath $lock -Destination "$dest\skill-lock.json" -Force
        }
        # Router skills of RepoSkills: only their SKILL.md is kept, the bundle comes from the repo.
        foreach ($name in $app.RepoSkills.Keys | Where-Object { $app.RepoSkills[$_].Bundle }) {
            $router = "$($app.Root)\skills\$name\SKILL.md"
            if (Test-Path -LiteralPath $router) {
                New-Item -ItemType Directory -Path "$dest\skills\$name" -Force | Out-Null
                Copy-Item -LiteralPath $router -Destination "$dest\skills\$name\SKILL.md" -Force
                $count++
            }
        }
        $skills = @(Get-ClaudeSkills $app $lock)
        $extra = ", $($skills.Count) skills listed"
        # Skills that are real folders here (not npx's symlinks), with no source to install them from
        # and not copied as files (Include).
        $known = $skills.Folders
        Get-ChildItem -LiteralPath "$($app.Root)\skills" -Directory -ErrorAction SilentlyContinue |
            Where-Object { -not $_.LinkType -and $_.Name -ne 'synced' -and $_.Name -notin $known } |   # synced: from claude.ai
            Where-Object { $n = $_.Name; -not ($app.Include | Where-Object { "skills\$n\SKILL.md" -like $_ }) } |
            ForEach-Object { Write-Host "  Skill '$($_.Name)' won't be restored: reinstall it with 'npx skills add <repo> -g', or add its repo to Skills in lib/Apps.ps1." -ForegroundColor DarkYellow }
    }
    Write-Host "$($app.Label): $count files$extra." -ForegroundColor Green
}

# A sorted list of every file with its hash: chezmoi watches this to know when to offer a restore.
# It's rewritten on every run, so its time is when the last backup ran (lib/Test-Snapshots.ps1 reads it).
$base = (Resolve-Path $Out).Path
Get-ChildItem $Out -Recurse -File | Where-Object Name -ne 'manifest.txt' | Sort-Object FullName | ForEach-Object {
    '{0}  {1}' -f (Get-FileHash $_.FullName -Algorithm SHA256).Hash.ToLower(), $_.FullName.Substring($base.Length + 1).Replace('\', '/')
} | Set-Content "$Out\manifest.txt" -Encoding utf8

Write-Host "Now commit: git add apps && git commit -m 'Update app settings backup'" -ForegroundColor DarkGray
