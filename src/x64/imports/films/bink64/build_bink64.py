# builds bink64.dll (x64) from ffmpeg/ (unmodified files of FFmpeg 8.1) + glue/ (ours, LGPL as well).  build_bink64.py --take <unpacked ffmpeg-8.1> copies the files needed and writes glue/config.h
import os,sys,re,subprocess,shutil,concurrent.futures as F
B=os.path.dirname(os.path.abspath(__file__)); G=os.path.normpath(B+'/../../..'); O=G+'/obj/bink64'; os.makedirs(O,exist_ok=True)
C=['libavcodec/bink.c','libavcodec/binkaudio.c','libavcodec/binkdsp.c','libavcodec/blockdsp.c','libavcodec/hpeldsp.c','libavcodec/vlc.c','libavcodec/wma_freqs.c','libavutil/mem.c','libavutil/tx.c','libavutil/tx_float.c','libavutil/mathematics.c','libavutil/rational.c','libavutil/intmath.c','libavutil/reverse.c','libavutil/log2_tab.c']
GEN={'config.h','config_components.h','libavutil/avconfig.h'}
if '--take' in sys.argv:
    S=sys.argv[-1]; C=[f for f in C if os.path.exists(S+'/'+f)]; todo=C+['glue:bink64.c','COPYING.LGPLv2.1','compat/atomics/win32/stdatomic.h']; seen=set(); txt=''
    shutil.rmtree(B+'/ffmpeg',ignore_errors=True)
    while todo:
        f=todo.pop()
        if f in seen: continue
        seen.add(f); p=B+'/glue/'+f[5:] if f.startswith('glue:') else S+'/'+f; s=open(p,encoding='utf8',errors='replace').read(); txt+=s; d='' if f.startswith('glue:') else os.path.dirname(f)
        if not f.startswith('glue:'): q=(B+'/' if f.startswith('COPYING') else B+'/ffmpeg/')+f; os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(p,q)
        for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"',s,re.M):
            for c in (os.path.normpath(d+'/'+m[1]).replace('\\','/'),m[1]):
                if os.path.exists(S+'/'+c) and c not in GEN: todo.append(c); break
            else:
                if m[1] not in GEN|{'bink64.h'}: print('not found:',f,m[1])
    on={'CONFIG_BINK_DECODER','CONFIG_BINKAUDIO_DCT_DECODER','CONFIG_BINKAUDIO_RDFT_DECODER','CONFIG_BLOCKDSP','CONFIG_HPELDSP','CONFIG_SMALL_OFF','HAVE_ATOMICS_WIN32','HAVE_W32THREADS','HAVE_THREADS','HAVE_ALIGNED_MALLOC','HAVE_IO_H','HAVE_MALLOC_H','HAVE_WINDOWS_H','HAVE_FAST_UNALIGNED','HAVE_FAST_64BIT','HAVE_FAST_CLZ','HAVE_LOCAL_ALIGNED','HAVE_STRUCT_STAT','HAVE_INLINE_ASM_OFF','HAVE_STDINT_H','HAVE_DOS_PATHS','HAVE_LIBC_MSVCRT'}|{'HAVE_'+x.upper() for x in 'atan2f cbrt cbrtf copysign cosf erf exp2 exp2f expf hypot isfinite isinf isnan ldexpf llrint llrintf log2 log2f log10f lrint lrintf powf rint round roundf sinf trunc truncf'.split()}
    mac=sorted(set(re.findall(r'\b(?:HAVE|CONFIG|ARCH)_[A-Z0-9_]+\b',txt)))
    with open(B+'/glue/config.h','w',newline='\n') as h:
        h.write('/* written by build_bink64.py --take: plain C, no assembler, only the Bink decoders. Replaces what FFmpeg\'s configure makes. */\n#ifndef BINK64_CONFIG_H\n#define BINK64_CONFIG_H\n#define FFMPEG_CONFIGURATION "bink only"\n#define FFMPEG_LICENSE "LGPL version 2.1 or later"\n#define CC_IDENT "msvc"\n#define av_restrict __restrict\n#define EXTERN_PREFIX ""\n#define EXTERN_ASM\n#define SWS_MAX_FILTER_SIZE 256\n'+''.join('#define %s %d\n'%(m,m in on) for m in mac)+'#ifndef _WIN32\n#include "config_linux.h"\n#endif\n#endif\n')   # Linux (gcc): glue/config_linux.h changes the Windows answers
    open(B+'/glue/config_components.h','w').write('#include "config.h"\n'); os.makedirs(B+'/glue/libavutil',exist_ok=True); open(B+'/glue/libavutil/avconfig.h','w',newline='\n').write('#ifndef AVUTIL_AVCONFIG_H\n#define AVUTIL_AVCONFIG_H\n#define AV_HAVE_BIGENDIAN 0\n#define AV_HAVE_FAST_UNALIGNED 1\n#endif\n'); print(len(seen),'files')
C=[f for f in C if os.path.exists(B+'/ffmpeg/'+f)]
e=dict(l.rstrip('\n').split('=',1) for l in open(G+'/proto/env64.txt',errors='replace') if '=' in l); tool=lambda n: next(x+'\\'+n for x in e[next(k for k in e if k.upper()=='PATH')].split(';') if os.path.exists(x+'\\'+n))
FL='/nologo /c /O2 /MT /std:c11 /utf-8 /W1 /wd4005 /wd4244 /wd4267 /wd4305 /DHAVE_AV_CONFIG_H /D_USE_MATH_DEFINES /D_CRT_SECURE_NO_WARNINGS /DWIN32_LEAN_AND_MEAN /D_WIN32_WINNT=0x0A00 /Dinline=__inline'.split()+['/I'+B+'/glue','/I'+B+'/ffmpeg','/I'+B+'/ffmpeg/libavcodec','/I'+B+'/ffmpeg/compat/atomics/win32']
sys.path.insert(0,G+'/boot'); import run_lock
def cc(f):
    with run_lock.cl(): return cc_(f)
def cc_(f): o=O+'/'+os.path.basename(f)[:-2]+'.obj'; r=subprocess.run([tool('cl.exe'),*FL,f,'/Fo'+o],env=e,capture_output=True,text=True,errors='replace',creationflags=0x40); return f,o,r.returncode,r.stdout
objs=[]; bad=0
with F.ThreadPoolExecutor(1) as p:
    for f,o,rc,t in p.map(cc,[B+'/ffmpeg/'+f for f in C]+[B+'/glue/bink64.c']):
        objs.append(o)
        if rc: bad=1; print(f,'\n'.join([l for l in t.splitlines() if 'error' in l][:8]))
if bad: sys.exit(1)
r=subprocess.run([tool('link.exe'),'/nologo','/DLL','/OUT:'+B+'/bink64.dll','/IMPLIB:'+O+'/bink64.lib','/OPT:REF,ICF',*objs],env=e,capture_output=True,text=True,errors='replace',creationflags=0x40); print(r.stdout[-4000:]); sys.exit(r.returncode)
