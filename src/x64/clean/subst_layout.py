# subst_layout.py : host structs handed to exe code by address must have the exe's 32-bit layout (B10.13 gunbot crash: an 8-byte pointer moved the
# next field). x32::Ptr4<T> (asmx64.h) is a 4-byte pointer that converts both ways. Found by tests\gunbot\host_layout_scan.py; these three files are not
# compiled into boot today (not in modules.json): the rules make them right before they are ported.
SUBST += [
 # 0x871750 (effect id by name): lower_bound 0x4BF370 tests [key] and strcmp's [key+4]
 ('dll\\features\\effect_guard.cpp',r'struct EngineName \{ uint32_t set; const char\* str; \};',
  'struct EngineName { uint32_t set; x32::Ptr4<const char> str; };   // subst_layout.py: 4-byte pointer, the exe reads [key+4]\n'
  'static_assert(sizeof(EngineName) == 8, "0x871750 reads [key] and [key+4]");'),
 # NativeString {len, buffer} of the listener functions (0x41E870 layout)
 ('lua_bindhot\\adapter32\\lua_bind_hot_feature.cpp',r'struct NStr \{ u32 len; const char\* p; \};',
  'struct NStr { u32 len; x32::Ptr4<const char> p; };   // subst_layout.py: 4-byte pointer, the exe reads [+4]\n'
  'static_assert(sizeof(NStr) == 8, "exe NativeString {len, buffer}");'),
 # narrative Override 0x734E50 arguments 1 and 2 (the file keeps its static_assert(sizeof == 8))
 ('dll\\features\\wpn.cpp',r'    int32_t len;\n    const char\* text;\n\};\nstatic_assert\(sizeof\(Legacy32_StrRef\) == 8\);',
  '    int32_t len;\n    x32::Ptr4<const char> text;   // subst_layout.py: 4-byte pointer, the exe reads [+4]\n};\nstatic_assert(sizeof(Legacy32_StrRef) == 8);'),
]
