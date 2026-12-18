// last46 g1: scene node / math / material leaves (claude2 last46_1312). CHUA THU trong game.
#define L46_ROWS_G1(X) \
    X(L46_401170, ::game::exe::fn::other::BSP_Math_AbsFloat, 6, (0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8), l46_401170, 4, l46::F_FLOAT, nullptr, "Math_AbsFloat") \
    X(L46_414DB0, ::game::exe::fn::entity::refreshWorld, 6, (0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1), l46_414db0_entry, 0, l46::F_EAXKEEP, l46_check_414db0, "EntityPose_RefreshWorld") \
    X(L46_B6DA70, ::game::exe::fn::node::setVisibility, 6, (0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04), l46_b6da70_entry, 8, l46::F_EAXKEEP, l46_check_b6da70, "SceneNode_SetVisibilityFactor") \
    X(L46_B6DAE0, ::game::exe::fn::scene::setNodeWorldPosition, 6, (0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00), l46_b6dae0, 4, 0, l46_check_b6dae0, "Transform_SetWorldPosition") \
    X(L46_B6DBC0, ::game::exe::fn::other::BSP_Transform_InvalidateBoundsAndNotifyGroup, 7, (0x83, 0xA1, 0x38, 0x01, 0x00, 0x00, 0xC3), l46_b6dbc0, 0, 0, l46_check_b6dbc0, "Transform_InvalidateBoundsAndNotifyGroup") \
    X(L46_B6DBE0, ::game::exe::fn::other::BSP_Transform_NotifyWorldChanged, 7, (0x83, 0xA1, 0x38, 0x01, 0x00, 0x00, 0xCF), l46_b6dbe0, 0, 0, l46_check_b6dbe0, "Transform_NotifyWorldChanged") \
    X(L46_B6DC50, ::game::exe::fn::render::BSP_Node_GetPointLights, 6, (0x8D, 0x81, 0x64, 0x01, 0x00, 0x00), l46_b6dc50, 0, 0, nullptr, "Node_GetPointLights") \
    X(L46_B17320, ::game::exe::fn::script::Material_GetWord104, 6, (0x8B, 0x81, 0x04, 0x01, 0x00, 0x00), l46_b17320, 0, 0, nullptr, "Material_GetWord104") \
    X(L46_B17390, ::game::exe::fn::render::Material_GetParameterTable, 6, (0x8D, 0x81, 0x80, 0x00, 0x00, 0x00), l46_b17390, 0, 0, nullptr, "Material_GetParameterTable") \
    X(L46_B200B0, ::game::exe::fn::mission::highestShaderModel, 6, (0x8B, 0x81, 0x48, 0x1B, 0x00, 0x00), l46_b200b0, 0, 0, nullptr, "D3D9Renderer_GetSettingsShaderCeiling") \
    X(L46_AF0990, ::game::exe::fn::app::BSP_GraphicsSingleton_00f8c278_Get, 6, (0x64, 0xA1, 0x00, 0x00, 0x00, 0x00), l46_af0990, 0, 0, nullptr, "GraphicsSingleton_00f8c278_Get") \
    X(L46_B73C60, ::game::exe::fn::menu::appendSection, 6, (0x8B, 0x41, 0x5C, 0x39, 0x41, 0x58), l46_b73c60, 4, 0, l46_check_b73c60, "Geometry_AppendDrawSection")
