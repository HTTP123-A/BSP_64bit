# tools/mod_tools

The clean scripts from the old `C:\BSP\Battlestation Pacifics\MOD\tools` folder, moved here by the MOD consolidation on 19/12/2026.

Only source files are here: .py, .ps1, .sh, .cs, .cmd, .md, plus the bsptool defs.

These stay outside git:
- run state and reports (`bsptool/state`, `bsptool/reports`, autotest outputs);
- the bundled `python312`;
- `.bak` and `__pre_reorg` copies;
- every script that names a machine, address or account.

Those machine-specific scripts still live under the old MOD\tools path until their host settings are moved into `local.json`.

Agent state lives outside git. Its root is the environment variable `BSP_OPS_ROOT`; without it, `C:/BSP/ops` once `C:/BSP/ops/agents` exists (after the MOD\agents rename + junction), else `C:/BSP/Battlestation Pacifics/MOD` (B10.97: the rename had not happened yet; the first default broke player.py compare, gate.py, w4060_run.sh).
