// x86 entry for 867EE0. The flush supplies the final return registers.
extern "C" void __stdcall sceneManagerBeforeFlush(void*,float,unsigned);
extern "C" __declspec(naked) void __stdcall sceneManagerEntry(float,unsigned) {
    __asm {
        push ecx
        push dword ptr [esp+12]
        push dword ptr [esp+12]
        push ecx
        call sceneManagerBeforeFlush
        mov ecx,[esp]
        mov edx,[ecx+10h]
        mov eax,[ecx+14h]
        lea eax,[edx+eax*4]
        call flushThunk
        pop ecx
        ret 8
flushThunk:
        push 08671A0h
        ret
    }
}
