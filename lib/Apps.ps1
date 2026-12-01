# Which app settings lib/Backup-Apps.ps1 saves into apps/ and lib/Restore-Apps.ps1 puts back.
#
#   Root     the app's settings folder
#   Include  wildcards, relative to Root, for the files to keep ('*' also matches '\')
#   Exclude  wildcards for files left out: history, caches, window positions, per-PC data
#   Exe      where the app may be installed: used to tell whether it is, and to start it again
#   Process  processes to stop before restoring (the apps rewrite their settings on exit)
#   Watch    a few files, relative to Root, that change when you change settings: lib/Test-Snapshots.ps1
#            checks only these on shell start (no recursion), so it stays fast
#   Admin    Root is under Program Files: restore copies the files in an elevated window
#   Strip    'Section.Key' wildcards for .ini settings that are per-PC or secret: they're cut out of
#            the backup, and on restore the PC keeps its own values (the rest is merged in)
#   Scrub    file wildcard = JSON object properties emptied ({}) in the backup: history the app
#            keeps inside a settings file it can't be split from

$AppDefinitions = @(
    [pscustomobject]@{
        Name    = 'powertoys'
        Label   = 'PowerToys'
        Root    = "$env:LOCALAPPDATA\Microsoft\PowerToys"
        Include = '*.json', '*_version.txt', 'NewPlus\Templates\*'
        Exclude = @(
            '*Logs*\*', 'Updates\*', 'etw\*', 'CmdPal\*'
            '*-20[0-9][0-9]-[0-9][0-9]-[0-9][0-9]-*'          # PowerToys Run's dated copies
            'UpdateState.json', 'last_version_run.json', 'oobe_settings.json', 'log_settings.json'
            'settings-telemetry.json', '*placement*.json'
            'FancyZones\applied-layouts.json', 'FancyZones\app-zone-history.json'   # tied to this PC's monitors
            'FancyZones\last-used-virtual-desktop.json', 'FancyZones\editor-parameters.json'
            'PowerDisplay\monitor_state.json', 'ColorPicker\colorHistory.json'
            'PowerRename\power-rename-last-run-data.json'
            'PowerToys Run\Settings\QueryHistory*', 'PowerToys Run\Settings\UserSelectedRecord*'
            'PowerToys Run\Settings\ImageCache*'
            'MouseWithoutBorders\*'                            # pairing key and machine ID, pair each PC again
        )
        Exe     = "$env:ProgramFiles\PowerToys\PowerToys.exe", "$env:LOCALAPPDATA\PowerToys\PowerToys.exe"
        Process = 'PowerToys*'
        Watch   = '*.json', '*\*.json'
    }
    [pscustomobject]@{
        Name    = 'flowlauncher'
        Label   = 'Flow Launcher'
        Root    = "$env:APPDATA\FlowLauncher"
        Include = 'Settings\*.json', 'Themes\*'
        Exclude = 'Settings\History.json', 'Settings\UserSelectedRecord.json'
        Exe     = , "$env:LOCALAPPDATA\FlowLauncher\Flow.Launcher.exe"
        Process = 'Flow.Launcher'
        Watch   = 'Settings\*.json', 'Settings\Plugins\*\*.json'
        Scrub   = @{ 'Settings\Plugins\Flow.Launcher.Plugin.Shell\Settings.json' = , 'CommandHistory' }   # commands you typed
        # Plugins are listed in plugins.json and downloaded again on restore (they bundle big runtimes).
    }
    [pscustomobject]@{
        Name    = 'spicetify'
        Label   = 'Spicetify'
        Root    = "$env:APPDATA\spicetify"
        Include = 'config-xpui.ini', 'CustomApps\*', 'Extensions\*', 'Themes\*', 'marketplace-settings.json'
        Exclude = , 'Extensions\marketplace-import.js'   # written by restore from marketplace-settings.json
        Exe     = "$env:LOCALAPPDATA\spicetify\spicetify.exe", "$env:LOCALAPPDATA\Microsoft\WinGet\Links\spicetify.exe"
        Process = @()
        Watch   = , 'config-xpui.ini'
        # config-xpui.ini is merged into this PC's own config on restore, keeping its Spotify paths.
    }
    [pscustomobject]@{
        Name    = 'nilesoft'
        Label   = 'Nilesoft Shell'
        Root    = "$env:ProgramFiles\Nilesoft Shell"
        Include = , '*.nss'                                    # shell.nss and everything it imports
        Exclude = @()
        Exe     = , "$env:ProgramFiles\Nilesoft Shell\shell.exe"
        Process = @()
        Watch   = 'shell.nss', 'imports\*.nss'
        Admin   = $true
        # After a restore, Ctrl+right-click in Explorer reloads the config (no Explorer restart needed).
    }
    [pscustomobject]@{
        Name    = 'claude'
        Label   = 'Claude Code'
        Root    = "$HOME\.claude"
        Include = @(
            'settings.json', 'keybindings.json', 'agents\*', 'commands\*'
            'skills\design-lead\*'                             # custom skill, no repo to install it from
        )
        Exclude = @()
        Exe     = "$env:LOCALAPPDATA\Microsoft\WinGet\Links\claude.exe", "$HOME\.local\bin\claude.exe"
        Process = @()
        Watch   = 'settings.json', 'agents\*'
        # Other skills aren't copied: restore installs them with `npx skills add`, from skill-lock.json
        # (~\.agents\.skill-lock.json, saved by the backup) plus this list of skills it doesn't cover,
        # name = source repo (empty: every skill is installed with `npx skills` now, so it's in the lock).
        # The plugins enabled in settings.json are installed with `claude plugin`.
        Skills  = [ordered]@{}
        # Skills `npx skills` can't install, downloaded from GitHub into ~\.agents\skills\<name> (linked
        # from ~\.claude\skills). Repo: owner/repo, the skill is the repo root unless Bundle is set.
        # Bundle: <name> is a router skill whose SKILL.md is kept in apps/claude/skills/<name>, and these
        # skills from the repo's skills\ folder go inside it (add one here when you add it to the router).
        RepoSkills = [ordered]@{
            geoint       = @{ Repo = 'marouane53/GeoINT' }   # npx rejects its SKILL.md (YAML error)
            emilkowalski = @{
                Repo   = 'emilkowalski/skills'
                Bundle = 'animate', 'animation-vocabulary', 'emil-design-eng', 'find-animation-opportunities',
                'improve-animations', 'mobile-native', 'pick-ui-library', 'prototype', 'review-animations'
            }
            jakubkrehel  = @{
                Repo   = 'jakubkrehel/skills'
                Bundle = 'better-accessibility', 'better-colors', 'better-interface', 'better-layout', 'better-typography',
                'better-ui', 'better-writing', 'break', 'explain-interface', 'interface-review', 'variant'
            }
        }
    }
    [pscustomobject]@{
        Name    = 'notepadpp'
        Label   = 'Notepad++'
        Root    = "$env:APPDATA\Notepad++"
        Include = @(
            'config.xml', 'shortcuts.xml', 'contextMenu.xml', 'stylers.xml', 'toolbarIcons.xml'
            'themes\*', 'userDefineLangs\*', 'plugins\Config\*'
        )
        Exclude = 'session*', 'backup\*', '*_preinstalled*', '*_example.xml'
        Exe     = "$env:ProgramFiles\Notepad++\notepad++.exe", "${env:ProgramFiles(x86)}\Notepad++\notepad++.exe"
        Process = , 'notepad++'
        Watch   = 'config.xml', 'shortcuts.xml'
    }
    [pscustomobject]@{
        Name    = 'sublime'
        Label   = 'Sublime Text'
        Root    = "$env:APPDATA\Sublime Text\Packages\User"
        Include = , '*'
        Exclude = 'Package Control.cache\*', 'Package Control.ca-*', '*.last-run', 'oscrypto-ca-bundle.crt'
        Exe     = , "$env:ProgramFiles\Sublime Text\sublime_text.exe"
        Process = , 'sublime_text'
        Watch   = , '*.sublime-settings'
        # Package Control installs the packages in its installed_packages list on the next start.
    }
    [pscustomobject]@{
        Name    = 'qbittorrent'
        Label   = 'qBittorrent'
        Root    = "$env:APPDATA\qBittorrent"
        Include = 'qBittorrent.ini', 'categories.json', 'watched_folders.json', 'rss\feeds.json', 'rss\download_rules.json'
        Exclude = @()
        Exe     = , "$env:ProgramFiles\qBittorrent\qbittorrent.exe"
        Process = , 'qbittorrent'
        Watch   = , 'qBittorrent.ini'
        Strip   = @(
            'WebUI.Password_PBKDF2', 'WebUI.Username'          # Web UI sign-in
            'BitTorrent.Session\Interface*'                     # this PC's network adapter
            '*.Size', '*.*\Size', '*.DialogSize', '*.*SplitterSizes', '*.*HeaderState', '*.Qt6\*', '*.geometry'   # window and column layout
            '*.*History', 'TorrentCreator.LastAddPath', 'Application.FileLogger\Path'
            'Preferences.General\*CustomUITheme*'               # a theme file on this PC's disk
        )
    }
)

