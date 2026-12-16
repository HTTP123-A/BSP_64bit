// xcamera_and_input5506c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input5506c0e_types.h"

namespace game::xcamera_and_input5506c0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_54ED10(Word self) { return call<s32>(0x54ED10, self); }
inline IdleCameraShot* function_54EEF0(Word self) { return callVia<IdleCameraShot*>(k3_0054EEF0, 0x54EEF0, self); }
inline s32 IdleCameraShot_Destroy(Word self) { return call<s32>(0x550390, self); }
inline IdleCameraShot* IdleCameraShot_Assign(Word self, Word a1) { return callVia<IdleCameraShot*>(k3_005506C0, 0x5506C0, self, {a1}); }
inline IdleCameraShot* IdleCameraShot_CopyConstruct(Word self, Word a1) { return callVia<IdleCameraShot*>(k3_005507E0, 0x5507E0, self, {a1}); }
inline IdleCameraShot* TMPL_IdleCameraShot_Copy(Word a1, Word a2, Word a3) { return callVia<IdleCameraShot*>(k3_005508A0, 0x5508A0, 0, {a1, a2, a3}); }
inline s32 function_550A10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00550A10, 0x550A10, 0, {a1, a2, a3}); }
inline IdleCameraShot* function_550AC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<IdleCameraShot*>(0x550AC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_550B50() { return callVia<s32>(k3_00550B50, 0x550B50, 0); }
inline s32 function_550BC0(Word a1, Word a2, Word a3) { return call<s32>(0x550BC0, 0, {a1, a2, a3}); }
inline s32 function_550BF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x550BF0, self, edx_, {a1, a2, a3, a4}); }
inline IdleCameraShot* TMPL_IdleCameraShot_UninitFillN(Word self, Word a1, Word a2, Word a3) { return callVia<IdleCameraShot*>(k3_00550DD0, 0x550DD0, self, {a1, a2, a3}); }
inline s32 TMPL_IdleCameraShot_DestroyRange(Word a1, Word a2) { return callVia<s32>(k3_00550E10, 0x550E10, 0, {a1, a2}); }
inline s32 IdleCameraShotVector_Tidy(Word self) { return call<s32>(0x550EF0, self); }
inline IdleCameraShot* function_550F40(Word self, Word a1, Word a2, Word a3) { return call<IdleCameraShot*>(0x550F40, self, {a1, a2, a3}); }
}
}
