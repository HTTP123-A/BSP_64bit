# effects.mk - used by ub.sh on the Ubuntu machine: our C++ and the tests, linked with the translated exe of fn_ora
R=../fn_ora
F=-DK3_VIA_DISPATCHER -std=c++20 -I$(R)/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fpermissive -fno-pie -include std_first.h -include $(R)/bodies/pre_gcc.h -include clean/pre_x64.h -Iclean
S=$(shell cat linux_sources.txt)
O=$(patsubst %.cpp,o/%.o,$(subst /,_,$(S)))
t: $(O) o/k3_exe.o
	cd $(R) && g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o ../fn_effects/t $(addprefix ../fn_effects/,$(O) o/k3_exe.o) o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive o/core.a -Wl,--no-whole-archive -ldl
# K3 direct calls (own/shared/k3_direct.h) whose target has no C++ here: through the dispatcher, so the stubs of a test answer (linux_sim.mk: straight to the translated exe), as in clean/linux/linux_sim.mk; the call counter is off
o/k3_exe.cpp: $(O)
	{ echo 'namespace x32 { struct Cpu; void call(Cpu& c, unsigned va); bool k3_counting = false; void k3_count(unsigned) {} }'; \
	  nm $(O) | awk '$$1 == "U" && $$2 ~ /^k3_00[0-9A-F]+$$/ { u[$$2] = 1 } $$2 ~ /^[TtWV]$$/ && $$3 ~ /^k3_00[0-9A-F]+$$/ { d[$$3] = 1 } \
	    END { for (k in u) if (!(k in d)) printf "extern \"C\" void %s(x32::Cpu& c) { x32::call(c, 0x%s); }\n", k, substr(k, 6) }' | sort; } > $@
o/k3_exe.o: o/k3_exe.cpp
	g++ -std=c++17 -O2 -c $< -o $@
define rule
o/$(subst /,_,$(1:.cpp=.o)): clean/$(1)
	@mkdir -p o
	g++ $$(F) -O2 -g1 -MMD -c $$< -o $$@
endef
$(foreach s,$(S),$(eval $(call rule,$(s))))
-include $(wildcard o/*.d)
