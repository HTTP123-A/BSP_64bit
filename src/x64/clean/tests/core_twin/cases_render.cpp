// cases_render.cpp - what the drawing of one picture is made of: buffers and cameras on the graphics card, materials, the queue of scenes to draw - against the frozen translation
// modules: own/render/buffers.cpp own/render/camera_planes.cpp own/render/batches.cpp own/scene/skin_model.cpp own/camera_input/shadow_map.cpp own/render/materials.cpp own/render/scene_command.cpp own/shared/library_objects.cpp own/shared/strings.cpp
// lifted: B4BA00 B4B9D0 B90490 B6D810 7C1180 4142E0 7BB620 B285A0 B25080 B250B0 B65080 B65700 B656F0 B65BA0 B62D10 413920 B84C60 A8FCF0 A8FDB0 B18B60 B17840 B17E10 B1E870 AF0990 AF09AA B1D5B0 B51D20 B1EDC0 B1DDD0
#include "../effects_twin/twin.h"
#include "own/camera_input/lens.h"
#include "own/shared/memory.h"
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe
DIRECT(B1D760) DIRECT(4FB850) DIRECT(B33AD0) DIRECT(B23E50) DIRECT(B632D0) DIRECT(B63B30) DIRECT(B6FCB0) DIRECT(B6FCF0) DIRECT(B70490) DIRECT(B70510) DIRECT(B70710) DIRECT(B748E0)

// the fog of a camera lies in the camera in the exe, beside it in ours
namespace optics { CameraLens& camera(const void* shell) { static CameraLens lens; lens.fog = reinterpret_cast<void*>(static_cast<uintptr_t>(m32(static_cast<u32>(reinterpret_cast<uintptr_t>(shell)) + 0x184))); return lens; } }

static const u32 kNever = 0xDEAD0000;                                     // a table slot nobody may call: no answer is known for it
static u32 classTable(std::initializer_list<std::pair<u32, u32>> slots) {
    const u32 made = arena(4 * 128);
    for (u32 i = 0; i < 128; ++i) m32(made + 4 * i) = kNever + i;
    for (const auto& [slot, function] : slots) m32(made + 4 * slot) = function;
    return made;
}
static u32 objectOf(u32 vtable, u32 bytes = 8) { const u32 made = arena(bytes); fill(made, bytes); m32(made) = vtable; return made; }

// ---- buffers {table, users, streams[3], usage, size, used, locks, isFull, made}
static u32 newBuffer() {
    const u32 buffer = arena(0x2C); fill(buffer, 0x2C);
    m32(buffer + 0x14) = number(0x10000) & ~0x1000u | (chance() ? 0x1000u : 0u);
    m32(buffer + 0x18) = 1000 + number(5000); m32(buffer + 0x1C) = chance(0.3f) ? 0 : number(6000);
    const u32 lock = madeUp({"Lock", "x x i i i o4 i", 5, Gives::Eax, [](Cpu& c, Answer&) { m32(argument(c, 3)) = 0x12340000 + argument(c, 1); }});
    const u32 unlock = madeUp({"Unlock", "x x i", 1, Gives::Eax});
    m32(buffer + 0x28) = chance(0.2f) ? 0 : objectOf(classTable({{11, lock}, {12, unlock}}));
    return buffer;
}
TWIN(lockVertexBuffer) {
    callee(0x4C14C0, {"the debug checks", "x x", 0, Gives::Eax});
    const u32 buffer = newBuffer(), place = arena(4); fill(place, 4);
    const u32 from = chance(0.4f) ? 0 : number(3000), size = chance(0.2f) ? 0 : number(3000), isReadOnly = (number(0x10000) << 8) | (chance() ? 1 + number(255) : 0);
    both({0xB4BA00, "D3D9VertexBuffer_Lock", 5, Pops::All, Gives::Eax}, buffer, 0, {size, from, number(100), place, isReadOnly});
}
TWIN(unlockVertexBuffer) { both({0xB4B9D0, "D3D9VertexBuffer_Unlock", 0, Pops::All, Gives::Nothing}, newBuffer(), 0, {}); }

