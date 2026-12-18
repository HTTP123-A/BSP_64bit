// last46 g4: note lookup, actuator channel / block, Lua GetPosition / GetPlayerActWeapon, job pool dispatch, input defaults (claude2 last46_1312).
// CHUA THU trong game. 58C010 (main menu mission page, ~1000 instructions) is not here: work\g4_notes.md.
#define L46_ROWS_G4(X) \
    X(L46_71AD50, ::game::exe::fn::node::find, 5, (0x83, 0xEC, 0x08, 0x55, 0x56), l46_71ad50, 4, 0, nullptr, "Model_FindNoteNode") \
    X(L46_7DE1E0, ::game::exe::fn::planes::stepActuator, 8, (0x83, 0xEC, 0x08, 0xF3, 0x0F, 0x10, 0x41, 0x04), l46_7de1e0, 4, 0, l46_check_7de1e0, "PlaneActuatorChannel_Step") \
    X(L46_7DE9A0, ::game::exe::fn::planes::movePartsOfModel, 6, (0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1), l46_7de9a0, 0, 0, l46_check_7de9a0, "ActuatorBlock_PushPartAnimFrame") \
    X(L46_8A7B00, ::game::exe::fn::script::LuaBinding_GetPosition, 7, (0x6A, 0xFF, 0x68, 0x3A, 0xC3, 0xC9, 0x00), l46_8a7b00, 0, 0, l46_check_lua, "Lua_GetPosition") \
    X(L46_8BE2F0, ::game::exe::fn::script::LuaBinding_GetPlayerActWeapon, 7, (0x6A, 0xFF, 0x68, 0x34, 0xFD, 0xC9, 0x00), l46_8be2f0, 0, 0, l46_check_lua, "Lua_GetPlayerActWeapon") \
    X(L46_BE3150, ::game::exe::fn::scene::FrameJobPool_Dispatch, 9, (0x56, 0x57, 0x8B, 0xF1, 0xE8, 0x87, 0xFB, 0x00, 0x00), l46_be3150, 4, 0, l46_check_be3150, "JobPool_Dispatch") \
    X(L46_6AB820, ::game::exe::fn::camera::BSP_InputSettings_PreserveDefaultBindings, 5, (0x83, 0xEC, 0x44, 0x53, 0x55), l46_6ab820, 0, 0, l46_check_6ab820, "InputSettings_PreserveDefaultBindings")
