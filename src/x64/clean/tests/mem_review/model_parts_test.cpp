// model_parts_test.cpp - models and classes whose parts are more, or fewer, than the loader counted on: a plane with 21 ConvexObjects (7D5D20), a skin with more weight names than skin items
// (B79BC0), a landing troop class without movements (49FC80).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_mixed/xshared7c32c3l_01.cpp"
#include "../../own/generated_camera_and_input/xcamera_and_inputb79bc0f_01.cpp"
#include "../../own/generated_scene/xscene49f9b0e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
struct Reached {};
namespace game::planes { Airframe& airframeOf(Plane*) { static Airframe one; return one; } }

static u32 plane(u32 parts) {                                                // the word after the caller's arguments, where the exe wrote the 21st shape
    guest_test::lenient = true; guest_test::logged = 0; static u32 visual; visual = block(0x60); const u32 p = block(0x1000), model = block(0x200), list = block(8 * parts), shape = block(0x30); word(p + 0x360) = model; word(p + 0x538) = block(0x700); word(p) = block(0x20); static u32 settings; settings = block(0x100); stub(fn::settings::tuning, [](Cpu& c) { answer(c, settings); }); word(model + 0x160) = visual; word(p + 0x3C) = 1;
    word(visual + 0x50) = list; word(visual + 0x54) = list + 8 * parts; for (u32 i = 0; i < parts; ++i) word(list + 8 * i) = shape; for (u32 i = 0; i < 0x30; i += 4) word(shape + i) = 0x11111111;
    stub(fn::entity::getVisualClassField160, [](Cpu& c) { answer(c, visual); }); stub(fn::memory::takeBytes, [](Cpu& c) { answer(c, block(arg(c, 0))); }); stub(fn::entity::refreshWorld, [](Cpu&) { throw Reached{}; });
    Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 0x200; for (u32 i = 0; i < 0x200; i += 4) word(c.esp + i) = 0; const u32 entry = c.esp; word(entry + 4) = block(0x100); c.ecx = p; bool reached = false;
    try { x32::call(c, fn::planes::BSP_Plane_ReadPropertyBag); } catch (Reached) { reached = true; } CHECK(reached); u32 written = 0; for (u32 i = 8; i < 0x200; i += 4) written += word(entry + i) != 0; c.esp = esp; return written;
}
TEST("a plane model with 21 convex parts") { CHECK(plane(20) == 0); CHECK(guest_test::logged == 0); CHECK(plane(21) == 0); CHECK(guest_test::logged == 1); CHECK(plane(60) == 0); CHECK(guest_test::logged == 1); }
// plain code counts on the stack coming back as the exe's functions leave it: n arguments taken away
static void does(u32 function, int n, std::function<void(Cpu&)> f = [](Cpu& c) { answer(c, 0); }) { stub(function, [n, f](Cpu& c) { const u32 esp = c.esp; f(c); c.esp = esp + 4 + 4 * u32(n); }); }
TEST("a skin with more weight names than skin items") {
    static const u32 model = block(0x190), item = block(8), node = block(0x34), names = block(8), three = block(24), isKind = block(0x20), owner = block(8), bucket = block(0x1C), pair = block(8); static u32 bound = 9;
    word(isKind + 0xC) = 0x00F10000; does(0x00F10000, 1, [](Cpu& c) { answer(c, 1); }); word(model) = word(item) = isKind; word(node + 0x30) = model; word(pair) = node; word(pair + 4) = item; word(bucket + 0x14) = pair; word(bucket + 0x18) = pair + 8;
    word(names) = three; word(names + 4) = 3; for (u32 i = 0; i < 3; ++i) { const char* n[] = {"hip", "arm", "head"}; word(three + 8 * i) = u32(strlen(n[i])); word(three + 8 * i + 4) = text(n[i]); }
    does(fn::camera::BSP_ResourceInstance_GetCompactTrackBindingRange, 1); does(fn::crt::newMemory, 0); does(fn::postprocessNodeTracks::resize, 1); does(fn::files::BSP_ResourceInstance_GetNodeCount, 0); does(fn::models::BSP_TrackItem_RegisterAnimationNames, 1); does(fn::scene::typeSkinModel, 0); does(fn::scene::typeSkin, 0); does(fn::effects::geometry, 1);
    does(fn::camera::BSP_ResourceInstance_GetTrackBindingRange, 1, [](Cpu& c) { word(c.ecx + 4) = owner; word(c.ecx + 8) = bucket; word(c.ecx + 0xC) = 1; });
    does(fn::models::BSP_ResourceInstance_GetSkinBindingRange, 1, [](Cpu& c) {   // one skin item in the file, and in the frame of the caller one skin model
        const u32 frame = c.ecx - 0x64, models = block(4); word(models) = model; word(frame + 0x3C) = models; word(frame + 0x40) = 1; word(c.ecx + 4) = owner; word(c.ecx + 8) = bucket; word(c.ecx + 0xC) = 1; });
    does(fn::other::BSP_PostprocessPairs_Reserve, 1, [](Cpu& c) { word(c.ecx) = block(8 * arg(c, 0)); word(c.ecx + 8) = arg(c, 0); }); does(fn::models::BSP_SkinModel_ResizeBindings, 1, [](Cpu& c) { CHECK(c.ecx == model); word(model + 0x184) = block(0x60 * arg(c, 0)); word(model + 0x188) = arg(c, 0); });
    does(fn::scene::boneNames, 0, [](Cpu& c) { answer(c, names); }); does(fn::files::BSP_ResourceInstance_GetItemCount, 0, [](Cpu& c) { answer(c, 1); }); does(fn::files::BSP_ResourceInstance_GetItem, 1, [](Cpu& c) { answer(c, item); }); does(fn::models::BSP_SkinItem_GetName, 0, [](Cpu& c) { answer(c, three + 16); }); does(fn::models::BSP_SkinItem_GetScalar, 0, [](Cpu& c) { answerFloat(c, 1); });
    does(fn::models::BSP_SkinItem_GetAngles, 0); does(fn::models::BSP_SkinItem_GetTranslation, 0); does(fn::other::stricmp, 0, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); }); does(fn::models::BSP_SkinModel_BindNode, 5, [](Cpu& c) { bound = arg(c, 0); CHECK(c.ecx == model); }); stub(fn::models::BSP_SkinModel_FinalizeBindings, [](Cpu&) { throw Reached{}; });
    bool reached = false; const u32 esp = x32::cur()->esp; try { Cpu& c = *x32::cur(); c.esp -= 4; c.ecx = block(0x100); x32::call(c, fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge); } catch (Reached) { reached = true; } x32::cur()->esp = esp; CHECK(reached); CHECK(bound == 2); CHECK(word(model + 0x188) == 3);
}
TEST("a landing troop class without movements") {
    guest_test::lenient = true; static const u32 type = block(0x80); static u32 lists = 0; stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); });
    stub(fn::other::STL_CheckedNativeStringVector_Append_00450540, [](Cpu& c) { CHECK(word(arg(c, 0)) > 0); lists |= 1u << ((c.ecx - type - 0x3C) / 16); const u32 one = block(8); word(c.ecx + 4) = one; word(c.ecx + 8) = one + 8; });
    setText(v::text::AnimRun, "AnimRun"); setText(v::text::AnimFire, "AnimFire"); setText(v::text::AnimDie, "AnimDie"); setText(v::text::AnimIdle, "AnimIdle"); ::game::call(fn::models::BSP_SoldierType_ConstructWithAnims, type, {0, block(0x20)}); CHECK(lists == 15); CHECK(guest_test::logged == 4); CHECK(word(type + 0x38) == 1);
}
