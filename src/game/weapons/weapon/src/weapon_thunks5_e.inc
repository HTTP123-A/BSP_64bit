// weapon_thunks5_e.inc - luot 5 nhom e: thunk x86 fn 204..216 (include trong weapon_game32.cpp). CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_rocket_goaway_enter_7b5f10(u32 s, u32) { CNT(204); Game32Env e; w5e::rocket_goaway_enter_7b5f10(e, s); }
extern "C" void __fastcall weapon32_rocket_attack_run_tick_7b4f60(u32 s, u32, u32 dt) { CNT(205); Game32Env e; w5e::rocket_attack_run_tick_7b4f60(e, s, F(dt)); }
extern "C" void __fastcall weapon32_rocket_go_towards_tick_7b4980(u32 s, u32, u32 dt) { CNT(206); Game32Env e; w5e::rocket_go_towards_tick_7b4980(e, s, F(dt)); }
extern "C" void __fastcall weapon32_rocket_goaway_tick_7b6240(u32 s, u32, u32 dt) { CNT(207); Game32Env e; w5e::rocket_goaway_tick_7b6240(e, s, F(dt)); }
static const u32 tick208_521ea0 = 0x521EA0;
static const u32 tick208_803510 = 0x803510;
static const u32 tick208_8fbce0 = 0x8FBCE0;
static const u32 tick208_8fc219 = 0x8FC219;
static const u32 tick208_8fc38a = 0x8FC38A;
static const u32 tick208_8fc3eb = 0x8FC3EB;
static const u32 tick208_927f10 = 0x927F10;
static u32 __fastcall tick208_argument(u32 bot, u32* target) {
    guns::PcScope precision(guns::pc_bits_now() ? guns::PC53 : guns::PC24);
    Game32Env e;
    if (guns::pc_mode() == guns::PC53)
        return w5e::depth_charge_argument<double>(e, bot, *target);
    return w5e::depth_charge_argument<float>(e, bot, *target);
}
static __declspec(naked) void __fastcall old_weapon32_gunbot_depth_charge_tick_8fc080(u32, u32, float) {
    X64_ASM_OPEN("modules/weapon/src/weapon_thunks5_e.inc:21");












































































































}
extern "C" void __fastcall weapon32_gunbot_depth_charge_tick_8fc080(u32 s, u32, u32 dt) { const Weapon64Hooks* const h = weapon64_weapon_hooks; if (h && h->depthCharge) h->depthCharge(s, F(dt), &old_weapon32_gunbot_depth_charge_tick_8fc080); else old_weapon32_gunbot_depth_charge_tick_8fc080(s, 0, F(dt)); }
extern "C" u32 __fastcall weapon32_gunbot_turning_ship_lead_902290(u32 p, u32 tgt, u32 spd, u32 sv, u32 out, u32 m, u32 dist) { CNT(209); Game32Env e; return w5e::gunbot_turning_ship_lead_902290(e, p, tgt, spd, sv, out, m, dist); }
static void __fastcall old_weapon32_gunbot_turret_aim_fire_tick_8ffa20(u32 s, u32, float dt) { CNT(210); Game32Env e; w5e::gunbot_turret_aim_fire_tick_8ffa20(e, s, dt); }
extern "C" void __fastcall weapon32_gunbot_turret_aim_fire_tick_8ffa20(u32 s, u32, u32 dt) { const Weapon64Hooks* const h = weapon64_weapon_hooks; if (h && h->spot) h->spot(s, F(dt), &old_weapon32_gunbot_turret_aim_fire_tick_8ffa20); else old_weapon32_gunbot_turret_aim_fire_tick_8ffa20(s, 0, F(dt)); }
extern "C" void __fastcall weapon32_gunbot_read_props_turret_8feac0(u32 s, u32, u32 v) { CNT(211); Game32Env e; w5e::gunbot_read_props_turret_8feac0(e, s, v); }
extern "C" void __fastcall weapon32_gunbot_write_props_turret_8fecf0(u32 s, u32, u32 v) { CNT(212); Game32Env e; w5e::gunbot_write_props_turret_8fecf0(e, s, v); }
static const u32 tick213_child_521ea0 = 0x521EA0;
static const u32 tick213_child_803510 = 0x803510;
static const u32 tick213_child_8fbce0 = 0x8FBCE0;
static const u32 tick213_child_927f10 = 0x927F10;
static u32 __fastcall tick213_argument(u32 bot, u32 dt) {
    guns::PcScope precision(guns::pc_bits_now() ? guns::PC53 : guns::PC24);
    Game32Env e;
    if (guns::pc_mode() == guns::PC53)
        return w5e::gunbot_ballistic_argument<double>(e, bot, F(dt));
    return w5e::gunbot_ballistic_argument<float>(e, bot, F(dt));
}
static __declspec(naked) void __fastcall old_weapon32_gunbot_ballistic_aim_fire_tick_9030c0(u32, u32, float) {
    X64_ASM_OPEN("modules/weapon/src/weapon_thunks5_e.inc:149");























































































}
extern "C" void __fastcall weapon32_gunbot_ballistic_aim_fire_tick_9030c0(u32 s, u32, u32 dt) { const Weapon64Hooks* const h = weapon64_weapon_hooks; if (h && h->naval) h->naval(s, F(dt), &old_weapon32_gunbot_ballistic_aim_fire_tick_9030c0); else old_weapon32_gunbot_ballistic_aim_fire_tick_9030c0(s, 0, F(dt)); }
extern "C" void __fastcall weapon32_bottask_gun_set_aim_sticks_9f9fc0(u32 s, u32, u32 st, u32 dt) { CNT(214); Game32Env e; w5e::bottask_gun_set_aim_sticks_9f9fc0(e, s, st, F(dt)); }
extern "C" void __fastcall weapon32_bottask_gun_tick_9fc7c0(u32 s, u32, u32 dt) { CNT(215); Game32Env e; w5e::bottask_gun_tick_9fc7c0(e, s, F(dt)); }
extern "C" void __fastcall weapon32_wd_autotarget_tick_9f5da0(u32 s, u32, u32 dt) { CNT(216); Game32Env e; w5e::wd_autotarget_tick_9f5da0(e, s, F(dt)); }
