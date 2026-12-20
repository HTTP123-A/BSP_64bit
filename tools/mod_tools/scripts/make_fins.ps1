# make_fins.ps1 [-Apply] [-Only names]: FinAnim on the missile models -> MOD\fin_build (needs the scratch loader ld.ps1 + Render.cs next to it, like the other make_*.ps1)
param([switch]$Apply,[string[]]$Only)
# fin_prev.ps1: dry-run FinAnim on the 4 missiles and render side/stern previews
$GameDir='C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $Out='C:\BSP\Battlestation Pacifics\MOD\fin_build'
$p="$GameDir\_ultra_tools\tools_mmod\FinAnim.cs"; $ExtraCs=@($p,"$PSScriptRoot\Render.cs"); . "$PSScriptRoot\ld.ps1"
Add-Type -AssemblyName System.Drawing
$cols=[Collections.Generic.List[Drawing.Color]]@([Drawing.Color]::Gray,[Drawing.Color]::Red,[Drawing.Color]::Lime,[Drawing.Color]::Blue,[Drawing.Color]::Orange)
$set=@(
 @('tomahawk',"$GameDir\models\planes\us\tomahawk_ultra.mmod",'plus',0.2,1.5),
 @('harpoon',"$GameDir\models\planes\us\harpoon_ultra.mmod",'x',0.14,1.5),
 @('p700',"$GameDir\models\planes\us\p700_ultra.mmod",'x',0.3,1.3),
 @('p1000',"$GameDir\models\planes\us\p1000_ultra.mmod",'plus',0.25,1.5,0.42,-3.6),
 @('yj18',"$GameDir\models\planes\us\yj18_ultra.mmod",'plus',0.25,1.5,0.32,-2.75),
 @('standard',"$GameDir\models\planes\us\standard_plane.mmod",'x',0.2,1.5))
foreach($e in $set){ if($Only -and $Only -notcontains $e[0]){continue}; if(-not (Test-Path $e[1])){ "missing $($e[1])"; continue }
 if($e.Count -gt 5){ [FinAnim]::BodyR=$e[5]; [FinAnim]::ZLo=$e[6] } else { [FinAnim]::BodyR=0; [FinAnim]::ZLo=-1e9 }
 [FinAnim]::Make($e[1],"$Out\$($e[0])_fin.mmod",46,$e[2],$e[3],$e[4],0.5,0,[bool]$Apply)
 $gl=[Collections.Generic.List[Geo]]([FinAnim]::LastSplit)
 [Render]::Draw($gl,$cols,"$Out\prev_$($e[0])_side.png",0,[float[]]@(0.8,4.6,-1.1,1.1),1400,$null)
 [Render]::Draw($gl,$cols,"$Out\prev_$($e[0])_stern.png",2,[float[]]@(-1.1,1.1,-1.1,1.1),700,$null) }




