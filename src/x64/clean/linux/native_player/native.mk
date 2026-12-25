# native.mk - bsp_native, the native Linux player (first part, linux_native 21.12): the Linux host's objects (linux_sim.mk, same build folder,
# same $(O)) + native_player.cpp + render_vulkan.cpp. SDL2 and Vulkan are loaded at run time (dlopen), so only the Vulkan headers are needed here
# (big: /usr/include/vulkan). Run by native_run.sh after linux_sim.sh has built the host:
#   make -f clean/linux/native_player/native.mk R=../fn_ora CORE=<core.a> bsp_native
include linux_sim.mk
NP=clean/linux/native_player
# media.mk: the game's audio mixer (au_engine + miniaudio, plan P3: linked into bsp_native now, called from the boot in B1) and the film
# decoder libbink64.so (P4: built next to bsp_native by native_run.sh, loaded at run time by imports/films/film_play.h as bink64.dll on Windows)
include clean/linux/media/media.mk
# the game's log calls (0x4254B0): a row of the game, so it links only where the row list (Rep) is, not in np_alone and input_test
ENG_O=o/np_engine_log.o
o/np_engine_log.o: boot/engine_log.cpp
	@mkdir -p o
	g++ $(F) -O2 -g1 -MMD -c $< -o $@
NPO=o/np_native_player.o o/np_render_vulkan.o o/np_native_input.o
o/np_%.o: $(NP)/%.cpp $(NP)/native.h $(NP)/native_input.h
	@mkdir -p o
	g++ -std=c++20 -O2 -g1 -Wall -Wno-unused-variable -pthread -I$(NP) -c $< -o $@
bsp_native: $(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o $(LUA)/liblua.a $(NPO) $(ENG_O) $(AU_O)
	$(file >o/link_native.rsp,$(addprefix ../$(notdir $(CURDIR))/,$(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o $(NPO) $(ENG_O) $(AU_O)))
	cd $(R) && g++ -no-pie -pthread -Wl,-Ttext-segment=0x70000000 -o ../$(notdir $(CURDIR))/bsp_native -Wl,--wrap=_ZN3x326hookedERNS_3CpuEjPFvS1_E @../$(notdir $(CURDIR))/o/link_native.rsp o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive $(CORE) -Wl,--no-whole-archive $(abspath $(LUA))/liblua.a -ldl
# the platform and renderer alone, without the game (seconds to build): ./np_alone runs the same boot and shows N made-up frames
np_alone: $(NPO) $(NP)/alone.cpp
	g++ -std=c++20 -O2 -g1 -pthread -o $@ $(NP)/alone.cpp $(NPO) -ldl
# bsp_native_a40: the same program for a40 (Ubuntu 22.04, glibc 2.35): libstdc++/libgcc static, the glibc 2.38 symbols mapped back
# (glibc_compat.cpp), debug info stripped (a40's /E is nearly full). native_run_a40.sh checks that no GLIBC_2.36+ symbol is left.
o/np_glibc_compat.o: $(NP)/glibc_compat.cpp
	@mkdir -p o
	g++ -std=c++20 -O2 -fno-builtin -c $< -o $@
bsp_native_a40: $(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o $(LUA)/liblua.a $(NPO) $(ENG_O) $(AU_O) o/np_glibc_compat.o
	$(file >o/link_native_a40.rsp,$(addprefix ../$(notdir $(CURDIR))/,$(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o $(NPO) $(ENG_O) $(AU_O) o/np_glibc_compat.o))
	cd $(R) && g++ -no-pie -pthread -static-libstdc++ -static-libgcc -s -Wl,-Ttext-segment=0x70000000 -o ../$(notdir $(CURDIR))/bsp_native_a40 -Wl,--wrap=_ZN3x326hookedERNS_3CpuEjPFvS1_E @../$(notdir $(CURDIR))/o/link_native_a40.rsp o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive $(CORE) -Wl,--no-whole-archive $(abspath $(LUA))/liblua.a -ldl
# posix_k32_test: unit test of linux/posix_k32.h (plan P1; no guest, no oracle): ./posix_k32_test, and POSIX_K32_PLANT=cs_noop ./posix_k32_test --expect-fail
posix_k32_test: $(NP)/posix_k32_test.cpp clean/linux/posix_k32.h
	g++ -std=c++20 -O2 -g1 -Wall -pthread -o $@ $<
# input_test: plan P2, SDL2 events -> DirectInput / XInput answers through the player's platform (xvfb-run -a -n 200 ./input_test; NATIVE_INPUT_PLANT=key ... --expect-fail)
# L5: the window / message / grab layer (imports/linux/user_sdl.cpp) is part of the test; native_player.cpp is not (the test makes its own window)
o/np_user_sdl.o: imports/linux/user_sdl.cpp imports/linux/user_sdl.h imports/linux/x11_desk.h $(NP)/native_input.h
	@mkdir -p o
	g++ -std=c++20 -O2 -g1 -Wall -Wno-unused-variable -pthread -I$(NP) -c $< -o $@
input_test: o/np_native_input.o o/np_user_sdl.o $(NP)/input_test.cpp $(NP)/dik.tsv $(NP)/input_keys.tsv
	g++ -std=c++20 -O2 -g1 -Wall -Wno-unused-variable -pthread -Iimports/linux -o $@ $(NP)/input_test.cpp o/np_native_input.o o/np_user_sdl.o -ldl
