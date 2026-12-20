. 'C:\BSP\Battlestation Pacifics\MOD\tools\scripts\common.ps1'
$rows=Import-Csv 'C:\BSP\Battlestation Pacifics\MOD\tools\mission_ships.csv'
$map=@{}
function Add-Cls($cls,$names){ foreach($q in $names -split ','){ $map[$q.Trim().ToLower()]=$cls } }
# IJN destroyers
Add-Cls 'Akatsuki' 'akatsuki,hibiki,ikazuchi,inazuma'
Add-Cls 'Fubuki' 'fubuki,shirayuki,hatsuyuki,miyuki,murakumo,shinonome,usugumo,shirakumo,isonami,uranami,ayanami,shikinami,asagiri,amagiri,sagiri,yugiri,oboro,akebono,sazanami,ushio'
Add-Cls 'ariake' 'hatsuharu,nenohi,wakaba,hatsushimo,ariake,yugure'
Add-Cls 'Shiratsuyu' 'shiratsuyu,shigure,murasame,yudachi,samidare,harusame,yamakaze,kawakaze,umikaze,suzukaze'
Add-Cls 'Kagero' 'asashio,arashio,michishio,oshio,yamagumo,natsugumo,asagumo,minegumo,kasumi,arare'
Add-Cls 'Kagero' 'kagero,kuroshio,oyashio,hatsukaze,natsushio,yukikaze,hayashio,maikaze,isokaze,shiranui,amatsukaze,tokitsukaze,urakaze,hamakaze,nowaki,arashi,hagikaze,tanikaze,akigumo'
Add-Cls 'Yugumo' 'yugumo,makigumo,kazagumo,naganami,makinami,takanami,onami,kiyonami,tamanami,suzunami,fujinami,hayanami,hamanami,okinami,kishinami,asashimo,hayashimo,akishimo,kiyoshimo'
Add-Cls 'Akizuki' 'akizuki,teruzuki,suzutsuki,hatsuzuki,niizuki,wakatsuki,shimotsuki,fuyutsuki'
Add-Cls 'Mutsuki' 'mutsuki,kisaragi,yayoi,uzuki,satsuki,minazuki,fumizuki,nagatsuki,kikuzuki,mikazuki,mochizuki,yuzuki'
Add-Cls 'Yunagi' 'kamikaze,asakaze,harukaze,matsukaze,hatakaze,oite,hayate,asanagi,yunagi'
Add-Cls 'Minekaze' 'minekaze,sawakaze,okikaze,shimakaze0,nadakaze,yakaze,hakaze,shiokaze,akikaze,yukaze,tachikaze,hokaze,nokaze,namikaze,numakaze'
Add-Cls 'Shimakaze' 'shimakaze'
# IJN cruisers
Add-Cls 'Nagara' 'nagara,isuzu,yura,natori,kinu,abukuma'
Add-Cls 'Sendai' 'sendai,jintsu,naka'
Add-Cls 'Kuma' 'kuma,tama,kiso'
Add-Cls 'KumaTorpedo' 'oi,kitakami'
Add-Cls 'Agano' 'agano,noshiro,yahagi'
Add-Cls 'AganoKai' 'sakawa'
Add-Cls 'Oyodo' 'oyodo'
Add-Cls 'YubariCR' 'yubari'
Add-Cls 'KatoriCR' 'katori,kashima,kashii'
Add-Cls 'PACK3_Aoba' 'aoba,kinugasa'
Add-Cls 'GIFT_Furutaka' 'furutaka,kako'
Add-Cls 'Myoko' 'myoko,nachi,haguro,ashigara'
Add-Cls 'Takao' 'takao,atago,chokai'
Add-Cls 'Maya' 'maya'
Add-Cls 'Mogami' 'mogami,mikuma,suzuya,kumano'
Add-Cls 'Tone' 'tone,chikuma'
# IJN capital
Add-Cls 'Kongo' 'kongo,hiei,kirishima'
Add-Cls 'Fuso' 'fuso,yamashiro'
Add-Cls 'Nagato' 'nagato,mutsu'
Add-Cls 'HoshoCR' 'hosho'
Add-Cls 'Zuiho' 'zuiho,shoho'
Add-Cls 'Ryujo' 'ryujo'
Add-Cls 'Akagi' 'akagi'
Add-Cls 'Kaga' 'kaga'
Add-Cls 'Soryu' 'soryu'
Add-Cls 'Hiryu' 'hiryu'
Add-Cls 'Zuikaku' 'zuikaku,shokaku'
# USN DD
Add-Cls 'Farragut' 'farragut,dewey,hull,macdonough,worden,dale,monaghan,aylwin'
Add-Cls 'Porter' 'porter,selfridge,mcdougal,winslow,phelps,clark,moffett,balch'
Add-Cls 'Mahan' 'mahan,cummings,drayton,lamson,flusser,reid,case,conyngham,cassin,shaw,tucker,downes,cushing,perkins,smith,preston,dunlap,fanning'
Add-Cls 'Benham' 'benham,ellet,lang,mayrant,trippe,rhind,rowan,stack,sterett,wilson,gridley,craven,mccall,maury,bagley,blue,helm,mugford,ralph talbot,henley,patterson,jarvis'
Add-Cls 'Somers' 'somers,warrington,sampson,davis,jouett'
Add-Cls 'Sims' 'sims,hughes,anderson,hammann,mustin,russell,o''brien,walke,morris,roe,wainwright,buck'
Add-Cls 'Gleaves' 'gleaves,niblack,livermore,eberle,plunkett,kearny,gwin,meredith,grayson,monssen,woolsey,ludlow,edison,ericsson,wilkes,nicholson,swanson,ingraham,aaron ward,buchanan,duncan,lansdowne,lardner,mccalla,mervine,quick,corry,hambleton,rodman,emmons,macomb,hobson,fitch,forrest'
Add-Cls 'Benson' 'benson,mayo,madison,lansdale,hilary p. jones,charles f. hughes,laffey,woodworth,farenholt,bailey,bancroft,barton,boyle,champlin,meade,murphy,parker,caldwell,coghlan,frazier,gansevoort,gillespie,hobby,kalk,kendrick,laub,mackenzie,mclanahan,nields,ordronaux'
Add-Cls 'Clemson' 'stewart,paul jones,john d. edwards,john d. ford,alden,pope,whipple,edsall,pillsbury,peary,barker,bulmer,parrott,ward,allen,schley,chew,jacob jones,southard,hovey,long,perry,zane,wasmuth,trever,gamble,breese,tracy,ramsay,preble,sicard,pruitt,thornton,hulbert,mcfarland,ballard,clemson,dent,talbot,waters,hopkins,stringham,manley'
# USN cruisers
Add-Cls 'Brooklyn' 'brooklyn,philadelphia,savannah,nashville,phoenix,boise,honolulu,st. louis,st louis,helena'
Add-Cls 'Omaha' 'omaha,milwaukee,cincinnati,raleigh,detroit,richmond,concord,trenton,marblehead,memphis'
Add-Cls 'NewOrleans' 'new orleans,astoria,minneapolis,tuscaloosa,san francisco,quincy,vincennes'
Add-Cls 'Northampton' 'northampton,chester,louisville,chicago,houston,augusta'
Add-Cls 'Portland' 'portland,indianapolis'
Add-Cls 'Pensacola' 'pensacola,salt lake city'
Add-Cls 'Wichita' 'wichita'
Add-Cls 'Atlanta' 'atlanta,juneau,san diego,san juan,oakland,reno,flint,tucson'
Add-Cls 'Baltimore' 'baltimore,boston,canberra,quincy ii'
# USN BB
Add-Cls 'nevada' 'nevada,oklahoma'
Add-Cls 'PACK3_Pennsylvania' 'pennsylvania,arizona'

