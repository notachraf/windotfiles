<div align="center">

# windotfiles

**A Windows 11 setup you can rebuild in one command.**

Apps, shell, terminal, Windows tweaks, Windhawk mods and app settings, managed with [chezmoi](https://chezmoi.io).

![Windows 11](https://img.shields.io/badge/Windows%2011-0078D4?style=flat-square&logo=windows11&logoColor=white)
![PowerShell 7](https://img.shields.io/badge/PowerShell%207-5391FE?style=flat-square&logo=powershell&logoColor=white)
![chezmoi](https://img.shields.io/badge/managed%20with-chezmoi-4B91E2?style=flat-square)
![License: MIT](https://img.shields.io/badge/license-MIT-green?style=flat-square)

<br>

![Desktop with the top taskbar and virtual desktop pills](assets/desktop.png)

</div>

---

## Requirements

- Windows 11 (x64; ARM64 works, but Windhawk mods are left for you to compile)
- winget, from the up-to-date **App Installer** in the Microsoft Store
- An admin account: a few steps (some tweaks, Windhawk, Nilesoft Shell) show a UAC prompt

Everything else, including PowerShell 7, Git and chezmoi, is installed for you.

## Install

In **Windows PowerShell** on a fresh Windows 11 install:

```powershell
irm https://raw.githubusercontent.com/notachraf/windotfiles/main/bootstrap.ps1 | iex
```

This installs PowerShell 7, Git and chezmoi with winget, then runs `chezmoi init --apply`, which:

1. asks for your git name and email (and, optionally, a UniGetUI backup gist),
2. opens the **package picker** so you can choose apps to install,
3. writes the config files into your user folder,
4. opens the **Windows tweaks** menu,
5. offers to restore **Windhawk** mods and **app settings**.

Sign out or reboot when it's done.

> [!WARNING]
> This overwrites your git, SSH, PowerShell and Windows Terminal configs. To see what would change first, run a dry run (`pwsh lib/Test-Bootstrap.ps1`) or `chezmoi diff`.

### Terminal only

To get just the terminal (Windows Terminal, PowerShell 7, the starship prompt, eza, zoxide, fastfetch, Terminal-Icons, JetBrainsMono Nerd Font and the PowerShell profile with its aliases), without chezmoi or anything else:

```powershell
irm https://raw.githubusercontent.com/notachraf/windotfiles/main/lib/Install-Terminal.ps1 | iex
```

It installs whatever tools are missing with winget, then copies the starship, fastfetch, PowerShell profile and Windows Terminal configs into your user folder. Any file it replaces is saved next to the new one as `<name>.bak-<timestamp>`.

To keep your own Windows Terminal settings, or to preview what would change first:

```powershell
& ([scriptblock]::Create((irm https://raw.githubusercontent.com/notachraf/windotfiles/main/lib/Install-Terminal.ps1))) -SkipTerminalSettings
& ([scriptblock]::Create((irm https://raw.githubusercontent.com/notachraf/windotfiles/main/lib/Install-Terminal.ps1))) -DryRun
```

From a clone it uses the local files: `pwsh lib/Install-Terminal.ps1`. `-SkipPackages` copies only the configs.

## What's inside

| | |
| --- | --- |
| **Packages** | A grouped winget catalog with Chocolatey, PowerShell Gallery and .NET tools ([`catalog.json`](packages/catalog.json)). GPU and CPU drivers are pre-checked only on matching hardware. |
| **Shell** | PowerShell 7 profile with [starship](https://starship.rs), zoxide, eza, Terminal-Icons and PSReadLine predictions. Each tool is skipped if it isn't installed. [fastfetch](https://github.com/fastfetch-cli/fastfetch) with 31 more looks to pick from: `fastfetch -c presets/<n>` (see below). |
| **Terminal** | Windows Terminal settings with JetBrainsMono Nerd Font. |
| **Git & SSH** | Sensible git defaults (rebase on pull, zdiff3, rerere) and Windows OpenSSH with the `ssh-agent` service. |
| **WSL** | `.wslconfig` with mirrored networking. Memory and CPU limits are calculated for each machine. |
| **Windows tweaks** | An opt-in menu: Explorer, dark mode, taskbar layout, multitasking, clipboard, lock screen and Start, language and keyboard, uninstalling OneDrive, developer settings and privacy. |
| **Windhawk** | Mod sources and settings. Every mod is recompiled from source on restore. |
| **App settings** | PowerToys, Flow Launcher, Spicetify, Nilesoft Shell, Claude Code, Notepad++, Sublime Text and qBittorrent. |

VS Code isn't included: use its built-in Settings Sync.

> [!NOTE]
> `apps/` and `windhawk/` are snapshots of one setup: keyboard remaps, launcher hotkeys, taskbar styling and so on. Restoring them is optional and asks first. To start from your own settings instead, see [Make it yours](#make-it-yours).

## Screenshots

**Terminal**: fastfetch, the starship prompt with git status, and eza's file icons in a split pane.

![Windows Terminal with fastfetch and a git repo listing](assets/terminal.png)

**Flow Launcher** (<kbd>Alt</kbd>+<kbd>D</kbd>): search and launch apps, files and web searches from the keyboard.

![Flow Launcher search](assets/flow-launcher.png)

**Wallpaper Engine Switcher** (Windhawk mod): a carousel picker with animated transitions.

![Wallpaper Engine Switcher carousel](assets/wallpaper-switcher.png)

## Day to day

```powershell
chezmoi update                 # pull from GitHub and apply
chezmoi diff                   # preview what apply would change
chezmoi re-add                 # copy configs you edited in place back into the repo
pwsh lib/Backup-All.ps1 -Windhawk -Only flowlauncher   # snapshot what you name into the repo (-All for everything)
```

Re-run any part on its own:

```powershell
pwsh lib/Install-Packages.ps1      # package picker
pwsh lib/Install-Terminal.ps1      # terminal only: tools + shell/terminal configs
pwsh lib/Set-WindowsTweaks.ps1     # tweaks menu
pwsh lib/Restore-Apps.ps1          # app settings (-Only spicetify,claude for some)
pwsh lib/Restore-Windhawk.ps1      # Windhawk mods
```

Scripts that change things accept `-DryRun`.

## Make it yours

1. **Fork** the repo and point the bootstrap at your fork:
   ```powershell
   $env:WINDOTFILES_REPO = 'https://github.com/<you>/windotfiles.git'
   irm https://raw.githubusercontent.com/<you>/windotfiles/main/bootstrap.ps1 | iex
   ```
2. **Edit** [`packages/catalog.json`](packages/catalog.json) to choose your apps and which ones are pre-checked.
3. **Snapshot** your own Windhawk and app settings with `pwsh lib/Backup-All.ps1 -All`, then commit `apps/` and `windhawk/`.
4. **Rehearse** with `pwsh lib/Test-Bootstrap.ps1 -Repo .`. It applies everything to a temporary fake home folder in dry-run mode.

Machine-specific settings go in untracked files: `~/.gitconfig.local` and `~/.ssh/config.local`.

## Details

<details>
<summary><b>Package picker</b></summary>

<br>

| Key | Action |
| --- | --- |
| ↑ ↓ / PgUp PgDn | move |
| Space | toggle item (on a group header: the whole group) |
| ← → | fold / unfold group, F folds all |
| A / N | select all / none |
| Enter / Esc | confirm / cancel |

- Packages already installed are shown as `[✓]` and skipped. A package counts as installed when a package manager reports it or an installed app has the same name.
- Package fields:
  - `"manager"`: `winget` (the default), `chocolatey`, `pwsh` or `dotnet-tool`.
  - `"source": "msstore"`: install the Store version.
  - `"requires"`: `nvidia-gpu`, `amd-gpu` or `amd-cpu`.
  - `"installer"`: pin an exact version, checked against its `sha256`.
  - `"ignoreUpdates"`: add the package to UniGetUI's ignored updates.
- **UniGetUI cloud backup (optional):** give the id or URL of your UniGetUI GitHub backup gist when `chezmoi init` asks for it, or set `$env:UNIGETUI_BACKUP_GIST`. Packages from that backup that aren't in the catalog appear in their own group. `-NoCloud` skips it.
- A UniGetUI export (`*.ubundle`) placed in `packages/` is read the same way.

</details>

<details>
<summary><b>fastfetch</b></summary>

<br>

The default look is based on fastfetch's example 13. `home/dot_config/fastfetch/presets/` holds fastfetch's other examples (2 to 32), copied to `~/.config/fastfetch/presets/`.

```powershell
fastfetch -c presets/7      # try a preset
```

To make one the default, copy it over `home/dot_config/fastfetch/config.jsonc` and run `chezmoi apply`.

</details>

<details>
<summary><b>Windhawk</b></summary>

<br>

`windhawk/` holds every mod's source (including `local@` mods), editor drafts, mod storage files such as theme images, and the `HKLM\SOFTWARE\Windhawk` registry tree as `registry.json`. That tree records which mods are installed and enabled, and their settings.

- **Back up:** `pwsh lib/Backup-Windhawk.ps1` (or `Backup-All.ps1 -Windhawk`). If Windhawk has no mods installed but the backup has some, it stops rather than empty the backup (`-Force` overrides). Compiled DLLs, symbol caches and the data mods collect while they run (history, per-user storage) are left out.
- **Restore:** runs after Windhawk is installed and shows a checklist of the backed-up mods, each with a short description. Mods that were enabled in the backup start checked and disabled ones start unchecked. Only the checked mods are restored, and they are restored enabled (`-Only id1,id2` skips the checklist, `-Yes` restores everything as backed up). It needs one UAC prompt, then compiles each mod with Windhawk's bundled compiler, which takes a minute or two. Mods aren't compiled on ARM64 PCs: recompile them in Windhawk.

</details>

<details>
<summary><b>App settings</b></summary>

<br>

These apps rewrite their own settings files all the time, so `apps/` holds a snapshot instead of live files. [`lib/Apps.ps1`](lib/Apps.ps1) defines which files are kept for each app. Add an app there and both backup and restore pick it up.

The backup only saves the apps you name (`-Only flowlauncher,notepadpp`, or `-All`), so an app you just installed, still on default settings, can't replace its backup. Apps you don't name, or that aren't installed, keep their backup as it is. It leaves out history, caches, window positions and anything that looks like a password or token. Paths into your user folder are saved as `%USERPROFILE%`. Restore shows a checklist of the installed apps. For each app you keep, it stops the app, copies the settings back and starts the app again.

| App | Notes |
| --- | --- |
| PowerToys | All module settings, Keyboard Manager remaps, FancyZones layouts, New+ templates. Mouse Without Borders isn't included: pair each PC again. |
| Flow Launcher | Settings and themes. Plugins are downloaded again, at the same versions, from `plugins.json`. |
| Spicetify | `config-xpui.ini` is merged into the new PC's config, then Spotify is patched. Open Spotify once before restoring. To include themes installed through Marketplace, export them first: Marketplace → Settings → Back up → Export. |
| Nilesoft Shell | `.nss` files, plus registration as the context menu. Needs one UAC prompt. |
| Claude Code | Settings and agents. Skills are installed again from `skill-lock.json`, and plugins with `claude plugin install`. |
| Notepad++ | Config, shortcuts, themes, user languages. |
| Sublime Text | `Packages\User`. Package Control installs the rest on the next start. |
| qBittorrent | `qBittorrent.ini` (without Web UI credentials or the network adapter), categories, RSS. Merged into the PC's own config. |

When the last backup is over a week old and an app's settings have changed, your PowerShell profile prints a one-line reminder with the backup command for the apps that changed.

</details>

<details>
<summary><b>Repository layout</b></summary>

<br>

```
home/                  chezmoi source: files mapped into %USERPROFILE%
home/.chezmoiscripts/  hooks that run the package picker, tweaks and restores
lib/                   PowerShell 7 scripts (run from the repo, not copied)
packages/catalog.json  grouped app catalog
windhawk/              Windhawk mods + settings snapshot
apps/                  app settings snapshot
bootstrap.ps1          fresh-install entry point
```

</details>

## License

[MIT](LICENSE). Third-party files keep their own licenses. These include the Windhawk mods (see each mod's header), the Spicetify custom apps and the fastfetch presets (MIT, from fastfetch's examples).
