# linux.mk: own/ai, own/shared and their tests under g++; the translated exe and the oracle come ready from ../fn_ora. make -f tests/ai/linux.mk
A=../fn_ora
F=-std=c++20 -I$(A)/rt -I$(A)/rt_gcc -I$(A) -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie -O2 -g1
P=-include $(A)/rt_gcc/pre_gcc.h -include pre_x64.h -I.
S=$(wildcard own/shared/*.cpp own/ai/*.cpp) entry.cpp
T=tests/writer/harness.cpp $(wildcard tests/ai/*.cpp)
B=o/j_rt.o o/j_world.o o/j_uc.o o/j_cmp.o
L=g++ -no-pie -Wl,-Ttext-segment=0x70000000
W=-Wl,--whole-archive $(A)/o/core.a -Wl,--no-whole-archive -ldl -lpthread
ob=$(patsubst %.cpp,o/%.o,$(subst /,_,$(1)))
all: o/ora o/test
o/ora: $(call ob,$(S)) $(B) o/j_batch.o
	$(L) -o $@ $^ $(W)
o/test: $(call ob,$(S) $(T)) $(B)
	$(L) -o $@ $^ $(W)
o/j_%.o: judge/%.cpp judge/int.h
	g++ $(F) -c $< -o $@
define rule
$(call ob,$(1)): $(1) $(wildcard own/shared/*.h own/shared/*.inc own/hot.h tests/writer/*.h) $(if $(findstring shared,$(1)),,$(wildcard own/ai/*.h tests/ai/*.h))
	g++ $(F) $(P) -c $(1) -o $$@
endef
$(foreach f,$(S) $(T),$(eval $(call rule,$(f))))
