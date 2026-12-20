# console_watch.ps1 -Minutes 20 : writes every console window that shows up on the screen, with its program and the chain of programs that started it. Only looks.
param([int]$Minutes=20,[string]$Log="$PSScriptRoot\..\..\..\agents\sub\guest64\obj\console_windows.txt")
Add-Type @"
using System;using System.Text;using System.Collections.Generic;using System.Runtime.InteropServices;
public class CW{ delegate bool P(IntPtr h,IntPtr l);
[DllImport("user32.dll")]static extern bool EnumWindows(P p,IntPtr l);[DllImport("user32.dll")]static extern bool IsWindowVisible(IntPtr h);
[DllImport("user32.dll",CharSet=CharSet.Unicode)]static extern int GetClassName(IntPtr h,StringBuilder s,int n);[DllImport("user32.dll",CharSet=CharSet.Unicode)]static extern int GetWindowText(IntPtr h,StringBuilder s,int n);
[DllImport("user32.dll")]static extern int GetWindowThreadProcessId(IntPtr h,out int p);
public static List<string> All(){var r=new List<string>();EnumWindows((h,l)=>{if(IsWindowVisible(h)){var c=new StringBuilder(200);GetClassName(h,c,200);var k=c.ToString();if(k=="ConsoleWindowClass"||k.StartsWith("CASCADIA")){var t=new StringBuilder(300);GetWindowText(h,t,300);int p;GetWindowThreadProcessId(h,out p);r.Add(h+"|"+p+"|"+k+"|"+t);}}return true;},IntPtr.Zero);return r;}}
"@
$seen=@{}; $end=(Get-Date).AddMinutes($Minutes)
while((Get-Date) -lt $end){ foreach($w in [CW]::All()){ $k=($w -split '\|')[0]; if($seen[$k]){continue}; $seen[$k]=1; $id=[int]($w -split '\|')[1]; $s=(Get-Date -f HH:mm:ss)+' '+$w
  for($i=0;$i -lt 6 -and $id;$i++){ $q=Get-CimInstance Win32_Process -Filter "ProcessId=$id" -EA 0; if(!$q){$s+="`n   (gone $id)";break}; $c="$($q.CommandLine)"; $s+="`n   $id $($q.Name): "+$c.Substring(0,[Math]::Min(220,$c.Length)); $id=$q.ParentProcessId }
  if($w -match 'CASCADIA'){ $t=(Get-Date).AddSeconds(-4); foreach($q in (Get-CimInstance Win32_Process | ? { $_.CreationDate -gt $t -and $_.Name -notmatch 'WindowsTerminal|OpenConsole|conhost|WmiPrv' } | select -First 12)){ $c="$($q.CommandLine)"; $pp=(Get-Process -Id $q.ParentProcessId -EA 0).ProcessName; $s+="`n   new: $($q.ProcessId) <- $($q.ParentProcessId) $pp : "+$c.Substring(0,[Math]::Min(150,$c.Length)) } }
  $s; Add-Content $Log $s }; Start-Sleep -Milliseconds 150 }
