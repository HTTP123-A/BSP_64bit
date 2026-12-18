// last46 g5: ocean (claude2 last46_1312, worker of group 5). CHUA THU trong game. Bodies + checks: last46_g5.h, notes: work\g5_notes.md.
// B9D7B0: [ocean] b2_skip_upload=1 hooks the same entry first; then the bytes differ and this row is not installed.
#define L46_ROWS_G5(X) \
    X(L46_B95750, ::game::exe::fn::ocean::buildSpectrum, 6, (0x81, 0xEC, 0xE0, 0x09, 0x00, 0x00), l46_b95750, 0, 0, l46_check_b95750, "OceanSpectrum_BuildInitial") \
    X(L46_B9D7B0, ::game::exe::fn::ocean::BSP_OceanWaveField_RefreshGridTiles, 9, (0x83, 0xEC, 0x48, 0x8B, 0x81, 0xB0, 0x02, 0x00, 0x00), l46_b9d7b0_entry, 0, 0, l46_check_b9d7b0, "OceanField_RefreshGridTiles")
