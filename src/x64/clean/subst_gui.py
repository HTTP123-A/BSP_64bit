# subst_gui.py : gui_cpp, effect_cpp, anim_cpp, lua_cpp, camera_input, camera64
SUBST += [
 # exceptions pass through the call: see own\\gui_call.cpp
 ('modules\\gui\\gui_abi.h', r'extern "C" uint64_t gui_game_call\(', 'uint64_t gui_game_call('),

 # both are in the sources from gui_stage14 on (after A129): drop these two lines when BSP_SRC moves there
]
