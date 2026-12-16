// ref_5484f0.inc - snapshot of the 005484F0 port (src/game/weapons/weapon/src/weapon_more5_a.h, main 8a101305b) BEFORE it read
// weapons/weapon_groups.h. The offline test runs this and the current port side by side. Do not edit; included inside namespace weapon::w5a.
template <class R, class E> inline void ref_hud_wg_update_t(E& e, u32 s) {
    if (e.r32(s + 0x40) == 0 || e.r32(s + 0x24) == 0) return;
    if (e.r32(e.r32(s + 0x20) + 0x14) == 0 || e.r32(A_G_PLAYER) == 0) return;
    if ((call_i(e, A_UNIT_IS_LOCAL_ROLE, e.r32(e.r32(s + 0x20) + 0x14), {0u}) & 0xFF) == 0) return;
    auto hud = [&]() { return e.r32(A_G_HUD); };
    auto game = [&]() { return e.r32(A_G_GAME); };
    auto al = [](u32 v) { return (v & 0xFF) != 0; };
    auto vt5c = [&](u32 o, u32 k) { return call_i(e, vfn(e, o, 0x5C), o, {k}); };
    auto vt34 = [&](u32 w, u32 a) { call_v(e, vfn(e, w, 0x34), w, {a}); };
    auto pressed = [&](u32 a) { return call_i(e, A_INPUT_WAS_PRESSED, game(), {a}); };
    auto held = [&](u32 a) { return call_i(e, A_INPUT_IS_HELD, game(), {a}); };
    auto unit0 = [&]() { return e.r32(e.r32(s + 0x20) + 0x14); };
    if (e.r8(s + 0x108) != 0) {
        e.w8(s + 0x108, 0);
        const u32 p = e.r32(A_G_PLAYER);
        if (e.r8(p + 0x5D) == 0 && e.r8(p + 0x5E) == 0) {
            if (al(vt5c(p, 8))) {
                if (e.r32(hud() + 0x84) != 0) {
                    call_v(e, A_HUD_6502C0, e.r32(hud() + 0x84), {1u});
                    const u32 x = e.r32(hud() + 0x84);
                    if (e.r32(x + 0x20) != 0) vt34(e.r32(x + 0x20), 1u);
                    e.wf(e.r32(hud() + 0x84) + 0x5C, 0.25f);
                }
            } else {
                const u32 b = e.r32(hud() + 0x4C);
                if (e.r32(b + 0x30) != 1) {
                    call_v(e, A_BINOC_UPDATE_ZOOM, b, {});
                    e.wf(e.r32(hud() + 0x4C) + 0x38, e.rf(e.r32(0x548602)));   // operand of 5485FE: 0.25f or our cell ([scale] binoc_zoom)
                }
            }
        }
    }
    if (e.r8(s + 0x109) != 0) {
        e.w8(s + 0x109, 0);
        const u32 p = e.r32(A_G_PLAYER);
        if (e.r8(p + 0x5D) == 0 && e.r8(p + 0x5E) == 0 && al(vt5c(p, 8))) {
            const u32 x = e.r32(hud() + 0x84);
            if (x != 0 && e.r32(x + 0x2C) != 0) {
                e.w32(e.r32(x + 0x2C) + 0x388, e.r32(s + 0x10C));
                e.w32(e.r32(x + 0x2C) + 0x384, e.r32(s + 0x110));
            }
        }
    }
    {
        const u32 g = e.r32(s + 0x44);
        if (!al(call_i(e, A_HUD_ANY_UNIT_HAS_GROUP, s, {g})) || e.r32(s + 0x44) == 0)
            call_v(e, A_HUD_STEP_GROUP, s, {1u, 0u});
    }
    call_v(e, A_HUD_HIDE_SLOT_WIDGETS, s, {});
    call_v(e, A_HUD_UPDATE_GROUP_SIGHT, s, {});
    u32 idx = 0;
    u8 f85 = 0;
    {
        const u32 k = e.r32(s + 0x44);
        if (k == 3) {
            if (e.r8(s + 0xD6) != 0) {
                idx = 4;
            } else {
                idx = 1;
                vt34(e.r32(s + 0xC4), e.r8(s + 0xD4));
                vt34(e.r32(s + 0xC8), e.r8(s + 0xD4));
                vt34(e.r32(s + 0xCC), e.r8(s + 0xD4));
                u32 c = e.r32(A_G_PLAYER);
                if (al(vt5c(c, 0x18))) c = e.r32(e.r32(A_G_PLAYER) + 0x3D0);
                const float l8c = fld32(e, c + 0x63C);
                const float l7c = (float)((R)l8c * (R)0.0199999996f);
                const float y = (float)((R)l7c + (R)0.280555010f);
                call_v(e, A_GUI_SET_LOCAL_Y, e.r32(s + 0xC4), {x87_fcopy(bitsf(y))});
                const float x1 = (float)((R)0.215625003f - (R)l7c);
                call_v(e, A_GUI_SET_LOCAL_X, e.r32(s + 0xC8), {x87_fcopy(bitsf(x1))});
                const float x2 = (float)((R)l7c + (R)0.284375012f);
                call_v(e, A_GUI_SET_LOCAL_X, e.r32(s + 0xCC), {x87_fcopy(bitsf(x2))});
            }
        } else if (k == 4) {
            idx = 2;
        } else if (k == 5) {
            const u32 w = e.r32(s + 0x98);
            call_v(e, vfn(e, w, 0x88), w, {e.r8(s + 0xD5) != 0 ? 1u : 0u, 0u, bitsf(1.0f)});
            idx = 3;
        }
    }
    if (al(pressed(0x99))) e.w32(s + 0x104, e.r32(A_G_TIME));
    const u32 mk = e.local_mark();
    const u32 pitch = e.local(4), yaw = e.local(4), msg = e.local(0x40), ent = e.local(0x30), angs = e.local(16);
    auto leave = [&]() { e.local_release(mk); };
    {
        u32 sel = 0xFFFFFFFFu;
        if (al(pressed(0x9C))) sel = 2;
        else if (al(pressed(0x9D))) sel = 3;
        else if (al(pressed(0x9E))) sel = 4;
        else if (al(pressed(0x9F))) sel = 5;
        if (sel != 0xFFFFFFFFu) {
            call_v(e, A_HUD_SELECT_GROUP, s, {sel});
        } else if (al(pressed(0x9B)) && al(held(0x99))) {
            const u32 h = hud();
            if (e.r8(e.r32(h + 0xBC) + 5) == 0 && e.r8(e.r32(h + 0xC0) + 5) == 0 && e.r32(s + 0x44) == 3) {
                const u32 lst = e.r32(e.r32(e.r32(game() + 0x19CC) + 4));
                (void)lst;
                const u32 lo = e.r32(e.r32(game() + 0x19CC) + 4);
                const i32 cnt = (i32)e.r32(lo + 8);
                u32 x = e.r32(lo + 4);
                bool found = false;
                for (i32 i = 0; i < cnt; ++i) {
                    if (al(vt5c(x, 0x29)) && e.r8(x + 0x5E) == 0) {
                        const u32 t = e.r32(e.r32(x + 0x174) + 8);
                        if (t == 4 || t == 5 || t == 6 || t == 7) {
                            bool bl = false;
                            bool live = false;
                            const u32 c = e.r32(x + 0x21C);
                            if (c != 0 && al(vt5c(c, 5))) {
                                call_v(e, A_HUD_ENTRYC_CTOR, ent, {e.r32(x + 0x21C)});
                                live = true;
                                bl = call_i(e, A_REC18_INDEX_OF_TARGET, s + 0x20, {ent}) != 0xFFFFFFFFu;
                            }
                            if (live) call_v(e, A_HUD_ENTRYB_DTOR, ent, {});
                            if (bl) { found = true; break; }
                        }
                    }
                    x = e.r32(x + 0x34);
                }
                if (found) {
                    u32 hh = hud();
                    const u32 b = e.r32(hh + 0x4C);
                    if (e.r32(b + 0x40) != 0) {
                        const u32 q = e.r32(b + 0x40);
                        call_v(e, A_HUD_QUEUE_SELECTION, e.r32(hh + 0x8C),
                               {x87_fcopy(e.r32(q + 0x384)), x87_fcopy(e.r32(q + 0x388))});
                        hh = hud();
                    }
                    call_v(e, A_FRONTEND_PUSH_REQUEST, hh, {0x26u, x});
                    return leave();
                }
            }
        } else {
            if (al(call_i(e, A_INPUT_REPEAT_FIRED, game(), {0x9Bu}))) {
                const u32 a9b = 0x9Bu;
                const CallRet r = e.call(A_INPUT_HOLD_TIME, game(), &a9b, 1, RET_ST0);
                const float t = (float)r.st0;
                call_v(e, A_HUD_STEP_GROUP, s, {(r.eax & 0xFFFFFF00u) | (t > 0.0f ? 1u : 0u), 0u});
            } else if (al(held(0x99)) && e.r32(s + 0x44) == 4) {
                const u32 st = call_i(e, A_GAME_SETTINGS, 0, {});
                const R sum = (R)e.rf(st + 0x460) + (R)e.rf(s + 0x104);
                if ((R)e.rf(A_G_TIME) > sum) {
                    const u32 h = hud();
                    if (e.r8(e.r32(h + 0xBC) + 5) == 0 && e.r8(e.r32(h + 0xC0) + 5) == 0) {
                        const u32 w = e.r32(game() + 0x19CC);
                        const i32 cnt = (i32)e.r32(w + 0x21C);
                        u32 nd = e.r32(w + 0x224);
                        u32 x = 0;
                        bool found = false;
                        for (i32 i = 0; i < cnt; ++i) {
                            x = e.r32(nd + 8);
                            if (e.r8(x + 0x5E) == 0 && e.r8(x + 0x468) == 0) {
                                const u32 o = e.r32(x + 0x3BC);
                                if (o != 0 && o == e.r32(A_G_PLAYER)) { found = true; break; }
                            }
                            nd = e.r32(nd);
                        }
                        if (found) {
                            const u32 b = e.r32(h + 0x4C);
                            if (e.r32(b + 0x40) != 0) {
                                const u32 q = e.r32(b + 0x40);
                                call_v(e, A_HUD_QUEUE_SELECTION, e.r32(h + 0x8C),
                                       {x87_fcopy(e.r32(q + 0x384)), x87_fcopy(e.r32(q + 0x388))});
                                e.w8(s + 0x108, e.r32(e.r32(hud() + 0x4C) + 0x30) == 1 ? 1 : 0);
                            } else if (al(vt5c(e.r32(A_G_PLAYER), 8))) {
                                const u32 c2 = e.r32(e.r32(hud() + 0x84) + 0x2C);
                                if (c2 != 0) {
                                    e.w32(s + 0x110, x87_fcopy(e.r32(c2 + 0x384)));
                                    const u32 c3 = e.r32(e.r32(hud() + 0x84) + 0x2C);
                                    const u32 l8c = e.r32(c3 + 0x388);
                                    e.w32(s + 0x10C, l8c);
                                    call_v(e, A_HUD_QUEUE_SELECTION, e.r32(hud() + 0x8C),
                                           {x87_fcopy(e.r32(s + 0x110)), x87_fcopy(l8c)});
                                    const bool ok = e.r32(e.r32(hud() + 0x84) + 0x74) == 1;
                                    e.w8(s + 0x109, 1);
                                    e.w8(s + 0x108, ok ? 1 : 0);
                                }
                            }
                            call_v(e, A_FRONTEND_PUSH_REQUEST, hud(), {0x26u, x});
                            e.w8(x + 0x468, 1);
                            return leave();
                        }
                    }
                }
            }
        }
    }
    // L839
    {
        const u32 M = call_i(e, A_POSE_WORLD_MATRIX, e.r32(s + 0x40), {});
        to_pitch_yaw_521370(e, v3_load(e, M + 0x20), pitch, yaw);
    }
    const u32 kk = e.r32(s + 0x44);
    e.w32(s + 0x54, e.r32(e.r32(hud() + 0xCC) + 0x4C));
    auto finish_c2 = [&]() {
        const u32 w = e.r32(s + 0xC0);
        vt34(w, 1u);
        e.w32(s + 0xD0, idx);
        leave();
    };
    if (kk == 0) return finish_c2();
    if (al(call_i(e, A_HUD_HOLDS_KIND_ROLE, s, {}))) {
        u8 f86 = 0;
        bool goto_s = false;
        if (al(call_i(e, A_HUD_ANY_ENTRY_HAS_ROLE, s, {2u})) || al(call_i(e, A_HUD_ANY_ENTRY_HAS_ROLE, s, {3u}))) {
            f86 = 1;
            if (e.r32(s + 0x54) != 0) {
                goto_s = true;
                u32 best = 0;
                float bestd = -1.0f;
                for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
                    const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
                    if (u == 0) continue;
                    if (!al(call_i(e, A_UNIT_IS_LOCAL_ROLE, u, {2u})) && !al(call_i(e, A_UNIT_IS_LOCAL_ROLE, u, {3u})))
                        continue;
                    const u32 pt = call_i(e, A_POSE_WORLD_POS, e.r32(s + 0x54), {});
                    const u32 pu = call_i(e, A_POSE_WORLD_POS, u, {});
                    const V3 d{e.rf(pu) - e.rf(pt), e.rf(pu + 4) - e.rf(pt + 4), e.rf(pu + 8) - e.rf(pt + 8)};
                    const float d2 = len_sq_427e30<R>(d);
                    const float rr = fld32(e, u + 0x49C);
                    if (rr > d2) {
                        if (best == 0 || bestd > d2) { best = u; bestd = d2; }
                    }
                }
                {
                    const u32 t = e.r32(s + 0x54);
                    if (al(call_i(e, vfn(e, t, 0x10C), t, {}))) {
                        const u32 u0 = unit0();
                        if (al(vt5c(u0, 0xF))) call_i(e, A_UNIT_IS_LOCAL_ROLE, unit0(), {2u});
                    }
                }
                if (best == 0) {
                    e.w32(s + 0x54, 0);
                } else if (call_fc(e, A_RECON_RELATION, e.r32(best + 0x54), e.r32(s + 0x54), {}) == 1) {
                    const u32 w = e.r32(s + 0x6C + idx * 0x14);
                    if (w != 0) {
                        vt34(w, e.r8(s + 0xD4));
                        f85 = 1;
                    }
                } else if (!al(vt5c(e.r32(s + 0x54), 0x36))) {
                    const u32 w = e.r32(s + 0x60 + idx * 0x14);
                    if (w != 0 && call_fc(e, A_RECON_RELATION, e.r32(best + 0x54), e.r32(s + 0x54), {}) != 2 &&
                        e.r32(s + 0x54) != unit0())
                        vt34(w, e.r8(s + 0xD4));
                }
            }
        }
        if (!goto_s) {
            // R (5488A3)
            const u32 t = e.r32(s + 0x54);
            if (t != 0 && call_fc(e, A_RECON_RELATION, e.r32(unit0() + 0x54), t, {}) == 0 &&
                !al(vt5c(e.r32(s + 0x54), 0x36))) {
                const u32 w = e.r32(s + 0x60 + idx * 0x14);
                if (w != 0 && e.r32(s + 0x54) != unit0()) vt34(w, e.r8(s + 0xD4));
            }
        }
        // S (5488FE)
        u32 id = 0;
        u32 flag = 0;
        if (f86 != 0) {
            const u32 t = e.r32(s + 0x54);
            if (t != 0 && e.r32(t + 0x54) != e.r32(unit0() + 0x54) && al(call_i(e, vfn(e, t, 0x10C), t, {}))) {
                const u32 t2 = e.r32(s + 0x54);
                id = e.r16(t2 + 0x174);
                flag = 1;
                if (e.r8(A_G_DEBUG_DRAW) != 0) {
                    const u32 c1 = call_i(e, A_COLOR_STATIC_RED, 0, {});
                    const u32 c2 = call_i(e, A_COLOR_STATIC_RED, 0, {});
                    const u32 pos = call_i(e, A_POSE_WORLD_POS, e.r32(s + 0x54), {});
                    call_fc(e, A_DEBUG_WIRE_SPHERE, pos, c2, {bitsf(25.0f), c1, 1u}, RET_VOID);
                }
            }
        }
        const u32 ref = e.r32(s + 0x40);
        const u32 pr = pressed(0x99);
        const u32 hd = held(0x99);
        const u32 pos = call_i(e, A_POSE_WORLD_POS, ref, {});
        call_i(e, A_AIM_MSG79_CTOR, msg,
               {e.r32(s + 0x44), x87_fcopy(e.r32(pos)), x87_fcopy(e.r32(pos + 4)), x87_fcopy(e.r32(pos + 8)),
                x87_fcopy(e.r32(yaw)), x87_fcopy(e.r32(pitch)), hd, pr, flag, id});
        for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
            const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
            if (u != 0 && al(call_i(e, A_HUD_UNIT_HAS_KIND_ROLE, s, {u})))
                call_v(e, A_SESSION_ROUTE_MESSAGE, e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14), {msg, 3u, 0u});
        }
        if (e.r32(s + 0x44) == 5) {
            e.w8(s + 0x100, e.r8(s + 0x100) | (u8)held(0x99));
            u8 a = 1;
            if (al(held(0x4B)) || al(held(0xEC))) a = 0;
            e.w8(s + 0x100, e.r8(s + 0x100) & a);
            u8 b = 1;
            if (!al(held(0x99)) && al(call_i(e, A_HUD_STATE_IS_ENGAGED, e.r32(hud() + 0x4C), {}))) b = 0;
            e.w8(s + 0x100, e.r8(s + 0x100) & b);
            if (e.r8(s + 0x100) != 0) {
                for (u32 g = e.r32(unit0() + 0x48); g != 0; g = e.r32(g + 0x44)) {
                    if (al(vt5c(g, 0x24)) && e.r32(e.r32(g + 0x3F4) + 0x80) == 9) {
                        e.w8(s + 0x100, 0);
                        break;
                    }
                }
                if (e.r8(s + 0x100) != 0) {
                    if (al(vt5c(unit0(), 0xE))) {
                        const u32 p = call_i(e, A_MATRIX_ANIM_ANGLES, unit0() + 0x74, {angs});
                        const float a0 = -fld32(e, p);
                        call_v(e, A_HUD_ORBIT_CAMERA, e.r32(hud() + 0x80), {x87_fcopy(bitsf(a0))});
                        call_v(e, A_BINOC_RESET, e.r32(hud() + 0x4C), {});
                    } else {
                        call_v(e, A_HUD_RESET_ORBIT_CAMERA, e.r32(hud() + 0x7C), {});
                        call_v(e, A_BINOC_RESET, e.r32(hud() + 0x4C), {});
                    }
                }
            }
        } else {
            e.w8(s + 0x100, 0);
        }
    }
    // P (549134)
    if (e.r32(s + 0x44) == 0) return finish_c2();
    if (al(call_i(e, A_INPUT_547250, game(), {0x99u}))) return finish_c2();
    if (f85 == 0) {
        const u32 w = e.r32(s + 0x5C + idx * 0x14);
        if (w != 0) vt34(w, e.r8(s + 0xD4));
    }
    {
        const u32 m = e.r32(e.r32(A_G_F8A0C4) + 0x178);
        if (m == 1) {
            const u32 w = e.r32(s + 0x64 + idx * 0x14);
            if (w != 0) vt34(w, e.r8(s + 0xD4));
        } else if (m == 2) {
            const u32 w = e.r32(s + 0x68 + idx * 0x14);
            if (w != 0) vt34(w, e.r8(s + 0xD4));
        }
    }
    e.w32(s + 0xD0, idx);
    leave();
}
template <class E> inline void ref_hud_wg_update_5484f0(E& e, u32 s) {
    if (pc_mode() == PC53) ref_hud_wg_update_t<double>(e, s);
    else ref_hud_wg_update_t<float>(e, s);
}
