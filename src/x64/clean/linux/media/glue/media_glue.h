// media_glue.h - test build only (media.mk imp_* targets), first include after compat_gcc.h. Until the joins of L1/L2 make imports/imp.h and
// runtime/quit.h build on Linux, they include windows.h: clean/linux/native/inc has it; here are the two words of imp.h it lacks.
// Neither is used by the sound and film shims or their tests.
#pragma once
#include <windows.h>
struct SECURITY_ATTRIBUTES { DWORD nLength; LPVOID lpSecurityDescriptor; BOOL bInheritHandle; };
inline void SetLastError(DWORD) {}