Add-Cls 'WyomingCR' 'arkansas,wyoming'
Add-Cls 'NewYork' 'new york,texas'
Add-Cls 'PACK3_NewMexico' 'new mexico,mississippi,idaho'
Add-Cls 'NorthCarolina' 'north carolina,washington'
Add-Cls 'SouthDakota' 'south dakota,indiana,massachusetts,alabama'
Add-Cls 'JavaCR' 'java'
Add-Cls 'DeRuyter' 'de ruyter'
Add-Cls 'VampireCR' 'vampire'
Add-Cls 'Independence' 'independence,belleau wood,bataan,cowpens,langley,san jacinto,cabot,monterey,princeton,balleau wood'
Add-Cls 'Baltimore' 'columbus,pittsburgh,st. paul'
Add-Cls 'PACK3_Colorado' 'maryland,colorado,west virginia'
$Gm='C:\BSP\BSP_Source\out\game'; $root="$Gm\universe\scenes\missions"
$hist='^bsm\\|^COTP-IJN\\ijn_0\d|^COTP-IJN\\PRCPIJN\\(prcp)?ijn_0\d|prcpijn_midway|bulls_run|^COTP-USN\\(PRCPUS\\)?(prcp|prcpus|usn)_(\d\d|engano)|^ijn\\ESMP|^ijn\\ijn_[12]_|^ijn\\JM\\ijn_0\d|^usn\\(?!usn_19)'
$cnt=@{}; foreach($r in $rows){ $cnt[$r.f]++ }
function Get-Date2($f){ switch -regex ($f){
 '^bsm\\bsm_0[1-3]'{return 194112} '^bsm\\bsm_0[4-7]'{return 194202} '^bsm\\bsm_0[89]'{return 194205} '^bsm\\'{return 194206}
 'ESMP\\01'{return 194205} 'ESMP\\02'{return 194206} 'ESMP\\0[34]'{return 194210} 'ESMP\\05'{return 194406} 'ESMP\\0[6-9]'{return 194410} 'ESMP\\10'{return 194412} 'ESMP\\11'{return 194504}
 'LOMP\\01'{return 194112} 'LOMP\\02'{return 194204} 'LOMP\\0[34]'{return 194206} 'LOMP\\05'{return 194210} 'LOMP\\06'{return 194301} 'LOMP\\07'{return 194303} 'LOMP\\08'{return 194304} 'LOMP\\09'{return 194410} 'LOMP\\10'{return 194412} 'LOMP\\11'{return 194504}
 'ijn_0[12]_|ijn_[12]_(pearl|force)|USNRM|prcpijn_02'{return 194112} 'ijn_03_'{return 194202} 'ijn_0[45]_|prcpijn_04'{return 194205} 'ijn_0[67]_|prcpijn_07|prcpijn_midway'{return 194206} 'ijn_0[89]_|prcpijn_08'{return 194209}
 'usn\\usn_[12]_'{return 194202} 'usn\\usn_5_'{return 194206} 'usn\\usn_[689]_'{return 194209} 'usn\\usn_12_augusta'{return 194311} 'usn_13_truk'{return 194402} 'usn_14_phil'{return 194406} 'usn_17_eng|usn_sibuyan'{return 194410} 'usn_ormoc'{return 194411}
 '(usn|prcp)_0[1-6]_'{return 194210} '(usn|prcp)_07'{return 194311} '(usn|prcp)_08'{return 194406} 'bulls_run|engano|(usn)_(09|10|15)_'{return 194410} '(usn|prcp)_11'{return 194411} 'usn_12_indo'{return 194501} '(usn|prcp)_13'{return 194502} '(usn|prcp)_14'{return 194504} 'usn_16'{return 194507} }; return 0 }
