# Interactive grouped checkbox menu for the console.
#
# Groups: objects with Name, Description, Items, Collapsed.
# Items:  objects with Label, Note, Value, Checked, Disabled.
#         Disabled items (e.g. already installed) are shown dimmed and can't be toggled.
#
# Returns the Value of every checked, enabled item, or $null if the user cancels.
# Without an interactive console it returns the pre-checked items without asking.

function Show-CheckboxMenu {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory)][string]$Title,
        [Parameter(Mandatory)][object[]]$Groups,
        [string]$DisabledText = 'already installed'
    )

    $allItems = @($Groups | ForEach-Object { $_.Items })
    $pickedValues = { @($allItems | Where-Object { $_.Checked -and -not $_.Disabled } | ForEach-Object { $_.Value }) }

    if ([Console]::IsInputRedirected -or [Console]::IsOutputRedirected) {
        Write-Host "No interactive console: using the default selection for '$Title'."
        return , (& $pickedValues)
    }

    $e = [char]27
    $dim = "$e[90m"; $reset = "$e[0m"
    $cursor = 0
    $top = 0
    $hideDisabled = $false
    $hasDisabled = [bool]($allItems | Where-Object Disabled)
    $prevEncoding = [Console]::OutputEncoding
    [Console]::OutputEncoding = [Text.Encoding]::UTF8
    [Console]::Write("$e[?1049h$e[2J")   # alternate screen buffer
    [Console]::CursorVisible = $false

    try {
        while ($true) {
            $rows = [Collections.Generic.List[object]]::new()
            foreach ($g in $Groups) {
                $rows.Add([pscustomobject]@{ Group = $g; Item = $null })
                if (-not $g.Collapsed) {
                    foreach ($i in $g.Items) {
                        if ($hideDisabled -and $i.Disabled) { continue }
                        $rows.Add([pscustomobject]@{ Group = $g; Item = $i })
                    }
                }
            }
            $cursor = [Math]::Max(0, [Math]::Min($cursor, $rows.Count - 1))
            $height = [Math]::Max(5, [Console]::WindowHeight - 6)
            $width = [Math]::Max(20, [Console]::WindowWidth - 1)
            if ($cursor -lt $top) { $top = $cursor }
            if ($cursor -ge $top + $height) { $top = $cursor - $height + 1 }

            $selectedCount = @($allItems | Where-Object { $_.Checked -and -not $_.Disabled }).Count
            $sb = [Text.StringBuilder]::new()
            $line = { param($text) [void]$sb.Append($text).Append("$e[K`n") }

            [void]$sb.Append("$e[H")
            & $line "$e[1m$Title$reset  $e[36m$selectedCount selected$reset"
            $keys = '↑↓ move · Space toggle · ←→ fold/unfold · F fold all · A all · N none'
            if ($hasDisabled) { $keys += " · H $(if ($hideDisabled) { 'show' } else { 'hide' }) $DisabledText" }
            & $line "$dim$keys · Enter confirm · Esc cancel$reset"
            $legend = '[x] selected   [ ] not selected'
            if ($hasDisabled) { $legend += "   ✓ $DisabledText (skipped)" }
            & $line "$dim$legend$reset"
            & $line ''

            $end = [Math]::Min($rows.Count, $top + $height)
            for ($r = $top; $r -lt $end; $r++) {
                $row = $rows[$r]
                $g = $row.Group
                $hl = if ($r -eq $cursor) { "$e[7m" } else { '' }
                if ($null -eq $row.Item) {
                    $enabled = @($g.Items | Where-Object { -not $_.Disabled })
                    $doneCount = $g.Items.Count - $enabled.Count
                    $on = @($enabled | Where-Object Checked).Count
                    $fold = if ($g.Collapsed) { '▸' } else { '▾' }
                    if ($enabled.Count -eq 0) {
                        $text = "$fold  ✓  $($g.Name)  (all $DisabledText)"
                        if ($text.Length -gt $width) { $text = $text.Substring(0, $width) }
                        & $line "$hl$dim$text$reset"
                        continue
                    }
                    $box = if ($on -eq $enabled.Count) { '[x]' } elseif ($on -gt 0) { '[-]' } else { '[ ]' }
                    $count = "$on/$($enabled.Count) selected"
                    if ($doneCount) { $count += " · $doneCount $DisabledText" }
                    $text = "$fold $box $($g.Name)  ($count)"
                    if ($text.Length -gt $width) { $text = $text.Substring(0, $width) }
                    $desc = ''
                    if ($g.Description -and ($text.Length + 3 + $g.Description.Length) -le $width) { $desc = "  $dim$($g.Description)$reset" }
                    & $line "$hl$e[1;33m$text$reset$desc"
                }
                else {
                    $i = $row.Item
                    $label = "$($i.Label)"
                    $room = $width - 8
                    if ($label.Length -gt $room) { $label = $label.Substring(0, $room) }
                    if ($i.Disabled) {
                        $note = if (($label.Length + 2 + $DisabledText.Length) -le $room) { "  $DisabledText" } else { '' }
                        & $line "$hl$dim     ✓  $label$note$reset"
                        continue
                    }
                    $box = if ($i.Checked) { '[x]' } else { '[ ]' }
                    $note = ''
                    if ($i.Note -and ($label.Length + 2 + "$($i.Note)".Length) -le $room) { $note = "  $dim$($i.Note)$reset" }
                    & $line "$hl    $box $label$reset$note"
                }
            }
            if ($rows.Count -gt $height) {
                & $line "$dim  … rows $($top + 1)-$end of $($rows.Count)$reset"
            }
            [void]$sb.Append("$e[J")
            [Console]::Write($sb.ToString())

            $key = [Console]::ReadKey($true)
            $row = $rows[$cursor]
            switch ($key.Key) {
                'UpArrow' { $cursor-- }
                'K' { $cursor-- }
                'DownArrow' { $cursor++ }
                'J' { $cursor++ }
                'PageUp' { $cursor -= $height }
                'PageDown' { $cursor += $height }
                'Home' { $cursor = 0 }
                'End' { $cursor = $rows.Count - 1 }
                'Spacebar' {
                    if ($null -eq $row.Item) {
                        $enabled = @($row.Group.Items | Where-Object { -not $_.Disabled })
                        $allOn = @($enabled | Where-Object Checked).Count -eq $enabled.Count
                        foreach ($i in $enabled) { $i.Checked = -not $allOn }
                    }
                    elseif (-not $row.Item.Disabled) {
                        $row.Item.Checked = -not $row.Item.Checked
                    }
                }
                'LeftArrow' {
                    $row.Group.Collapsed = $true
                    $cursor = $rows.IndexOf(($rows | Where-Object { $_.Group -eq $row.Group -and $null -eq $_.Item } | Select-Object -First 1))
                }
                'RightArrow' { $row.Group.Collapsed = $false }
                'F' {
                    $anyOpen = [bool]($Groups | Where-Object { -not $_.Collapsed })
                    foreach ($g in $Groups) { $g.Collapsed = $anyOpen }
                    $cursor = 0; $top = 0
                }
                'H' { if ($hasDisabled) { $hideDisabled = -not $hideDisabled; $cursor = 0; $top = 0 } }
                'A' { foreach ($i in $allItems) { if (-not $i.Disabled) { $i.Checked = $true } } }
                'N' { foreach ($i in $allItems) { $i.Checked = $false } }
                'Enter' { return , (& $pickedValues) }
                'Escape' { return $null }
                'Q' { return $null }
            }
        }
    }
    finally {
        [Console]::CursorVisible = $true
        [Console]::Write("$e[?1049l")
        [Console]::OutputEncoding = $prevEncoding
    }
}
