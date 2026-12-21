# sample64.ps1 -ProcessId N [-Symbols <package>\BSP64\bin] [-Seconds 24] [-Threads 2] [-Out sample64.txt]
# Samples the busiest threads of a running x64 game from outside (about 270 rounds a second, 40 us stopped per sample). Windows PowerShell 5.1, 64-bit.
param([Parameter(Mandatory)][int]$ProcessId, [string]$Symbols, [int]$Seconds = 24, [int]$Threads = 2, [string]$Out = "$PWD\sample64.txt")
if (-not $Symbols) { $Symbols = Split-Path (Get-Process -Id $ProcessId).Path }
Add-Type -TypeDefinition ([IO.File]::ReadAllText("$PSScriptRoot\sample64.cs"))
[Sample64]::Run($ProcessId, $Symbols, $Seconds, $Threads, $Out)
