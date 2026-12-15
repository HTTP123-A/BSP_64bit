# compiles own/shared, own/planes and their test with g++ against the translated exe of ../fn_ora (only read). linux.sh sends it.
R=../fn_ora
F=-std=c++20 -I$(R)/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fpermissive -fno-pie -include $(R)/bodies/pre_gcc.h -include clean/pre_x64.h -Iclean
S=$(shell cat linux_sources.txt)
C=$(wildcard cov/*.cpp)
O=$(patsubst cov/%.cpp,o/cov_%.o,$(C)) $(patsubst %.cpp,o/%.o,$(subst /,_,$(S)))
t: $(O)
	cd $(R) && g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o ../fn_planes/t $(addprefix ../fn_planes/,$(O)) o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive o/core.a -Wl,--no-whole-archive -ldl
o/cov_%.o: cov/%.cpp
	@mkdir -p o
	g++ -std=c++20 -I$(R)/rt -I$(R)/rt_gcc -I$(R) -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-pie -O1 -c $< -o $@
define rule
o/$(subst /,_,$(1:.cpp=.o)): clean/$(1)
	@mkdir -p o
	g++ $$(F) -O2 -g1 -MMD -c $$< -o $$@
endef
$(foreach s,$(S),$(eval $(call rule,$(s))))
-include $(wildcard o/*.d)
