# boot.mk - the Linux boot (plan L1, docs/proposals/linux_native_plan.md): boot.exe's own runtime (runtime/, eh/) built with g++ through
# clean/linux/boot/inc (windows.h = the Win32 subset of the runtime in POSIX calls). Run from src/x64 (or a staged copy of it):
#   make -f clean/linux/boot/boot.mk rt_test
B=clean/linux/boot
F=-std=c++20 -O2 -g1 -Wall -Wno-unused-variable -Wno-unused-function -Wno-unused-label -pthread -fwrapv -fno-strict-aliasing -include clean/linux/native/compat_gcc.h -I$(B)/inc -Iruntime $(SAN)
RT_H=runtime/guest.h runtime/x32lift.h $(B)/inc/windows.h $(B)/inc/intrin.h
o/boot_%.o: runtime/%.cpp $(RT_H)
	@mkdir -p o
	g++ $(F) -MMD -MP -c $< -o $@
# rt_test: runtime/mem.cpp (guest memory below 4 GB) unchanged, with its test (./rt_test; ./rt_test low; BOOT_RT_PLANT=blind ./rt_test --expect-fail)
rt_test: o/boot_mem.o $(B)/rt_test.cpp $(RT_H)
	g++ $(F) -o $@ $(B)/rt_test.cpp o/boot_mem.o
# vk_probe: where the Vulkan driver maps below 4 GB, and Vulkan after the guest's reservation (vk_run.sh). vk_probe_a40: the same for a40's
# glibc 2.35 (static libstdc++/libgcc, glibc_compat.cpp of the native player)
vk_probe: o/boot_mem.o $(B)/vk_probe.cpp $(RT_H)
	g++ $(F) -o $@ $(B)/vk_probe.cpp o/boot_mem.o -ldl
vk_probe_a40: o/boot_mem.o $(B)/vk_probe.cpp $(RT_H) clean/linux/native_player/glibc_compat.cpp
	g++ -std=c++20 -O2 -fno-builtin -c clean/linux/native_player/glibc_compat.cpp -o o/boot_glibc_compat.o
	g++ $(F) -static-libstdc++ -static-libgcc -o $@ $(B)/vk_probe.cpp o/boot_mem.o o/boot_glibc_compat.o -ldl
# boot_probe: the runtime + the translation (CORE=<core.a built from game_core/gen with g++>), linked at 0x70000000 like the Linux host
BOOT_RT=o/boot_rt.o o/boot_mem.o o/boot_home.o o/boot_hostfn.o o/boot_quit_linux.o o/boot_x87_linux.o o/boot_lowstack_linux.o o/boot_space_linux.o
o/boot_%.o: $(B)/%.cpp $(RT_H) runtime/quit.h clean/lowstack.h
	@mkdir -p o
	g++ $(F) -MMD -MP -c $< -o $@
o/boot_input_script_linux.o: $(B)/player_steps.h
o/boot_%.o: $(B)/%.S
	@mkdir -p o
	g++ -MMD -MP -c $< -o $@
TEXT?=0x70000000   # memguard asan_build.sh: the ASan program lies lower (the sanitizer's shadow begins at 0x7FFF8000)
BOOT_LINK=-no-pie -pthread -Wl,-Ttext-segment=$(TEXT) -Wl,--section-start=.kuser_page=0x7FFE0000
# .kuser_page: the clock page of main_linux.cpp, checked by kuser_page_check.py
boot_probe: $(BOOT_RT) $(B)/boot_probe.cpp $(CORE)
	rm -f boot_probe_undefined.txt; g++ $(F) $(BOOT_LINK) -o $@ $(B)/boot_probe.cpp $(BOOT_RT) -Wl,--start-group $(CORE) -Wl,--end-group -ldl 2> boot_probe_link.log || { grep -o "undefined reference to \`[^']*'" boot_probe_link.log | sort | uniq -c | sort -rn > boot_probe_undefined.txt; wc -l < boot_probe_undefined.txt; exit 1; }
