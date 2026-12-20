# Run as administrator. Restores the previous state: no per-app dump settings for the game.
Remove-Item -Path 'HKLM:\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps\battlestationspacific.exe' -Confirm:$false
