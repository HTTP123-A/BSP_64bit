# quiet_pc.ps1 -Minutes 60 : our own background programs (python, cl, link of the agents) get idle priority (link: below normal while a series runs).
# -User: the owner uses the PC, the 4-processor limit holds all the time.
# While a timing series runs (command line contains -Series) they may only use the last 4 of 16 logical processors, afterwards all again. Stops nothing.
param([int]$Minutes=60,[string]$Series='renderer[\\/]series\.py',[switch]$User)
$end=(Get-Date).AddMinutes($Minutes); $was=$false; $all=[IntPtr]0xFFFF; $few=[IntPtr]0xF000
while((Get-Date) -lt $end){
  $P=Get-CimInstance Win32_Process -Filter "Name='python.exe' or Name='cl.exe' or Name='link.exe' or Name='c1xx.exe' or Name='ml64.exe' or Name like 'ora%' or Name like 'replay%'"
  $now=$User -or [bool]($P | ? { $_.CommandLine -match $Series -and $_.CommandLine -notmatch 'quiet_pc' })
  if($now -ne $was){ '{0} series {1}' -f (Get-Date -f HH:mm:ss),$(if($now){'on: background on 4 processors'}else{'over: all processors'}) }
  foreach($q in $P){ if($q.CommandLine -match "$Series|hangwatch"){continue}
    try{ $x=Get-Process -Id $q.ProcessId -EA Stop
      if($q.Name -ne 'link.exe' -and $x.PriorityClass -ne 'Idle'){$x.PriorityClass='Idle'}
      $want=$(if($now){$few}else{$all}); if($x.ProcessorAffinity -ne $want){$x.ProcessorAffinity=$want} }catch{} }
  $was=$now; Start-Sleep 3 }