# clean/jobs.cpp: the helper threads of jobs.h, the same file as on Windows (until 24.12 a stand-in without helpers was linked here)
o/boot_jobs.o: clean/jobs.cpp clean/jobs.h clean/perf_threads.h clean/own/shared/os_sync.h
	@mkdir -p o
	g++ $(F) -MMD -MP -c $< -o $@
# eh_test: guest threads, TLS, SEH on Linux (eh/eh.cpp + eh/tls.cpp + threads_linux, seh_linux, kobj), -fnon-call-exceptions where faults are thrown through
EH_O=o/eh_eh.o o/eh_tls.o o/boot_threads_linux.o o/boot_seh_linux.o o/boot_kobj.o
o/eh_%.o: eh/%.cpp eh/eh.h $(RT_H)
	@mkdir -p o
	g++ $(F) -fnon-call-exceptions -MMD -MP -c $< -o $@
o/boot_seh_linux.o: $(B)/seh_linux.cpp eh/eh.h $(RT_H)
	@mkdir -p o
	g++ $(F) -fnon-call-exceptions -MMD -MP -c $< -o $@
eh_test: $(BOOT_RT) $(EH_O) $(B)/eh_test.cpp $(B)/kobj.h $(CORE)
	g++ $(F) -fnon-call-exceptions $(BOOT_LINK) -o $@ $(B)/eh_test.cpp $(BOOT_RT) $(EH_O) -Wl,--start-group $(CORE) -Wl,--end-group -ldl
# ---- M1 join (linux_m1): the Linux imports in bsp_boot. L2: kernel32 & co. (imports/imp_kernel32.cpp, imp_system.cpp, imp_xlive.cpp,
# xlive_offline.cpp, imports/linux/k32_posix.cpp on kobj). L3: files, paths (imp_kernel32_file.cpp, linux/file_posix.cpp, runtime/paths.cpp).
# IMP_O grows with each lane (L5 user32/input, L6 fmod/films, L4 d3d9).
IMP_H=imports/audio/media_os.h imports/live.h imports/linux/user_sdl.h imports/linux/x11_desk.h imports/imp.h imports/linux/k32_posix.h $(B)/kobj.h runtime/quit.h $(RT_H)
IMP_O?=o/imp_imp_kernel32.o o/imp_imp_system.o o/imp_imp_xlive.o o/imp_xlive_offline.o o/imp_k32_posix.o o/imp_imp_kernel32_file.o o/imp_file_posix.o o/boot_paths.o \
  o/imp_imp_user32.o o/imp_imp_input.o o/imp_user_sdl.o o/np_native_input.o o/boot_live_linux.o o/boot_jobs.o \
  o/imp_imp_fmod.o o/imp_imp_films.o o/imp_live_engine.o o/imp_live_miniaudio.o o/imp_picker.o   # picker: the profile screen (imp_xlive.cpp)
o/np_%.o: clean/linux/native_player/%.cpp clean/linux/native_player/native_input.h
	@mkdir -p o
	g++ $(F) -MMD -MP -c $< -o $@
o/imp_%.o: imports/%.cpp $(IMP_H)
	@mkdir -p o
	g++ $(F) -fnon-call-exceptions -Iclean/linux/native_player -Iimports -Iimports/audio -MMD -MP -c $< -o $@
o/imp_%.o: imports/linux/%.cpp $(IMP_H)
	@mkdir -p o
	g++ $(F) -fnon-call-exceptions -Iclean/linux/native_player -Iimports -Iimports/audio -MMD -MP -c $< -o $@
# bsp_boot: clean/linux/boot/main_linux.cpp + boot/hooks.cpp + patches/check.cpp + the runtime + eh + the translation: runs the exe's entry point
o/bootm_%.o: boot/%.cpp $(RT_H) eh/eh.h
	@mkdir -p o
	g++ $(F) -fnon-call-exceptions -Ipatches -MMD -MP -c $< -o $@
o/patches_check.o: patches/check.cpp patches/image_id.h patches/image_sites.inc $(RT_H)
	@mkdir -p o
	g++ $(F) -Ipatches -include windows.h -MMD -MP -c $< -o $@
o/bootm_main_linux.o: $(B)/main_linux.cpp $(RT_H) eh/eh.h
	@mkdir -p o
	g++ $(F) -fnon-call-exceptions -MMD -MP -c $< -o $@