// ---- a camera on the card
static u32 newMatrix(float low, float high) { const u32 m = arena(64); for (u32 i = 0; i < 16; ++i) mf(m + 4 * i) = real(low, high); return m; }
static void statesAreKnown() { callee(0xB24460, {"set a state of the card", "i x i i", 2, Gives::Nothing}); }
TWIN(prepareCamera) {
    statesAreKnown(); for (u32 va : {0xB250B0u, 0xB65080u, 0xB65700u, 0xB656F0u, 0xB65BA0u, 0xB62D10u, 0x413920u, 0xB84C60u}) through(va);
    const u32 device = arena(0x1DA0); fill(device, 0x1DA0); m8(device + 0x1B51) = chance(0.8f) ? 1 + number(255) : 0;
    const u32 camera = arena(0x458); fill(camera, 0x458);
    const u32 fog = arena(0x20); for (u32 i = 0; i < 8; ++i) mf(fog + 4 * i) = real(-0.2f, 1.3f);
    m32(camera + 0x184) = chance(0.7f) ? fog : 0;
    const u32 planes = arena(0x144), count = chance(0.1f) ? 0 : number(17); fill(planes, 0x144); m32(planes + 0x140) = count;
    for (u32 i = 0; i < 16; ++i) { for (u32 j = 0; j < 4; ++j) mf(planes + 0x14 * i + 4 * j) = real(0.1f, 3); m32(planes + 0x14 * i + 0x10) = chance(0.2f) ? 7 : oneOf<u32>({2, 2, 3, 0, 1, 6, 0xFFFFFF02, number(256)}); }
    const u32 view = newMatrix(0.1f, 2), projection = newMatrix(0.1f, 2);
    callee(0xB70510, {"the camera's inverse", "i x", 0, Gives::Eax});
    callee(0xB70710, {"the camera's planes", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = planes; }});
    // ours asks for these once for all planes, the exe for every plane again; each is answered by its own change of the matrix, so that an exchanged one shows
    callee(0xB6FCB0, {"view", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = view; }, Pops::All, false});
    callee(0xB6FCF0, {"projection", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = projection; }, Pops::All, false});
    callee(0xB63B30, {"inverse of a pose", "x p64", 0, Gives::Eax, [](Cpu& c, Answer& a) { for (u32 i = 0; i < 16; ++i) mf(c.ecx + 4 * i) = mf(c.edx + 4 * i) + 0.25f * i; a.eax = c.ecx; }, Pops::All, false});
    callee(0xB632D0, {"inverse", "x p64", 0, Gives::Eax, [](Cpu& c, Answer& a) { for (u32 i = 0; i < 16; ++i) mf(c.ecx + 4 * i) = mf(c.edx + 4 * (15 - i)) + 0.5f; a.eax = c.ecx; }, Pops::All, false});
    callee(0xB23E50, {"clip at a plane", "i x i q16", 2, Gives::Nothing});
    callee(0x4FB850, {"pack a colour", "x x p16", 1, Gives::Eax, [](Cpu& c, Answer& a) { m32(c.ecx) = 0xC0000000u ^ m32(argument(c, 0)) ^ m32(argument(c, 0) + 12); a.eax = c.ecx; }});   // C0..: two floats alike give a small number, on Windows that is a stack address
    both({0xB285A0, "Renderer_PrepareCamera", 1, Pops::All, Gives::Nothing}, device, 0, {camera});
}
TWIN(cameraClipPlanes) {
    statesAreKnown(); const u32 device = arena(0x1DA0); fill(device, 0x1DA0); m32(device + 0x19F0) = chance(0.8f) ? number(7) : number(70);
    both({0xB25080, "Renderer_RestorePendingClipPlanes", 0, Pops::All, Gives::Nothing}, device, 0, {});
}

