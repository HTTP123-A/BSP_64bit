// The judge imports and exports both pool books. Only the judge writes the old free stacks.
// Written by hand, not by tools/native64/marshal_gen.py: the table language has no rule for a list of blocks that each carry a free stack.
// What the shell holds and where it goes:
//   +0   .. +27   class table, the game's list of pools, its critical section   no twin: the owner pool has none of them (the exe's pool and lock object is gone)
//   +28  .. +33   list of blocks (items, count, room)                             slabs + room      export keeps an unchanged list, else grows it by the game's own Array::reserve
//   +34           first block with a free place                                   firstWithSpace
//   each block, +800 .. +901   the free stack (128 words) and its count           freeStack, freeCount  verbatim: the order of the stack is the order places go out
//   each block, the places: the objects belong to their users, the word behind each one (its block number) is written by the pool at its start and read at a give
#include "curve_pool.h"
#include "own/shared/weak_pool.h"
#include "own/native64/marshal.h"
#include "../scene/pools.h"
#include "../exe/addresses.h"
#include <cstddef>
#include <cstring>
#include <vector>

namespace effects {
namespace {
using namespace game;
using Shell = Pool<PoolBlock<12, 128>>;                                   // the exe's pool of curves, 0x38 bytes
using Block = PoolBlock<12, 128>;
constexpr std::uint32_t kListAt = offsetof(Shell, blocks), kFirstAt = offsetof(Shell, firstWithSpace);
constexpr std::uint32_t kStackAt = offsetof(Block, freePlaces), kCountAt = offsetof(Block, freeCount);
static_assert(sizeof(Shell) == 0x38 && kListAt == 0x28 && kFirstAt == 0x34 && kStackAt == 0x800 && kCountAt == 0x900 && sizeof(Block) == PlacePool::kSlabBytes);
constexpr const char* kNotes = "twin of a fixed pool: list of blocks + room + first block with space, the free stack and count of each block; ignore +0..+27 (class table, the game's list of pools, critical section: the owner has no such object)";


Block* blockAt(std::uint32_t address) { return reinterpret_cast<Block*>(static_cast<std::uintptr_t>(address)); }

bool importFrom(const Shell& from, PlacePool& to, native64::Check& check) {
    const auto& list = from.blocks;
    if (list.count < 0 || list.count > list.capacity || (list.capacity > 0 && !list.items)) return check.fail("blocks +28", list.items.address, "is a list with a count below 0 or above its room, or a room and no block");
    if (list.capacity > 0 && !check.block(list.items.address, list.capacity, 4, "blocks +28 items")) return false;   // the block of a list holds its whole room: the export grows it to that room
    if (from.firstWithSpace != PlacePool::kNone && from.firstWithSpace >= static_cast<std::uint32_t>(list.count)) return check.fail("firstWithSpace +34", from.firstWithSpace, "is no block of the list");
    to.slabs.clear();
    to.nextSerial = 1;
    for (std::int32_t i = 0; i < list.count; ++i) {
        const std::uint32_t at = list.items.get()[i].address;
        if (at == 0 && check.known) return check.fail("blocks +28 item", 0, "is an empty place in the list: nothing to read (the judge refuses it, the game takes what it has)");
        if (!check.pointer(at, sizeof(Block), "blocks +28 item")) return false;
        for (const auto& earlier : to.slabs) if (native64::shellAddress(earlier.places) == at) return check.fail("blocks +28 item", at, "is in the list twice");
        const Block& block = *blockAt(at);
        if (block.freeCount > PlacePool::kPlaces) return check.fail("block free count", block.freeCount, "is more than the 128 places of a block");
        for (std::uint32_t k = 0; k < PlacePool::kPlaces; ++k)             // the number of its block stands behind every place (written at the block's start, and by the exe's trim): a place that holds another number is no pool of the game
            if (block.places[k].block != static_cast<std::uint32_t>(i)) return check.fail("block number of a place", block.places[k].block, "is not the number of its block (every place holds it)");
        PlacePool::Slab slab;
        native64::setPointer(slab.places, at);
        slab.serial = to.nextSerial++;
        slab.changed = false; slab.dirtyFrom = PlacePool::kPlaces; slab.dirtyTo = 0;
        slab.freeCount = block.freeCount;
        std::memcpy(slab.freeStack, block.freePlaces, sizeof slab.freeStack);   // the whole stack, also the words above the count: the shell gives them back as they were
        for (std::uint32_t k = 0; k < PlacePool::kPlaces; ++k) slab.life[k] = 1;   // in use, but for the places on the stack
        for (std::uint32_t k = 0; k < slab.freeCount; ++k) {
            if (slab.freeStack[k] >= PlacePool::kPlaces) return check.fail("block free stack", slab.freeStack[k], "is no place of the block");
            slab.life[slab.freeStack[k]] = 0;
        }
        to.slabs.push_back(slab);
    }
    if (from.firstWithSpace != PlacePool::kNone && to.slabs[from.firstWithSpace].freeCount == 0) return check.fail("firstWithSpace +34", from.firstWithSpace, "is a block with no free place");
    to.room = list.capacity;
    to.firstWithSpace = from.firstWithSpace;
    to.listChanged = to.firstChanged = false;
    return true;
}

// where the free stack and count of block i are written: the block itself, or a copy (the round-trip check)
template <class SlabOf> void exportTo(const PlacePool& from, Shell& to, SlabOf slabOf) {
    auto& list = to.blocks;
    bool same = !from.listChanged || (list.count == static_cast<std::int32_t>(from.slabs.size()) && list.capacity == from.room);
    for (std::size_t i = 0; same && from.listChanged && i < from.slabs.size(); ++i) same = list.items.get()[i].address == native64::shellAddress(from.slabs[i].places);
    if (!same) {
        list.count = 0;                                                   // the blocks are not ended: the book keeps them
        list.reserve(from.room);                                          // the game's own growth: a block of the room, the old one let go
        for (std::size_t i = 0; i < from.slabs.size(); ++i) list.items.get()[i].address = native64::shellAddress(from.slabs[i].places);
        list.count = static_cast<std::int32_t>(from.slabs.size());
    }
    if (from.firstChanged) to.firstWithSpace = from.firstWithSpace;
    for (std::size_t i = 0; i < from.slabs.size(); ++i) {
        if (!from.slabs[i].changed) continue;                              // a block the row did not touch keeps what the row left in it (a made-up count can make a row write over it, as the exe's row does)
        Block& block = slabOf(i, from.slabs[i]);
        for (std::uint16_t k = from.slabs[i].dirtyFrom; k < from.slabs[i].dirtyTo; ++k) block.freePlaces[k] = from.slabs[i].freeStack[k];   // the words a give wrote (a take writes none)
        block.freeCount = from.slabs[i].freeCount;
    }
}

struct Row { std::uint32_t va; const char* name; bool givesSelf = false; };
struct Curves {
    using Type = CurvePool;
    static constexpr auto name = "CurvePool";
    static auto shell() { return curvePoolShell(); }
    static auto& pool() { return effectsOwner().curves; }
    static bool made() { return effectsOwnerMade(); }
    static void forget() { effectsOwnerForget(); }
};
struct WeakSlots {
    using Type = shared_weak_owner::WeakPool;
    using Owner = shared_weak_owner::WeakHandleOwner;
    static constexpr auto name = "WeakPool";
    static auto shell() { return shared_weak_owner::weakPoolShell(); }
    static auto& pool() { return Owner::get().pool; }
    static bool made() { return Owner::made(); }
    static void forget() { Owner::forget(); }
};
template<class Binding>
struct PoolTwin {
    inline static bool imported = false;
    static int importShell(std::uint32_t given, bool givesSelf, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) {
        native64::Check check;
        check.known = known; native64::rememberKnown(known);
        imported = false;
        Binding::forget();
        if (check.pointer(Binding::shell(), sizeof(Shell), "the pool") && importFrom(*reinterpret_cast<const Shell*>(static_cast<std::uintptr_t>(Binding::shell())), Binding::pool(), check)
            && (!givesSelf || isPlaceInUse(Binding::pool(), given, check))) { imported = true; return 1; }
        Binding::forget();
        if (why && whyBytes) std::snprintf(why, whyBytes, "%s", check.why);
        return 0;
    }
    static int importRow(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) { return importShell(self, false, known, why, whyBytes); }
    // A row whose `this` is the place it gives back. A place of a flight capture lies in no block of the made-up pool: the exe then writes a strange number on the free stack
    // and the owner refuses the give (925470 in the gate of B10.101). The game never holds that state, so it is no case.
    static int importGive(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) { return importShell(self, true, known, why, whyBytes); }
    static bool isPlaceInUse(typename Binding::Type& pool, std::uint32_t place, native64::Check& check) {
        if (pool.handleOf(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(place)))) return true;
        return check.fail("the place given back", place, "is no place in use of the pool");
    }
    static void exportAll() {
        if (!imported || !Binding::made()) return;
        const x32::Cpu saved = *x32::cur();                                    // the export may grow the list by the game's allocator (a call): the registers the row left (its answer in eax) are what the judge compares
        exportTo(Binding::pool(), *reinterpret_cast<Shell*>(static_cast<std::uintptr_t>(Binding::shell())), [](std::size_t, const PlacePool::Slab& slab) -> Block& { return *blockAt(native64::shellAddress(slab.places)); });
        *x32::cur() = saved;
    }
    static void exportRow(std::uint32_t) { native64::exportEverything(); }
    // export(import(x)) == x on every byte the twin covers: the export goes into copies that start with every covered byte turned over (the list's three words keep theirs: an unchanged list is not rebuilt)
    static int checkShell(std::uint32_t given, bool givesSelf, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) {
        native64::Check check;
        check.known = known;
        if (!check.pointer(Binding::shell(), sizeof(Shell), "the pool")) { if (why && whyBytes) std::snprintf(why, whyBytes, "%s", check.why); return 0; }
        const Shell& shell = *reinterpret_cast<const Shell*>(static_cast<std::uintptr_t>(Binding::shell()));
        typename Binding::Type probe;
        if (!importFrom(shell, probe, check) || (givesSelf && !isPlaceInUse(probe, given, check))) { if (why && whyBytes) std::snprintf(why, whyBytes, "%s", check.why); return 0; }
        Shell head;
        std::memcpy(static_cast<void*>(&head), &shell, sizeof head);
        head.firstWithSpace = ~shell.firstWithSpace;
        std::vector<Block> tails(probe.slabs.size());
        for (std::size_t i = 0; i < tails.size(); ++i) {
            const Block& real = *blockAt(native64::shellAddress(probe.slabs[i].places));
            std::memcpy(static_cast<void*>(&tails[i]), &real, sizeof real);
            for (auto& word : tails[i].freePlaces) word = static_cast<std::uint16_t>(~word);
            tails[i].freeCount = static_cast<std::uint16_t>(~real.freeCount);
        }
        probe.listChanged = probe.firstChanged = true;
        for (auto& slab : probe.slabs) { slab.changed = true; slab.dirtyFrom = 0; slab.dirtyTo = PlacePool::kPlaces; }   // the check writes every block back
        exportTo(probe, head, [&tails](std::size_t i, const PlacePool::Slab&) -> Block& { return tails[i]; });
        const char* wrong = nullptr;
        if (head.firstWithSpace != shell.firstWithSpace) wrong = "firstWithSpace +34";
        for (std::size_t i = 0; !wrong && i < tails.size(); ++i) {
            const Block& real = *blockAt(native64::shellAddress(probe.slabs[i].places));
            if (std::memcmp(tails[i].freePlaces, real.freePlaces, sizeof real.freePlaces) != 0 || tails[i].freeCount != real.freeCount) wrong = "the free stack or count of a block";
        }
        if (wrong) { if (why && whyBytes) std::snprintf(why, whyBytes, "PlacePool %s: export(import) differs (%s)", wrong, kNotes); return -1; }
        return 1;
    }
    static int checkRow(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) { return checkShell(self, false, known, why, whyBytes); }
    static int checkGive(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) { return checkShell(self, true, known, why, whyBytes); }   // the judge asks this before it runs the case

