// last3 flight rows: 7DB680 PlaneFlight_CoreLaw (sub esp,48h ; fld [esp+4Ch], no relative instruction in the 7 bytes). No keepregs /
// ret_bad entry for 7DB680 (callers keep nothing, void): flags 0.
#define L3_ROWS_FLIGHT(X) X(L3_7DB680, 0x7DB680, 7, (0x83, 0xEC, 0x48, 0xD9, 0x44, 0x24, 0x4C), l3_7db680, 16, 0, l3_check_7db680, "PlaneFlight_CoreLaw", "flight_law")
