bink64.dll - decoders for the game's films (Bink 1 video, Bink audio), as a library of its own.

ffmpeg/   unmodified files of FFmpeg 8.1 (ffmpeg-8.1.tar.xz, SHA-256 b072aed6871998cce9b36e7774033105ca29e33632be5b6347f3206898e0756a, https://ffmpeg.org/releases/).
          Used: libavcodec/bink.c, binkaudio.c, binkdsp.c and the few files they need. FFmpeg's demuxer is not used; our program reads the file itself.
glue/     our small interface (bink64.h, bink64.c) and the settings that replace FFmpeg's configure step.
COPYING.LGPLv2.1   the licence of both folders: GNU LGPL, version 2.1 or later.

This software uses code of FFmpeg (http://ffmpeg.org) licensed under the LGPLv2.1. Our program loads bink64.dll at run time; anyone may replace the DLL by an own build with the same functions (glue/bink64.h).
Build: python build_bink64.py (Visual C++, x64). A package that contains bink64.dll must also contain this folder (source, licence, this text).
