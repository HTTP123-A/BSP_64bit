// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h8f31a0_calls.h"

namespace game::h8f31a0 {
namespace {
// 8F31A0
// the lines "name = number;" of an enum, up to the closing brace
void SceneEnum_ReadSymbols(SceneEnum* self, SceneTokenizer* tokens) {
    while (std::strcmp(exe::SceneTokenizer_PeekToken(tokens), "}") != 0) {
        std::strcpy(g_symbolName, exe::SceneTokenizer_PeekToken(tokens));
        exe::SceneTokenizer_ConsumeToken(tokens);
        bool isRead = exe::SceneTokenizer_ExpectToken(tokens, kText_Equals);
        const s32 number = exe::SceneTokenizer_ReadInt(tokens, &isRead);
        if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(tokens), kText_Semicolon) == 0) exe::SceneTokenizer_ConsumeToken(tokens);
        exe::SceneEnum_InsertID(self, g_symbolName, number);
    }
    exe::SceneTokenizer_ExpectToken(tokens, kText_CloseBrace);
}

x32::Rep rows[] = {
    {0x8F31A0, "auto_scene", "SceneEnum_ReadSymbols", GAME_MEMBER(SceneEnum_ReadSymbols)},
};
const bool installed = install(rows);
}  // namespace
}
