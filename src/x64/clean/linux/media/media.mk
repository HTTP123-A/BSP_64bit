# media.mk - plan P3/P4 (linux_p): the game's audio mixer and film decoder built for Linux. Paths from src/x64 (or a build folder with the same
# layout: imports/audio, imports/fsb.h, imports/films, clean/linux/media). Included by native_player/native.mk; alone:
#   make -f clean/linux/media/media.mk au_mix_test
# AU_O: imports/audio/au_engine.cpp (unchanged copy, see imports/live_engine.cpp) + miniaudio (C, its reverb node included), as boot.exe has them.
MED=clean/linux/media
AUD=imports/audio
AU_O=o/med_au_engine.o o/med_miniaudio.o
o/med_miniaudio.o: $(AUD)/miniaudio_impl.c $(AUD)/miniaudio.h
	@mkdir -p o
	gcc -O2 -g1 -fPIC -w -I$(AUD) -c $< -o $@
o/med_au_engine.o: $(AUD)/au_engine.cpp $(AUD)/au_engine.h $(AUD)/au_ipc.h imports/fsb.h
	@mkdir -p o
	g++ -std=c++20 -O2 -g1 -fPIC -w -Iimports -I$(AUD) -c $< -o $@
# au_mix_test: the fixed sound list with no device, mix hash vs the Windows golden (media_run.sh)
au_mix_test: $(MED)/au_mix_test.cpp $(AU_O)
	g++ -std=c++20 -O2 -g1 -pthread -Iimports -I$(AUD) -o $@ $(MED)/au_mix_test.cpp $(AU_O) -ldl -lm
# libbink64.so: the film decoders (bink64 = 15 unmodified FFmpeg 8.1 C files + glue/bink64.c, LGPL, kept a library of its own as on Windows);
# glue/config.h + glue/config_linux.h (pthreads, stdatomic.h, posix_memalign). Plain C, no assembler, as bink64.dll.
BK=imports/films/bink64
BK_C=libavcodec/bink.c libavcodec/binkaudio.c libavcodec/binkdsp.c libavcodec/blockdsp.c libavcodec/hpeldsp.c libavcodec/vlc.c libavcodec/wma_freqs.c libavutil/mem.c libavutil/tx.c libavutil/tx_float.c libavutil/mathematics.c libavutil/rational.c libavutil/intmath.c libavutil/reverse.c libavutil/log2_tab.c
BK_O=$(addprefix o/bk_,$(notdir $(BK_C:.c=.o))) o/bk_bink64.o
BK_FL=-O2 -g1 -fPIC -std=gnu11 -w -DHAVE_AV_CONFIG_H -D_GNU_SOURCE -D_USE_MATH_DEFINES -I$(BK)/glue -I$(BK)/ffmpeg -I$(BK)/ffmpeg/libavcodec
o/bk_%.o: $(BK)/ffmpeg/libavcodec/%.c $(BK)/glue/config.h $(BK)/glue/config_linux.h
	@mkdir -p o
	gcc $(BK_FL) -c $< -o $@
o/bk_%.o: $(BK)/ffmpeg/libavutil/%.c $(BK)/glue/config.h $(BK)/glue/config_linux.h
	@mkdir -p o
	gcc $(BK_FL) -c $< -o $@
o/bk_bink64.o: $(BK)/glue/bink64.c $(BK)/glue/bink64.h $(BK)/glue/config.h $(BK)/glue/config_linux.h
	@mkdir -p o
	gcc $(BK_FL) -c $< -o $@
libbink64.so: $(BK_O)
	gcc -shared -Wl,-soname,libbink64.so -Wl,--no-undefined -o $@ $(BK_O) -lm -pthread
# film_hash_test: the player of imports/films/film_play.h (bik_file.h, dlopen of libbink64.so, bik_rgb.h) against the Windows frame list (media_run.sh)
FILM_H=imports/films/film_play.h imports/films/bik_file.h imports/films/bik_rgb.h $(BK)/glue/bink64.h
film_hash_test: $(MED)/film_hash_test.cpp $(FILM_H) o/med_miniaudio.o libbink64.so
	g++ -std=c++20 -O2 -g1 -pthread -Iimports -o $@ $(MED)/film_hash_test.cpp o/med_miniaudio.o -ldl -lm
# plan L6: the import entry points of the sound and film shims (imports/imp_fmod.cpp, imports/imp_films.cpp, imports/audio/media_os.h) on the test
# runtime media_rt.cpp, driven like the exe calls them. imp.h and quit.h still include windows.h until the L1/L2 joins: the test build takes the
# Linux stub of clean/linux/native/inc and glue/ (two words). No game, no device, no window.
IMP_FL=-std=c++20 -O2 -g1 -pthread -w -include clean/linux/native/compat_gcc.h -include $(MED)/glue/media_glue.h -Iclean/linux/native/inc -I$(MED)/glue -I. -Iruntime -Iimports -I$(AUD)
IMP_H=$(MED)/media_rt.h $(AUD)/media_os.h imports/imp.h imports/live.h runtime/guest.h runtime/quit.h
IMP_O=o/imp_rt.o o/imp_fmod.o o/imp_films.o
o/imp_rt.o: $(MED)/media_rt.cpp $(IMP_H)
	@mkdir -p o
	g++ $(IMP_FL) -c $< -o $@
o/imp_fmod.o: imports/imp_fmod.cpp imports/fmod_events.h imports/fmod_abi.h imports/fsb.h $(AUD)/au_engine.h $(IMP_H)
	@mkdir -p o
	g++ $(IMP_FL) -c $< -o $@
o/imp_films.o: imports/imp_films.cpp $(FILM_H) $(IMP_H)
	@mkdir -p o
	g++ $(IMP_FL) -c $< -o $@
imp_fmod_test: $(MED)/imp_fmod_test.cpp $(IMP_O) $(AU_O)
	g++ $(IMP_FL) -o $@ $< $(IMP_O) $(AU_O) -ldl -lm
imp_film_test: $(MED)/imp_film_test.cpp $(IMP_O) $(AU_O) libbink64.so
	g++ $(IMP_FL) -o $@ $< $(IMP_O) $(AU_O) -ldl -lm
