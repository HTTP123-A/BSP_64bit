#include "setup.h"
// h1 21.12: AiGroup_ResourceSum = totalCost (00A2C530, group.cpp): __thiscall(ecx = Group*). The members are an std::list at +563C (+5640 its head node; a node is
// {next, prev, unit}); the sum is roleOf(unit).cost (shell +304). In the game every member is a unit born by 77EED0, so it has its role owner: twin_also gives each
// member its owner from its shell (row 779AD0 reportAge, RoleState, self = the unit), and both sides start from the same words. Without it the C++ met members
// without owners (adopted from the shell, refused): a start the game never has (U4b, 83 of 99 cases).
namespace ori {
namespace groupMembers {
// the members of a group, each a unit with its role owner; sight = also the words reconLevel 779D00 reads: the unit's side (+54), the sighting of the other
// side (+1E8 + 34h k: level +4, forced level +8, forced +10) and the role owner's best level and its time (+2FC, +300)
static void members(u32 self, bool sight) {
    const u32 head = empty(12); set(head, head); set(head + 4, head); keep(head, 8);
    const u32 n = sight ? 1 + random(5) : random(6); u32 last = head;   // knownShare of no member: 0 on purpose (MOD_CHANGES 00A2C3D0 ai_rules), the exe 0 / 0
    for (u32 i = 0; i < n; ++i) {
        const u32 unit = empty(0x400), node = empty(12);
        set(unit + 0x304, 0.25f * (float)random(400));
        if (sight) {
            set(unit + 0x54, random(2));
            for (u32 k = 0; k < 2; ++k) { const u32 s = unit + 0x1E8 + 0x34 * k; set(s + 4, random(4)); set(s + 8, random(4)); setByte(s + 0x10, random(4) == 0); }
            set(unit + 0x2FC, random(4)); set(unit + 0x300, random(3) ? 0.5f * (float)random(200) : -1e10f);   // -1e10: never seen (the constructor's value)
        }
        set(node, head); set(node + 4, last); set(node + 8, unit); set(last, node); set(head + 4, node); keep(node, 12); last = node;
        twin_also(unit, 0x779AD0);
    }
    set(self + 0x5640, head); set(self + 0x5644, n); keep(self + 0x5640, 8);
}
}
}
SETUP(0x00A2C530) { ori::groupMembers::members(self, false); }
// B20 triage 21.12: knownShare 00A2C3D0 (group.cpp) walks the same members; reconLevel = knownLevel 779D00 (sight.cpp) reads roleOf(unit) since U4h. The made-up
// list reached "units" in the judge's read-only class-table page (06010000..), whose role owner the C++ writes back at the end (export): 40 of 180 cases faulted at
// 060102A4, a start the game never has (a member is always a unit). The exe gave the same answers. An empty group is left out: there the C++ answers 0 and the
// exe 0 / 0 = NaN on purpose (bugfix, MOD_CHANGES 00A2C3D0; seen as 'result st0: exe -nan, C++ 0' in 22 of 540 cases of the first try).
SETUP(0x00A2C3D0) { ori::groupMembers::members(self, true); }
