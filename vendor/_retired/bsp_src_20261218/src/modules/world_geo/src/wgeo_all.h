// wgeo_all.h - every world_geo port header (port_world_geo_1211). luot 5 groups guarded by WGEO_L5_SEL / WGEO_L5_<TAG> (build.ps1 -Only).
#pragma once
#include "wgeo_flag.h"
#include "wgeo_trace.h"
#include "wgeo_misc.h"
#include "wgeo_pool.h"
#include "wgeo_geo.h"
#include "wgeo_l3.h"
#include "wgeo_l4.h"
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_DEBRIS)
#include "wgeo_l5_debris.h"
#endif
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_COAST)
#include "wgeo_l5_coast.h"
#endif
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_FLARE)
#include "wgeo_l5_flare.h"
#endif
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_GRID)
#include "wgeo_l5_grid.h"
#endif
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_TREE)
#include "wgeo_l5_tree.h"
#endif
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_HYB)
#include "wgeo_l5_hyb.h"
#endif
#if !defined(WGEO_L5_SEL) || defined(WGEO_L5_SYSC)
#include "wgeo_l5_sysc.h"
#endif
