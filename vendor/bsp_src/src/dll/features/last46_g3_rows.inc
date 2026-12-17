// last46 g3: D3D9Renderer bind methods + stream tail calls (claude2 last46_1312 worker G). CHUA THU trong game.
#define L46_ROWS_G3(X) \
    X(L46_B48CF0, ::game::exe::fn::render::BSP_D3D9LogicalVertexStream_GetBuffer, 5, (0x8B, 0x49, 0x58, 0x8B, 0x01), l46_b48cf0, 0, 0, nullptr, "VertexStream_GetNativeBuffer") \
    X(L46_B48DC0, ::game::exe::fn::render::BSP_D3D9LogicalIndexStream_GetBuffer, 5, (0x8B, 0x49, 0x08, 0x8B, 0x01), l46_b48dc0, 0, 0, nullptr, "IndexStream_GetNativeBuffer") \
    X(L46_B1FE50, ::game::exe::fn::render::Renderer_GetSecondaryStreamRegistrationByte, 6, (0x8A, 0x81, 0xAC, 0x19, 0x00, 0x00), l46_b1fe50, 0, 0, l46_check_b1fe50, "D3D9Renderer_GetByte19AC") \
    X(L46_B46A70, ::game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, 6, (0x81, 0xEC, 0xD4, 0x04, 0x00, 0x00), l46_b46a70, 0, l46::F_INNERKEEP, l46_check_b46a70, "ShaderConstants_GatherAndUploadSystemPrefix")