bsp_boot: $(BOOT_RT) $(EH_O) o/bootm_main_linux.o o/bootm_hooks.o o/patches_check.o $(IMP_O) $(CORE)
	g++ $(F) $(BOOT_LINK) -o $@ o/bootm_main_linux.o o/bootm_hooks.o o/patches_check.o $(IMP_O) $(BOOT_RT) $(EH_O) -Wl,--start-group $(CORE) -Wl,--end-group -ldl 2> boot_link.log || { grep -o "undefined reference to \`[^']*'" boot_link.log | sort | uniq -c | sort -rn > boot_undefined.txt; grep -m5 "multiple definition" boot_link.log; wc -l < boot_undefined.txt; head -40 boot_undefined.txt; exit 1; }
	python3 -I $(B)/kuser_page_check.py $@ || { rm -f $@; exit 1; }
# bsp_boot_rows: bsp_boot + the player's C++ rows (ROWS=<rows folder>: rows.a + o/k3_exe.o of rows.mk), replace_install as boot.exe does it
ROWS?=../rows
CHECKED=$(if $(strip $(SAN)),-DBSP_CHECK_ADDRESSES)   # as rows.mk: handles.h must be the same in every object of the program
o/bootm_main_linux_rows.o: $(B)/main_linux.cpp $(RT_H) eh/eh.h
	@mkdir -p o
	g++ $(F) $(CHECKED) -fnon-call-exceptions -DBOOT_ROWS -MMD -MP -c $< -o $@
# D9_O: the d3d9 facade (L4) built by d3d9/linux/build_l4.sh with DXVK-native's headers (o/d3d9/*.o + win_shim_impl.o); no r4 lib = the ring runs without a renderer (null)
D9_O?=
# R4_O / R4_LIBS (M2): the DX11 renderer linked in (r4core.o as BSP_R4_LIB, ocean modules, r4api_linux.o with the plain r4_ names) and DXVK-native (m2_build.sh)
R4_O?=
R4_LIBS?=
# TEST_O (linux_m5, M5/M6): the test driver linked in (clean/linux/boot/test_linux.cpp + test/autostart.cpp), started only by G64_TEST
TEST_O?=
o/test_%.o: test/%.cpp test/test_api.h $(RT_H) $(B)/test_compat.h
	@mkdir -p o
	g++ $(F) -include $(B)/test_compat.h -MMD -MP -c $< -o $@
bsp_boot_rows: $(TEST_O) $(BOOT_RT) $(EH_O) $(IMP_O) $(D9_O) $(R4_O) o/bootm_main_linux_rows.o o/bootm_hooks.o o/patches_check.o o/boot_rows_weak.o $(CORE) $(ROWS)/rows.a
	g++ $(F) $(BOOT_LINK) -o $@ o/bootm_main_linux_rows.o o/boot_rows_weak.o $(TEST_O) $(IMP_O) $(D9_O) $(R4_O) o/bootm_hooks.o o/patches_check.o $(BOOT_RT) $(EH_O) -Wl,--whole-archive $(ROWS)/rows.a -Wl,--no-whole-archive $(ROWS)/o/k3_exe.o -Wl,--start-group $(CORE) -Wl,--end-group $(R4_LIBS) -ldl -lpthread 2> rows_link.log || { grep -o "undefined reference to \`[^']*'" rows_link.log | sort | uniq -c | sort -rn > rows_undefined.txt; grep -c "multiple definition" rows_link.log; wc -l < rows_undefined.txt; exit 1; }
	python3 -I $(B)/kuser_page_check.py $@ || { rm -f $@; exit 1; }
# L20.11: header dependencies (-MMD -MP), as rows.mk
-include $(wildcard o/*.d)
# an object made before the .d files (no o/x.d beside it) is made again once, so no old object stays without its dependencies
$(foreach o,$(wildcard o/*.o),$(if $(wildcard $(o:.o=.d)),,$(eval $(o): FORCE_NO_DEPS)))
.PHONY: FORCE_NO_DEPS
FORCE_NO_DEPS:
