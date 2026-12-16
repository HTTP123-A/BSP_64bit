// fixtures of the classes that escaped on 16.12 (abi_check.py --selftest must flag every one)
struct Legacy32_StrRefOld { int32_t len; const char* text; };                       // WIDE + SIZE: wpn.cpp before 333b41acc
static_assert(sizeof(Legacy32_StrRefOld) == 8);
struct GunbotIter { uint8_t* st; uint8_t* entry; };                                 // WIDE: gunbot 0x9F5860 (address handed to exe code)
void score(GuestFn<int(void*)> flagOrig) { GunbotIter it{}; flagOrig((u32)(uintptr_t)&it); }
struct DamageQuestion { float pos[3]; float radius; u32 shot; float base[14]; };    // 76 bytes
float damageByDistance(DamageQuestion q) { return q.radius; }                        // BYVAL: a row taking 76 bytes by value
x32::Rep rows[] = { {0x6E7C60, "fixture", "damageByDistance", damageByDistance} };
