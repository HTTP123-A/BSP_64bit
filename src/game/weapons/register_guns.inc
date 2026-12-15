// [guns], then [fast_guns], each with its line in dll\main.cpp
#include "../replace/guestfn.h"
namespace ultra { int IniInt(const char*, const char*, int); namespace fastguns { void Install(); } }
static const bool g_at_guns = (x32::at_install([] { if (ultra::IniInt("guns", "enabled", 0)) ultra::guns::Install(); }, 250), x32::at_install(&ultra::fastguns::Install, 251), true);
