// lua_binding turn 4 (claude3, port_lua_binding_1211, 11/12/2026): the 71 remaining bindings, one header per group.
// CHUA THU in game. Every group header lua_binding_t4_<tag>.h holds its bindings (namespace luabinding, template over
// H, same rules as lua_binding_more.h / lua_binding_t3.h) and defines LB_T4_LIST_<TAG>(X) = X(Name, entry) ...
// in the harness order of test\lb_t4_<tag>.py (BINDS).
//
// Build selection (harness work on one group while others are unfinished): define LB_T4_SEL plus LB_T4_SEL_<TAG>
// for each wanted group (build_ref.ps1 -Defines "/DLB_T4_SEL /DLB_T4_SEL_SESS"). Without LB_T4_SEL all groups.
#pragma once

#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_SESS)
#include "lua_binding_t4_sess.h"     // SessionMessage senders, messages, narrative, hints
#endif
#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_MOVCAM)
#include "lua_binding_t4_movcam.h"   // MovCam_* (LuaStateHolder)
#endif
#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_CAM)
#include "lua_binding_t4_cam.h"      // camera getters/setters, day time, light
#endif
#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_STL)
#include "lua_binding_t4_stl.h"      // STL vector / list walks
#endif
#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_ENT)
#include "lua_binding_t4_ent.h"      // entity setters / Put / TurnTo
#endif
#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_MISC)
#include "lua_binding_t4_misc.h"     // PrepareClass, Effect, GetDevice, AI ...
#endif
#if !defined(LB_T4_SEL) || defined(LB_T4_SEL_WPN)
#include "lua_binding_t4_wpn.h"      // GetPayload
#endif

#ifndef LB_T4_LIST_SESS
#define LB_T4_LIST_SESS(X)
#endif
#ifndef LB_T4_LIST_MOVCAM
#define LB_T4_LIST_MOVCAM(X)
#endif
#ifndef LB_T4_LIST_CAM
#define LB_T4_LIST_CAM(X)
#endif
#ifndef LB_T4_LIST_STL
#define LB_T4_LIST_STL(X)
#endif
#ifndef LB_T4_LIST_ENT
#define LB_T4_LIST_ENT(X)
#endif
#ifndef LB_T4_LIST_MISC
#define LB_T4_LIST_MISC(X)
#endif
#ifndef LB_T4_LIST_WPN
#define LB_T4_LIST_WPN(X)
#endif

// order = test\lb_harness.py T4_TAGS
#define LUABINDING_LIST_MORE(X)                                                                                       \
    LB_T4_LIST_SESS(X) LB_T4_LIST_MOVCAM(X) LB_T4_LIST_CAM(X) LB_T4_LIST_STL(X) LB_T4_LIST_ENT(X)                     \
    LB_T4_LIST_MISC(X) LB_T4_LIST_WPN(X)
