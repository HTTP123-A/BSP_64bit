// frame_cost calls_p1 (rows 16-20): app_core port entries (APPC_ENTER = PcScope + counter + Game32Env) (claude2 frame_cost_1312). CHUA THU trong game.
// X(ID, va, len, (vanilla bytes: len of them + the byte at va + len), body, pops, flags, check, "name")
#define FCC_ROWS_AC(X) \
    X(FCC_BEE080, 0xBEE080, 6, (0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1, 0x80), fcc_bee080, 4, 0, fcc_check_bee080, "FrameClock_SampleRawTimestamp") \
    X(FCC_BE3020, 0xBE3020, 6, (0x8B, 0x41, 0x20, 0x8B, 0x51, 0x20, 0x8B), fcc_be3020, 8, 0, fcc_check_be3020, "FrameJobPool_Enqueue") \
    X(FCC_4C1130, 0x4C1130, 6, (0x64, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x6A), fcc_4c1130, 0, 0, fcc_check_singleton, "FrameJobPool_GetSingleton") \
    X(FCC_424C40, 0x424C40, 6, (0x64, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x6A), fcc_424c40, 0, 0, fcc_check_singleton, "GameSettings_GetSingleton") \
    X(FCC_419CC0, 0x419CC0, 6, (0x64, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x6A), fcc_419cc0, 0, 0, fcc_check_singleton, "SizedStoragePool_GetSingleton")
