# rt_test_win.ps1 - RT harness suite on the Windows test machine (rt_test_win.exe = rt_test.cpp + rt_dxr.cpp, build_rt_test_win.py).
#   powershell -NoProfile -NonInteractive -ExecutionPolicy Bypass -File rt_test_win.ps1 [-Dir <folder with rt_test_win.exe>] [-Timeout 300]
# Runs in a non-interactive ssh session (session 0): no window, no prompt, no UI; every step BelowNormal priority, its own timeout.
# Order: probe, plants, check (D32), check (RT_TEST_DEPTH=d24), paths (dyn / alpha / motion / churn; again with the D3D12 debug layer), offpixels, hash off / shadows 0 1 2, bench 1920x1080 + 2560x1440 off and
# shadows q1 (24 ships, as rt_run.sh), shot off + shadows q1 (PPM -> PNG with System.Drawing when it can). Everything goes to
# <Dir>\rt_test_win.txt (and to the console); last line "RT WIN SUITE PASS|FAIL". Exit code 0 = PASS.
param([string]$Dir = $PSScriptRoot, [int]$Timeout = 300)
$ErrorActionPreference = 'Continue'; $ProgressPreference = 'SilentlyContinue'
try { (Get-Process -Id $PID).PriorityClass = 'BelowNormal' } catch {}   # children inherit BelowNormal
$exe = Join-Path $Dir 'rt_test_win.exe'; $log = Join-Path $Dir 'rt_test_win.txt'; $shots = Join-Path $Dir 'shots'
$utf8 = New-Object System.Text.UTF8Encoding $false
[IO.File]::WriteAllText($log, '', $utf8)
function Out-Log([string]$s) { [IO.File]::AppendAllText($log, $s + "`r`n", $utf8); [Console]::Out.WriteLine($s) }
Out-Log ("rt_test_win suite " + (Get-Date -Format 'yyyy-MM-dd HH:mm:ss') + " on " + $env:COMPUTERNAME + ", exe " + $exe)
if (-not (Test-Path $exe)) { Out-Log "RT WIN SUITE FAIL (rt_test_win.exe missing in $Dir)"; exit 1 }
try { Get-CimInstance Win32_VideoController | ForEach-Object { Out-Log ("gpu: " + $_.Name + ", driver " + $_.DriverVersion) } } catch {}
New-Item -ItemType Directory -Force $shots | Out-Null

$fails = New-Object System.Collections.Generic.List[string]
$all = New-Object System.Collections.Generic.List[string]   # every "RT ..." line, for the summary
function Invoke-Step([string]$name, [string]$cmdArgs, [hashtable]$envs) {
    Out-Log ""
    $envText = ''
    if ($envs) { $envText = ' (' + (($envs.GetEnumerator() | ForEach-Object { $_.Key + '=' + $_.Value }) -join ' ') + ')' }
    Out-Log ("== " + $name + ": rt_test_win " + $cmdArgs + $envText)
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $exe; $psi.Arguments = $cmdArgs; $psi.WorkingDirectory = $Dir
    $psi.UseShellExecute = $false; $psi.CreateNoWindow = $true; $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true
    foreach ($k in @('RT_PLANT', 'RT_TEST_DEPTH', 'RT_TEST_DEBUG', 'RT_DEBUG')) { if ($psi.EnvironmentVariables.ContainsKey($k)) { $psi.EnvironmentVariables.Remove($k) } }
    if ($envs) { foreach ($e in $envs.GetEnumerator()) { $psi.EnvironmentVariables[$e.Key] = $e.Value } }
    $t0 = Get-Date
    $p = New-Object System.Diagnostics.Process; $p.StartInfo = $psi
    try { [void]$p.Start() } catch { Out-Log ("cannot start: " + $_.Exception.Message); $fails.Add($name + ' (no start)'); return @{ rc = -1; out = @() } }
    try { $p.PriorityClass = 'BelowNormal' } catch {}
    $so = $p.StandardOutput.ReadToEndAsync(); $se = $p.StandardError.ReadToEndAsync()
    $rc = $null
    if (-not $p.WaitForExit($Timeout * 1000)) { try { $p.Kill() } catch {}; [void]$p.WaitForExit(10000); Out-Log ("TIMEOUT after " + $Timeout + " s: killed") }
    else { $p.WaitForExit(); $rc = $p.ExitCode }
    $text = ''; try { $text = $so.Result + $se.Result } catch {}
    $lines = @($text -split "`r?`n" | Where-Object { $_ -ne '' })
    foreach ($l in $lines) { Out-Log $l; if ($l -match '^\s*(plant transpose: )?RT ') { $all.Add($l.Trim()) } }
    if ($null -eq $rc) { $rcText = 'timeout' } else { $rcText = [string]$rc }
    Out-Log ("-- exit " + $rcText + ", " + [math]::Round(((Get-Date) - $t0).TotalSeconds, 1) + " s")
    if ($null -eq $rc) { $rc = -1 }
    return @{ rc = $rc; out = $lines }
}
function Find-Line($r, [string]$re) { foreach ($l in $r.out) { if ($l -match $re) { return $l } }; return $null }
function Require($r, [string]$name, [string]$re, [bool]$rcMustBe0 = $true) {
    $l = Find-Line $r $re
    if (-not $l -or ($rcMustBe0 -and $r.rc -ne 0)) { $fails.Add($name); Out-Log ("STEP FAIL " + $name + " (wanted /" + $re + "/, exit " + $r.rc + ")") }
    return $l
}

