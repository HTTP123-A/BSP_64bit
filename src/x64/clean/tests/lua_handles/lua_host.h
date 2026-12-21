// lua_host.h - the game's own Lua (own/lua64.cpp as it is) with a small stand-in for the game around it: guest memory, guest stack, the pool.
#pragma once
#include <cstdint>

namespace lua_host {
using State = std::uint32_t;                                                  // address of the lua_State: guest memory, below 4 GB
using Function = int (*)(State);                                              // a function for scripts; returns the count of its results
using GameFunction = int (*)(std::uint32_t target, std::uint32_t self, std::uint32_t argument, std::uint32_t& result);      // the bytes it takes off the stack; -1: not one of these
void setGame(GameFunction);
State open();
void openBase(State);                                                         // pcall, type, assert, error
void close(State);
std::uint32_t guestBlock(std::uint32_t bytes);                                // memory of the pool, for the test's game objects
void freeBlock(std::uint32_t at);
const char* run(State, const char* text);                                     // null = ran; else the error
void bind(State, const char* name, Function);
double number(State, const char* name);                                       // a global number; -1 when it is nil
// what a binding needs
std::uint32_t pointerField(State, int argument, const char* name);            // argument.name as a light userdata, 0 when it is none
std::uint32_t pointer(State, int argument);
void pushPointer(State, std::uint32_t word);
void pushNumber(State, double);
void pushTable(State);
void setField(State, const char* name);                                       // the top value becomes a field of the table below it
void setGlobal(State, const char* name);                                      // the top value becomes a global
void pop(State);
void collect(State);                                                          // a full garbage collection
void pushThreadWith(State, std::uint32_t word);                               // a coroutine with the word on its stack
void pushClosureWith(State, std::uint32_t word);                              // a C function with the word as its up-value
void pushUserdata(State, std::uint32_t word);                                 // 8 bytes, the word in the second half
}  // namespace lua_host
