// vdc_r64.h - B10 [vdclass] remote64=1: vdr::BuildPlan on the 64-bit worker (logic-64, 09/12/2026). CHUA THU trong game.
// Implementation: vdc_r64.cpp; worker op: MOD\migrate\logic64\include\lg_vdc64.h.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace ultra::vdc64 {
void Init();   // reads [vdclass] remote64, starts the worker channel (once, at install)
bool On();
// true = the worker planned it: verdict 0 Ok / 1 Null / 2 Fallback (why), plan bytes; false = plan locally
bool Plan(const std::vector<uint8_t>& row, int32_t id, bool retain, bool pc24, int& verdict, std::string& why, std::vector<uint8_t>& plan);
void Counters(long long& remote, long long& local);
void Report();
}  // namespace ultra::vdc64
