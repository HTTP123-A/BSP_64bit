# Run as administrator. Full crash dumps for battlestationspacific.exe ONLY (max 2 kept). Undo: full_dumps_off.ps1
# State before (2026-11-25): no LocalDumps subkey for battlestationspacific.exe.
$ErrorActionPreference = 'Stop'
$k = 'HKLM:\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps\battlestationspacific.exe'
if (Test-Path $k) { throw 'key already exists, not touching it' }
New-Item -Path $k | Out-Null
New-ItemProperty -Path $k -Name DumpFolder -PropertyType ExpandString -Value '%LOCALAPPDATA%\CrashDumps\BSP_full' | Out-Null
New-ItemProperty -Path $k -Name DumpType -PropertyType DWord -Value 2 | Out-Null
New-ItemProperty -Path $k -Name DumpCount -PropertyType DWord -Value 2 | Out-Null
