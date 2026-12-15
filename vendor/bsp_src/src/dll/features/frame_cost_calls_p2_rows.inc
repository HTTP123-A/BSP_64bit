// frame_cost calls_p2 (frame_cost2_1312): effect rows that grow with the battle (particle quads, damage smoke). CHUA THU trong game.
// X(ID, va, len, (vanilla bytes: len of them + the byte at va + len), body, pops, flags, check, "name")
//   B09510: bytes are the same in bsp.exe and bsp_hybrid.exe (the hybrid's cave jump sits at B0954D, honoured by the body); effect's hook len 6.
#define FCC_ROWS_P2(X) \
    X(FCC_B09510, 0xB09510, 6, (0x81, 0xEC, 0x84, 0x00, 0x00, 0x00, 0xF3), fcc_b09510, 20, 0, fcc_check_b09510, "ParticleSprite_EmitQuad") \
    X(FCC_867D00, 0x867D00, 6, (0x83, 0xEC, 0x58, 0x56, 0x8B, 0xF1, 0x80), fcc_867d00, 8, 0, fcc_check_867d00, "Effect_AdvanceTransform") \
    X(FCC_867790, 0x867790, 7, (0x6A, 0xFF, 0x68, 0x18, 0x4F, 0xC9, 0x00, 0x64), fcc_867790, 8, 0, fcc_check_867790, "Effect_UpdateChildren") \
    X(FCC_B0C8B0, 0xB0C8B0, 6, (0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1, 0x8B), fcc_b0c8b0, 0, fcc::F_FLOAT, fcc_check_b0c8b0, "ParticleState_AdvanceTextureFrame")