// ---- a model with a skin: how large it looks {.. 4C screenScale of the camera, A0 the size comes from the parent}
TWIN(drawSkinModel) {
    for (u32 va : {0xB6D810u, 0x7C1180u, 0x4142E0u, 0x7BB620u}) through(va);
    const u32 camera = arena(0x458), walk = arena(0x14), bounds = arena(16); fill(camera, 0x458); fill(walk, 0x14); m32(walk + 0xC) = camera;
    const bool isBehind = chance(0.2f); const u32 view = newMatrix(isBehind ? -2.0f : 0.05f, isBehind ? -0.05f : 2.0f);
    if (chance(0.3f)) { for (u32 i = 0; i < 12; ++i) mf(view + 4 * i) = real(1e-5f, 1e-4f); mf(view + 0x38) = real(0.004f, 0.03f); }   // about as near as anything counts
    for (u32 i = 0; i < 3; ++i) mf(bounds + 4 * i) = real(0.1f, 40);
    mf(bounds + 12) = real(0.1f, 10) * (chance(0.1f) ? -1 : 1); mf(camera + 0x4C) = real(0.1f, 3) * (chance(0.2f) ? -1 : 1);   // a scale below 0: more than 1 comes out
    callee(0xB70490, {"what the camera sees", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = view; }});
    const u32 inWorld = madeUp({"bounds in the world", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = bounds; }});
    const u32 node = objectOf(classTable({{18, inWorld}}), 0x184); if (chance(0.2f)) m32(node + 0xA0) = 0;
    callee(0xB748E0, {"draw the mesh", "i x i f f i", 4, Gives::Nothing});
    both({0xB90490, "SkinModel_Render", 4, Pops::All, Gives::Nothing}, node, 0, {walk, bits(real(0, 1)), bits(real(0, 1)), number(0x1000)});
}
TWIN(shadowDepths) {
    const u32 map = arena(0x508), renderer = arena(0x20); fill(map, 0x508); fill(renderer, 0x20); m32(0xF8BBF0) = renderer;
    for (u32 at : {0xCu, 0xDu}) if (chance(0.3f)) m8(renderer + at) = 0;
    through(0xA8FDB0);
    both({0xA8FCF0, "SystemShadowMap_GetDepthTexture", 0, Pops::All, Gives::Eax}, map, 0, {});
}

// ---- materials {table, users, 8, C, textures[9], count, colours, 7C effect, 80 parameters[32], 100 count, 104, 108, 10C copy, 10D is a user of C}
static u32 newCounted(u32 bytes = 8) { const u32 made = arena(bytes); fill(made, bytes); m32(made + 4) = 1 + number(5); return made; }
static void usersAreCounted() {                                           // ours counts on the spot: the counts are compared, not the calls
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }, Pops::All, false});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }, Pops::All, false});
}
TWIN(copyMaterial) {
    usersAreCounted(); through(0xB17840);
    constexpr const char* why = "the copy is raw memory: its places for pictures and effect are 0 just before, so nothing lies there that is the same or has to be let go";
    for (u32 label : {0xB18C35u, 0xB18C5Du, 0xB18C69u, 0xB18CB7u, 0xB18CC3u}) unreached(label, why);
    const u32 from = arena(0x110), to = arena(0x110); fill(from, 0x110); fill(to, 0x110);
    const u32 shared = newCounted(); m32(from + 0xC) = chance(0.3f) ? 0 : shared; if (chance(0.4f)) m8(from + 0x10D) = 0;
    for (u32 i = 0; i < 9; ++i) m32(from + 0x10 + 4 * i) = chance(0.2f) ? 0 : chance(0.1f) ? shared : newCounted();
    m16(from + 0x34) = static_cast<u16>(chance(0.1f) ? -static_cast<int>(number(9)) : number(10));
    m32(from + 0x7C) = chance(0.2f) ? 0 : newCounted();
    both({0xB18B60, "Material_CloneConstruct", 1, Pops::All, Gives::Eax}, to, 0, {from});
}
static u32 newText(const char* text, u32 at) { const u32 length = static_cast<u32>(strlen(text)); m32(at) = length; m32(at + 4) = length ? arena(length + 1) : 0; if (length) memcpy(&m8(m32(at + 4)), text, length + 1); return at; }
TWIN(setParameter) {
    static const char* const kNames[] = {"cTex1", "CTEX1", "cTex2", "cTime", "", "cWind", "x"};
    unreached(0xB17E8F, "a found parameter has a place in the list, never -1");
    unreached(0xB17E61, "of two texts of one length none is empty alone"); unreached(0xB17E56, "of two texts of one length none is empty alone");
    callee(0xBF7FBF, {"stricmp", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = static_cast<u32>(_stricmp(reinterpret_cast<const char*>(&m8(argument(c, 0))), reinterpret_cast<const char*>(&m8(argument(c, 1))))); }, Pops::None, false});
    const u32 set = madeUp({"set the parameter", "i x i i i i i i", 6, Gives::Eax});
    const u32 material = arena(0x110); fill(material, 0x110); m32(material + 0x7C) = chance(0.1f) ? 0 : objectOf(classTable({{4, set}}));
    const u32 count = chance(0.1f) ? 0 : chance(0.1f) ? 32 : number(7); m32(material + 0x100) = count;
    for (u32 i = 0; i < count; ++i) m32(material + 0x80 + 4 * i) = newText(kNames[number(count > 7 ? 3 : 7)], arena(0x84));
    both({0xB17E10, "Material_RegisterParameter", 4, Pops::All, Gives::Eax}, material, 0, {newText(kNames[number(7)], arena(8)), number(100000), number(100), number(100000)});
}

