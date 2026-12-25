# core.mk - plan L1 (copied to <build folder>/core/ by boot_run.sh): boot.exe's translation (game_core/gen of a Windows build, which
# boot_run.sh puts in core/gen with LB_GEN=<that gen folder>) with g++ and runtime/x32lift.h, as core/core.a. 305 files, under a minute at -j14 (-O1).
G=$(wildcard gen/*.cpp)
O=$(patsubst gen/%.cpp,o/%.o,$(G))
F=-std=c++20 -O1 -g0 -w -pthread -fnon-call-exceptions -include ../x64/clean/linux/native/compat_gcc.h -I../x64/clean/linux/boot/inc -I../x64/runtime $(SAN)
core.a: $(O)
	rm -f $@; ar rcs $@ $(O)
o/%.o: gen/%.cpp
	@mkdir -p o
	g++ $(F) -MMD -MP -c $< -o $@ 2> o/$*.err || { echo "FAIL $<"; head -5 o/$*.err; exit 1; }
# L20.11: header dependencies (-MMD -MP), as rows.mk
-include $(wildcard o/*.d)
# an object made before the .d files (no o/x.d beside it) is made again once, so no old object stays without its dependencies
$(foreach o,$(wildcard o/*.o),$(if $(wildcard $(o:.o=.d)),,$(eval $(o): FORCE_NO_DEPS)))
.PHONY: FORCE_NO_DEPS
FORCE_NO_DEPS:
