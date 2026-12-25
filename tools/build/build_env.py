"""build_env.py - BSP_GAME_EXE and BSP_DLSS_SDK for a build (24.12). One function for the release kit (tools/release/kit.py build_env) and for a bare
player.py: until now only the kit knew local.json.release, so a train build started as plain player.py stopped at once (no assets/ref in a worktree) or
made an exe without DLSS.   Test: python -B tools/build/test_build_env.py"""
import json, os


def read(path):
    try:
        with open(path, encoding='utf-8') as f: return json.load(f)
    except (OSError, ValueError): return {}


def build_env(main, release=None, env=os.environ):
    """main = the main checkout; release = the release configuration (default: the file BSP_RELEASE_CONFIG or <main>/local.json.release, {} without it).
    BSP_GAME_EXE = its "game_exe"; BSP_DLSS_SDK = the environment, else its "dlss_sdk", else "dlss_sdk" of <main>/local.json. Only what is configured."""
    if release is None: release = read(env.get('BSP_RELEASE_CONFIG') or main + '/local.json.release')
    e = {'BSP_GAME_EXE': release['game_exe']} if release.get('game_exe') else {}
    d = env.get('BSP_DLSS_SDK') or release.get('dlss_sdk') or read(main + '/local.json').get('dlss_sdk')
    if d: e['BSP_DLSS_SDK'] = d.replace('\\', '/').rstrip('/')
    return e


def apply(main, repo, env=os.environ):
    """for a bare player.py: what the caller set stays, a game exe inside the worktree wins over the configured one. Returns what was filled in"""
    e = build_env(main, env=env)
    if os.path.exists(repo + '/assets/ref/bsp_hybrid.exe'): e.pop('BSP_GAME_EXE', None)
    e = {k: v for k, v in e.items() if not env.get(k)}; env.update(e); return e
