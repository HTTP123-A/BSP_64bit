// mg_all.h - every math_geom port header (include this from other clusters, or the single header you need).
#pragma once
#include "mg_core.h"
#include "mg_vec.h"
#include "mg_mat.h"
#include "mg_geom.h"
#include "mg_xform.h"
#include "mg_rand.h"
#include "mg_fast.h"   // o_port_entry_cost step d: plain C++ core of the hottest leaves (mgf::)
#include "mg_geom2.h"   // stage11 agent rl: clean ports of the former rest_lift (fxlift) math_geom functions
#include "mg_geom3.h"   // stage11_wire agent D: 85E4D0 RotateByAngularVelocity (+ B63F10 LookAt), value cores of 480A90 / 6058A0 / 92D000
