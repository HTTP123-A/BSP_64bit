# Tracked git hooks

- `pre-commit`: runs `tools/checks/privacy_check.py --staged` (only the lines added in the index, about 0.3 s). A machine address or account name refuses the commit.
- The check is the same code the build gate (`tools/build/player.py`) and publish use: `python tools/checks/privacy_check.py` (whole tracked tree, must print `privacy 0`). Patterns come from the untracked `privacy_patterns.local.txt` (found in the checkout, the main checkout, or `C:/BSP/BSP_Source`).
- Enable (once per clone; git config is shared, so every worktree is covered, each using its own checked-out `tools/hooks`): `python tools/hooks/install.py`. Disable: `python tools/hooks/install.py --off`.
- A worktree on a branch without `tools/hooks` simply runs no hook (rebase/merge to get it).
- Emergency bypass: `git commit --no-verify` (publish still checks the whole tree).
- Proof: `python tools/hooks/test_privacy_hook.py` (planted hit refused, clean accepted; throwaway worktree, changes no config).
