# hinge lines measured on the rebuilt skins (top view: x, z; side view: y, z). Right side; left is mirrored.
$k = (1.691 - 1.586) / (-5.657 + 5.951)
$CtrlCfg = @{
 val = @{ Ail = @{ A = @(3.653, -1.104); B = @(6.69, -0.561); T = 0.15; C = 1.0 }
   Elev = @{ A = @(0.12, -6.22); B = @(2.5, -6.22); Y = 0.09; T = 0.1; C = 1.0 }
   Rud = @{ A = @(0.28, -5.986); B = @(1.586, -5.951); T = 0.12; C = 1.0; Extra = @(@{ Planes = @(@(0, 0, -1, -5.99), @(0, -1, $k, (1.691 + 5.657 * $k)), @(0, 0, 1, 5.6)); Cuts = @(@{ P = [single[]]@(0, -1, $k, (1.691 + 5.657 * $k)); Box = [single[]]@(-0.3, 1.4, -6.1, 0.3, 1.9, -5.5) }) }) } }
 kate = @{ Ail = @{ A = @(3.856, -1.259); B = @(7.014, -1.017); T = 0.15; C = 1.0 }
   Elev = @{ A = @(0.22, -6.20); B = @(1.94, -6.20); Y = 0.395; T = 0.12; C = 1.2; EndB = $false; Extra = @(@{ Planes = @(@(-1, 0, 0, 1.94), @(0, 0, 1, 6.04), @(0, 0, -1, -6.45)); Cuts = @(@{ P = [single[]]@(0, 0, 1, 6.04); Box = [single[]]@(1.9, -1, -6.3, 2.6, 2, -5.9) }, @{ P = [single[]]@(1, 0, 0, -1.94); Box = [single[]]@(1.8, -1, -6.3, 2.1, 2, -5.95) }) }) }
   Rud = @{ A = @(0.67, -6.177); B = @(2.04, -6.105); T = 0.12; C = 1.2 } }
 tbf = @{ Elev = @{ A = @(0.18, -6.98); B = @(2.62, -7.08); T = 0.12; C = 1.4 }
   Rud = @{ A = @(0.17, -7.09); B = @(2.41, -7.09); T = 0.12; C = 1.3 } }
 b17 = @{ Ail = @{ A = @(8.91, -2.985); B = @(14.61, -2.525); YA = 0.25; YB = 0.743; T = 0.2; C = 0.9 }
   Elev = @{ A = @(0.67, -12.64); B = @(5.61, -12.64); YA = 0.60; YB = 0.745; T = 0.2; C = 1.8 }
   Rud = @{ A = @(1.32, -13.438); B = @(3.787, -13.586); T = 0.25; C = 2.2; EndB = $true; Extra = @(@{ Planes = @(@(0, -1, 0, 3.787), @(0, 0.314, 1, 12.397)); Cuts = @(@{ P = [single[]]@(0, 0.314, 1, 12.397); Box = [single[]]@(-0.5, 3.7, -14.3, 0.5, 5.1, -13.3) }) }) } }
 emily = @{ Ail = @{ A = @(10.59, -2.889); B = @(17.512, -1.841); YA = 1.66; YB = 2.2; T = 0.25; C = 1.4 }
   Elev = @{ A = @(0.55, -16.21); B = @(4.76, -16.21); T = 0.2; C = 2.2 }
   Rud = @{ A = @(1.15, -16.11); B = @(4.46, -16.11); T = 0.25; C = 2.2 } }
 pby = @{ Ail = @{ A = @(8.84, -1.42); B = @(15.1, -0.98); T = 0.25; C = 1.3 }
   Elev = @{ A = @(0.27, -10.55); B = @(4.05, -10.55); T = 0.2; C = 1.8 }
   Rud = @{ A = @(1.85, -10.3); B = @(3.9, -10.3); T = 0.22; C = 2.2 } }
 tbd = @{ Ail = @{ A = @(3.49, -1.04); B = @(7.12, -0.73); YA = 0.36; YB = 0.74; T = 0.15; C = 0.7 }
   Elev = @{ A = @(0.25, -5.70); B = @(2.6, -5.57); T = 0.1; C = 1.2 }
   Rud = @{ A = @(0.833, -5.827); B = @(1.885, -5.94); T = 0.1; C = 1.3; EndB = $true; Extra = @(@{ Planes = @(@(0, -1, 0, 1.885), @(0, 0.335, 1, 5.3085)); Cuts = @(@{ P = [single[]]@(0, 0.335, 1, 5.3085); Box = [single[]]@(-0.3, 1.8, -6.3, 0.3, 2.5, -5.8) }) }) } }
}
# file -> config (sub = new skin subset index)
$CtrlFiles = @(
 @('japan\d3a_val.MMOD', 'val'), @('japan\d3a_val_enemy.MMOD', 'val'),
 @('japan\b5n_kate.MMOD', 'kate'), @('japan\b5n_kate_enemy.MMOD', 'kate'),
 @('us\tbf_avenger.MMOD', 'tbf'), @('us\tbf_avenger_enemy.MMOD', 'tbf'), @('us\tbm_avenger.mmod', 'tbf'), @('us\tbm_avenger_enemy.mmod', 'tbf'),
 @('us\b17.MMOD', 'b17'), @('us\b17_enemy.MMOD', 'b17'),
 @('japan\h8k_emily.mmod', 'emily'), @('japan\h8k_emily_enemy.mmod', 'emily'),
 @('us\catalina.mmod', 'pby'), @('us\catalina_enemy.mmod', 'pby'),
 @('us\tdb_devastator.mmod', 'tbd'), @('us\tdb_devastator_enemy.mmod', 'tbd'))
