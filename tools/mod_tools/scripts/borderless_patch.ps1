# 2026-11-29 BORDERLESS: with "Fullscreen 0" in options.txt the game window becomes a borderless popup that covers the whole
# primary monitor (GetSystemMetrics SM_CXSCREEN / SM_CYSCREEN, physical pixels: the exe has the HIGHDPIAWARE compat flag).
# The D3D9 device stays windowed with the backbuffer of "Resolution" (e.g. 1920x1200); DXVK scales it to the window.
# Why: in exclusive fullscreen every alt-tab is a display mode change 1920x1200 <-> 3072x1920, DXVK minimizes the window and
# rebuilds the Vulkan swapchain (237x39 when minimized); the crashes 08:09 / 13:16 and the GPU timeout 13:38 (29/11) all came
# after such cycles. A borderless window keeps the mode, the window and the swapchain as they are when the focus changes.
# Hooks (the windowed branches only; Fullscreen 1 is unchanged):
#   0xBED04C (window creation)     : push eax(hwnd) / call W / jmp 0xBED07D   (was: WS_CAPTION, ex 0x300, SetWindowPos)
#   0xBEC017 (mode switch, SetMode): push ebp / push [esi+30h] / call W / jmp 0xBEC09E (ShowWindow / focus code stays)
#   cave 0xCE1840: W(hwnd) = SetWindowLong(GWL_STYLE, WS_POPUP), SetWindowLong(GWL_EXSTYLE, 0), SetWindowPos(HWND_TOP, 0, 0, cx, cy)
# -Off puts the original bytes back and clears the cave. Close the game first.
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
function Off([uint32]$va) { [int]($va - 0x400000) }
$cave = 0xCE1840; $caveLen = 0x60
$hA = 0xBED04C; $origA = [byte[]](0x8B, 0x1D, 0x28, 0x23, 0xCE, 0x00, 0x68, 0x00, 0x00, 0xC0, 0x00)
$hB = 0xBEC017; $origB = [byte[]](0x8B, 0x4E, 0x30, 0x55, 0x8D, 0x44, 0x24, 0x20, 0x50, 0x51, 0xFF, 0x15, 0x68, 0x23)
$b = [IO.File]::ReadAllBytes($Exe)
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]($to - $next)) }
function Imp([uint32]$a) { [BitConverter]::GetBytes($a) }
$c = New-Object Collections.Generic.List[byte]
function E([byte[]]$x) { $c.AddRange($x) }
$SetWindowLongA = 0xCE2328; $GetSystemMetrics = 0xCE230C; $SetWindowPos = 0xCE2324
E (0x60)                                         # pushad
E (0x8B, 0x5C, 0x24, 0x24)                       # mov ebx, [esp+24h] (hwnd)
E (0x68, 0x00, 0x00, 0x00, 0x80, 0x6A, 0xF0, 0x53); E (0xFF, 0x15); E (Imp $SetWindowLongA)   # GWL_STYLE = WS_POPUP
E (0x6A, 0x00, 0x6A, 0xEC, 0x53); E (0xFF, 0x15); E (Imp $SetWindowLongA)                     # GWL_EXSTYLE = 0
E (0x6A, 0x01); E (0xFF, 0x15); E (Imp $GetSystemMetrics); E (0x8B, 0xF8)                     # edi = SM_CYSCREEN
E (0x6A, 0x00); E (0xFF, 0x15); E (Imp $GetSystemMetrics)                                     # eax = SM_CXSCREEN
E (0x6A, 0x20, 0x57, 0x50, 0x6A, 0x00, 0x6A, 0x00, 0x6A, 0x00, 0x53); E (0xFF, 0x15); E (Imp $SetWindowPos)   # SWP_FRAMECHANGED
E (0x61, 0xC2, 0x04, 0x00)                       # popad / ret 4
if ($c.Count -gt $caveLen) { throw 'cave too long' }
$jA = New-Object Collections.Generic.List[byte]; $jA.Add(0x50); $jA.Add(0xE8); $jA.AddRange([byte[]](Rel ($hA + 6) $cave)); $jA.Add(0xE9); $jA.AddRange([byte[]](Rel ($hA + 11) 0xBED07D))
$jB = New-Object Collections.Generic.List[byte]; $jB.AddRange([byte[]](0x55, 0xFF, 0x76, 0x30)); $jB.Add(0xE8); $jB.AddRange([byte[]](Rel ($hB + 9) $cave)); $jB.Add(0xE9); $jB.AddRange([byte[]](Rel ($hB + 14) 0xBEC09E))
if ($jA.Count -ne $origA.Length -or $jB.Count -ne $origB.Length) { throw 'hook length' }
$curA = [BitConverter]::ToString($b, (Off $hA), $origA.Length); $curB = [BitConverter]::ToString($b, (Off $hB), $origB.Length)
if ($curA -ne [BitConverter]::ToString($origA) -and $curA -ne [BitConverter]::ToString($jA.ToArray())) { throw "hook A bytes $curA" }
if ($curB -ne [BitConverter]::ToString($origB) -and $curB -ne [BitConverter]::ToString($jB.ToArray())) { throw "hook B bytes $curB" }
$co = Off $cave
if ($curA -eq [BitConverter]::ToString($origA) -and -not $Off) { for ($i = 0; $i -lt $caveLen; $i++) { if ($b[$co + $i] -ne 0) { throw 'cave not empty' } } }
if ($Off) { $origA.CopyTo($b, (Off $hA)); $origB.CopyTo($b, (Off $hB)); for ($i = 0; $i -lt $caveLen; $i++) { $b[$co + $i] = 0 } }
else { $c.ToArray().CopyTo($b, $co); $jA.ToArray().CopyTo($b, (Off $hA)); $jB.ToArray().CopyTo($b, (Off $hB)) }
[IO.File]::WriteAllBytes($Exe, $b)
"borderless patch: off $Off, cave $($c.Count) bytes, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
