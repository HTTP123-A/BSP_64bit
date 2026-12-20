# 2026-11-29 LAYERGUARD: the WER reports of the crashes on 29/11 list three implicit Vulkan layers inside the game, loaded into
# DXVK's Vulkan instance: OBS (C:\ProgramData\obs-studio-hook\graphics-hook32.dll), Steam overlay (SteamOverlayVulkanLayer.dll)
# and Steam Fossilize (VkLayer_steam_fossilize.dll). All of them wrap the swapchain / pipeline calls that DXVK makes when the
# window is minimized, restored or reset. Each layer manifest has a "disable_environment" variable; the game now sets them for
# itself right before Direct3DCreate9 (the Vulkan loader reads them when DXVK creates its instance). Other programs are not
# touched. OBS "Game capture" of this game stops working (use Window or Display capture); the Steam overlay still works through
# its Direct3D 9 hook (gameoverlayrenderer.dll).
# Hooks: the two "call Direct3DCreate9" (0x991F08 hardware report, 0xB32479 renderer) -> call cave 0xCE18C0:
#   pushad / SetEnvironmentVariableA(name, "1") x3 / popad / jmp Direct3DCreate9 (thunk 0xA4C2A8).
# -Off puts the original calls back and clears the cave. Close the game first.
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
function Off([uint32]$va) { [int]($va - 0x400000) }
$cave = 0xCE18C0; $caveLen = 0x100; $d3dCreate = 0xA4C2A8; $SetEnv = 0xCE21CC
$hooks = @(0x991F08, 0xB32479)
$names = @('DISABLE_VULKAN_OBS_CAPTURE', 'DISABLE_VK_LAYER_VALVE_steam_overlay_1', 'DISABLE_VK_LAYER_VALVE_steam_fossilize_1')
$b = [IO.File]::ReadAllBytes($Exe)
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]($to - $next)) }
# layout: code first, then the strings
$codeLen = 1 + $names.Count * 16 + 1 + 5
$strBase = $cave + $codeLen
$strs = New-Object Collections.Generic.List[byte]; $addr = @{}
$addr['1'] = $strBase; $strs.AddRange([Text.Encoding]::ASCII.GetBytes("1`0"))
foreach ($n in $names) { $addr[$n] = $strBase + $strs.Count; $strs.AddRange([Text.Encoding]::ASCII.GetBytes("$n`0")) }
$c = New-Object Collections.Generic.List[byte]
function E([byte[]]$x) { $c.AddRange($x) }
E (0x60)
foreach ($n in $names) { E (0x68); E ([BitConverter]::GetBytes([uint32]$addr['1'])); E (0x68); E ([BitConverter]::GetBytes([uint32]$addr[$n])); E (0xFF, 0x15); E ([BitConverter]::GetBytes([uint32]$SetEnv)) }
E (0x61); E (0xE9); E (Rel ($cave + $c.Count + 4) $d3dCreate)
if ($c.Count -ne $codeLen) { throw "code length $($c.Count) <> $codeLen" }
$c.AddRange($strs)
if ($c.Count -gt $caveLen) { throw 'cave too long' }
$co = Off $cave; $patched = $false
foreach ($h in $hooks) {
    $orig = New-Object byte[] 5; $orig[0] = 0xE8; (Rel ($h + 5) $d3dCreate).CopyTo($orig, 1)
    $new = New-Object byte[] 5; $new[0] = 0xE8; (Rel ($h + 5) $cave).CopyTo($new, 1)
    $cur = [BitConverter]::ToString($b, (Off $h), 5)
    if ($cur -eq [BitConverter]::ToString($new)) { $patched = $true } elseif ($cur -ne [BitConverter]::ToString($orig)) { throw ("hook {0:X} bytes {1}" -f $h, $cur) }
}
if (-not $patched -and -not $Off) { for ($i = 0; $i -lt $caveLen; $i++) { if ($b[$co + $i] -ne 0) { throw 'cave not empty' } } }
foreach ($h in $hooks) {
    $x = New-Object byte[] 5; $x[0] = 0xE8
    if ($Off) { (Rel ($h + 5) $d3dCreate).CopyTo($x, 1) } else { (Rel ($h + 5) $cave).CopyTo($x, 1) }
    $x.CopyTo($b, (Off $h))
}
if ($Off) { for ($i = 0; $i -lt $caveLen; $i++) { $b[$co + $i] = 0 } } else { $c.ToArray().CopyTo($b, $co) }
[IO.File]::WriteAllBytes($Exe, $b)
"layer guard patch: off $Off, cave $($c.Count) bytes, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
