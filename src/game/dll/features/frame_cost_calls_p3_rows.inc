// frame_cost calls_p3 (frame_cost2_1312): render batch rows (draw list execution / sort). CHUA THU trong game.
// X(ID, va, len, (vanilla bytes: len of them + the byte at va + len), body, pops, flags, check, "name")
// Lengths = render_rest's hook lengths (rr_game32.cpp S_ 317 / 320); no relative instruction in them (partB\tools\prolog.py).
#define FCC_ROWS_P3(X) \
    X(FCC_B55550, 0xB55550, 9, (0x57, 0x8B, 0xF9, 0x8B, 0x0D, 0x94, 0xD3, 0xF8, 0x00, 0x8B), fcc_b55550, 8, 0, fcc_check_b55550, "RenderBatch_ExecuteEntries") \
    X(FCC_B51DF0, 0xB51DF0, 5, (0x83, 0xEC, 0x10, 0x56, 0x57, 0x8B), fcc_b51df0, 4, 0, fcc_check_b51df0, "RenderBatch_PrepareSort")
