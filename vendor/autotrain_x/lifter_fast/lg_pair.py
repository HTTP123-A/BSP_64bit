# lg_pair.py push | go NAME "switches" ... | get NAME ... : clean/tests/lg_run.py with two programs in its own folder on the LG (wf): a run whose name starts with f takes the fast translation, every other one the common build
#   push FASTFOLDER COMMONFOLDER (each with boot.exe; bsp_guest.exe from the second). Environment as in lg_run.py
# lg_run_base.py = lg_run.py of commit 1bed4d1
import os,sys,re
P=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/lg_run_base.py'); t=open(P,encoding='utf-8').read()
def sub(a,b):
    global t
    assert a in t,'lg_run.py changed: '+a; t=t.replace(a,b)
sub(r"R=r'C:\BSP_test\one64\w'",r"R=r'C:\BSP_test\one64\wf'"); sub("'\\\\obj\\\\t\\\\lgw'","'\\\\obj\\\\t\\\\lgwf'"); sub('BSPONE64W','BSPONE64WF')
sub(r'"$PSScriptRoot\boot.exe" "$n\boot_$n.exe"',r'"$PSScriptRoot\$(if ($n -match "^[fp]") { "fast" } else { "common" }).exe" "$n\boot_$n.exe"'); sub('Test-Path boot.pdb','$false')
sub('$(if ($n -match "^[fp]") { "fast" }','$(if ($n[0] -eq "g") { "pgi"; Copy-Item pgort140.dll $n; $env:VCPROFILE_PATH = "$PSScriptRoot\\$n" } elseif ($n -match "^[a-b]") { $n.Substring(0, 2) } elseif ($n -match "^[fp]") { "fast" }')      # g..: instrumented pgi.exe (counts boot*.pgc stay in the run folder); a1.. b3..: a1.exe .. of "send"
sub(r'(Test-Path BSP64\bin\renderer)',r'(Test-Path "$PSScriptRoot\r4")'); sub(r'"$PSScriptRoot\BSP64\bin\renderer"',r'"$PSScriptRoot\r4"')
sub('$p = Start-Process "$PSScriptRoot\\$n\\boot_$n.exe" -ArgumentList "$PSScriptRoot\\$n\\paths.txt"','$ex = "$PSScriptRoot\\$n\\boot_$n.exe"; $ar = "$PSScriptRoot\\$n\\paths.txt"; if ($n[0] -eq "p") { Copy-Item "$n\\paths.txt" "$n\\boot\\paths.txt"; $ex = "$PSScriptRoot\\prof.exe"; $ar = "$PSScriptRoot\\$n\\prof.tsv 60 1 $PSScriptRoot\\$n\\boot_$n.exe" }; $p = Start-Process $ex -ArgumentList $ar')      # a run whose name starts with p: the fast one under the sampler (tests/prof/prof.cpp, stops nothing)
sub('fixed=0\\n','fixed=%s\\n'%os.environ.get('FIXED','0'))      # FIXED=1: fixed step, as fast as the PC can: real frame times for the same work
sub("H+'/obj/pkg/BSP64/user/xlive_stub.ini'","H+'/obj/fast/xlive_stub.ini'")      # own copy: the package is made anew at times
g={'__name__':'lg','__file__':os.path.abspath(P+'/../../clean/tests/lg_run.py')}; exec(compile(t,P,'exec'),g); os.makedirs(g['L'],exist_ok=True)
if sys.argv[1]=='push':
    R,far,cp,ps=g['R'],g['far'],g['cp'],g['ps']; f,c=sys.argv[2:4]; ps(r"New-Item -ItemType Directory -Force '%s\imports\films\bink64' | Out-Null"%R)
    if os.path.exists(c+'/bsp_r4.dll'): ps(r"New-Item -ItemType Directory -Force '%s\r4' | Out-Null; if (-not (Test-Path '%s\r4\analysis')) { New-Item -ItemType Junction -Path '%s\r4\analysis' -Target 'C:\BSP_test\one64\w\BSP64\bin\renderer\analysis' | Out-Null }"%(R,R,R)); cp([c+'/bsp_r4.dll'],far('r4/bsp_r4.dll'))      # renderer of the common build
    cp([f+'/boot.exe'],far('fast.exe')); cp([c+'/boot.exe'],far('common.exe')); cp([c+'/bsp_guest.exe'],far('bsp_guest.exe')); cp([g['H']+'/obj/prof/prof.exe'],far('prof.exe')); cp([g['H']+'/imports/films/bink64/bink64.dll'],far('imports/films/bink64/bink64.dll')); cp([r'C:\BSP\BSP_Source\config\game\bsp_ultra.ini'],far('bsp_ultra.ini'))
    print(ps("Get-ChildItem '%s' -File | %% { $_.Name+' '+$_.Length+' '+(Get-FileHash $_.FullName -Algorithm MD5).Hash }"%R))
elif sys.argv[1]=='send':      # send FILE NAME ... : more programs
    for f,n in zip(sys.argv[2::2],sys.argv[3::2]): g['cp']([f],g['far'](n))
elif sys.argv[1]=='look': print(g['ps'](sys.argv[2]))
else: g['__name__']='__main__'; exec(compile(t,P,'exec'),g)
