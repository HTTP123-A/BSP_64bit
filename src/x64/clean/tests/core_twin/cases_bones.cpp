// cases_bones.cpp - own/scene/resources.cpp, bindBones (B87E80): the bones of the skinned meshes and their boxes, against the frozen translation.
// Ours asks a bone and its box once per number and reads the positions without a call (24.12): how often the game is asked is not compared, everything it leaves in memory is.
// modules: own/scene/resources.cpp own/render/vertices.cpp own/shared/memory.cpp own/shared/strings.cpp
// lifted: B87E80 B87CE0 B783E0 B76510 4768D0 475F80 427D10 B6D800 B72730 B74640 B90620 B90600 B72B20 B73260 B47C90 B47C40
#include "../effects_twin/twin.h"
#include "../../own/scene/resources.h"
#include <cstring>
#include <limits>
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe
// reading a file is not part of this test
static void noFile() { std::printf("a file was read\n"); std::exit(1); }
namespace game {
bool NodeFile::hasMore() { noFile(); return false; } u32 NodeFile::readNumber() { noFile(); return 0; } float NodeFile::readFloat() { noFile(); return 0; } void NodeFile::readText(String&) { noFile(); } void NodeFile::skip() { noFile(); }
FilePartReader::FilePartReader(NodeFile&) { noFile(); } FilePartReader::~FilePartReader() {}
}
constexpr u32 kMeshType = 77, kModelType = 78, kBoneUsage = 2;

