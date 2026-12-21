#pragma once
#include "../lanec_shared_layouts/xlayout42dfd0_calls.h"

namespace game::xlayout42dfd0::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_53* function_659B40() { return callVia<Object_53*>(k3_00659B40, game::exe::fn::other::fn_659B40, 0); }
inline Object_12* function_659BE0(Word a1, Word a2, Word a3) { return callVia<Object_12*>(k3_00659BE0, game::exe::fn::menu::fn_659BE0, 0, {a1, a2, a3}); }
inline s32 function_662FB0(Word self, Word a1) { return callVia<s32>(k3_00662FB0, game::exe::fn::other::fn_662FB0, self, {a1}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665040(Word self, Word a1) { return callVia<s32>(k3_00665040, game::exe::fn::other::fn_665040, self, {a1}); }
inline Object_58* function_66E770(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_58*>(k3_0066E770, game::exe::fn::scene::fn_66E770, self, {a1, a2, a3, a4}); }
inline Object_1* function_6876D0(Word self) { return callVia<Object_1*>(k3_006876D0, game::exe::fn::other::fn_6876D0, self); }
inline Object_1* function_687BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_00687BD0, game::exe::fn::network::fn_687BD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_687D80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00687D80, game::exe::fn::other::fn_687D80, 0, {a1, a2, a3}); }
inline s32 function_687FA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00687FA0, game::exe::fn::network::fn_687FA0, 0, {a1, a2, a3}); }
inline Object_1* function_6880A0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_006880A0, game::exe::fn::other::fn_6880A0, self, {a1, a2, a3}); }
inline Object_1* function_688190(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_00688190, game::exe::fn::other::fn_688190, self, {a1, a2, a3}); }
inline s32 function_688310() { return callVia<s32>(k3_00688310, game::exe::fn::network::fn_688310, 0); }
}
