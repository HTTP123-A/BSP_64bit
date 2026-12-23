/* written by build_bink64.py --take: plain C, no assembler, only the Bink decoders. Replaces what FFmpeg's configure makes. */
#ifndef BINK64_CONFIG_H
#define BINK64_CONFIG_H
#define FFMPEG_CONFIGURATION "bink only"
#define FFMPEG_LICENSE "LGPL version 2.1 or later"
#define CC_IDENT "msvc"
#define av_restrict __restrict
#define EXTERN_PREFIX ""
#define EXTERN_ASM
#define SWS_MAX_FILTER_SIZE 256
#define ARCH_AARCH64 0
#define ARCH_ARM 0
#define ARCH_LOONGARCH64 0
#define ARCH_MIPS 0
#define ARCH_MIPS64 0
#define ARCH_PPC 0
#define ARCH_PPC64 0
#define ARCH_RISCV 0
#define ARCH_X86 0
#define ARCH_X86_32 0
#define ARCH_X86_64 0
#define CONFIG_BINKAUDIO_DCT_DECODER 1
#define CONFIG_BINKAUDIO_RDFT_DECODER 1
#define CONFIG_LCMS2 0
#define CONFIG_MEMORY_POISONING 0
#define CONFIG_SAFE_BITSTREAM_READER 0
#define CONFIG_SHARED 0
#define CONFIG_SMALL 0
#define HAVE_6REGS 0
#define HAVE_7REGS 0
#define HAVE_ALIGNED_MALLOC 1
#define HAVE_ARMV5TE_INLINE 0
#define HAVE_ARMV6 0
#define HAVE_ARMV6_INLINE 0
#define HAVE_ASM_MOD_Q 0
#define HAVE_ATAN2F 1
#define HAVE_ATANF 0
#define HAVE_AV_CONFIG_H 0
#define HAVE_BIGENDIAN 0
#define HAVE_CBRT 1
#define HAVE_CBRTF 1
#define HAVE_COPYSIGN 1
#define HAVE_COSF 1
#define HAVE_EBP_AVAILABLE 0
#define HAVE_EBX_AVAILABLE 0
#define HAVE_ERF 1
#define HAVE_EXP2 1
#define HAVE_EXP2F 1
#define HAVE_EXPF 1
#define HAVE_FAST_64BIT 1
#define HAVE_FAST_CLZ 1
#define HAVE_FAST_UNALIGNED 1
#define HAVE_HYPOT 1
#define HAVE_I686 0
#define HAVE_INLINE_ASM 0
#define HAVE_INLINE_ASM_DIRECT_SYMBOL_REFS 0
#define HAVE_INTRINSICS_NEON 0
#define HAVE_INTRINSICS_SSE2 0
#define HAVE_ISFINITE 1
#define HAVE_ISINF 1
#define HAVE_ISNAN 1
#define HAVE_LDBRX 0
#define HAVE_LDEXPF 1
#define HAVE_LLRINT 1
#define HAVE_LLRINTF 1
#define HAVE_LOG10F 1
#define HAVE_LOG2 1
#define HAVE_LOG2F 1
#define HAVE_LOONGSON3 0
#define HAVE_LRINT 1
#define HAVE_LRINTF 1
#define HAVE_MALLOC_H 1
#define HAVE_MEMALIGN 0
#define HAVE_MIPS64R6 0
#define HAVE_MIPSFPU 0
#define HAVE_OS2THREADS 0
#define HAVE_POSIX_MEMALIGN 0
#define HAVE_POWF 1
#define HAVE_PPC4XX 0
#define HAVE_PRAGMA_DEPRECATED 0
#define HAVE_PRCTL 0
#define HAVE_PTHREADS 0
#define HAVE_PTHREAD_NP_H 0
#define HAVE_PTHREAD_SETNAME_NP 0
#define HAVE_PTHREAD_SET_NAME_NP 0
#define HAVE_RINT 1
#define HAVE_ROUND 1
#define HAVE_ROUNDF 1
#define HAVE_RV 0
#define HAVE_RVV 0
#define HAVE_SIMD_ALIGN_16 0
#define HAVE_SIMD_ALIGN_32 0
#define HAVE_SIMD_ALIGN_64 0
#define HAVE_SINF 1
#define HAVE_THREADS 1
#define HAVE_TRUNC 1
#define HAVE_TRUNCF 1
#define HAVE_UWP 0
#define HAVE_W32THREADS 1
#define HAVE_WINRT 0
#define HAVE_X86ASM 0
#define HAVE_XFORM_ASM 0
#define HAVE_XMM_CLOBBERS 0
#ifndef _WIN32
#include "config_linux.h"
#endif
#endif
