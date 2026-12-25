# rows.mk - plan L1 (big, <build folder>/rows): the player's C++ rows for the Linux boot. The same units and per-unit flags as the Linux host's
# player build (linux_sources.txt, player_units.mk of linux_sim.sh LH_EXTRA=player, whose staged tree rows_run.sh links in here), but
# against boot.exe's own runtime headers (runtime/guest.h, not the oracle's), with thread_local globals (no BSP_ORACLE_RUNTIME) and
# -fnon-call-exceptions. Output: rows.a + o/k3_exe.o.
F=-std=c++20 -O2 -g0 $(CHECKED) -DBSP_LINUX_BOOT -Iclean/linux/native/inc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-pie -fnon-call-exceptions -pthread -include clean/linux/native/compat_gcc.h -include clean/pre_x64.h -Iclean -Iclean/lua/lua_cpp -Iclean/lua/gui -Iclean/lua -Iclean/gen_src -Iclean/gen_src/modules/render_core -Iclean/gen_src/modules/ocean/include -idirafter o/inc
# CHECKED: the test flavour of the owner memory and the cut addresses (own/shared/handles.h, own/hot.h, low32.h). Only in the sanitizer build: until 24.12
# the player's rows had it, too (one mmap per block: 42 us instead of 0.24 us for a vector that grows to 20; Windows' boot.exe never had it).
# The same line is in boot.mk (main_linux.cpp uses handles.h); tools/checks/lx_parity.py checks that the player's build has no test flavour
CHECKED=$(if $(strip $(SAN)),-DBSP_CHECK_ADDRESSES -DBSP_LISTS_MOVE)
F+=$(SAN)   # memguard asan_build.sh: SAN=-fsanitize=address,undefined ... (empty in every other build)
$(shell mkdir -p o/inc && touch o/inc/share.h)   # <share.h> of MSVC: Linux has no share modes (compat_gcc.h has _SH_DENYNO)
# the Linux test host's own units are not the player's: its serve loop, snapshot loader and oracle harness (they need the oracle runtime)
HOST_ONLY=linux/bsp_linux_sim.cpp linux/host_left_out.cpp linux/snapshot.cpp tests/writer/harness.cpp
# what boot.exe has and the host does not: the row registry of the wraps (entry.cpp; the host has the oracle's). ultra_x64.cpp is in the host list
# already. time_calls.cpp (an instrument, off without its boot\*.txt) is a no-op here: rows_weak.cpp
# + the units that wrap a game function through wrap_fn (left_out.txt: the oracle runtime of the host has none; boot.exe's runtime has it). As in boot.exe:
# their *_install() runs from replace_install; a unit that does not compile here falls back to rows_weak.cpp's no-op (the FAIL line in rows_make.log names it)
BOOT_EXTRA=entry.cpp own/fx/ship_wake.cpp own/fx/birds.cpp own/fx/flags.cpp own/weapons/torpedo_sight.cpp own/menu/hud_readouts.cpp own/weapons/missiles/missile_map.cpp own/weapons/missiles/aam_lock.cpp \
           own/planes/airgroup.cpp own/menu/airgroup_panel.cpp own/menu/screenshot_key.cpp   # L20.10: B20.x carrier air groups (wrap_fn, left_out.txt of the host)
S=$(filter-out $(HOST_ONLY),$(shell cat linux_sources.txt)) $(BOOT_EXTRA)
O=$(patsubst %.cpp,o/%.o,$(subst /,_,$(S)))
# + clean/replace.cpp (replace_install: replace.ini, the rows on) and o/k3_exe.o (K3 direct calls whose target has no C++ here: the translation)
RX=o/clean_replace.o o/boot_engine_log.o
BOOT_EXTRA+=count_calls.cpp   # guestrep1: boot/count_calls.txt -> boot/calls.txt in the run folder, as on Windows (tools/retire: which translated functions a Linux flight runs)
BOOT_EXTRA+=own/menu/support_double_click.cpp   # loadoutui: a left double click in the Support Manager = Enter (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=own/menu/loadout_line.cpp   # loadoutui: the line that says what is in the weapon set under the cursor (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=draw_calls.cpp   # guestrep1: the renderer's functions that run for every draw, straight to the d3d9 facade; until then Linux ran their translation (15 % of a battle's work)
BOOT_EXTRA+=own/weapons/bomb_sight.cpp   # altitude1: the bomb sight (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=own/weapons/aa/aa_layers.cpp   # altitude2: AA by layers (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=own/planes/ceilings.cpp   # altitude2: the heights of the plane's class (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=own/ai/bomb_dodge.cpp own/weapons/bomb_drop.cpp   # altitude2: bomb spread by height, ships dodge bombs (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=own/menu/aids/aa_aids.cpp   # max_altitude2: help at the AA guns (wrap_fn, left_out.txt of the host)
BOOT_EXTRA+=own/ai/tactics.cpp   # aitactics: fleet tactics (wrap_fn, left_out.txt of the host); S= and O= above expand late (=), so they see it
BOOT_EXTRA+=own/script/time_compression.cpp   # SetTimeCompression of the scripts (wrap_fn, left_out.txt of the host)
o/boot_engine_log.o: boot/engine_log.cpp
	g++ $(F) -MMD -MP -c $< -o $@