function Get-Ship($r){ $cand=@(); if($r.g -and $r.g -notmatch '^(globals|ingame\.unit)'){ $cand+=$r.g } else { $cand+=$r.n }
 foreach($s in $cand){ $t=([string]$s).ToLower() -replace '^ingame\.shipnames_','' -replace '_',' ' -replace '^(uss|ijn|hms|hmas|hnlms|hijms|usn)\s+','' -replace '\s*\(.*$','' -replace '[,\s]+$',''; $t2=$t -replace '\s*\d+$',''; foreach($v in $t,$t2){ if($map.ContainsKey($v)){ return $v } } }; return $null }
# class ids
$en=[IO.File]::ReadAllText("$Gm\universe\library\global.enums",$enc); $n2i=@{}; foreach($q in [regex]::Matches($en,'(?m)^\s*(\w+)\s*=\s*(\d+)')){ if(!$n2i.ContainsKey($q.Groups[1].Value)){$n2i[$q.Groups[1].Value]=[int]$q.Groups[2].Value} }
$n2i['Trawler']=988; $n2i['SmallFisher']=989; $n2i['Fletcher']=23; $n2i['Yorktown']=2
$vt=[IO.File]::ReadAllText("$Gm\scripts\datatables\autoload\vehicleclasses.lua",$enc); $vall=@{}; [LuaVC]::Parse($vt,'VehicleClass')|%{ $vall[[int]$_.Id]=$_ }
function Get-Type($nm){ $id=$n2i[$nm]; if(!$id -or !$vall[$id]){return ''}; [regex]::Match($vt.Substring($vall[$id].BodyStart,$vall[$id].BodyEnd-$vall[$id].BodyStart+1),'(?m)^\t?\t?\["Type"\] = "(\w+)"').Groups[1].Value }
$luas=@{}; foreach($f in Get-ChildItem "$Gm\scripts\missions" -Recurse -Filter *.lua){ $k=$f.BaseName.ToLower(); if(!$luas[$k]){$luas[$k]=@()}; $luas[$k]+=$f.FullName }
$info=@{}
function Get-Info($f){ if($info[$f]){return $info[$f]}; $xx=[IO.File]::ReadAllText("$root\$f",$enc); $bn=@(([regex]::Match($xx,'StageScript = S "([^"]*)"').Groups[1].Value -split '\\')[-1].ToLower(),[IO.Path]::GetFileNameWithoutExtension($f).ToLower())|select -Unique; $ids=@(); $chg=$false; $ns=0; foreach($b0 in $bn){ foreach($p in $luas[$b0]){ $ns++; $s=[IO.File]::ReadAllText($p,$enc); $ids+=@([regex]::Matches($s,'(?i)(?:\.ID|ClassID|classid|\.Type)\s*[=~]=\s*(\d+)')|%{[int]$_.Groups[1].Value}); if($s -match 'IsClassChanged'){ $chg=$true } } }; $info[$f]=@{ids=@($ids|select -Unique);chg=$chg;ns=$ns}; return $info[$f] }
$reused='preston','cushing','anderson','monssen','laffey','duncan','barton','aaron ward','o''brien','walke','gwin','hammann','sims','porter','jarvis','ingraham','meredith','benham','blue','hughes0'
$skipPair=@('Fubuki>Nagara','York>Baltimore','Alaska>Baltimore','AllenMSumner>Clemson','SoDak1920>SouthDakota')
$chgList=New-Object System.Collections.ArrayList; $skip=New-Object System.Collections.ArrayList
$fk=0;$ck=0;$fl=0;$rs=0;$fs=0
foreach($r in $rows){ if($r.f -notmatch $hist){continue}; $d=Get-Date2 $r.f; if(!$d){ "NODATE $($r.f)"; continue }
 $old=$r.c; $new=$null; $why=''
 $s=Get-Ship $r; $small=$cnt[$r.f] -le 80
 $un=(!$r.g) -or ($r.n -match '-class \d' -and !$s)
 if($old -match '^(PH|Arizona|Mission_|Spec)'){continue}
 if($s -and $small){ $t=$map[$s]; $ok=$true
   if($t -eq $old){ $ok=$false }
   if($s -in $reused -and $d -ge 194307 -and $old -match 'Fletcher|AllenMSumner|Gearing'){ $ok=$false }
   if($old -eq 'Cleveland' -and $d -ge 194307 -and $t -match 'NewOrleans|Atlanta' ){ $ok=$false }
   if($old -eq 'Cleveland' -and $d -ge 194307 -and $s -in 'helena','houston'){ $ok=$false }
   if($t -eq 'Baltimore' -and $d -lt 194307){ $ok=$false }
   if($t -eq 'Maya' -and $d -lt 194404){ $ok=$false }
   if($t -eq 'Kongo' -and $old -match 'Haruna' -and $d -ge 194401){ $ok=$false }
   if($t -eq 'Independence' -and $old -ne 'Bogue'){ $ok=$false }
   if($t -eq 'PACK3_Colorado' -and $old -ne 'NewYork'){ $ok=$false }
   if($t -eq 'Ryujo' -and $d -ge 194301){ $ok=$false }
   if($ok){ $new=$t; $why="ten $s" } }
 if(!$new){
  if($old -eq 'Kongo' -and $r.g -match '(?i)haruna' -and $d -ge 194401){ $new='Haruna'; $why='Haruna 1944-45' }
  elseif($old -eq 'Iowa' -and $d -ge 194501){ $new='Iowa1945'; $why='Iowa nam 1945' }
  elseif($old -eq 'Yorktown' -and $r.g -match '(?i)enterprise' -and $d -ge 194402){ $new='EnterpriseAA'; $why='Enterprise 1944-45' }
  elseif($old -eq 'DeRuyter' -and $r.n -eq 'DeRuyter-class 02' -and $r.f -match 'ijn_03'){ $new='JavaCR'; $why='HNLMS Java' }
  elseif($old -eq 'Agano' -and $r.g -match '(?i)katori'){ $new='KatoriCR'; $why='Katori' }
  elseif($old -eq 'Cleveland' -and $d -le 194209 -and $small){ $new='Brooklyn'; $why='Cleveland chua co' }
  elseif($old -eq 'Rescue'){ $rs++; if($rs%2 -eq 0){ $new='Trawler'; $why='tau cuu ho' } }
  elseif($old -eq 'Fishingboat'){ $fs++; if($fs%3 -eq 1){ $new='Trawler' } elseif($fs%3 -eq 2){ $new='SmallFisher' }; $why='tau ca' }
  elseif($old -eq 'Fubuki' -and $un -and $small -and !(Get-Info $r.f).chg){ $fk++; switch($fk%4){ 1{$new='Kagero'} 3{$new='Akatsuki'} }; $why='Fubuki khong ten' }
  elseif($old -eq 'Fletcher' -and $un -and $small -and $d -le 194206 -and !(Get-Info $r.f).chg){ $new=@('Mahan','Sims','Benham')[$fl%3]; $fl++; $why='Fletcher chua co' } }
 if(!$new){continue}
 $tag="$old>$new"; $inf=Get-Info $r.f
 if($tag -in $skipPair){ [void]$skip.Add("$tag $($r.f) $($r.g): cap bi loai"); continue }
 if($new -in 'Trawler','SmallFisher'){ $ty='Cargo' } else { $ty=Get-Type $new }
 if((Get-Type $old) -ne $ty){ [void]$skip.Add("$tag $($r.f) $($r.g): khac Type $(Get-Type $old)/$ty"); continue }
 if($n2i[$old] -in $inf.ids -or $n2i[$new] -in $inf.ids){ [void]$skip.Add("$tag $($r.f) $($r.g): script so ma"); continue }
 if(!$inf.ns){ [void]$skip.Add("$tag $($r.f): khong thay script"); continue }
 [void]$chgList.Add([pscustomobject]@{f=$r.f;n=$r.n;g=$r.g;old=$old;new=$new;why=$why;date=$d}) }
$chgList|Export-Csv 'C:\BSP\Battlestation Pacifics\MOD\tools\history_changes.csv' -NoTypeInformation -Encoding UTF8
"changes $($chgList.Count) in $(@($chgList|group f).Count) scenes; skipped $($skip.Count)"
$chgList|group {"$($_.old)>$($_.new)"}|sort Count -desc|%{ "$($_.Count) $($_.Name)" }
'--- skipped'; $skip