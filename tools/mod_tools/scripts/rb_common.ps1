. "$PSScriptRoot\common.ps1"
$RBP = 'C:\BSP\Battlestation Pacifics\MOD\Kantai Kessen V 1.26.14 Bate Realistic Build\Battlestations Pacific'
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'
$manifest = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\added_files.txt'
$nl = "`r`n"
function Log($m) { if (-not $DryRun) { Add-Content $log -Encoding utf8 $m }; Write-Host $m }
function ReadT($p) { [IO.File]::ReadAllText($p, $enc) }
function WriteT($p, $t) { if (-not $DryRun) { [IO.File]::WriteAllText($p, $t, $enc) } }

# device remap used by every RB unit body: RB id -> KK id
$DevRemap = @{ 515 = 600; 180 = 601; 239 = 602; 240 = 603; 241 = 604; 242 = 605; 243 = 606; 246 = 607; 248 = 608; 359 = 609; 360 = 610; 366 = 611 }

# filename index (lower-case name -> full path) of texture folders
function Get-TexIndex($root) {
    $h = @{}
    foreach ($d in "$root\models\textures", "$root\interface\textures") { if (Test-Path $d) { Get-ChildItem $d -Recurse -File | % { $k = $_.Name.ToLower(); if (-not $h[$k]) { $h[$k] = $_.FullName } } } }
    $h
}

# copy one RB file (absolute path under $RBP) into KK if missing; returns 1 if copied
function Copy-RB($src) {
    $rel = $src.Substring($RBP.Length); $dst = "$KK$rel"
    if (Test-Path $dst) { return 0 }
    if (-not $DryRun) { New-Item -ItemType Directory -Force (Split-Path $dst) | Out-Null; Copy-Item $src $dst; Add-Content $manifest -Encoding utf8 $rel }
    Log ("  + copy {0} ({1:N0} KB)" -f $rel, ((Get-Item $src).Length / 1KB)); 1
}

# copy a mesh plus every texture it names that KK lacks
function Copy-MeshWithTextures($meshRel, $rbTex, $kkTex) {
    $src = Join-Path $RBP ($meshRel -replace '/', '\')
    if (-not (Test-Path $src)) { if (Test-Path (Join-Path $KK ($meshRel -replace '/', '\'))) { return } ; throw "mesh $meshRel missing in RB and KK" }
    [void](Copy-RB (Get-Item $src).FullName)
    $str = $enc.GetString([IO.File]::ReadAllBytes($src))
    foreach ($t in ([regex]::Matches($str, '[\w\-\.]+\.(?:dds|tga)', 'IgnoreCase') | % { [IO.Path]::ChangeExtension($_.Value.ToLower(), '.dds') } | sort -Unique)) {
        if ($kkTex[$t]) {
            if ($rbTex[$t] -and (Get-Item $rbTex[$t]).Length -ne (Get-Item $kkTex[$t]).Length) { $script:texConflicts += "$t" }
            continue
        }
        if ($rbTex[$t]) { [void](Copy-RB $rbTex[$t]); $kkTex[$t] = $rbTex[$t] }
        else { $script:texMissing += "$t (in $meshRel)" }
    }
}
$script:texConflicts = @(); $script:texMissing = @()
