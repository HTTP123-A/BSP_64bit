# linux_sim.mk - builds the Linux test host on Ubuntu (g++ 13, run by linux_sim.sh in ~/bsp_ci/agents/linuxhost):
#   sim : bsp_linux_sim = our own files (linux_sources.txt, compiled as for every Linux test of clean/) + the translated exe of the oracle (R) + Lua 5.1.5
#   msl_step : the Lua system stage = MOD\native\test\msl\step\step_diff.cpp on src/shared/msl_*.h (the headers of the Windows DLL) with the real Lua 5.1.5
R?=../fn_ora
CORE?=o/core.a
# Lua 5.1.5 as the game builds it: nested [[ ]] in a long comment are counted (vehicleclasses.lua nests them), so LUA_COMPAT_LSTR 2 (linux_sim.sh makes ./lua51)
LUA?=lua51
# our own sources compile as for the native port (16.12): plain g++, no -fpermissive, the MSVC words only in clean/linux/native/compat_gcc.h + inc/intrin.h
# (the oracle's rt_gcc stays on the path after them, for its own headers)
F=-std=c++20 -Iclean/linux/native/inc -I$(R)/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-pie -DBSP_ORACLE_RUNTIME -include clean/linux/native/compat_gcc.h -include clean/pre_x64.h -Iclean -Iclean/lua/lua_cpp -Iclean/lua/gui -Iclean/lua
S=$(shell cat linux_sources.txt)
O=$(patsubst %.cpp,o/%.o,$(subst /,_,$(S)))
all: sim msl_step r4null bspserver
# bspserver: the headless game server of the Ubuntu port = this program in its serve mode (./bspserver serve; SNAP=, SERVE_FRAMES=, SERVE_OUT=)
bspserver: sim
	ln -f sim bspserver
# K3 direct calls (own/shared/k3_direct.h) whose target has no C++ here: the translated exe function (generated from what the objects lack)
o/k3_exe.cpp: $(O) linux_sources.txt
	{ echo 'namespace x32 { struct Cpu; using Fn = void (*)(Cpu&); Fn core_fn(unsigned va); }'; \
	  nm $(O) | awk '$$1 == "U" && $$2 ~ /^k3_00[0-9A-F]+$$/ { u[$$2] = 1 } $$2 ~ /^[TtWV]$$/ && $$3 ~ /^k3_00[0-9A-F]+$$/ { d[$$3] = 1 } \
	    END { for (k in u) if (!(k in d)) printf "extern \"C\" void %s(x32::Cpu& c) { x32::core_fn(0x%s)(c); }\n", k, substr(k, 6) }' | sort; } > $@
o/k3_exe.o: o/k3_exe.cpp
	g++ -std=c++17 -O2 -c $< -o $@
sim: $(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o $(LUA)/liblua.a
	cd $(R) && g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o ../$(notdir $(CURDIR))/sim -Wl,--wrap=_ZN3x326hookedERNS_3CpuEjPFvS1_E $(addprefix ../$(notdir $(CURDIR))/,$(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o) o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive $(CORE) -Wl,--no-whole-archive $(abspath $(LUA))/liblua.a -ldl
# sim_static: one file for the other Ubuntu machines (pctest: Ubuntu 22.04, glibc 2.35, gcc 11 cannot link the gcc 13 oracle objects)
sim_static: $(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o $(LUA)/liblua.a
	cd $(R) && g++ -static -no-pie -Wl,-Ttext-segment=0x70000000 -o ../$(notdir $(CURDIR))/sim_static -Wl,--wrap=_ZN3x326hookedERNS_3CpuEjPFvS1_E $(addprefix ../$(notdir $(CURDIR))/,$(O) o/k3_exe.o o/host_assets.o o/host_mmod.o o/host_hull.o) o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive $(CORE) -Wl,--no-whole-archive $(abspath $(LUA))/liblua.a -ldl
o/host_assets.o: clean/linux/assets.cpp clean/linux/assets.h
	@mkdir -p o
	g++ -std=c++20 -O2 -g1 -I$(LUA) -c $< -o $@
# the model reader of the tree (vendor/bsp_src/src/modules/mmod, plain C++17) and the hull lines on it: host side, no guest memory
o/host_mmod.o: mmod/mmod.cpp mmod/mmod.h
	@mkdir -p o
	g++ -std=c++20 -O2 -g1 -Immod -c $< -o $@
o/host_hull.o: clean/linux/hull_lines.cpp clean/linux/hull_lines.h mmod/mmod.h
	@mkdir -p o
	g++ -std=c++20 -O2 -g1 -Immod -c $< -o $@
msl_step: msl/step_diff.cpp shared/msl_step.h $(LUA)/liblua.a
	g++ -std=c++17 -O2 -DLUA51 -Ishared -o $@ msl/step_diff.cpp $(LUA)/liblua.a -lm -ldl
define rule
o/$(subst /,_,$(1:.cpp=.o)): clean/$(1)
	@mkdir -p o
	g++ $$(F) -O2 -g1 -MMD -c $$< -o $$@
endef
$(foreach s,$(S),$(eval $(call rule,$(s))))
-include $(wildcard o/*.d)

# the null renderer (r4null.cpp): plain C++17 on the record headers of src/shared, nothing of the game
r4null: clean/linux/r4null.cpp shared/r4_ipc.h shared/r7_ipc.h
	g++ -std=c++17 -O2 -g1 -Ishared -o $@ $<
r4null_static: clean/linux/r4null.cpp shared/r4_ipc.h shared/r7_ipc.h
	g++ -std=c++17 -O2 -static -Ishared -o $@ $<
