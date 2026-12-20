# Read-only: which .mmod files contain a given shader name (default waterclip), and in which hierarchy items.
param([string[]]$Paths, [string]$Shader = 'waterclip')
$enc = [Text.Encoding]::GetEncoding(28591)
foreach ($p in $Paths) {
    $t = $enc.GetString([IO.File]::ReadAllBytes($p))
    $n = ([regex]::Matches($t, [regex]::Escape($Shader))).Count
    $sh = ([regex]::Matches($t, '[A-Za-z0-9_]+\.mshd') | ForEach-Object { $_.Value.ToLower() } | Group-Object | ForEach-Object { "$($_.Name)x$($_.Count)" }) -join ' '
    "{0}  {1}={2}  [{3}]" -f $p, $Shader, $n, $sh
}