$r = Invoke-Step 'probe' 'probe' $null
$avail = Require $r 'probe' '^RT AVAIL yes'
$r = Invoke-Step 'plants' 'plants' $null
[void](Require $r 'plants' '^RT PLANTS PASS')
$r = Invoke-Step 'check d32' 'check' $null
[void](Require $r 'check d32' '^RT SHADOW CHECK PASS')
$r = Invoke-Step 'check d24' 'check' @{ RT_TEST_DEPTH = 'd24' }
[void](Require $r 'check d24' '^RT SHADOW CHECK PASS.*\[depth d24\]')
$r = Invoke-Step 'paths' 'paths' $null
[void](Require $r 'paths' '^RT PATHS PASS')
foreach ($d in @(@('check', '1'), @('paths', '2'))) {   # the D3D12 debug layer (2: + GPU-based validation); SKIP where Windows has no Graphics Tools
    $r = Invoke-Step ('debug layer ' + $d[0]) $d[0] @{ RT_TEST_DEBUG = $d[1] }
    if (-not (Find-Line $r '^RT DEBUG LAYER SKIP')) { [void](Require $r ('debug layer ' + $d[0]) '^RT DEBUG LAYER PASS') }
}
$r = Invoke-Step 'offpixels' 'offpixels' $null
$stock = Require $r 'offpixels' '^RT OFF STOCK PASS'
[void](Require $r 'offpixels after rt' '^RT OFF AFTER RT PASS')
$stockHash = $null; if ($stock -match '^RT OFF STOCK PASS ([0-9a-f]{16})') { $stockHash = $Matches[1] }

$hashes = @{}
foreach ($h in @(@('off', 0), @('shadows', 0), @('shadows', 1), @('shadows', 2))) {
    $m = $h[0]; $q = $h[1]; $tag = 'hash ' + $m + ' ' + $q
    $r = Invoke-Step $tag ('hash ' + $m + ' ' + $q) $null
    $l = Require $r $tag ('^RT HASH ' + $m + ' ' + $m + ' [0-9a-f]{16}')
    if ($l -and $l -match '([0-9a-f]{16})\s*$') { $hashes[$tag] = $Matches[1] }
}
$offHash = $hashes['hash off 0']
if ($offHash -and $stockHash -and $offHash -ne $stockHash) { $fails.Add('hash off = stock'); Out-Log ("STEP FAIL hash off " + $offHash + " != offpixels stock " + $stockHash) }
foreach ($q in 0, 1, 2) {
    $hs = $hashes['hash shadows ' + $q]
    if ($hs -and $offHash -and $hs -eq $offHash) { $fails.Add('hash shadows ' + $q + ' differs'); Out-Log ("STEP FAIL hash shadows q" + $q + " = rt=off frame (RT did nothing)") }
}

