/* config_linux.h - the answers of glue/config.h that differ when bink64 is built with gcc on Linux (libbink64.so, linux_p P4, 21.12.2026).
 * Included at the end of config.h when _WIN32 is not defined. Same decoders, same plain C (no assembler, no SIMD): only the system parts change.
 * Threads: pthreads instead of the Win32 wrapper; atomics: the compiler's <stdatomic.h> (Windows uses ffmpeg/compat/atomics/win32);
 * aligned memory: posix_memalign instead of _aligned_malloc. LGPL 2.1 or later, like FFmpeg (../COPYING.LGPLv2.1). */
#ifndef BINK64_CONFIG_LINUX_H
#define BINK64_CONFIG_LINUX_H
#undef CC_IDENT
#define CC_IDENT "gcc"
#undef av_restrict
#define av_restrict restrict
#undef HAVE_W32THREADS
#define HAVE_W32THREADS 0
#undef HAVE_PTHREADS
#define HAVE_PTHREADS 1
#undef HAVE_ALIGNED_MALLOC
#define HAVE_ALIGNED_MALLOC 0
#undef HAVE_POSIX_MEMALIGN
#define HAVE_POSIX_MEMALIGN 1
#endif
