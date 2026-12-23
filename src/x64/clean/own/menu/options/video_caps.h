// video_caps.h - what the graphics card can run (video_caps.cpp: probed once, on first use; video_model.h Caps).
#pragma once
#include "video_model.h"
namespace bsp::video {
const Caps& caps();
}
