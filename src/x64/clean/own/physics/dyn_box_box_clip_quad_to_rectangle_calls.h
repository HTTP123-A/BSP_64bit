#pragma once
#include "dyn_box_box_clip_quad_to_rectangle_types.h"

namespace game::physics_dyn_box_box_clip_quad_to_rectangle {

namespace exe {
inline s32 DYN_ClipPolygon_UpperPlane_C33710(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::DYN_ClipPolygon_UpperPlane_00C33710, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipPolygon_LowerPlane(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::DYN_ClipPolygon_LowerPlane_00C33CA0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipPolygon_UpperPlane(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::DYN_ClipPolygon_UpperPlane_00C34240, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipQuad_LowerPlane(Word self, Word edx_, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::DYN_ClipQuad_LowerPlane_00C347D0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
}
}
