// frame_cost calls_p1 (rows 1-6): effect / model_anim rows that went through fx32 / ma32 run_lift (claude2 frame_cost_1312). CHUA THU trong game.
// X(ID, va, len, (vanilla bytes: len of them + the byte at va + len), body, pops, flags, check, "name")
#define FCC_ROWS_FX(X) \
    X(FCC_B45360, 0xB45360, 6, (0x51, 0x53, 0x8B, 0x5C, 0x24, 0x0C, 0x8B), fcc_b45360, 4, 0, fcc_check_b45360, "MaterialEffect_DispatchEntry") \
    X(FCC_8663B0, 0x8663B0, 10, (0x8B, 0x4C, 0x24, 0x04, 0xD9, 0x05, 0x08, 0x76, 0xF8, 0x00, 0x8B), fcc_8663b0, 4, 0, fcc_check_8663b0, "EffectJob_ExecuteCurrentEvent") \
    X(FCC_AFD7A0, 0xAFD7A0, 6, (0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF, 0x39), fcc_afd7a0, 8, 0, fcc_check_afd7a0, "UpdateNativeParticleRecords") \
    X(FCC_6FDF20, 0x6FDF20, 7, (0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x24, 0x74), fcc_6fdf20, 4, 0, nullptr, "MSTGun_IsKindOf") \
    X(FCC_6FE530, 0x6FE530, 7, (0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x07, 0x74), fcc_6fe530, 4, 0, nullptr, "MDestroyer_IsKindOf") \
    X(FCC_B74390, 0xB74390, 6, (0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00, 0xD9), fcc_b74390, 4, 0, fcc_check_b74390, "GeneratedModel_SetLocalBounds")
