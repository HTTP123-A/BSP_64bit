// packet_render.cpp - the per-draw functions of render_core (bind_geometry, apply_state) for packet.cpp, under own names: clean/ has the same sources in its module render_core, and boot.exe is linked with and without clean's library.
#include "packet_names.h"
#include "../clean/gen_src/modules/render_core/apply_state.cpp"
#include "../clean/gen_src/modules/render_core/bind_geometry.cpp"
#include "../clean/gen_src/modules/render_core/bind_geometry_runtime.cpp"
#include "../clean/gen_src/modules/render_misc/render_fields.cpp"
#include "../clean/gen_src/shared/n3/n3_shadow_cascade.cpp"
// B10.7: recompiled for the English log lines of the included gen_src text (the object cache did not see that include change)
