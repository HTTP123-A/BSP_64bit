# linux.mk: own/ai, own/shared and their tests under g++; the translated exe and the oracle come ready from ../fn_ora. make -f tests/ai/linux.mk
A=../fn_ora
F=-DK3_VIA_DISPATCHER -std=c++20 -I$(A)/rt -I$(A)/rt_gcc -I$(A) -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie -O2 -g1
P=-include $(A)/rt_gcc/pre_gcc.h -include pre_x64.h -I.
S=$(filter-out own/shared/k3_direct.cpp own/ai/tactics.cpp,$(wildcard own/shared/*.cpp own/ai/*.cpp)) entry.cpp   # k3_direct.cpp: the K3 table needs the build's adapters; tactics.cpp wraps through wrap_fn (linux/left_out.txt; its rules: tests/tactics)
T=tests/writer/harness.cpp $(wildcard tests/ai/*.cpp)
B=o/j_rt.o o/j_world.o o/j_uc.o o/j_cmp.o
L=g++ -no-pie -Wl,-Ttext-segment=0x70000000
W=-Wl,--whole-archive $(A)/o/core.a -Wl,--no-whole-archive -ldl -lpthread
ob=$(patsubst %.cpp,o/%.o,$(subst /,_,$(1)))
all: o/ora o/test
o/ora: $(call ob,$(S)) $(B) o/j_batch.o o/k3_exe.o
	$(L) -o $@ $^ $(W)
o/test: $(call ob,$(S) $(T)) $(B) o/k3_exe.o
	$(L) -o $@ $^ $(W)
# K3 direct calls (own/shared/k3_direct.h) whose target has no C++ here: through the dispatcher, so the stubs of a test answer (linux_sim.mk: straight to the translated exe), as in linux/linux_sim.mk; the call counter is off
o/k3_exe.cpp: $(call ob,$(S) $(T))
	{ echo 'namespace x32 { struct Cpu; void call(Cpu& c, unsigned va); bool k3_counting = false; void k3_count(unsigned) {} }'; \
	  nm $^ | awk '$$1 == "U" && $$2 ~ /^k3_00[0-9A-F]+$$/ { u[$$2] = 1 } $$2 ~ /^[TtWV]$$/ && $$3 ~ /^k3_00[0-9A-F]+$$/ { d[$$3] = 1 } \
	    END { for (k in u) if (!(k in d)) printf "extern \"C\" void %s(x32::Cpu& c) { x32::call(c, 0x%s); }\n", k, substr(k, 6) }' | sort; } > $@
o/k3_exe.o: o/k3_exe.cpp
	g++ -std=c++17 -O2 -c $< -o $@
o/j_%.o: judge/%.cpp judge/int.h
	g++ $(F) -c $< -o $@
define rule
$(call ob,$(1)): $(1) $(wildcard own/shared/*.h own/shared/*.inc own/hot.h tests/writer/*.h) $(if $(findstring shared,$(1)),,$(wildcard own/ai/*.h tests/ai/*.h))
	g++ $(F) $(P) -c $(1) -o $$@
endef
$(foreach f,$(S) $(T),$(eval $(call rule,$(f))))
