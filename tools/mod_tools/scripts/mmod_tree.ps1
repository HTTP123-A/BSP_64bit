param([string]$Path, [int]$MaxDepth = 4, [int]$MaxLines = 120)
# Read-only: prints the chunk tree of a .mmod. Chunk = u32 nameLen, name, u32 size, data.
# Containers may start with 0..12 bytes of their own header, or be raw data: a nested tree is
# only accepted when its chunks end exactly on the parent's end.
$script:b = [IO.File]::ReadAllBytes($Path); $script:lines = 0
function Read-Chunk([int]$o, [int]$end) {
    if ($o + 8 -gt $end) { return $null }
    $n = [BitConverter]::ToUInt32($b, $o); if ($n -lt 2 -or $n -gt 64 -or $o + 8 + $n -gt $end) { return $null }
    for ($i = 0; $i -lt $n; $i++) { $c = $b[$o + 4 + $i]; if ($c -lt 32 -or $c -gt 126) { return $null } }
    $sz = [BitConverter]::ToUInt32($b, $o + 4 + $n); $d = $o + 8 + $n
    if ([int64]$d + $sz -gt $end) { return $null }
    [pscustomobject]@{ Name = [Text.Encoding]::ASCII.GetString($b, $o + 4, $n); Data = $d; Size = [int]$sz; Next = [int]($d + $sz) }
}
function Find-Children([int]$s, [int]$end) {
    foreach ($skip in 0, 4, 8, 12) {
        $l = @(); $o = $s + $skip
        while ($o -lt $end) { $c = Read-Chunk $o $end; if (-not $c) { break }; $l += $c; $o = $c.Next }
        if ($l.Count -and $o -eq $end) { return @{ Skip = $skip; List = $l } }
    }
    $null
}
function Show([int]$s, [int]$end, [int]$depth) {
    if ($depth -gt $MaxDepth) { return }
    $k = Find-Children $s $end; if (-not $k) { return }
    foreach ($c in $k.List) {
        if ($script:lines -ge $MaxLines) { return }
        $script:lines++
        "{0}{1}  size={2} @0x{3:X}" -f ('  ' * $depth), $c.Name, $c.Size, $c.Data
        Show $c.Data $c.Next ($depth + 1)
    }
}
"$Path ($($b.Length) bytes)"; Show 0 $b.Length 0
