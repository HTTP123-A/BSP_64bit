#include "scene_transfer.h"
#include "scene_pending.h"

namespace {
using namespace scene_effect;
struct UpdateCalls : ChildMemory<GameMemory> {
    template<class Callback> Callback method(Address obj, unsigned byteOffset) {
        return reinterpret_cast<Callback>(slot(slot(obj)+byteOffset));
    }
    void tick(Address obj,float dt,Address argument) {
        method<void (__thiscall*)(Address,float,Address)>(obj,40)(obj,dt,argument);
    }
    bool ready(Address obj) {
        return method<unsigned char (__thiscall*)(Address)>(obj,8)(obj)!=0;
    }
    void finish(Address obj) {
        auto callback=method<void (__thiscall*)(Address)>(obj,48);
        get<ChildFields>(obj).active=0;
        callback(obj);
    }
    Address create(Address definition,Address owner) {
        return method<Address (__thiscall*)(Address,Address)>(definition,24)(definition,owner);
    }
    void retain(Address obj) {
        get<unsigned (__stdcall*)(unsigned*)>(0xce221c)(&get<ChildFields>(obj).refs);
    }
    void release(Address obj) {
        if (!get<unsigned (__stdcall*)(unsigned*)>(0xce2220)(&get<ChildFields>(obj).refs))
            method<void (__thiscall*)(Address)>(obj,0)(obj);
    }
    void append(Address owner,Address source) {
        using Append=void (__thiscall*)(ReferenceList*,Address*);
        reinterpret_cast<Append>(0x867320)(&get<ReferenceList>(owner+24),&get<Address>(source));
    }
    void erase(ReferenceList& list,Address& cursor) {
        using Erase=void (__thiscall*)(ReferenceList*,Address*);
        reinterpret_cast<Erase>(0x867210)(&list,&cursor);
    }
};
}
// ECX and stack arguments follow the original child entry. EDX is unused.
extern "C" __declspec(noinline) void __fastcall sceneUpdate(Address owner, Address, float dt, Address argument) {
    UpdateCalls calls;
    const Address definitionSet=calls.slot(owner+132);
    updateActive(owner,calls.get<Effect>(owner).children,calls.slot(definitionSet+8),dt,argument,calls);
    updatePending(calls.get<ReferenceList>(owner+24),calls.get<OwnerFields>(owner).updates,
                  dt,argument,calls.get<float>(0xd7a218),calls);
    __asm movss xmm0,dt
}