static void gameIsKnown() {
    for (u32 va : {0xB87CE0u, 0xB783E0u, 0xB76510u, 0x4768D0u, 0x475F80u, 0x427D10u, 0xB6D800u, 0xB72730u, 0xB74640u, 0xB90620u, 0xB90600u, 0xB72B20u, 0xB73260u, 0xB47C90u, 0xB47C40u}) through(va);
    callee(0xB931B0, {"type of a mesh", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = kMeshType; }, Pops::All, false});
    callee(0xB74310, {"type of a model", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = kModelType; }, Pops::All, false});
    callee(0xB90E30, {"setBoneCount", "i x i", 1, Gives::Nothing});
    callee(0xBF7FBF, {"compare names", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = static_cast<u32>(strcmp(reinterpret_cast<const char*>(&m8(argument(c, 0))), reinterpret_cast<const char*>(&m8(argument(c, 1))))); }, Pops::None, false});
    callee(0xA4C2AE, {"D3DXFloat16To32Array", "x x o12 i x", 3, Gives::Eax, [](Cpu& c, Answer&) { for (u32 i = 0; i < 3; ++i) mf(argument(c, 0) + 4 * i) = static_cast<float>(static_cast<x32::s16>(m16(argument(c, 1) + 2 * i))) / 1000; }, Pops::All, false});
}
static u32 nameAt(u32 at, u32 which) {                                     // {length, text}; 0 = without a name
    const u32 text = arena(8); if (which) { m8(text) = 'b'; m8(text + 1) = static_cast<u8>('a' + which % 26); m8(text + 2) = static_cast<u8>('a' + which / 26); }
    m32(at) = which ? 3 : 0; m32(at + 4) = which ? text : 0; return at;
}
static u32 newNode(u32 name) {
    const u32 node = arena(0x60); fill(node, 0x54); nameAt(node + 0x54, name); const u32 isModel = number(5) == 0;
    const u32 isOfType = madeUp({"isOfType", "i x i", 1, Gives::Al, [=](Cpu&, Answer& a) { a.eax = (a.eax & ~0xFFu) | isModel; }});
    const u32 box = madeUp({"box", "x x x", 1, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(c.ecx + 0x18), 24); }, Pops::All, false});
    const u32 vtable = arena(4 * 20); m32(vtable + 4 * 3) = isOfType; m32(vtable + 4 * 19) = box; m32(node) = vtable;
    for (int i = 0; i < 6; ++i) mf(node + 0x18 + 4 * i) = real(-20, 20);
    return node;
}
// a stream of COUNT vertices; the number of a bone is one of USABLE
static u32 newStream(const std::vector<int>& usable, bool wild) {
    const u32 stream = arena(0x54), count = usable.empty() ? 0 : chance(0.1f) ? 0 : 1 + number(chance(0.2f) ? 200 : 40), stride = 24 + 4 * number(4), positionAt = 4 * number(2), boneAt = 16 + 4 * number(2);
    const u32 type = oneOf<u32>({2, 3, 5, 7, 8, 10, 12, 13, 16}), bytes = arena((stride * (count + 1) + positionAt) * 4 + 16); fill(bytes, (stride * (count + 1) + positionAt) * 4);
    const bool packed = chance(0.7f);
    for (u32 i = 0; i < count; ++i) {
        const u32 vertex = bytes + stride * i;
        if (!packed || type < 5) for (int k = 0; k < 3; ++k) mf(vertex + positionAt + 4 * k) = wild && chance(0.1f) ? oneOf<float>({0.0f, -0.0f, 3e38f, -3e38f, std::numeric_limits<float>::infinity()}) : real(-60, 60);
        const int bone = usable[number(static_cast<u32>(usable.size()))]; mf(vertex + boneAt) = static_cast<float>(bone) + (chance(0.3f) ? 0.5f : 0);
    }
    const u32 layout = arena(0x60), items = arena(3 * 0x14), hasBones = chance(0.85f); m32(layout + 0xC) = items; m32(layout + 0x10) = 3;
    for (u32 i = 0; i < 3; ++i) { m32(items + 0x14 * i) = i == 2 ? boneAt : 4 * i; m32(items + 0x14 * i + 0xC) = i == 2 && hasBones ? kBoneUsage : 5 + i; }
    m32(layout + (kBoneUsage * 3 + 6) * 4) = items + 2 * 0x14;
    const u32 vtable = arena(4 * 12); m32(stream) = vtable; m32(stream + 4) = 1; m32(stream + 8) = bytes; m32(stream + 0xC) = stride;
    m32(stream + 0x10) = positionAt; m32(stream + 0x14) = type; m32(stream + 0x18) = number(3);
    if (packed) { const u32 ranges = arena(3 * 32); for (u32 i = 0; i < 24; ++i) mf(ranges + 4 * i) = real(-9, 9); m32(stream + 0x50) = ranges; }
    m32(vtable + 4 * 4) = madeUp({"lock", "i x i i i", 3, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = bytes; }});
    m32(vtable + 4 * 5) = madeUp({"unlock", "i x", 0, Gives::Nothing});
    m32(vtable + 4 * 8) = madeUp({"count", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = count; }});
    m32(vtable + 4 * 9) = madeUp({"layout", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = layout; }});
    return stream;
}
static void onlySoundLists() {
    constexpr const char* checked = "the checked library complains (BF6713) about a broken list or place: the game ends";
    for (u32 label : {0xB87EE2u, 0xB87F4Au, 0xB87EC1u, 0xB87ECFu, 0xB87EE7u, 0xB87F4Fu, 0xB87D33u, 0xB87D38u, 0xB87D59u, 0xB87D69u}) unreached(label, checked);
    unreached(0xB87F79, "names of the same length: both have a text or none has");
    unreached(0xB47CCD, "bindBones asks only for the first part of a kind, never for a later one");
    for (u32 label : {0x475F9Eu, 0x475FC1u, 0x475FDEu}) unreached(label, "nine bits are never below 0");
}
static void bind(bool many) {
    gameIsKnown(); onlySoundLists();
    // the instance: its nodes {+14 first, +18 last}, and a tree {+34 head} with the list of the meshes
    const u32 self = arena(0x3C), nodeCount = number(12), nodes = arena(4 * nodeCount + 4); std::vector<u32> names;
    if (nodeCount || chance()) { m32(self + 0x14) = nodes; m32(self + 0x18) = m32(self + 0x1C) = nodes + 4 * nodeCount; }
    for (u32 i = 0; i < nodeCount; ++i) { names.push_back(chance(0.1f) ? 0 : 1 + number(30)); m32(nodes + 4 * i) = newNode(names.back()); }
    const u32 head = arena(0x24), entry = arena(0x24), models = many ? 1 : number(4), list = arena(8 * models + 8); m32(self + 0x34) = head; m32(self + 0x38) = 1; m8(head + 0x20) = m8(head + 0x21) = 1;
    const bool listed = chance(0.95f); m32(head) = m32(head + 4) = m32(head + 8) = listed ? entry : head;
    m32(entry) = m32(entry + 4) = m32(entry + 8) = head; m32(entry + 0xC) = kMeshType + (chance(0.1f) ? oneOf<u32>({static_cast<u32>(-1), 1}) : 0); m8(entry + 0x20) = 1; if (models || chance()) { m32(entry + 0x14) = list; m32(entry + 0x18) = m32(entry + 0x1C) = list + 8 * models; }
    for (u32 m = 0; m < models; ++m) {
        const u32 model = arena(0x190), mesh = arena(0xC0), bones = many ? 300 : number(9), parts = arena(8 * bones + 8), places = arena(4 * bones + 4); m32(list + 8 * m) = model;
        m32(model + 0x180) = mesh; m32(model + 0x184) = places; m32(mesh + 0xB0) = parts; m32(mesh + 0xB4) = bones; std::vector<int> usable;
        // numbers outside the table are not here: ours leaves such a vertex out (memreview; the exe takes whatever lies beside the table): tests/mem_review
        for (u32 i = 0; i < bones; ++i) {
            const u32 name = names.empty() || chance(0.1f) ? 55 : names[number(nodeCount)]; nameAt(parts + 8 * i, name);
            for (u32 n : names) if (n == name) { usable.push_back(static_cast<int>(i)); break; }
        }
        const u32 streams = number(4); m32(mesh + 0x7C) = streams; for (u32 i = 0; i < streams; ++i) m32(mesh + 0x64 + 4 * i) = newStream(usable, chance(0.2f));
    }
    both({0xB87E80, "ResourceInstance_BindBones", 0, Pops::All, Gives::Nothing}, self, 0, {});
}
TWIN(bindBones) { bind(false); }
TWIN(manyBones) { if (number(20) == 0) bind(true); }                       // more numbers than the table of ours holds
