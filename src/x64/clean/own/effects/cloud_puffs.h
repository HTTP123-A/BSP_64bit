// cloud_puffs.h - the puffs of one kind of cloud as a native 64-bit object (Bước 2a S3b, the second pilot; recipe: agents/sub/step2a/S3a_pilot_ocean_life/PATTERN.md).
//
//   CloudKind (= Legacy32_CloudKind)  the kind in the exe's layout (the shell, below 4 GB, clouds.h). Load, the destructor and the spheres still read and write most of it.
//   CloudPuffs                        the native object (an owner, above 4 GB, shared/handles.h): the list of puffs of the kind, found by the shell's address: cloudKinds().of(address)
//   Puff                              stays a game object (a shell): the game makes it (BC03C0) and its table writes the quad (BC64C0). The owner holds real pointers to them.
//
// What moved: the list (+1C items, +20 count, +24 room) and everything that walks it: adding, scattering, sorting, lighting, drawing the quads and the indices.
// The room keeps the game's growth rule (twice, at least 1), so that the shell can be given back exactly as the exe leaves it (the twin judge; tools/native64/types/CloudPuffs.tsv).
// cloud_puffs.cpp = the native methods; clouds.cpp = the exe's rows, the owners and what the native side still asks of the 32-bit game.
#pragma once
#include "clouds.h"
#include "own/shared/handles.h"

namespace effects {
using Legacy32_CloudKind = CloudKind;

class CloudPuffs {
public:
    explicit CloudPuffs(Legacy32_CloudKind* itsShell = nullptr) : shell(itsShell) {}

    void addPuff(Vec3 place, float angle, float size);                    // not where one is already
    void scatterPuffs(const Vec3* middle, float nearest, float farthest, float count, float size);   // `count` puffs at random places around the middle
    void sortFrom(Vec3 way);                                              // the farthest first, seen from outside in this direction (the game's qsort: equal ones stay in the exe's order)
    float computeLight(int which, Vec3 toLight, float thinness, float blur);   // answers how bright it is on the whole
    void writeQuads(u32 buffer) const;                                    // the corners of every puff into the vertex buffer at `buffer`, 4 x 0x20 bytes for each number
    void writeIndices(u16* index) const;                                  // the six indices of every puff, in the order of the list
    bool numberAt(s32 i, u32& number) const;                              // the number of puff i; false: there is none
    void end();                                                           // lets go of every puff, in order

    Legacy32_CloudKind* shell;                                            // the shared part (radius, box, ...)
    OwnedVector<Puff*> puffs;
    void (*publishPuff)(CloudPuffs&, Puff*) = nullptr;  // A twin shares each append with the shell.
    s32 room = 0;                                                         // the game's room of the list (its capacity word)

private:
    float lightThrough(s32 puff, float thinness, const Matrix& view) const;
    void blurLight(int which, float blur);
};
Owners<CloudPuffs>& cloudKinds();
CloudPuffs& puffsOf(Legacy32_CloudKind* shell);                           // the owner of a kind; made from the shell if the kind was made before its owner (a captured state)

// ---- what the native side asks of the 32-bit game (clouds.cpp). A struct comes by value: its address is taken in the bridge, next to the call, where host_locals.py sees it
namespace bridge {
Puff* makePuff(s32 number, Vec3 place, float angle, float size);          // the game's factory; null: it made none
void letGoPuff(Puff* puff);
void releaseBlock(u32 block);                                             // a block of the game's heap
void lookAt(Matrix* view, Vec3 eye, Vec3 middle, Vec3 up);
float random(float low, float high);
void writeQuad(const Legacy32_CloudKind* kind, const Puff* puff, u32 buffer);   // the puff's table writes its four corners at buffer + number * 0x80
}  // namespace bridge
}  // namespace effects
