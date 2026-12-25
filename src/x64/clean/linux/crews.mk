# crews.mk - the crew test (tests/writer/crews_test.cpp) and the line of fire (sight_test.cpp testSight): the rows it tests, the owners of their state and the translated exe. Run by crews.sh.
# What other rows of the same headers would call and no crew does is left unresolved: a call there ends the case as a fault, never as "equal".
override S=own/shared/geometry.cpp own/shared/library_arrays.cpp own/shared/library_objects.cpp own/shared/library_trees.cpp own/shared/memory.cpp own/shared/observers.cpp own/shared/strings.cpp own/native64/twin.cpp own/gui_call.cpp \
  own/ships/unit_state.cpp own/weapons/crews/crew_base.cpp own/weapons/sight/sight.cpp tests/writer/harness.cpp tests/writer/crews_test.cpp tests/writer/sight_test.cpp
include clean/linux/linux_sim.mk
crews: $(O) o/k3_exe.o
	$(file >o/crews.rsp,$(addprefix ../$(notdir $(CURDIR))/,$(O) o/k3_exe.o))
	cd $(R) && g++ -no-pie -Wl,-Ttext-segment=0x70000000 -Wl,--unresolved-symbols=ignore-all -o ../$(notdir $(CURDIR))/crews -Wl,--wrap=_ZN3x326hookedERNS_3CpuEjPFvS1_E @../$(notdir $(CURDIR))/o/crews.rsp o/rt.o o/world.o o/cmp.o o/uc.o o/b_entry.o -Wl,--whole-archive $(CORE) -Wl,--no-whole-archive -ldl
