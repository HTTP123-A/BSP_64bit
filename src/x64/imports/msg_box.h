// msg_box.h - the button a message box nobody sees is answered with: its default one (user32 on both systems: imp_user32.cpp, linux/imp_user32_sdl.inc).
#pragma once
namespace msgbox {
inline int defaultButton(unsigned type) {   // MB_* flags -> ID*
    const unsigned t = type & 15, d = (type >> 8) & 3; static const int b[7][3] = {{1, 1, 1}, {1, 2, 2}, {3, 4, 5}, {6, 7, 2}, {6, 7, 7}, {4, 2, 2}, {2, 10, 11}};
    return t < 7 ? b[t][d < 3 ? d : 0] : 1;
}
}
