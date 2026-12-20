#include "pass_model.h"
// crit5_1219: MaterialPass_BindGeometryAndDraw (00B44750): its C++ (render_core/bind_geometry.cpp) was not in the judge (fs_unlinked: every case 'C++ status 7', verdict crash, 3/32
// branches); build_judge.sh links it now. Same renderer, pass and packet as 00B43410 (pass_model.h) plus 1..3 vertex streams, the index buffer and the instance count of the section.
SETUP(0x00B44750) { const u32 pk = pass_model(self, true); arg(1) = pk; }
