// lua_reader_inplace.h (ax 13/12, CHUA THU): LuaReader_Construct(reader, LuaObject by value) on the saved Lua data of an entity, as the exe does it.
// 9238A0 stores the ADDRESS of the LuaObject in the LuaState list (B67720) and 4425C0 unlinks it by address (B67700 -> B66DE0), so the object must be
// built in the argument slot itself. A copy of its 5 dwords leaves a dangling stack pointer in the list. Same code as l3e_saved_lua_reader_x86.
#pragma once
#if defined(_M_IX86)
__declspec(noinline) inline void saved_lua_reader_inplace(unsigned ent, unsigned reader) {
    __asm {
        push esi
        push edi
        mov esi, ent
        mov edi, reader
        sub esp, 0x14
        mov eax, esp
        push eax
        mov ecx, esi
        mov eax, 0x9238A0
        call eax                 // ret 4 -> ESP = the LuaObject
        mov ecx, edi
        mov eax, 0x4425C0
        call eax                 // ret 14h pops the by-value LuaObject
        pop edi
        pop esi
    }
}
#endif
