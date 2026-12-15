# lg_test.ps1 [-Copy] [-Extra 'mission=IJN11;play=100000'] -Steps 'w:30 shot:a ...' -Name x : the package on the laptop LG in C:\BSP_test\one64, results -> obj\pkg\lg\<Name>. Only after the coordinator gave LG free.
# Refuses while a flight is open, the lock is held, or any game runs there; stops at the end only what it started (the test program does, by id).
param([switch]$Copy, [string]$Extra = '', [string]$Steps, [string]$Name = 'run', [int]$Wait = 400)
$G = Split-Path $PSScriptRoot; $O = "$G\obj\pkg"; $R = 'C:\BSP_test\one64'
$open = Get-ChildItem 'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\*lg*.out.txt' | ? { $_.LastWriteTime -gt (Get-Date).AddHours(-2) -and (Get-Content $_.FullName -Tail 1) -notmatch 'ALL STEPS CLEAN|NOT CLEAN|END,' } | % Name
if ($open) { "REFUSED: flight not finished: $open"; exit 1 }
Set-Location "$G\..\..\..\analysis\automation"; . .\bspauto.ps1; Set-BspTarget LG | Out-Null; $h = $script:Bsp.Hosts['LG'].Host
if ($l = Get-GameLock) { "REFUSED: lock $l"; exit 1 }
$b = Invoke-Bsp "Get-Process | ? { `$_.Name -match '^(bsp|battlestations|boot|replay)' } | % { `$_.Name + ' ' + `$_.Id }"; if ($b) { "REFUSED: running on LG: $b"; exit 1 }
Invoke-Bsp "New-Item -ItemType Directory -Force '$R' | Out-Null" | Out-Null; $script:Bsp.LapAuto = $R   # the starter files go there too
if (-not $Copy) { & "$env:windir\System32\OpenSSH\scp.exe" -q -o BatchMode=yes "$O\probe.exe" "${h}:C:/BSP_test/one64/probe.exe" }
if ($Copy) {
    Remove-Item "$O\p.tar" -EA 0; & "$env:windir\System32\tar.exe" -cf "$O\p.tar" -C $O BSP64 probe.exe; & "$env:windir\System32\OpenSSH\scp.exe" -q -o BatchMode=yes "$O\p.tar" "${h}:C:/BSP_test/one64/p.tar"; "copied $LASTEXITCODE"; if ($LASTEXITCODE) { exit 1 }
    Invoke-Bsp "tar -xf '$R\p.tar' -C '$R'; Remove-Item '$R\p.tar'; `$f = '$R\BSP64\boot.ini'; (Get-Content `$f -Encoding UTF8) -replace '^game=.*', 'game=C:\BSP_test' | Set-Content `$f -Encoding UTF8; Copy-Item `$f '$R\boot.ini.base'"
}
$x = ($Extra -split ';' | ? { $_ }) -join "','"; Write-BspFile "$R\go.ps1" "Copy-Item '$R\boot.ini.base' '$R\BSP64\boot.ini'; Add-Content '$R\BSP64\boot.ini' @('','$x'); & '$R\probe.exe' '$R\BSP64\Battlestations Pacific x64.exe' '$R\out' $Steps"
Invoke-Bsp "Remove-Item '$R\out' -Recurse -EA 0" | Out-Null
Start-BspInteractive "$R\go.ps1" -Wait $Wait -Task BSPONE64; Invoke-Bsp "Unregister-ScheduledTask -TaskName BSPONE64 -Confirm:`$false"
New-Item -ItemType Directory -Force "$O\lg\$Name" | Out-Null; & "$env:windir\System32\OpenSSH\scp.exe" -q -r -o BatchMode=yes "${h}:C:/BSP_test/one64/out/*" "${h}:C:/BSP_test/one64/BSP64/logs/*" "$O\lg\$Name"; Get-Content "$O\lg\$Name\probe.txt"
