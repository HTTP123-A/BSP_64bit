# lg_manifest.ps1 -Root DIR -Out FILE [-Main main_manifest.tsv] : the same manifest as out/lenovo_sync/manifest.py (relpath<TAB>size<TAB>md5, '/' separators, same skipped top folders) for a machine without python.
# With -Main only files that the main manifest lists AND with the same size are hashed (others get '-': they differ anyway); files only this machine has are not listed.
param([string]$Root, [string]$Out, [string]$Main = '')
$skip = 'bin', 'user', 'logs', 'boot.ini', 'battlestations pacific x64.exe', '_ultra_tools'; $m = @{}
if ($Main) { foreach ($l in [IO.File]::ReadLines($Main)) { $p = $l -split "`t"; if ($p.Count -ge 3) { $m[$p[0]] = $p[1] } } }
$root = (Resolve-Path -LiteralPath $Root).Path.TrimEnd('\'); $rows = New-Object System.Collections.Generic.List[string]
foreach ($f in Get-ChildItem -LiteralPath $root -Recurse -File -Force -EA 0) {
  $rel = $f.FullName.Substring($root.Length + 1).Replace('\', '/'); if ($skip -contains $rel.Split('/')[0].ToLower()) { continue }
  if ($Main) { if (-not $m.ContainsKey($rel)) { continue }; if ($m[$rel] -ne [string]$f.Length) { $rows.Add("$rel`t$($f.Length)`t-"); continue } }
  $h = (Get-FileHash -Algorithm MD5 -LiteralPath $f.FullName).Hash.ToLower(); $rows.Add("$rel`t$($f.Length)`t$h")
}
$rows.Sort([StringComparer]::Ordinal); [IO.File]::WriteAllLines($Out, $rows, (New-Object Text.UTF8Encoding $false)); "manifest $($rows.Count) rows"
