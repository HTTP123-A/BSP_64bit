// lua_reader_inplace.h (ax 13/12, CHUA THU): LuaReader_Construct(reader, LuaObject by value) on the saved Lua data of an entity, as the exe does it.
// 9238A0 stores the ADDRESS of the LuaObject in the LuaState list (B67720) and 4425C0 unlinks it by address (B67700 -> B66DE0), so the object must be
// built in the argument slot itself. A copy of its 5 dwords leaves a dangling stack pointer in the list. Same code as l3e_saved_lua_reader_x86.
#pragma once
#if defined(BSP_X86)
__declspec(noinline) inline void saved_lua_reader_inplace(unsigned ent, unsigned reader) {
    x32::asm_call_object(0x9238A0, ent, 0x14, 0x4425C0, reader);
















}
#endif
