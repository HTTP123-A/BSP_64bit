// by hand: fix_network, 15.12.2026; the judge: weak
#include "h8d8a70_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h8d8a70 {
namespace {
bool isOneOf(char letter, s32 letters) { return exe::strchr(letters, s32(letter)) != 0; }
// looks at the next letter without taking it (the exe has this written out in many places)
void peek(SceneTokenizer* self) {
    if (self->hasNext) return;
    if (self->position >= self->length) {
        self->atEnd = 1;
        self->next = 0;
        return;
    }
    self->next = self->text[self->position++];
    self->hasNext = 1;
    if (self->next == '\n') ++self->line;
}
void take(SceneTokenizer* self) {
    self->current = self->next;
    self->hasNext = 0;
}
void readToken(SceneTokenizer* self) {
    for (;;) {                                                            // blanks and comments
        do {
            peek(self);
            if (!isOneOf(self->next, g_E0C940)) break;
            take(self), peek(self);
        } while (!self->atEnd);
        take(self), peek(self);
        if (self->current == '/' && self->next == '/') {
            while (!self->atEnd && self->next != '\n') take(self), peek(self);
            take(self);
            exe::SceneTokenizer_PeekByte(self);
        }
        else if (self->current == '/' && self->next == '*') {
            while (!self->atEnd && !(self->current == '*' && self->next == '/')) take(self), peek(self);
            take(self), peek(self);
        }
        else break;
        if (self->atEnd) return;
    }
    if (isOneOf(self->current, self->delimiters)) {                       // a token of its own
        exe::strncat(self->token, &self->current, 1);
        return;
    }
    if (self->current == '"') {
        self->quoted = 1;
        while (!self->atEnd) {
            if (exe::SceneTokenizer_PeekByte(self) == '"') {
                exe::SceneTokenizer_AdvanceByte(self);
                return;
            }
            exe::strncat(self->token, &self->next, 1);
            take(self);
            exe::SceneTokenizer_PeekByte(self);
        }
        return;
    }
    exe::strncat(self->token, &self->current, 1);
    while (!self->atEnd) {
        if (isOneOf(exe::SceneTokenizer_PeekByte(self), g_E0C940)) return;
        if (isOneOf(exe::SceneTokenizer_PeekByte(self), self->delimiters)) return;
        exe::strncat(self->token, &self->next, 1);
        take(self);
        exe::SceneTokenizer_PeekByte(self);
    }
}
// 8D8A70
char* SceneTokenizer_PeekToken(SceneTokenizer* self) {
    if (self->tokenReady) return self->token;
    self->quoted = 0;
    self->field_80A = self->atEnd;
    self->token[0] = 0;
    exe::SceneTokenizer_PeekByte(self);
    if (!self->atEnd) readToken(self);
    self->tokenReady = 1;
    return self->token;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneTokenizer_PeekToken), "auto_scene", "SceneTokenizer_PeekToken", GAME_MEMBER(SceneTokenizer_PeekToken)},
};
extern "C" const x32::Fn k3a_008D8A70 = GAME_MEMBER(SceneTokenizer_PeekToken); extern "C" void k3_008D8A70(x32::Cpu& c) { k3a_008D8A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
