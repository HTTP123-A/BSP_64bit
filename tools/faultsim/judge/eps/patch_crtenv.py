# patch_crtenv.py SRC_DIR (ora_fs19): the CRT environment of the game thread, as _setenvp leaves it (faultsim 17.12).
# Without it getenv/_dupenv_s find nothing; BE4800 (thread count of the job pool) then calls atoi(NULL) -> _invalid_parameter
# -> C000000D, and every lazy singleton that builds a job pool (4C1130, 424C40, 42E740 ..) "ends the program" in the judge.
import sys
p = sys.argv[1] + '/rt.cpp'; t = open(p).read()
old = 'm32(0x109EEA0) = m32(0x109EEA4) = 1;\n'
assert t.count(old) == 1
new = old + r'''    { static const char* env[] = {"ALLUSERSPROFILE=C:\\ProgramData", "COMPUTERNAME=PC", "NUMBER_OF_PROCESSORS=8", "OS=Windows_NT", "PROCESSOR_ARCHITECTURE=x86", "SystemRoot=C:\\Windows", "TEMP=C:\\Temp", "TMP=C:\\Temp", "windir=C:\\Windows"};   // faultsim 17.12: _environ as _setenvp builds it
      const u32 n = sizeof env / sizeof *env, arr = gmalloc(4 * (n + 1), true); for (u32 i = 0; i < n; ++i) { const u32 l = (u32)strlen(env[i]) + 1, s = gmalloc(l, true); memcpy((void*)(uintptr_t)s, env[i], l); m32(arr + 4 * i) = s; } m32(arr + 4 * n) = 0; m32(0x109DDA4) = arr; m32(0x109FEC8) = 1; }
'''
t = t.replace(old, new); open(p, 'w').write(t); print('patched', p)
