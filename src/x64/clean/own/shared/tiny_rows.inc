// tiny_rows.inc - functions of one to three instructions (bodies: tiny_functions.cpp); made by tools/build/tiny_rows.py from the census
ROW(0x415680, "clearFirst", (tiny::clearFirst))  // RefCountedHandle: mov eax, ecx ; mov dword ptr [eax], 0 ; ret
ROW(0x42B120, "nothing", (tiny::nothing<1>))  // NoOpRet4: ret 4
ROW(0x42BB40, "returnsByte", (tiny::returnsByte<0, 0>))  // ReturnFalseByte: xor al, al ; ret
ROW(0x4B4630, "nothing", (tiny::nothing<0>))  // InputStartup: ret
ROW(0x4BA0D0, "clearFirst", (tiny::clearFirst))  // PointerSlot: mov eax, ecx ; mov dword ptr [eax], 0 ; ret
ROW(0x4C2D30, "forward", (tiny::forward<0, ::game::exe::fn::mission::clearUnitLinks>))  // ParentList: jmp 0x4bf8e0
ROW(0x4C9C90, "nothing", (tiny::nothing<0>))  // Trace: ret
ROW(0x4E95F0, "returns", (tiny::returns<::game::exe::var::text::LandingPoint, 0>))  // SceneLandingPoint: mov eax, 0xce9238 ; ret
ROW(0x4F17D0, "returns", (tiny::returns<0, 0>))  // return: xor eax, eax ; ret
ROW(0x4F8F30, "nothing", (tiny::nothing<2>))  // GuiListboxListener: ret 8
ROW(0x51F380, "nothing", (tiny::nothing<0>))  // callback: ret
ROW(0x51F390, "nothing", (tiny::nothing<1>))  // callback: ret 4
ROW(0x522E90, "returns", (tiny::returns<0, 0>))  // ReturnNull: xor eax, eax ; ret
ROW(0x545AB0, "forward", (tiny::forward<0, ::game::exe::fn::weapons::BSP_HudWeaponGroupEntryA_Destruct>))  // HudWeaponGroupEntryA: jmp 0x545550
ROW(0x54D440, "clearFirst", (tiny::clearFirst))  // PointerSlot: mov eax, ecx ; mov dword ptr [eax], 0 ; ret
ROW(0x54D450, "field", (tiny::field<236>))  // word: mov eax, dword ptr [ecx + 0xec] ; ret
ROW(0x553060, "part", (tiny::part<12>))  // member: lea eax, [ecx + 0xc] ; ret
ROW(0x6CF3F0, "returnsByte", (tiny::returnsByte<1, 0>))  // AirFieldSite: mov al, 1 ; ret
ROW(0x6D1D20, "returns", (tiny::returns<16, 0>))  // AirFieldClass: mov eax, 0x10 ; ret
ROW(0x6D1F20, "nothing", (tiny::nothing<1>))  // UnitTick: ret 4
ROW(0x6E0750, "nothing", (tiny::nothing<1>))  // BombCreateMessage: ret 4
ROW(0x6EB1D0, "returns", (tiny::returns<5, 0>))  // CargoClass: mov eax, 5 ; ret
ROW(0x6FBC10, "setTable", (tiny::setTable<::game::exe::vtable::NoOwner>))  // Vt00CF88F8: mov dword ptr [ecx], 0xcf88f8 ; ret
ROW(0x6FF890, "returns", (tiny::returns<1, 0>))  // DummySubmarineShot: mov eax, 1 ; ret
ROW(0x7001E0, "returnsByte", (tiny::returnsByte<0, 0>))  // Class35: xor al, al ; ret
ROW(0x700200, "returns", (tiny::returns<19, 0>))  // DummyTargetVehicleClass: mov eax, 0x13 ; ret
ROW(0x743D80, "setTable", (tiny::setTable<::game::exe::var::rdata::rdata_CFF354>))  // Vt00CFF354: mov dword ptr [ecx], 0xcff354 ; ret
ROW(0x749150, "returns", (tiny::returns<0, 1>))  // VehicleClassDummyTarget: xor eax, eax ; ret 4
ROW(0x74E2B0, "returns", (tiny::returns<11, 0>))  // ReconPlaneClass: mov eax, 0xb ; ret
ROW(0x74E340, "returns", (tiny::returns<11, 0>))  // LargeReconPlaneClass: mov eax, 0xb ; ret
ROW(0x7581F0, "returns", (tiny::returns<0, 0>))  // MotherShipClass: xor eax, eax ; ret
ROW(0x758390, "forward", (tiny::forward<0, ::game::exe::fn::ships::BSP_ShipInstance_OnHealthChanged>))  // ShipInstance: jmp 0x827a90
ROW(0x759090, "forward", (tiny::forward<0, ::game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Instantiate>))  // instantiate: jmp 0x81bfe0
ROW(0x781080, "returnsByte", (tiny::returnsByte<0, 1>))  // session: xor al, al ; ret 4
ROW(0x78E730, "nothing", (tiny::nothing<1>))  // modifier: ret 4
ROW(0x78E740, "nothing", (tiny::nothing<1>))  // modifier: ret 4
ROW(0x78E760, "returns", (tiny::returns<0, 0>))  // modifier: xor eax, eax ; ret
ROW(0x7AB9F0, "returns", (tiny::returns<::game::exe::var::text::Paratrooper, 0>))  // Paratrooper: mov eax, 0xcfa6c4 ; ret
ROW(0x7B3C90, "forward", (tiny::forward<0, ::game::exe::fn::observer::end>))  // ObserverLockedLink: jmp 0x695870
ROW(0x7B5910, "setTable", (tiny::setTable<::game::exe::var::rdata::rdata_D05840>))  // Vt00D05840: mov dword ptr [ecx], 0xd05840 ; ret
ROW(0x7E23B0, "nothing", (tiny::nothing<2>))  // engine: ret 8
ROW(0x7E23C0, "nothing", (tiny::nothing<1>))  // engine: ret 4
ROW(0x7E23D0, "nothing", (tiny::nothing<0>))  // engine: ret
ROW(0x846B70, "nothing", (tiny::nothing<1>))  // shipyard: ret 4
ROW(0x846B80, "nothing", (tiny::nothing<1>))  // shipyard: ret 4
ROW(0x858180, "nothing", (tiny::nothing<1>))  // NoOpRet4: ret 4
ROW(0x8581B0, "nothing", (tiny::nothing<2>))  // NoOpRet8: ret 8
ROW(0x8581E0, "returnsByte", (tiny::returnsByte<0, 0>))  // ReturnFalseByte: xor al, al ; ret
ROW(0x858200, "nothing", (tiny::nothing<0>))  // NoOp: ret
ROW(0x861B90, "returns", (tiny::returns<0, 0>))  // aa: xor eax, eax ; ret
ROW(0x861BE0, "returnsByte", (tiny::returnsByte<1, 1>))  // aa: mov al, 1 ; ret 4
ROW(0x865F50, "forward", (tiny::forward<144, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87>))  // effect: add ecx, 0x90 ; jmp 0x4134f0
ROW(0x86BD60, "returns", (tiny::returns<6, 0>))  // EffectShake: mov eax, 6 ; ret
ROW(0x86BDF0, "returns", (tiny::returns<0, 0>))  // EffectWaterdrops: xor eax, eax ; ret
ROW(0x86BE30, "returns", (tiny::returns<0, 0>))  // EffectLight: xor eax, eax ; ret
ROW(0x86D060, "returns", (tiny::returns<6, 0>))  // EffectSquareRumble: mov eax, 6 ; ret
ROW(0x8D88F0, "nothing", (tiny::nothing<0>))  // GameCleanup: ret
ROW(0x951AE0, "returns", (tiny::returns<::game::exe::var::text::MReconPlane, 0>))  // MReconPlane: mov eax, 0xd19c20 ; ret
ROW(0x953720, "returns", (tiny::returns<::game::exe::var::text::MSmallReconPlane, 0>))  // SmallReconPlaneClass: mov eax, 0xd1a5d4 ; ret
ROW(0x9537B0, "returns", (tiny::returns<::game::exe::var::text::MLargeReconPlane, 0>))  // LargeReconPlaneClass: mov eax, 0xd1a618 ; ret
ROW(0x9940F0, "nothing", (tiny::nothing<0>))  // XLiveSystemBase: ret
ROW(0x9A28A0, "returns", (tiny::returns<::game::exe::var::text::closetoship, 0>))  // Closetoship: mov eax, 0xcfb630 ; ret
ROW(0x9ADD20, "returns", (tiny::returns<::game::exe::var::data::data_F8A424, 0>))  // Static00F8A424: mov eax, 0xf8a424 ; ret
ROW(0x9AF970, "setTable", (tiny::setTable<::game::exe::var::rdata::rdata_D1FDB8>))  // Vt00D1FDB8: mov dword ptr [ecx], 0xd1fdb8 ; ret
ROW(0x9B0240, "clearByte", (tiny::clearByte<24>))  // BotStateLandStandby: mov byte ptr [ecx + 0x18], 0 ; ret
ROW(0x9B02F0, "clearByte", (tiny::clearByte<24>))  // BotStateLandLine: mov byte ptr [ecx + 0x18], 0 ; ret
ROW(0x9B21C0, "clearByte", (tiny::clearByte<24>))  // BotStateLandPark: mov byte ptr [ecx + 0x18], 0 ; ret
ROW(0x9B33C0, "returns", (tiny::returns<::game::exe::var::text::LAND, 0>))  // LAND: mov eax, 0xd20008 ; ret
ROW(0x9B33E0, "returns", (tiny::returns<::game::exe::var::ship::moveCommand, 0>))  // Static00E08FA0: mov eax, 0xe08fa0 ; ret
ROW(0x9B7B60, "returns", (tiny::returns<::game::exe::var::data::data_F8A474, 0>))  // Static00F8A474: mov eax, 0xf8a474 ; ret
ROW(0x9BA820, "returns", (tiny::returns<::game::exe::var::text::conditioned, 0>))  // Conditioned: mov eax, 0xd203f0 ; ret
ROW(0x9BAA90, "returns", (tiny::returns<::game::exe::var::text::gainaltitude, 0>))  // Gainaltitude: mov eax, 0xd204e8 ; ret
ROW(0x9BB160, "returns", (tiny::returns<10, 0>))  // BotTaskManoeuvre: mov eax, 0xa ; ret
ROW(0x9BC680, "setTable", (tiny::setTable<::game::exe::var::rdata::rdata_D20838>))  // Vt00D20838: mov dword ptr [ecx], 0xd20838 ; ret
ROW(0x9BE0E0, "returns", (tiny::returns<0, 0>))  // VirtualReturnZero: xor eax, eax ; ret
ROW(0x9BE140, "field", (tiny::field<16>))  // MoveToTargetEntity: mov eax, dword ptr [ecx + 0x10] ; ret
ROW(0x9C2B70, "forward", (tiny::forward<-24, ::game::exe::fn::other::CG_scalar_deleting_dtor_009c3d10>))  // LandMoveTo: sub ecx, 0x18 ; jmp 0x9c3d10
ROW(0x9C3B80, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // Static00E08F78: mov eax, 0xe08f78 ; ret
ROW(0x9C79A0, "returns", (tiny::returns<::game::exe::var::ai::cmdBomb, 0>))  // Static00E08F20: mov eax, 0xe08f20 ; ret
ROW(0x9CC3F0, "returns", (tiny::returns<::game::exe::var::text::strafe, 0>))  // Strafe: mov eax, 0xcfb4d0 ; ret
ROW(0x9CE290, "nothing", (tiny::nothing<0>))  // BotStateTakeoff: ret
ROW(0x9CFA00, "returns", (tiny::returns<::game::exe::var::text::takeoff, 0>))  // Takeoff: mov eax, 0xd21290 ; ret
ROW(0x9DAA60, "nothing", (tiny::nothing<2>))  // ShipAiState: ret 8
ROW(0x9DAAA0, "returnsByte", (tiny::returnsByte<0, 1>))  // VirtualReturnFalse: xor al, al ; ret 4
ROW(0x9DAC20, "returns", (tiny::returns<::game::exe::var::script::setTurnsValue2, 0>))  // Static00E08F70: mov eax, 0xe08f70 ; ret
ROW(0x9DAC80, "returns", (tiny::returns<::game::exe::var::ai::patrol, 0>))  // ShipAiStop: mov eax, 0xe08f88 ; ret
ROW(0x9DADB0, "returns", (tiny::returns<::game::exe::var::data::data_E08F60, 0>))  // ShipAiFollow: mov eax, 0xe08f60 ; ret
ROW(0x9DAF50, "returns", (tiny::returns<::game::exe::var::ship::moveCommand, 0>))  // ShipAiLand: mov eax, 0xe08fa0 ; ret
ROW(0x9DB000, "nothing", (tiny::nothing<0>))  // VirtualNoOp: ret
ROW(0x9DB040, "clearByte", (tiny::clearByte<8>))  // ShipAiMoveOnPath: mov byte ptr [ecx + 8], 0 ; ret
ROW(0x9DB050, "returns", (tiny::returns<::game::exe::var::ai::followPath, 0>))  // ShipAiMoveOnPath: mov eax, 0xe08f80 ; ret
ROW(0x9DB310, "returnsByte", (tiny::returnsByte<1, 0>))  // ShipAiKamikazeAttack: mov al, 1 ; ret
ROW(0x9DB350, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiKamikazeAttack: mov eax, 0xe08f78 ; ret
ROW(0x9DB5A0, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiAttackSubState2171C: mov eax, 0xe08f78 ; ret
ROW(0x9DB610, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiAttackSubState2174C: mov eax, 0xe08f78 ; ret
ROW(0x9DB690, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiAttackSubState2177C: mov eax, 0xe08f78 ; ret
ROW(0x9DB7E0, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiAttackSubState217AC: mov eax, 0xe08f78 ; ret
ROW(0x9E49F0, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiState218F0: mov eax, 0xe08f78 ; ret
ROW(0x9E4CA0, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiState21920: mov eax, 0xe08f78 ; ret
ROW(0x9E50D0, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiState2195C: mov eax, 0xe08f78 ; ret
ROW(0x9E6060, "returns", (tiny::returns<::game::exe::var::attackMoveOrder, 0>))  // ShipAiState21994: mov eax, 0xe08f78 ; ret
ROW(0x9F5280, "setTable", (tiny::setTable<::game::exe::var::rdata::rdata_D21B40>))  // Vt00D21B40: mov dword ptr [ecx], 0xd21b40 ; ret
ROW(0x9F6C10, "returnsByte", (tiny::returnsByte<1, 0>))  // SquadronFilter: mov al, 1 ; ret
ROW(0x9F7070, "returnsByte", (tiny::returnsByte<0, 0>))  // SquadronFilter: xor al, al ; ret
ROW(0x9F7090, "returnsByte", (tiny::returnsByte<0, 0>))  // AutoTargetFilterHold: xor al, al ; ret
ROW(0xA317F0, "nothing", (tiny::nothing<0>))  // FixedStep: ret
ROW(0xA3A340, "nothing", (tiny::nothing<0>))  // NetworkConsoleSlot: ret
ROW(0xA3A3E0, "nothing", (tiny::nothing<0>))  // NetworkConsoleQueue82c: ret
ROW(0xA3A520, "nothing", (tiny::nothing<0>))  // NetworkConsoleQueue820: ret
ROW(0xA41320, "returnsByte", (tiny::returnsByte<1, 0>))  // MNetworkXLive: mov al, 1 ; ret
ROW(0xA42520, "returns", (tiny::returns<0, 0>))  // XLiveTaskStub: xor eax, eax ; ret
ROW(0xA778C0, "clearFirst", (tiny::clearFirst))  // StreamedDialogReference: mov eax, ecx ; mov dword ptr [eax], 0 ; ret
ROW(0xA8DDB0, "forward", (tiny::forward<-4, ::game::exe::fn::render::BSP_ShadowJob_DeletingDestructor>))  // ShadowJob: sub ecx, 4 ; jmp 0xa8dde0
ROW(0xA8FDC0, "field", (tiny::field<28>))  // ShadowTarget: mov eax, dword ptr [ecx + 0x1c] ; ret
ROW(0xA95BD0, "returns", (tiny::returns<2, 0>))  // GamepadInputDevice: mov eax, 2 ; ret
ROW(0xA96350, "returns", (tiny::returns<0, 0>))  // KeyboardDevice: xor eax, eax ; ret
ROW(0xA97220, "returnsByte", (tiny::returnsByte<0, 2>))  // TextListenerBase: xor al, al ; ret 8
ROW(0xA9A380, "fieldFloat", (tiny::fieldFloat<568>))  // MouseInput: fld dword ptr [ecx + 0x238] ; ret
ROW(0xAD5740, "fieldByte", (tiny::fieldByte<17>))  // Foliage: mov al, byte ptr [ecx + 0x11] ; ret
ROW(0xAE0750, "nothing", (tiny::nothing<0>))  // ShadowEntry: ret
ROW(0xAE2CA0, "nothing", (tiny::nothing<0>))  // ShadowEntry: ret
ROW(0xAF10A0, "field", (tiny::field<4>))  // NativeParticleResources: mov eax, dword ptr [ecx + 4] ; ret
ROW(0xAF10B0, "field", (tiny::field<28>))  // NativeParticleResources: mov eax, dword ptr [ecx + 0x1c] ; ret
ROW(0xAF1120, "field", (tiny::field<24>))  // NativeParticleResources: mov eax, dword ptr [ecx + 0x18] ; ret
ROW(0xAF8A30, "nothing", (tiny::nothing<0>))  // ParticleObject: ret
ROW(0xB04910, "nothing", (tiny::nothing<0>))  // NativeParticleEmitterRow: ret
ROW(0xB0A040, "nothing", (tiny::nothing<1>))  // NativeParticleTracer: ret 4
ROW(0xB0A0F0, "nothing", (tiny::nothing<0>))  // ParticleTracer: ret
ROW(0xB0A100, "nothing", (tiny::nothing<0>))  // ParticleTracer: ret
ROW(0xB14590, "forward", (tiny::forward<0, ::game::exe::fn::render::BSP_RendererRecordVector_DestroyStorage>))  // RendererRecordVector: jmp 0xb14500
ROW(0xB1BF20, "field", (tiny::field<4>))  // ShadowCommand: mov eax, dword ptr [ecx + 4] ; ret
ROW(0xB1BF30, "field", (tiny::field<40>))  // ShadowCommand: mov eax, dword ptr [ecx + 0x28] ; ret
ROW(0xB48D00, "field", (tiny::field<88>))  // LogicalVertex: mov eax, dword ptr [ecx + 0x58] ; ret
ROW(0xB49B30, "nothing", (tiny::nothing<0>))  // LogicalStream: ret
ROW(0xB4B810, "nothing", (tiny::nothing<1>))  // PrivateIndexBuffer: ret 4
ROW(0xB4B840, "field", (tiny::field<40>))  // D3D9PhysicalIndexBuffer: mov eax, dword ptr [ecx + 0x28] ; ret
ROW(0xB4B9C0, "nothing", (tiny::nothing<1>))  // PrivateVertexBuffer: ret 4
ROW(0xB4B9F0, "field", (tiny::field<40>))  // D3D9PhysicalVertexBuffer: mov eax, dword ptr [ecx + 0x28] ; ret
ROW(0xB4CB10, "field", (tiny::field<8>))  // ShadowTextureHolder: mov eax, dword ptr [ecx + 8] ; ret
ROW(0xB4CB90, "field", (tiny::field<8>))  // PostEffectPass: mov eax, dword ptr [ecx + 8] ; ret
ROW(0xB4D170, "field", (tiny::field<12>))  // NativeShadowMap: mov eax, dword ptr [ecx + 0xc] ; ret
ROW(0xB4EC50, "field", (tiny::field<24>))  // PostEffectPass: mov eax, dword ptr [ecx + 0x18] ; ret
ROW(0xBC3010, "fieldFloat", (tiny::fieldFloat<44>))  // Raw: fld dword ptr [ecx + 0x2c] ; ret
ROW(0xBD90F0, "fieldByte", (tiny::fieldByte<4>))  // VfsExistsVisitor: mov al, byte ptr [ecx + 4] ; ret
ROW(0xBD9160, "fieldByte", (tiny::fieldByte<4>))  // VfsFlaggedExistsVisitor: mov al, byte ptr [ecx + 4] ; ret
ROW(0xBDEF80, "forward", (tiny::forward<72, ::game::exe::fn::stringArray::append>))  // VfsManager: add ecx, 0x48 ; jmp 0x4cdc20
ROW(0xBE2C40, "returnsByte", (tiny::returnsByte<0, 0>))  // FrameJobPoolBase: xor al, al ; ret
ROW(0xBED910, "forward", (tiny::forward<-4, ::game::exe::fn::other::BSP_PhysicalDirectoryFactory_Delete>))  // PhysicalDirectoryFactory: sub ecx, 4 ; jmp 0xbed950
ROW(0xBF0A30, "returnsByte", (tiny::returnsByte<1, 1>))  // CsvTable: mov al, 1 ; ret 4
ROW(0xCD82C0, "forwardWith", (tiny::forwardWith<::game::exe::var::data::data_109021C, ::game::exe::fn::script::BSP_FallbackResourceType_InitializeDescriptor>))  // UnknownResourceTypeTokens: mov ecx, 0x109021c ; jmp 0xb86a00
ROW(0xCD9240, "forward", (tiny::forward<0, ::game::exe::fn::other::Mit_PoolAllocator_532_128_DestroyGlobal_00407D70>))  // DynConvexShapePool: jmp 0x407d70
ROW(0xCD9260, "forwardWith", (tiny::forwardWith<::game::exe::var::data::data_E175B0, ::game::exe::fn::enumNodePool::destroy14h>))  // PropertyRecordPool: mov ecx, 0xe175b0 ; jmp 0x410a60
ROW(0xCE0B70, "forwardWith", (tiny::forwardWith<::game::exe::var::data::data_F8C288, ::game::exe::fn::other::BSP_NativeTracelinePool_Destroy>))  // StaticNativeTracelinePool: mov ecx, 0xf8c288 ; jmp 0xaf1c70
ROW(0xCE0BE0, "forwardWith", (tiny::forwardWith<::game::exe::var::effects::curvePool, ::game::exe::fn::other::BSP_Pool128x16_Destroy>))  // ParticleParameterPool: mov ecx, 0xf8d344 ; jmp 0xb002c0
ROW(0xCE0D00, "forwardWith", (tiny::forwardWith<::game::exe::var::render::indexBuffers, ::game::exe::fn::other::BSP_PhysicalBufferPool_Destroy>))  // PhysicalIndexBufferPool: mov ecx, 0x108fda8 ; jmp 0xb4a190
ROW(0xCE0D10, "forwardWith", (tiny::forwardWith<::game::exe::var::render::vertexBuffers, ::game::exe::fn::other::BSP_PhysicalBufferPool_Destroy>))  // PhysicalVertexBufferPool: mov ecx, 0x108fde0 ; jmp 0xb4a190
ROW(0xCE0D20, "forwardWith", (tiny::forwardWith<::game::exe::var::render::vertexStreams, ::game::exe::fn::render::BSP_LogicalVertexBufferPool_Destroy>))  // LogicalVertexBufferPool: mov ecx, 0x108fe18 ; jmp 0xb4a310
ROW(0xCE0D30, "forwardWith", (tiny::forwardWith<::game::exe::var::render::indexStreams, ::game::exe::fn::other::BSP_LogicalIndexBufferPool_Destroy>))  // LogicalIndexBufferPool: mov ecx, 0x108fe50 ; jmp 0xb4a490
ROW(0xCE0D50, "forwardWith", (tiny::forwardWith<::game::exe::var::render::stateLists, ::game::exe::fn::render::BSP_ShaderStateListPool_Destroy>))  // ShaderStateListPool: mov ecx, 0x108fee4 ; jmp 0xb62500
ROW(0xCE0F20, "forwardWith", (tiny::forwardWith<::game::exe::var::scene::backValue2, ::game::exe::fn::other::Mit_PoolAllocator_400_32_Destruct>))  // MatrixIndexedModelPool: mov ecx, 0x1090390 ; jmp 0xb90090
