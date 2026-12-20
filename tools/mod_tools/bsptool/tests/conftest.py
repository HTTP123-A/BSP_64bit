"""Shared test setup. LuaCheck (tools\\scripts\\LuaCheck.cs through PowerShell Add-Type) only runs on Windows:
elsewhere (Ubuntu CI) it is replaced by a stub that accepts every file, and the tests that need the real one are skipped
(marker windows_only)."""
import os
import shutil
import sys

import pytest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bsptext as T   # noqa: E402

HAVE_LUACHECK = bool(shutil.which('powershell')) and os.path.isfile(T.LUACHECK_CS)
windows_only = pytest.mark.skipif(not HAVE_LUACHECK, reason='needs LuaCheck.cs through Windows PowerShell')


@pytest.fixture(autouse=True)
def _luacheck_stub(monkeypatch):
    if not HAVE_LUACHECK:
        monkeypatch.setattr(T, 'luacheck', lambda paths: {p: None for p in paths})


@pytest.fixture(autouse=True)
def _no_real_heartbeat(monkeypatch, tmp_path):
    """09/12: tests wrote MOD\pipeline\heartbeat.json with the pytest pid -> the dash showed the live watcher DEAD"""
    import bsppipeline as P
    monkeypatch.setattr(P, 'HEARTBEAT', str(tmp_path / 'heartbeat.json'))
    monkeypatch.setattr(P, 'SELFCHECK', str(tmp_path / 'selfcheck.json'))
    monkeypatch.setattr(P, 'MACHINE_OFF_DIR', str(tmp_path))
    monkeypatch.setattr(P, 'SPEED_STARVED_FILE', str(tmp_path / 'speed_starved.json'))   # live file must not reach tests
    monkeypatch.setattr(P, 'main_idle_s', lambda: P.MAIN_IDLE_S)   # live main_idle_s.txt (0 since 09/12) must not reach tests