// ---- the queue of pictures: heap, pool of small blocks and one-of-a-kind objects are answered here
namespace game {                                                          // own/shared/memory.cpp asks the pool in plain C++; its calls are made here, so that both sides are answered alike
void* allocate(u32 bytes) { return call<void*>(0xBF681B, 0, {bytes}); }
void release(void* block) { if (block) call(0xBF6989, 0, {block}); }
void enter(Lock& lock) { call(m32(0xCE2218), 0, {&lock}); ++lock.depth; }
void leave(Lock& lock) { --lock.depth; call(m32(0xCE2210), 0, {&lock}); }
Singletons& singletons() { return *call<Singletons*>(0x415350, 0); }
void* poolAllocate(u32 bytes) { return call<void*>(0xBD1120, call(0x419CC0, 0), {bytes, 1}); }
void poolRelease(void* block, u32 bytes) { if (block) call(0xBD1510, call(0x419CC0, 0), {block, bytes, 1}); }
}
static void locksAreKnown() {                                             // p28: the count of its holders, too
    m32(0xCE2218) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing}); m32(0xCE2210) = madeUp({"LeaveCriticalSection", "x x p28", 1, Gives::Nothing});
}
static u32 newLock() { const u32 lock = chance(0.2f) ? 0 : arena(0x1C); if (lock) { fill(lock, 0x1C); m32(lock + 0x18) = number(3); } return lock; }
static void heapIsKnown(float isFull = 0.0f) {                            // what is freed goes into a list in memory: nothing is freed when there is nothing, whether the exe asks for that or not
    const u32 room = arena(0x200), used = arena(4), freed = arena(4 * 64); fill(room, 0x200); const bool none = chance(isFull);
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = none ? 0 : room + m32(used); m32(used) += (argument(c, 0) + 15) & ~15u; }, Pops::None});
    for (u32 va : {0xBF6989u, 0xBF65ACu}) callee(va, {"free", "x x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { if (argument(c, 0)) m32(freed + 4 + 4 * m32(freed)++) = argument(c, 0); }, Pops::None, false});
}
static void singletonsAreKnown() {
    const u32 all = arena(0x14); fill(all, 0x14); m32(all + 0x10) = newLock();
    callee(0x415350, {"all one-of-a-kind objects", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = all; }, Pops::All, false});
    callee(0xBD0C30, {"ends with the game", "i x i", 1, Gives::Nothing});
}
static u32 newBatches(u32 most) {                                         // the array of unused ones
    const u32 array = arena(12), count = number(most + 1); m32(array) = arena(4 * most + 4); m32(array + 4) = count; m32(array + 8) = most;
    for (u32 i = 0; i < count; ++i) { const u32 batch = chance(0.1f) && most < 5 ? 0 : arena(0x18); if (batch) fill(batch, 0x18); m32(m32(array) + 4 * i) = batch; }
    return array;
}
static void batchesAreKnown() {                                           // ours reads the place of the lock itself and asks only when there is none yet
    const u32 owner = arena(8); fill(owner, 8); m32(owner + 4) = newLock(); m32(0x109DBBC) = chance(0.7f) ? owner : 0;
    callee(0xB1CD90, {"lock of the batches", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = owner; }, Pops::All, false});
    through(0xB51D20);
}
TWIN(batchPool) {
    locksAreKnown(); heapIsKnown(0.1f); singletonsAreKnown(); const u32 made = arena(16); fill(made, 16); m32(0x108FE8C) = chance(0.4f) ? made : 0;
    if (chance(0.3f) && !m32(0x108FE8C)) m32(0xCE2218) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing, [=](Cpu&, Answer&) { m32(0x108FE8C) = made; }});   // another thread was faster
    both({0xB1E870, "RenderBatchPool_GetSingleton", 0, Pops::All, Gives::Eax}, 0, 0, {});
}
TWIN(particlesClient) {
    through(0xAF09AA);
    locksAreKnown(); heapIsKnown(0.1f); singletonsAreKnown(); const u32 made = arena(8); fill(made, 8); m32(0xF8C278) = chance(0.4f) ? made : 0;
    if (chance(0.3f) && !m32(0xF8C278)) m32(0xCE2218) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing, [=](Cpu&, Answer&) { m32(0xF8C278) = made; }});
    both({0xAF0990, "GraphicsSingleton_00f8c278_Get", 0, Pops::All, Gives::Eax}, 0, 0, {});
}
TWIN(takeBatch) {
    locksAreKnown(); heapIsKnown(0.1f); batchesAreKnown();
    both({0xB1D5B0, "RenderBatchPool_Acquire", 0, Pops::All, Gives::Eax}, newBatches(4), 0, {});
}