# Claude Code skills to install with `npx skills add`: those in a skill-lock.json, then the
# app's Skills list. Folders: the names the skill's folder may have once installed.
function Get-ClaudeSkills($App, [string]$LockFile) {
    if ($LockFile -and (Test-Path -LiteralPath $LockFile)) {
        foreach ($s in (Get-Content -LiteralPath $LockFile -Raw | ConvertFrom-Json).skills.PSObject.Properties) {
            [pscustomobject]@{
                Name    = $s.Name
                Source  = $s.Value.source
                # Named after the skill (lowercased, dashes) or after its folder in the source repo.
                Folders = ($s.Name.ToLower() -replace '[^a-z0-9._-]+', '-'), (Split-Path (Split-Path $s.Value.skillPath) -Leaf)
            }
        }
    }
    foreach ($name in $App.Skills.Keys) {
        [pscustomobject]@{ Name = $name; Source = $App.Skills[$name]; Folders = , $name }
    }
    # RepoSkills: Download set, so they're downloaded from GitHub instead of installed with npx.
    foreach ($name in $App.RepoSkills.Keys) {
        $r = $App.RepoSkills[$name]
        [pscustomobject]@{ Name = $name; Source = $r.Repo; Folders = , $name; Download = $r }
    }
}

function Find-AppExe($App) {
    $App.Exe | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
}

# Relative paths of the files under $Root that $App keeps.
function Get-AppFiles($App, [string]$Root) {
    if (-not (Test-Path -LiteralPath $Root)) { return }
    foreach ($f in Get-ChildItem -LiteralPath $Root -Recurse -File -Force) {
        $rel = $f.FullName.Substring($Root.TrimEnd('\').Length + 1)
        if (-not ($App.Include | Where-Object { $rel -like $_ })) { continue }
        if ($App.Exclude | Where-Object { $rel -like $_ }) { continue }
        $rel
    }
}
