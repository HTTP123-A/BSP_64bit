// shared_part.h - a part of an archive that is held by copies: the last copy that goes closes the part. It has the class table of an archive, so the loaders use it like one.
// Made by openPart / partOf in own/mission/archive_text.cpp.
#pragma once
#include "own/mission/archive.h"
#include "own/shared/owners.h"

namespace mission { struct SharedPart { u32 table; Ref<s32> users; Ref<const Archive> archive; }; }
