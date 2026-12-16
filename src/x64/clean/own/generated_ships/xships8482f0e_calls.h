// xships8482f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8482f0e_types.h"

namespace game::xships8482f0e {

namespace exe {
inline Shipyard* operator_new(Word a1) { return call<Shipyard*>(0xBF55BE, 0, {a1}); }
inline bool STL_Vector_Buy(Word self, Word a1) { return call<bool>(0x664120, self, {a1}); }
inline s32 function_847340(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00847340, 0x847340, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_847FE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00847FE0, 0x847FE0, 0, {a1, a2, a3}); }
inline Unit* Shipyard_Construct(Word self, Word a1) { return call<Unit*>(0x848080, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
}
}
