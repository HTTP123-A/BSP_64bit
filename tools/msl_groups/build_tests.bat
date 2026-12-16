@rem build_tests.bat - the weapon group tests now live beside the code that runs (src/x64, 16/12): this runs them.
@rem The option-B Lua proof (msl_groups.lua, test_msl_groups.*) and the src/game proof (test_5484f0, ref_*.inc) are history: commit c240467a1 / 0a483935b.
python -B "%~dp0..\..\src\x64\clean\tests\weapon_groups\run.py" %*
