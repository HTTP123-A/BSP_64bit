Set-Location 'C:\BSP\Battlestation Pacifics\MOD\analysis\automation'; . .\bspauto.ps1; Set-BspTarget LG | Out-Null
$o='C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\renderer\results_lg'
foreach ($f in 'results\game_1.png','results\game_2.png','results\compare.txt','results\game_1.txt','results\game_2.txt','results\test_1.txt','results\test_2.txt','bsp_r4host.log','bsp_r4lib.log') { Copy-BspFromRemote "C:\BSP_test\render64\$f" "$o\$(Split-Path $f -Leaf)" }
