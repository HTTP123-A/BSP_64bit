# Plays renderer\laptop on LG. LG is shared with the test flights: start it only after the coordinator gave LG free. It refuses while a flight log is open or a game / renderer runs there,
# looks again after the copying, and stops at the end only processes started from its own folder, by id.
$open=Get-ChildItem 'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\*lg*.out.txt' | ? { $_.LastWriteTime -gt (Get-Date).AddHours(-2) -and (Get-Content $_.FullName -Tail 1) -notmatch 'ALL STEPS CLEAN|NOT CLEAN' } | % Name
if ($open) { "REFUSED: flight not finished: $open"; exit 1 }
Set-Location 'C:\BSP\Battlestation Pacifics\MOD\analysis\automation'; . .\bspauto.ps1; Set-BspTarget LG
$L='C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\renderer\laptop'; $R='C:\BSP_test\render64'; $h=$script:Bsp.Hosts['LG'].Host
(Get-Content "$L\run.cmd") | Where-Object { $_ -notmatch '^pause' } | Set-Content -Encoding ascii "$L\run_auto.cmd"
Invoke-Bsp "New-Item -ItemType Directory -Force '$R\results' | Out-Null; 'ready'" | Out-Null
$busy={ Invoke-Bsp "Get-Process BSP,bsp_hybrid*,battlestationspacific,bsp_r4host*,replay -EA 0 | % { `$_.Name + ' ' + `$_.Id }" }
if ($b=& $busy) { "REFUSED: running on LG: $b"; exit 1 }
& scp -q -o BatchMode=yes (Get-ChildItem $L -File | % FullName) "${h}:C:/BSP_test/render64/"; "copied $LASTEXITCODE"
if ($b=& $busy) { "REFUSED after copying: running on LG: $b"; exit 1 }
Write-BspFile "$R\go.ps1" "Remove-Item '$R\results\done.txt' -EA 0; & cmd /c '$R\run_auto.cmd' *> '$R\results\out.txt'; 'done' | Set-Content '$R\results\done.txt'"
Start-BspInteractive "$R\go.ps1" | Out-Null
$t=Get-Date; do { Start-Sleep 6; $d=Invoke-Bsp "Test-Path '$R\results\done.txt'" } until ("$d" -match 'True' -or ((Get-Date)-$t).TotalSeconds -gt 480)
"waited $([int]((Get-Date)-$t).TotalSeconds) s"; New-Item -ItemType Directory -Force "$L\..\results_lg" | Out-Null
& scp -q -o BatchMode=yes "${h}:C:/BSP_test/render64/results/*" "$L\..\results_lg\"; Invoke-Bsp "Get-Process replay,bsp_r4host -EA 0 | ? { `$_.Path -like '$R\*' } | % { Stop-Process -Id `$_.Id -Force; 'stopped own ' + `$_.Id }"
Get-ChildItem "$L\..\results_lg" | % { '{0} {1}' -f $_.Length,$_.Name }