o/clean_replace.o: clean/replace.cpp
	g++ $(F) -MMD -MP -c $< -o $@
rows.a: $(O) $(RX) o/k3_exe.o
	rm -f $@; $(file >o/ar.lst,$(wildcard $(O)) $(RX)) xargs ar qc $@ < o/ar.lst; ranlib $@
o/k3_exe.cpp: $(O)
	$(file >o/nm.lst,$(wildcard $(O)))
	{ echo 'namespace x32 { struct Cpu; using Fn = void (*)(Cpu&); Fn core_fn(unsigned va); }'; \
	  xargs nm < o/nm.lst | awk '$$1 == "U" && $$2 ~ /^k3a?_00[0-9A-F]+$$/ { u[$$2] = 1 } $$2 ~ /^[TtWVDdRrBb]$$/ && $$3 ~ /^k3a?_00[0-9A-F]+$$/ { d[$$3] = 1 } \
	    END { for (k in u) if (!(k in d)) { if (k ~ /^k3a_/) printf "static void x_%s(x32::Cpu& c) { x32::core_fn(0x%s)(c); } extern \"C\" const x32::Fn %s = x_%s;\n", k, substr(k, 7), k, k; \
	                                       else printf "extern \"C\" void %s(x32::Cpu& c) { x32::core_fn(0x%s)(c); }\n", k, substr(k, 6) } }' | sort; } > $@
o/k3_exe.o: o/k3_exe.cpp
	g++ -std=c++17 -O2 -c $< -o $@
define rule
o/$(subst /,_,$(1:.cpp=.o)): clean/$(1)
	@mkdir -p o
	g++ $$(F) -MMD -MP -c $$< -o $$@ 2> $$@.err || { echo "FAIL $$<"; head -3 $$@.err; true; }
endef
$(foreach s,$(S),$(eval $(call rule,$(s))))
-include player_units.mk
# draw_calls.cpp talks to the d3d9 facade, so it is compiled like the facade (d3d9/linux/build_l4.sh: DXVK's windows.h / d3d9.h and d3d9_posix.h, both in ../l4), with the code flags of the rows
DXVK?=/mnt/bspfast/bsp_native/dxvk-native
L4?=../l4/x64
o/draw_calls.o: F=-std=c++20 -O2 -g0 $(CHECKED) -DBSP_LINUX_BOOT -DNOMINMAX -w -fpermissive -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-pie -fnon-call-exceptions -pthread \
  -include $(L4)/d3d9/linux/d3d9_posix.h -include clean/own/exe/addresses.h -I$(L4)/renderer/linux -I$(DXVK)/include/dxvk -Iclean -Ishared -I. $(SAN)
o/own_generated_ships_xships845c10m_01.o: F += -fno-tree-vectorize
o/gen_src_dll_features_fast_guns.o: F += -fpermissive
# L20.11: header dependencies (-MMD -MP): a header-only change (f28f97867 lua_types.h / lua_fields.h) rebuilds the rows that include it;
# without them make kept the old objects and rows.a stayed the same (rows_a hash unchanged): stale code shipped silently
-include $(wildcard o/*.d)
# an object made before the .d files (no o/x.d beside it) is made again once, so no old object stays without its dependencies
$(foreach o,$(wildcard o/*.o),$(if $(wildcard $(o:.o=.d)),,$(eval $(o): FORCE_NO_DEPS)))
.PHONY: FORCE_NO_DEPS
FORCE_NO_DEPS:
