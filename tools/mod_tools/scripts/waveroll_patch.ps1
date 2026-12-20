# 2026-11-29 WAVEROLL: ships roll / pitch with the sea state of the scene (needs the HEEL patch, whose hook 0x933AA7 is in the
# ship physics step: torques are summed in [esi+384h..38Ch], frame axes on the stack: right [esp+B8h], forward [esp+D8h]).
#  - the scene parser stores WaveHeight / ChoppyWavesFactor / IsRain into the environment object (+9E4h, +9E8h, +9F0h); three
#    small hooks also copy them to 0x109FF00 / 04 / 08 (zero-initialised slack at the end of .data, last page before .rsrc);
#  - sea = WaveHeight / 200 * sqrt(Choppy / 1.5) * (1.5 if rain); amp = clamp(sea - Base, 0, Max). A normal scene (200, 1.5, dry)
#    gives sea 1.0 -> amp 0.2 (barely moves), storms (rain + waves 200..500, choppy 3-4) amp 1.4..2.9;
#  - the end of the HEEL code jumps here: roll torque Kr * amp * mass * sin(w_r t + phase) about the forward axis, pitch torque
#    Kp * amp * mass * sin(w_p t + 1.7 phase) about the right axis; t = Windows InterruptTime (0x7FFE0008, 100 ns), periods 8 s
#    and 6.3 s, phase from the ship's address so ships do not move together. Narrow (small) ships turn more for the same torque
#    per mass (inertia ~ mass * width^2), as at sea.
# Params: -Kr 3 -Kp 1.2 -Base 0.8 -Max 3. -Off restores the HEEL tail and the 3 parser stores and clears the caves.
param([double]$Kr = 3, [double]$Kp = 1.2, [double]$Base = 0.8, [double]$Max = 3, [switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
function O([uint32]$va) { [int]($va - 0x400000) }
function U32([uint32]$v) { [BitConverter]::GetBytes($v) }
function F32([double]$v) { [BitConverter]::GetBytes([single]$v) }
function F64([double]$v) { [BitConverter]::GetBytes([double]$v) }
$b = [IO.File]::ReadAllBytes($Exe)
$GV = [uint32]0x109FF00; $KC = [uint32]0xCE1980; $CODEVA = [uint32]0xCE19C0; $CAPVA = [uint32]0xCE1B70; $END = 0xCE1C00
$heelTail = [uint32]0xCE135B; $heelOrig = [byte[]](0xD9, 0x86, 0x84, 0x03, 0x00, 0x00, 0xE9, 0x47, 0x27, 0xC5, 0xFF)
$hooks = @(
    @{ At = [uint32]0x4EC1AA; Orig = [byte[]](0xF3, 0x0F, 0x11, 0x86, 0xE4, 0x09, 0x00, 0x00); Copy = [byte[]](0xF3, 0x0F, 0x11, 0x05) + (U32 ($GV + 0)) },
    @{ At = [uint32]0x4EC1D0; Orig = [byte[]](0xF3, 0x0F, 0x11, 0x86, 0xE8, 0x09, 0x00, 0x00); Copy = [byte[]](0xF3, 0x0F, 0x11, 0x05) + (U32 ($GV + 4)) },
    @{ At = [uint32]0x4ECA9E; Orig = [byte[]](0x88, 0x8F, 0xF0, 0x09, 0x00, 0x00); Copy = [byte[]](0x88, 0x0D) + (U32 ($GV + 8)) })
# ---- state check
$tailCur = [BitConverter]::ToString($b, (O $heelTail), 11)
$heelHook = [BitConverter]::ToString($b, (O 0x933AA7), 1); if ($heelHook -ne 'E9') { throw 'the HEEL patch is not installed (hook 0x933AA7)' }
$installed = $tailCur -ne [BitConverter]::ToString($heelOrig)
if ($Off) {
    if (-not $installed) { 'not installed'; return }
    $heelOrig.CopyTo($b, (O $heelTail)); foreach ($h in $hooks) { $h.Orig.CopyTo($b, (O $h.At)) }
    for ($i = O $KC; $i -lt (O $END); $i++) { $b[$i] = 0 }
    [IO.File]::WriteAllBytes($Exe, $b); "waveroll removed, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return
}
if (-not $installed) {
    for ($i = O $KC; $i -lt (O $END); $i++) { if ($b[$i] -ne 0) { throw ('cave not empty at {0:X}' -f ($i + 0x400000)) } }
    foreach ($h in $hooks) { if ([BitConverter]::ToString($b, (O $h.At), $h.Orig.Length) -ne [BitConverter]::ToString($h.Orig)) { throw ('hook bytes at {0:X}' -f $h.At) } }
}
# ---- constants
$k = New-Object Collections.Generic.List[byte]
$k.AddRange([byte[]](F32 (1 / 200.0))); $k.AddRange([byte[]](F32 (1 / 1.5))); $k.AddRange([byte[]](F32 1.5)); $k.AddRange([byte[]](F32 $Base))      # +00 +04 +08 +0C
$k.AddRange([byte[]](F32 0)); $k.AddRange([byte[]](F32 $Max)); $k.AddRange([byte[]](F32 $Kr)); $k.AddRange([byte[]](F32 $Kp))                     # +10 +14 +18 +1C
$k.AddRange([byte[]](F64 (2 * [Math]::PI / 8.0 * 1e-7))); $k.AddRange([byte[]](F64 (2 * [Math]::PI / 6.3 * 1e-7)))               # +20 +28
$k.AddRange([byte[]](F32 (2 * [Math]::PI / 256))); $k.AddRange([byte[]](F32 (2 * [Math]::PI / 256 * 1.7)))                       # +30 +34
if ($k.Count -gt 0x40) { throw 'constants too long' }
# ---- main code
$c = New-Object Collections.Generic.List[byte]
function E([byte[]]$x) { $c.AddRange($x) }
function Abs([byte[]]$op, [uint32]$a) { E $op; E (U32 $a) }
Abs (0xF3, 0x0F, 0x10, 0x05) ($GV + 0)       # movss xmm0, [wave height]
Abs (0xF3, 0x0F, 0x59, 0x05) ($KC + 0)        # / 200
Abs (0xF3, 0x0F, 0x10, 0x0D) ($GV + 4)       # movss xmm1, [choppy]
Abs (0xF3, 0x0F, 0x59, 0x0D) ($KC + 4)        # / 1.5
E (0xF3, 0x0F, 0x51, 0xC9)                   # sqrtss xmm1, xmm1
E (0xF3, 0x0F, 0x59, 0xC1)                   # mulss xmm0, xmm1
Abs (0x80, 0x3D) ($GV + 8); E (0x00)         # cmp byte [rain], 0
E (0x74, 0x08)                               # je +8
Abs (0xF3, 0x0F, 0x59, 0x05) ($KC + 8)        # * 1.5
Abs (0xF3, 0x0F, 0x5C, 0x05) ($KC + 0x0C)     # - base
Abs (0xF3, 0x0F, 0x5F, 0x05) ($KC + 0x10)     # max 0
Abs (0xF3, 0x0F, 0x5D, 0x05) ($KC + 0x14)     # min max
Abs (0x0F, 0x2F, 0x05) ($KC + 0x10)           # comiss xmm0, 0
E (0x0F, 0x86); $jbe = $c.Count; E (0, 0, 0, 0)   # jbe done
E (0x8B, 0x46, 0x1C)                         # mov eax, [esi+1Ch]
E (0x8B, 0x80); E (U32 0x538)                # mov eax, [eax+538h]
E (0xF3, 0x0F, 0x59, 0x80); E (U32 0xB0)     # mulss xmm0, [eax+0B0h] (mass)
E (0x8B, 0xC6, 0xC1, 0xE8, 0x06, 0x25, 0xFF, 0x00, 0x00, 0x00)   # eax = (esi >> 6) & 255
E (0xA3); E (U32 ($GV + 0x10))
foreach ($q in @(@(0x20, 0x30, 0x14), @(0x28, 0x34, 0x18))) {
    E (0xDF, 0x2D); E (U32 0x7FFE0008)       # fild qword [InterruptTime]
    Abs (0xDC, 0x0D) ($KC + $q[0])            # fmul qword w
    Abs (0xDB, 0x05) ($GV + 0x10)            # fild dword phase index
    Abs (0xD8, 0x0D) ($KC + $q[1])            # fmul dword 2pi/256
    E (0xDE, 0xC1, 0xD9, 0xFE)               # faddp / fsin
    Abs (0xD9, 0x1D) ($GV + $q[2])           # fstp dword s
}
foreach ($q in @(@(0x18, 0x14, 0xD8), @(0x1C, 0x18, 0xB8))) {   # roll about forward, pitch about right
    E (0xF3, 0x0F, 0x10, 0xC8)               # movss xmm1, xmm0
    Abs (0xF3, 0x0F, 0x59, 0x0D) ($KC + $q[0])
    Abs (0xF3, 0x0F, 0x59, 0x0D) ($GV + $q[1])
    for ($i = 0; $i -lt 3; $i++) {
        E (0xF3, 0x0F, 0x10, 0x94, 0x24); E (U32 ($q[2] + 4 * $i))   # movss xmm2, [esp+axis]
        E (0xF3, 0x0F, 0x59, 0xD1)                                   # mulss xmm2, xmm1
        E (0xF3, 0x0F, 0x58, 0x96); E (U32 (0x384 + 4 * $i))         # addss xmm2, [esi+torque]
        E (0xF3, 0x0F, 0x11, 0x96); E (U32 (0x384 + 4 * $i))         # movss [esi+torque], xmm2
    }
}
$done = $c.Count
$rel = [BitConverter]::GetBytes([int]($done - ($jbe + 4))); for ($i = 0; $i -lt 4; $i++) { $c[$jbe + $i] = $rel[$i] }
E (0xD9, 0x86, 0x84, 0x03, 0x00, 0x00)       # fld [esi+384h] (the instruction the HEEL hook replaced)
E (0xE9); E ([BitConverter]::GetBytes([int](0x933AAD - ($CODEVA + $c.Count + 4))))
if ($CODEVA + $c.Count -gt $CAPVA) { throw "main code too long: $($c.Count)" }
# ---- capture caves
$cap = New-Object Collections.Generic.List[byte]; $jumps = @()
foreach ($h in $hooks) {
    $at = $CAPVA + $cap.Count; $cap.AddRange($h.Orig); $cap.AddRange([byte[]]$h.Copy)
    $back = $h.At + $h.Orig.Length; $cap.Add(0xE9); $cap.AddRange([BitConverter]::GetBytes([int]($back - ($CAPVA + $cap.Count + 4))))
    $j = New-Object byte[] $h.Orig.Length; $j[0] = 0xE9; [BitConverter]::GetBytes([int]($at - ($h.At + 5))).CopyTo($j, 1); for ($i = 5; $i -lt $j.Length; $i++) { $j[$i] = 0x90 }
    $jumps += , @($h.At, $j)
}
if ($CAPVA + $cap.Count -gt $END) { throw 'capture caves too long' }
# ---- write
$k.ToArray().CopyTo($b, (O $KC)); $c.ToArray().CopyTo($b, (O $CODEVA)); $cap.ToArray().CopyTo($b, (O $CAPVA))
foreach ($j in $jumps) { $j[1].CopyTo($b, (O $j[0])) }
$t = New-Object byte[] 11; $t[0] = 0xE9; [BitConverter]::GetBytes([int]($CODEVA - ($heelTail + 5))).CopyTo($t, 1); for ($i = 5; $i -lt 11; $i++) { $t[$i] = 0x90 }; $t.CopyTo($b, (O $heelTail))
[IO.File]::WriteAllBytes($Exe, $b)
"waveroll: Kr $Kr Kp $Kp base $Base max $Max, code $($c.Count) + caps $($cap.Count) bytes, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
