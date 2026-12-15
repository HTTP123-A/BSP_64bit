// ac_owned.inc: from conflict_scan.py -> conflict_scan.json "shared_with_app_core" (claude3 g5, 12/12 16:xx).
// Exact VA overlap between app_core_lift (75 sites) and the BUILT hand port [app_core] (appc_game32.cpp, 62 rows): NONE.
// Area overlap only: 40 lifted calls INTO app_core VAs (0x415350, 0x419CC0, 0x4C1E90, 0x956600 - they go through the exe VA,
// so the [app_core] hook still runs) + app_core calling lift VAs 0x87BCC0 / 0x53BCC0 (both lift rows are "KHONG", never
// installed). Kept as an array (leading 0 sentinel) so a later app_core row that collides only needs a VA added here.
const uint32_t kAcAppcOwned[] = {0};