foreach ($res in @(@(1920, 1080), @(2560, 1440))) {
    $w = $res[0]; $hh = $res[1]
    $r = Invoke-Step ('bench ' + $w + 'x' + $hh + ' off') ('bench ' + $w + ' ' + $hh + ' off 0 24') $null
    [void](Require $r ('bench ' + $w + 'x' + $hh + ' off') ('^RT BENCH ' + $w + 'x' + $hh + ' off q0 ships 24: wall'))
    $r = Invoke-Step ('bench ' + $w + 'x' + $hh + ' shadows 1') ('bench ' + $w + ' ' + $hh + ' shadows 1 24') $null
    [void](Require $r ('bench ' + $w + 'x' + $hh + ' shadows 1') ('^RT BENCH ' + $w + 'x' + $hh + ' shadows q1 ships 24: wall .*GPU tlas'))
}

# PPM (P6) -> PNG: C# via Add-Type (a PowerShell pixel loop is too slow); kept as PPM when System.Drawing is not there
$png = $false
try {
    Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System; using System.IO; using System.Drawing; using System.Drawing.Imaging; using System.Runtime.InteropServices;
public static class RtPpm {
    static string Tok(byte[] b, ref int i) { while (i < b.Length && (b[i] == 32 || b[i] == 10 || b[i] == 13 || b[i] == 9)) i++; int s = i; while (i < b.Length && b[i] > 32) i++; return System.Text.Encoding.ASCII.GetString(b, s, i - s); }
    public static void ToPng(string ppm, string png) {
        byte[] b = File.ReadAllBytes(ppm); int i = 0;
        if (Tok(b, ref i) != "P6") throw new Exception("not P6");
        int w = int.Parse(Tok(b, ref i)), h = int.Parse(Tok(b, ref i)); Tok(b, ref i); i++;
        using (Bitmap bm = new Bitmap(w, h, PixelFormat.Format24bppRgb)) {
            BitmapData d = bm.LockBits(new Rectangle(0, 0, w, h), ImageLockMode.WriteOnly, PixelFormat.Format24bppRgb);
            byte[] row = new byte[d.Stride];
            for (int y = 0; y < h; y++) { for (int x = 0; x < w; x++) { int s = i + (y * w + x) * 3; row[x * 3] = b[s + 2]; row[x * 3 + 1] = b[s + 1]; row[x * 3 + 2] = b[s]; }
                Marshal.Copy(row, 0, new IntPtr(d.Scan0.ToInt64() + (long)y * d.Stride), d.Stride); }
            bm.UnlockBits(d); bm.Save(png, ImageFormat.Png);
        }
    }
}
'@
    $png = $true
} catch { Out-Log ("no PNG conversion (System.Drawing): " + $_.Exception.Message) }
foreach ($s in @(@('off', 0), @('shadows', 1))) {
    $m = $s[0]; $q = $s[1]; $f = Join-Path $shots ($m + '_q' + $q + '.ppm'); $tag = 'shot ' + $m + ' ' + $q
    $r = Invoke-Step $tag ('shot ' + $m + ' ' + $q + ' "' + $f + '"') $null
    [void](Require $r $tag ('^RT SHOT ' + $m + ' q' + $q + ' ->'))
    if ($png -and (Test-Path $f)) {
        try { [RtPpm]::ToPng($f, [IO.Path]::ChangeExtension($f, '.png')); Out-Log ("png: " + [IO.Path]::ChangeExtension($f, '.png')) } catch { Out-Log ("png conversion failed: " + $_.Exception.Message) }
    }
}

Out-Log ""
Out-Log "== summary"
foreach ($l in $all) { Out-Log $l }
if ($fails.Count -eq 0) { Out-Log "RT WIN SUITE PASS"; exit 0 }
Out-Log ("RT WIN SUITE FAIL (" + ($fails -join ', ') + ")")
exit 1
