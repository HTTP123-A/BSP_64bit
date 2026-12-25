// dialog_kills.h - a line of a dialog may call the mission script, and the script may end the running dialog (KillDialog: 4514A0; shipped: bsm_04, FAILED1 -> luaMissionFailed ->
// luaStopDialogues). Its record is freed then, so who called the script asks here before it goes on with the record.
#pragma once
#include "own/hot.h"

namespace menu {
inline x32::u32 runningDialogsKilled = 0;                                    // only counted up, on the thread of the scripts
}  // namespace menu