// ---- the order to draw one picture {table, 4 scene, 8, C batches[2], 14 name, 1C marker[3], 28 view, 2C groups {items, count, room}, 38 the same}
static void poolIsKnown() {
    const u32 pool = arena(4), blocks = arena(0x40);
    callee(0x419CC0, {"pool of the strings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = pool; }, Pops::All, false});
    callee(0xBD1120, {"take a block", "i x i i", 2, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = blocks; }});
    callee(0xBD1510, {"put a block back", "i x i i i", 3, Gives::Nothing});
}
static u32 newShared() {                                                  // an object with users; the last one ends it
    static u32 last; last = classTable({{0, madeUp({"end the object", "i x", 0, Gives::Nothing})}}); const u32 made = objectOf(last); m32(made + 4) = 1 + number(2); return made;
}
static u32 newName(u32 at) { const u32 length = oneOf<u32>({0, 0, 1, 2, 9}); m32(at) = length; m32(at + 4) = length ? arena(length + 1) : 0; if (length) fill(m32(at + 4), length); return at; }
TWIN(prepareCommand) {
    unreached(0xB1EDF4, "operator new (BF681B) never answers null: it throws. With null the exe writes to address 8");
    constexpr const char* why = "the view was made here: its places are still 0, so nothing lies there that has to be let go";
    for (u32 label : {0xB1EE69u, 0xB1EE9Cu, 0xB1EECFu}) unreached(label, why);
    unreached(0xB1EF53, "a name of one character has a block");
    usersAreCounted(); locksAreKnown(); heapIsKnown(); singletonsAreKnown(); batchesAreKnown(); poolIsKnown(); through(0xB1E870); through(0xB1D5B0);
    callee(0xBF7680, {"memcpy", "x x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None, false});
    const u32 pool = arena(16), unused = newBatches(6); m32(pool) = 0xD5E5DC; memcpy(&m8(pool + 4), &m8(unused), 12); m32(0x108FE8C) = chance(0.8f) ? pool : 0;
    const u32 command = arena(0x44), scene = newShared(), camera = newShared(); fill(command, 0x44);
    m32(command + 4) = chance(0.7f) ? 0 : chance(0.3f) ? scene : newShared(); newName(command + 0x14);
    both({0xB1EDC0, "RenderCommand_InitializeContextAndBatches", 4, Pops::All, Gives::Nothing}, command, 0,
         {chance(0.1f) ? 0 : scene, chance(0.1f) ? 0 : camera, chance(0.1f) ? 0 : chance() ? camera : newShared(), chance(0.1f) ? 0 : newShared()});
}
TWIN(endCommand) {
    constexpr const char* why = "the array's own code for a count or a room below 0; the command counts its groups up from 0";
    for (u32 label : {0xB1DEC0u, 0xB1DECCu, 0xB1DED7u, 0xB1DEEDu, 0xB1DF00u, 0xB1DF09u, 0xB1DF0Eu, 0xB1DF52u, 0xB1DF5Eu, 0xB1DF69u, 0xB1DF7Fu, 0xB1DF90u, 0xB1DF99u, 0xB1DF9Eu}) unreached(label, why);
    usersAreCounted(); heapIsKnown(); poolIsKnown(); callee(0xB1D760, {"end the group", "i x", 0, Gives::Nothing});
    const u32 command = arena(0x44); fill(command, 0x44); newName(command + 0x14);
    for (u32 at : {4u, 0x28u}) m32(command + at) = chance(0.2f) ? 0 : newShared();
    const u32 batch = newShared(); m32(command + 0xC) = batch; m32(command + 0x10) = newShared(); if (chance(0.1f)) { m32(command + 0x10) = batch; m32(batch + 4) = 2; }
    for (u32 at : {0x2Cu, 0x38u}) {
        const u32 room = chance(0.3f) ? 0 : 1 + number(6), count = number(room + 1); m32(command + at) = room ? arena(4 * room) : 0; m32(command + at + 4) = count; m32(command + at + 8) = room;
        for (u32 i = 0; i < room; ++i) m32(m32(command + at) + 4 * i) = chance(0.3f) ? 0 : arena(0x30);
    }
    both({0xB1DDD0, "RenderCommand_Destroy", 0, Pops::All, Gives::Nothing}, command, 0, {});
}