    static void forgetImported(void*) { imported = false; }
    template<std::size_t N> static bool registerRows(const Row (&entries)[N]) {
        static FsTwinRow rows[N];
        native64::addExporter(&exportAll);
        {                                                                      // the harness's "forget every owner": a run that took no pool in must not write one back
            std::lock_guard<std::mutex> sets(ownerSetsMutex());
            ownerSets().push_back(&imported);
            ownerResetters().push_back(&forgetImported);
        }
        for (std::size_t i = 0; i < N; ++i) {
            rows[i] = FsTwinRow{entries[i].va, native64::kTwinImport | native64::kTwinExport | native64::kTwinShared, 0, 0, 0, Binding::name, entries[i].name, kNotes, nullptr, entries[i].givesSelf ? &importGive : &importRow, &exportRow, entries[i].givesSelf ? &checkGive : &checkRow, nullptr};
            native64::addTwinRow(&rows[i]);
        }
        return true;
    }
};
// The rows that reach the pool: the exe's two functions on it (B004A0 takes, B00090 gives), the maker of a curve (AFBF60), and every function that holds a call of B004A0, B00090 or AFBF60
// in the machine code (call graph of the exe read by a scan, 20/12) or calls one that does: the particle kinds' loaders (they make curves), destroyers (they give them back), and the
// destructors and Delete rows that call a destroyer by its address. A row's C++ (readable, generated, or the lift of the exe) reaches the owner's pool through the exe's own addresses
// (K3 or call), which our rows answer; a row of the list that is not registered would run its C++ against an empty owner, and the exe against the made-up pool.

constexpr Row kRows[] = {
    {0xB004A0, "takeCurve"}, {0xB00090, "giveCurve", true}, {0xAFBF60, "makeCurve"},
    {0xAF81C0, "ParticleParameter_ScalarDeletingDtor", true}, {0xAF8400, "ParticleParameterPtr_Delete"}, {0xAF8A40, "ObjectParticleType_Destroy"}, {0xAF8BD0, "ObjectParticleDefinition_LoadText"},
    {0xAF9D00, "ParticleDefinition_LoadBaseParameter"}, {0xAFA100, "ParticleDefinition_DestroyBase"}, {0xB00980, "ParticleTypeDefinition_LoadParameter"}, {0xB00FB0, "ParticleTypeBase_Destroy"},
    {0xB01D60, "SmartAreaEmissionDefinition_Destroy"}, {0xB02210, "SmartAreaEmissionDefinition_Load"}, {0xB02C40, "SphereEmissionDefinition_Destroy"}, {0xB02FD0, "SphereEmissionDefinition_Load"},
    {0xB039F0, "ConeEmissionDefinition_Destroy"}, {0xB03EC0, "ConeEmissionDefinition_Load"}, {0xB05940, "AxialParticleType_Destroy"}, {0xB064A0, "AxialParticle_LoadDefinition"},
    {0xB07730, "FloatingParticleType_Destroy"}, {0xB07D60, "FloatingParticleDefinition_Load"}, {0xB088B0, "SpriteParticleType_Destroy"}, {0xB08AC0, "SpriteParticleDefinition_Load"},
    {0xB0A4E0, "TracerParticleType_Destroy"}, {0xB0AD50, "TracerParticleDefinition_LoadText"},
    {0xAF8BB0, "ObjectParticleType_ScalarDeletingDestructor"}, {0xAFA350, "ParticleDefinition_DeleteBase"}, {0xB008C0, "AxialParticleDefinition_ScalarDeletingDestructor"},
    {0xB008E0, "FloatingParticleDefinition_ScalarDeletingDestructor"}, {0xB00900, "SpriteParticleDefinition_ScalarDeletingDestructor"}, {0xB01130, "ParticleTypeBase_ScalarDeletingDestructor"},
    {0xB01EA0, "SmartAreaEmissionDefinition_Delete"}, {0xB02FB0, "SphereEmissionDefinition_Delete"}, {0xB03B40, "ConeEmissionDefinition_Delete"}, {0xB05CE0, "AxialParticleBase_ScalarDeletingDestructor"},
    {0xB07C60, "FloatingParticleBase_ScalarDeletingDestructor"}, {0xB089C0, "SpriteParticleBase_ScalarDeletingDestructor"}, {0xB0A820, "TracerParticleType_ScalarDeletingDestructor"},
};
constexpr Row weakRows[] = {
    {0x924D20, "takeWeakSlot"}, {0x924D30, "giveWeakSlot", true}, {0x925470, "deleteWeakSlot", true},
    {0x925490, "construct"}, {0x925540, "destroy"},
    {0x42A830, "CameraMover_DestructBase"},
    {0x432750, "CameraMover_ConstructBase"},
    {0x487380, "ClassEntity37_DestructBase"},
    {0x489F30, "ClassEntity37_ConstructBase"},
    {0x4DE610, "Game_ConstructWorld"},
    {0x502480, "TacticalLibraryPreview_SetupEnvironment"},
    {0x6E7B00, "ProjectileTickableEntity_Construct"},
    {0x6E7DE0, "Bullet_Destruct"},
    {0x748A40, "StationaryProp_Construct"},
    {0x748B70, "StationaryProp_Destruct"},
    {0x78DBA0, "OceanEnvironment_InitWaterParticles"},
    {0x78DCF0, "OceanEnvironment_InitBeams"},
    {0x80D690, "EntityPath_Construct"},
    {0x80D700, "EntityPath_Destruct"},
    {0x925780, "Entity_DestructBase"},
    {0x925BD0, "HitRecordListClear"},
    {0x925CE0, "SceneNode_Construct"},
    {0x925F00, "Entity_ScalarDeletingDtor"},
    {0x926420, "EntityFullPathName"},
    {0x926700, "DeferredEntityEventQueue_Drain"},
    {0x928630, "GameEntity_Construct"},
    {0x9287B0, "GameEntity_Destruct"},
    {0x929E50, "TickableGameEntity_Construct"},
    {0x92A040, "TickableGameEntityDestruct"},
    {0x93CCC0, "Simple3dScene_Init"},
    {0xA31730, "AiController_Construct"},
    {0xA32460, "AiController_DestructBody"},
    {0xAC59A0, "GuiLayer_AcquireCameraStore"},
    {0xADD1B0, "TerrainHeightField_Destroy"},
    {0xADD290, "TerrainHeightField_Construct"},
    {0xAE9870, "TerrainWeakLink_Construct"},
    {0xAE9930, "TerrainWeakLink_Destruct"},
    {0xB4F560, "DistortionOwner_Initialize_D61F1C"},
    {0xB72430, "NativeScene_Destruct"},
    {0xB724E0, "NativeScene_Construct"},
    {0xB72580, "CG_scalar_deleting_dtor_00b72580"},
    {0xBA1400, "OceanWaveFieldBase_Construct"},
    {0xBA2E60, "OceanBeams_Destruct"},
    {0xBA3A60, "OceanBeams_Construct"},
    {0xBA42A0, "OceanWaterParticles_Destruct"},
    {0xBA43B0, "OceanWaterParticles_Construct"},
    {0xBA6F70, "OceanWaveField_DeletingDestructorThunk"},
    {0xBA7530, "OceanHeightGenerator_InitializePasses"},
    {0xBB0C90, "CoastMesh_Destruct"},
    {0xBB0E30, "CoastMesh_Construct"},
    {0xBBDFF0, "Atmosphere_Construct"},
    {0xBBE1A0, "Atmosphere_DestructBody"},
    {0xC5E849, "EHHandler@00c5e849"},
    {0xC61CB0, "EH_SceneRecordMap_Insert_DestroyCompletedMessage_00C61CB0"},
    {0xC7F9D0, "Unwind@00c7f9d0"},
    {0xC85C20, "Unwind@00c85c20"},
    {0xC8F9A8, "EH_handler_00c8f9a8"},
};
// The sea already has a twin. Keep its checks and export both owners together.
template<std::uint32_t Address>
struct WithWeakPool {
    inline static FsTwinRow original{};
    using Known = int (*)(std::uint32_t, std::uint32_t);
    static int import(std::uint32_t self, Known known, char* why, std::uint32_t size) {
        int result = original.import_shell(self, known, why, size);
        return result == 1 ? PoolTwin<WeakSlots>::importRow(self, known, why, size) : result;
    }
    static int check(std::uint32_t self, Known known, char* why, std::uint32_t size) {
        int result = original.check_shell(self, known, why, size);
        return result == 1 ? PoolTwin<WeakSlots>::checkRow(self, known, why, size) : result;
    }
    static void add() {
        static native64::TwinExtension extra{Address, [](FsTwinRow& row) {
            original = row;
            row.import_shell = &import;
            row.check_shell = &check;
        }};
        native64::extendTwinRow(&extra);
    }
};
bool registerRows() {
    WithWeakPool<game::exe::fn::ocean::BSP_OceanWaveFieldBase_Destruct>::add();
    WithWeakPool<game::exe::fn::ocean::constructField>::add();
    WithWeakPool<game::exe::fn::ocean::createField>::add();
    return PoolTwin<Curves>::registerRows(kRows) && PoolTwin<WeakSlots>::registerRows(weakRows);
}
const bool registered = registerRows();
}  // namespace
}  // namespace effects
