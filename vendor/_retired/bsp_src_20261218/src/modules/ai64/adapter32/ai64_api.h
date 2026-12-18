// ai64_api.h - the bots' target scores (gunbot.cpp, 0x9F5B70) take the distance owner - candidate from BSP.exe's world. See ai64.cpp.
#pragma once
#include <cstdint>

namespace ultra::ai64 {
void Install();
// the distance of the pair in this fixed step. false = no answer (counted by reason, first 40 logged): compute it from the positions.
bool MirrorDist(uint32_t ownerKey, uint32_t candKey, int pc, float& dist);
// [ai_clean] target=1 (gun_choice.cpp): the whole choice of a gun's target in BSP.exe. ai64.cpp carries the messages.
void InstallChoice(bool host);                    // hooks 0x9F5D30; host = BSP.exe answers questions
void InstallSwitch();                             // after every other hook (ai_clean.cpp)
bool ChoiceQuestion(uint32_t step, uint32_t frameNo, uint32_t waitUs, const void*& data, uint32_t& size, uint32_t& guns);   // the guns that choose in this step
void ChoiceAnswered(uint32_t step, const void* data, uint32_t size);   // data = payload of OP_AI64_CHOICE_OUT
void ChoiceNoFrame(uint32_t step);
}  // namespace ultra::ai64
