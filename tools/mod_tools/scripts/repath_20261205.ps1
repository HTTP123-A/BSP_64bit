param([switch]$DryRun)
# 2026-12-05 PATHS: Windows reinstalled onto SSD. Rewrite hard-coded paths in tool scripts.
# Bytes are kept as-is (Latin-1 round trip); only the ASCII path text changes.
$ErrorActionPreference = 'Stop'
$GameDir = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'
$DevDir  = 'C:\BSP\Battlestation Pacifics'
$SrcDir  = 'D:\GAMES\BSP\Ultra_Mod_sources'
$BakDir  = Join-Path $DevDir '_backup_KK_original\pre_PATHS_20261205'
$Enc     = [Text.Encoding]::GetEncoding(28591)

$Rules = @(
    @{ Pat = '(?i)D:\\SteamLibrary\\steamapps\\common\\Battlestations Pacific'; New = $GameDir },
    @{ Pat = '(?i)[DE]:\\Battlestation Pacifics';                              New = $DevDir },
    @{ Pat = '(?i)[DE]:\\Ultra_Mod(?![A-Za-z_])';                              New = $SrcDir }
)
$Roots = @(
    @{ Tag = 'dev';  Dir = $DevDir },
    @{ Tag = 'game'; Dir = (Join-Path $GameDir '_ultra_tools') }
)
$Skip = '\\(backup|_backup_KK_original|crash_[^\\]*|crashlogs|_removed_BC7[^\\]*|Downloads_untrusted)\\'
$Self = $MyInvocation.MyCommand.Path

$Changed = New-Object System.Collections.Generic.List[string]
$Total = 0
foreach ($Root in $Roots) {
    # NB: -Include is ignored together with -LiteralPath on PS 5.1, so filter by extension here.
    $AllFiles = Get-ChildItem -LiteralPath $Root.Dir -Recurse -File -Force |
        Where-Object { $_.Extension -in '.ps1','.psm1','.py','.cs','.bat','.cmd','.iss' -and $_.FullName -notmatch $Skip -and $_.FullName -ne $Self }
    foreach ($F in $AllFiles) {
        $Raw = [IO.File]::ReadAllBytes($F.FullName)
        if ($Raw.Length -ge 2 -and $Raw[0] -eq 0xFF -and $Raw[1] -eq 0xFE) { Write-Warning "UTF-16 skipped: $($F.FullName)"; continue }
        $Text = $Enc.GetString($Raw)
        $NewText = $Text
        $Hits = 0
        foreach ($R in $Rules) {
            $Hits += ([regex]::Matches($NewText, $R.Pat)).Count
            $NewText = [regex]::Replace($NewText, $R.Pat, { param($M) $R.New })
        }
        if ($Hits -eq 0) { continue }
        $Total += $Hits
        $Rel = $F.FullName.Substring($Root.Dir.Length).TrimStart('\')
        $Changed.Add("$($Root.Tag)\$Rel ($Hits)")
        if ($DryRun) { continue }
        $BakFile = Join-Path (Join-Path $BakDir $Root.Tag) $Rel
        New-Item -ItemType Directory -Force -Path (Split-Path $BakFile) | Out-Null
        [IO.File]::WriteAllBytes($BakFile, $Raw)
        [IO.File]::WriteAllBytes($F.FullName, $Enc.GetBytes($NewText))
    }
}

"files changed: $($Changed.Count), replacements: $Total" + ($(if ($DryRun) { ' (DRY RUN)' } else { '' }))
if ($DryRun) { $Changed | Sort-Object { [int]([regex]::Match($_, '\((\d+)\)$').Groups[1].Value) } -Descending | Select-Object -First 8 }
if (-not $DryRun -and $Changed.Count -gt 0) {
    $Stamp = Get-Date -Format 'yyyy-MM-dd HH:mm'
    $Entry = @(
        '',
        "[$Stamp] PATHS_20261205: Windows cai lai len SSD. Doi duong dan cung trong $($Changed.Count) script ($Total cho):",
        "  D:\SteamLibrary\steamapps\common\Battlestations Pacific -> $GameDir",
        "  D:\ / E:\Battlestation Pacifics -> $DevDir",
        "  D:\ / E:\Ultra_Mod -> $SrcDir",
        "  Sao luu: $BakDir (dev\ va game\). Script: MOD\tools\scripts\repath_20261205.ps1"
    ) -join "`r`n"
    foreach ($Log in (Join-Path $DevDir 'MOD\install_log.txt'), (Join-Path $GameDir '_ultra_tools\docs\install_log.txt')) {
        [IO.File]::AppendAllText($Log, $Entry + "`r`n", $Enc)
    }
    $Changed | Set-Content -LiteralPath (Join-Path $BakDir 'changed_files.txt') -Encoding UTF8
}
