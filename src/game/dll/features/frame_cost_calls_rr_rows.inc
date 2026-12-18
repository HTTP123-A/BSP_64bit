// frame_cost calls_p1 (rows 7-15): render_rest (rr32 run_lift) and game_world (port entry with PcScope) rows (claude2 frame_cost_1312). CHUA THU trong game.
// X(ID, va, len, (vanilla bytes: len of them + the byte at va + len), body, pops, flags, check, "name")
#define FCC_ROWS_RR(X) \
    X(FCC_A8FCF0, 0xA8FCF0, 5, (0xA1, 0xF0, 0xBB, 0xF8, 0x00, 0x80), fcc_a8fcf0, 0, 0, nullptr, "SystemShadowMap_GetDepthTexture") \
    X(FCC_875B90, 0x875B90, 6, (0xD9, 0x05, 0x84, 0xDE, 0xD0, 0x00, 0x51), fcc_875b90, 4, 0, fcc_check_old4, "StepJobWave2_Run") \
    X(FCC_874FE0, 0x874FE0, 6, (0xD9, 0x05, 0x84, 0xDE, 0xD0, 0x00, 0x56), fcc_874fe0, 4, 0, fcc_check_old4, "StepJobWave3_Run") \
    X(FCC_8750A0, 0x8750A0, 6, (0xD9, 0x05, 0x84, 0xDE, 0xD0, 0x00, 0x56), fcc_8750a0, 4, 0, fcc_check_old4, "StepJobWave1_Run") \
    X(FCC_875160, 0x875160, 6, (0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04, 0xD9), fcc_875160, 4, 0, fcc_check_old4, "StepJobInterpolation_Run") \
    X(FCC_BF02F0, 0xBF02F0, 7, (0x8B, 0x09, 0x8B, 0x01, 0x8B, 0x40, 0x24, 0x8D), fcc_bf02f0, 12, 0, fcc_check_bf02f0, "StructuredReader_ReadRawBytesDebitActual") \
    X(FCC_ADC5F0, 0xADC5F0, 8, (0x8B, 0x41, 0x38, 0x0F, 0xAF, 0x44, 0x24, 0x0C, 0x03), fcc_adc5f0, 12, 0, fcc_check_adc5f0, "TerrainBlockU16_Sample") \
    X(FCC_78CF20, 0x78CF20, 7, (0x83, 0xEC, 0x08, 0xD9, 0x44, 0x24, 0x10, 0x56), fcc_78cf20, 8, fcc::F_FLOAT, fcc_check_78cf20, "GameWorld_SampleWaterHeight") \
    X(FCC_AEE0F0, 0xAEE0F0, 5, (0x53, 0x8B, 0x5C, 0x24, 0x08, 0x56), fcc_aee0f0, 4, 0, fcc_check_old4, "TextureAtlasItem_MatchesName")
