# subst_gunbot.py : gunbot score replace (dll\features\gunbot.cpp, 0x9F5B70 accept path). The 32-bit source hands the exe's checked iterator
# deref 0x9F5860 a local { uint8_t* st; uint8_t* entry; }: in x64 that is 16 bytes, the exe reads [it+4] = the high half of st (0) as the entry,
# 0x9F5860 returns 0 and `*FlagOrig(&it)` reads address 0 (B10.13, usn_15 at 585 s: guest fault at 0, host ultra::gunbot +0x696).
# The exe's iterator is two 4-byte guest pointers {vector, element}. Offline check: tests\gunbot\iter_test.py (the exe's own bytes in Unicorn).
SUBST += [
 ('dll\\features\\gunbot.cpp',r'struct \{ uint8_t\* st; uint8_t\* entry; \} it\{st, p\.b \+ 8 \* hit\};',
  'struct { uint32_t st, entry; } it{Key(st), Key(p.b + 8 * hit)};   // subst_gunbot.py: the exe iterator {vector, element}, 4 bytes each\n'
  '    static_assert(sizeof(it) == 8, "0x9F5860 reads [it] and [it+4]");'),
]
