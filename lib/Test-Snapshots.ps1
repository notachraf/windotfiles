<#
.SYNOPSIS
    Print one line if the settings snapshots in apps/ and windhawk/ look out of date.

.DESCRIPTION
    Your PowerShell profile runs this on every shell start, so it only looks at a few files
    per app (the Watch list in lib/Apps.ps1, plus Windhawk's mod sources and drafts and the
    Claude Code skill list ~\.agents\.skill-lock.json), starts no
    processes and never throws. It prints nothing when the snapshots are fine.

    A live file counts as changed when it is newer than the last backup (the time of
    apps/manifest.txt or windhawk/manifest.txt, rewritten on every backup) AND it has no copy
    in the snapshot or its size differs from the copy. The size check is what keeps it quiet:
    PowerToys and Flow Launcher rewrite their settings files all the time without changing them.

    It only speaks up once the last backup is more than -Days old, so tweaking a setting
    doesn't make every new shell nag you the same day. Until then it reads just the two
    manifests' times. Once it's due, a check that finds nothing is remembered for a day
    (%LOCALAPPDATA%\windotfiles\snapshots-checked) so the full look runs at most daily.

    Not seen: Windhawk mod settings (they're in the registry) and edits that keep a file's
    size exactly the same.

.EXAMPLE
    & "$repo\lib\Test-Snapshots.ps1"
#>
param(
    [int]$Days = 7
)

try {
    if ($env:OS -ne 'Windows_NT') { return }
    $repo = Split-Path $PSScriptRoot
    $now = [DateTime]::UtcNow
    # Fast path: both backups are recent (or missing), so there's nothing to look at.
    $due = $false
    foreach ($m in "$repo\apps\manifest.txt", "$repo\windhawk\manifest.txt") {
        $f = [IO.FileInfo]$m
        if ($f.Exists -and ($now - $f.LastWriteTimeUtc).TotalDays -gt $Days) { $due = $true }
    }
    if (-not $due) { return }
    # The full check takes ~100 ms, so after one that finds nothing it waits a day before the next.
    $stamp = [IO.FileInfo]"$env:LOCALAPPDATA\windotfiles\snapshots-checked"
    if ($stamp.Exists -and ($now - $stamp.LastWriteTimeUtc).TotalHours -lt 24) { return }

    . (Join-Path $PSScriptRoot 'Apps.ps1')
    $secretNames = '*auth*', '*token*', '*secret*', '*credential*', '*password*', '*cookie*'   # never backed up

    # What to compare: live folder, files to look at, and where their copies are in the repo.
    $sets = @(
        foreach ($app in $AppDefinitions) {
            [pscustomobject]@{ Label = $app.Label; Name = $app.Name; Root = $app.Root; Watch = $app.Watch; Include = $app.Include; Exclude = $app.Exclude
                Copy = "$repo\apps\$($app.Name)"; Manifest = "$repo\apps\manifest.txt" }
        }
        [pscustomobject]@{ Label = 'Windhawk'; Root = 'C:\ProgramData\Windhawk\ModsSource'; Watch = , '*.wh.cpp'; Include = $null; Exclude = $null
            Copy = "$repo\windhawk\ModsSource"; Manifest = "$repo\windhawk\manifest.txt" }
        [pscustomobject]@{ Label = 'Windhawk'; Root = 'C:\ProgramData\Windhawk\EditorWorkspace\Drafts'; Watch = '*', '*\*'; Include = $null; Exclude = $null
            Copy = "$repo\windhawk\Drafts"; Manifest = "$repo\windhawk\manifest.txt" }
        # npx skills records each skill you add here; the backup saves it as apps\claude\skill-lock.json.
        [pscustomobject]@{ Label = 'Claude Code'; Name = 'claude'; Root = "$HOME\.agents"; Watch = , '.skill-lock.json'; Include = $null; Exclude = $null
            Copy = "$repo\apps\claude"; CopyName = 'skill-lock.json'; Manifest = "$repo\apps\manifest.txt" }
    )

    # Files matching a relative wildcard path, one folder level per segment (no recursion).
    function Find-Watched([string]$Dir, [string[]]$Segments) {
        if (-not [IO.Directory]::Exists($Dir)) { return }
        if ($Segments.Count -eq 1) { return [IO.Directory]::EnumerateFiles($Dir, $Segments[0]) }
        foreach ($d in [IO.Directory]::EnumerateDirectories($Dir, $Segments[0])) { Find-Watched $d $Segments[1..($Segments.Count - 1)] }
    }

    function Test-Like([string]$Text, $Patterns) {
        foreach ($p in $Patterns) { if ($Text -like $p) { return $true } }
        $false
    }

    $stale = [ordered]@{}
    $oldest = $now
    foreach ($set in $sets) {
        try {
            $manifest = [IO.FileInfo]$set.Manifest
            if (-not $manifest.Exists -or -not $set.Watch -or -not [IO.Directory]::Exists($set.Root)) { continue }
            $since = $manifest.LastWriteTimeUtc
            if (($now - $since).TotalDays -le $Days -or $stale.Contains($set.Label)) { continue }
            $root = $set.Root.TrimEnd('\')
            $changed = $false
            foreach ($pattern in $set.Watch) {
                foreach ($path in Find-Watched $root ($pattern -split '\\')) {
                    $live = [IO.FileInfo]$path
                    if ($live.LastWriteTimeUtc -le $since) { continue }
                    $rel = $path.Substring($root.Length + 1)
                    $copyRel = if ($set.CopyName) { $set.CopyName } else { $rel }   # saved under another name
                    $copy = [IO.FileInfo]"$($set.Copy)\$copyRel"
                    if ($copy.Exists -and $copy.Length -eq $live.Length) { continue }   # rewritten, not changed
                    # Not in the snapshot, or a different size: count it unless the backup leaves it out.
                    if ($set.Include -and -not (Test-Like $rel $set.Include)) { continue }
                    if ((Test-Like $rel $set.Exclude) -or (Test-Like $live.Name $secretNames)) { continue }
                    $changed = $true; break
                }
                if ($changed) { break }
            }
            if ($changed) {
                $stale[$set.Label] = $set.Name   # null for Windhawk
                if ($since -lt $oldest) { $oldest = $since }
            }
        }
        catch { }
    }

    if (-not $stale.Count) {
        try { [void][IO.Directory]::CreateDirectory($stamp.DirectoryName); [IO.File]::WriteAllText($stamp.FullName, "$now") } catch { }
        return
    }
    $age = [int][Math]::Floor(($now - $oldest).TotalDays)
    $script = (Join-Path $PSScriptRoot 'Backup-All.ps1') -replace "^$([regex]::Escape($HOME))", '~'
    # Backup-All only saves what it's told to, so name what changed.
    if ($stale.Contains('Windhawk')) { $script += ' -Windhawk' }
    $names = @($stale.Values | Where-Object { $_ } | Select-Object -Unique)
    if ($names) { $script += " -Only $($names -join ',')" }
    $e = [char]27
    # [Console] rather than Write-Host, which costs ~35 ms the first time.
    [Console]::WriteLine("$e[2;33mwindotfiles: $($stale.Keys -join ', ') settings changed since last backup ($age days ago) — run $script$e[0m")
}
catch { }
