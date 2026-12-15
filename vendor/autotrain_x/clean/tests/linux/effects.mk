# effects.mk - used by ub.sh on the Ubuntu machine: our C++ and the tests, linked with the translated exe of fn_ora
R=../fn_ora
F=-std=c++20 -I$(R)/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fpermissive -fno-pie -include std_first.h -include $(R)/bodies/pre_gcc.h -include clean/pre_x64.h -Iclean
S=$(shell cat linux_sources.txt)
O=$(patsubst %.cpp,o/%.o,$(subst /,_,$(S)))
t: $(O)
	cd $(R) && g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o ../fn_effects/t $(addprefix ../fn_effects/,$(O)) o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive o/core.a -Wl,--no-whole-archive -ldl
define rule
o/$(subst /,_,$(1:.cpp=.o)): clean/$(1)
	@mkdir -p o
	g++ $$(F) -O2 -g1 -MMD -c $$< -o $$@
endef
$(foreach s,$(S),$(eval $(call rule,$(s))))
-include $(wildcard o/*.d)
