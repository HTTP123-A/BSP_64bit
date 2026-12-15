# What is still translated

Counted 2026-12-14 20:52. An instruction of the game counts as done when a clean C++ function for it exists; that does not say it is switched on or was seen in the game.
Left out of the count: code that is never reached, libraries with known source, clean-up code made by the compiler, second copies (652,319 instructions).

All together: 402,522 of 1,629,223 instructions, 24.7 %.

| Subject | Functions left | Instructions left | Done |
|---|---:|---:|---:|
| menu | 2,188 | 269,476 | 21 % |
| script | 1,085 | 135,520 | 12 % |
| network | 1,908 | 115,593 | 6 % |
| AI | 1,411 | 113,978 | 30 % |
| scene | 1,946 | 107,859 | 35 % |
| render | 924 | 77,522 | 12 % |
| effects | 784 | 69,561 | 20 % |
| ships | 814 | 62,800 | 33 % |
| planes | 719 | 62,003 | 20 % |
| mission | 480 | 44,513 | 36 % |
| save | 238 | 32,972 | 15 % |
| shared by all / not assigned | 910 | 30,453 | 22 % |
| camera and input | 412 | 29,881 | 31 % |
| ocean | 213 | 28,881 | 10 % |
| weapons | 701 | 28,775 | 45 % |
| sound | 249 | 16,533 | 44 % |
| physics | 15 | 381 | 99 % |

## The largest functions left
- **AI**: Ai_LoadHighLevelGlobals `00A335D0` (3,409), PilotBot_AvoidTerrain `0099F1C0` (2,101), BotStateFollow_SteerGeometry `009BFEE0` (1,795), read_PilotBot_parameters_009973b0 `009973B0` (1,776), ShipAi_ControlsStep `009ED6B0` (1,628), HudFormationScreen_Register `00538F80` (1,560)
- **camera and input**: MovCam_Step `007A91A0` (1,815), ResourceInstance_BindAnimatorsSkinAndCameraTargets `00B79BC0` (1,115), PixelShader_CompileAndCollectInputUsage `00B61280` (687), MovCam_EditVehicleCameraWindow `0079F9E0` (646), MovCam_EnterMode `007A5110` (547), IdleCamera_LoadShotPairs `00551440` (513)
- **effects**: HudPlaneEffectsScreen_Update `0060ABD0` (1,580), PostEffectState_RenderOldFilm `00B529A0` (1,574), CloudEntity_ApplySceneProperties `00477710` (1,266), NativeParticleTracer_InitializeState `00B0B6A0` (1,180), RainEmitter_Build `008023B0` (1,171), Plane_UpdateEngineEffects `007C4DD0` (889)
- **menu**: RewardsScreen_Enter `0062C2C0` (10,752), HudSupportManagerScreen_Update `00675C40` (5,595), HudMapScreen_UpdateUnitIcon `005ADDA0` (5,027), HudMapScreen_Register `005AB190` (3,209), TacticalLibraryScreen_Enter `00511F40` (3,066), MissionScoreRecord_EvaluateCampaignAwards `0091D780` (3,058)
- **mission**: MissionObjectives_RebuildLists `00627960` (2,287), MissionScoreRecord_MergeInto `0091A080` (1,336), MissionScoreRecord_SendSync `0090ABB0` (1,231), MissionScoreRecord_EvaluateAchievementCounters `00912A60` (1,227), MissionScoreRecord_RecomputeCategoryTotals `00914390` (835), MissionScoreRecord_EvaluateBadgeCounters `00911E80` (832)
- **network**: MultiGameLobbyScreen_BindWidgets `005DB050` (4,159), MultiSessionBrowserScreen_BindLayout `0056BDA0` (1,921), MultiGameLobby_ReadVehicleClassTypes `005DF510` (1,391), SessionMessage_PLANE_SYNC_Write `007C7A40` (1,254), NetworkPacketStatistics_WriteCsvRow `007884D0` (1,179), MultiGameLobbyScreen_RefreshPlayerRows `005D73A0` (1,155)
- **ocean**: OceanHeightGenerator_InitializePasses `00BA7530` (1,903), OceanWaveField_ComputeProjectorMatrices `00B9AE00` (1,738), OceanWaveField_InitializeRenderResources `00BA5610` (1,574), OceanWaveFieldBase_Construct `00BA1400` (1,171), SceneRecord_ReadWaterProperties `004EB9B0` (1,090), OceanWaveField_Update `00BA0090` (818)
- **physics**: D3D9Renderer_ReleaseDynamicBuffersForReset `00B237D0` (82), InputDeviceTable_AnyDynamicDeviceButtonDown `00A91020` (60), Mit_PoolAllocator_532_128_DestroyGlobal_00407D70 `00407D70` (45),  `00446EF0` (42), DYN_Vector4_SetCapacity_0040EEF0 `0040EEF0` (29), DYN_VectorOfVectors_Destroy_0040D360 `0040D360` (27)
- **planes**: GameTuning_LoadFromPlaneGlobals `007E2A20` (6,454), Plane_ReadPropertyBag `007D5D20` (1,634), PlaneClass_BindModelData_Provisional `007D3E60` (1,632), AirOpsHolder_DebugDrawRunwayDistances `006C2400` (1,610), HudPlaneScreen_LoadLayout `00606C60` (1,184), PlaneTickElement_FixedStep `007CE040` (1,095)
- **render**: RenderResources_InitializeMembers_PartialEntry `00B107F0` (2,623), ShaderStateDefinitions_Initialize `00B585A0` (2,091), SceneRenderer_RenderScene `00B156C0` (1,717), DirectionalShadow_FitCascade `00A8BD20` (1,715), SceneRecord_ReadStaticShadowAndShaderTextures `004EE9E0` (1,533), ShaderBuilder_CompileMaterialPass `00B3B3C0` (1,281)
- **save**: MissionScoreRecord_ReadArchive `00916A00` (4,259), MissionScoreRecord_WriteArchive `00908A30` (2,522), PlayerProfile_ReadArchive `007FDF00` (1,194), MissionSave_EncodeLuaState `006B68C0` (1,061), MissionSave_EncodeTableByStringKey `006B3FD0` (861), MissionSave_EncodeTableByCStringKey `006B5BF0` (860)
- **scene**: Game_LoadMissionScene `004DFB70` (2,260), FoliageSystem_ParseTypeTable `00AE84E0` (1,419), Landscape_LoadTerrain `00882AC0` (1,003), Landscape_ResetTerrainState `00881A70` (749), CommandBuilding_CaptureTick `006F6760` (739), CommandBuilding_AdoptNearbyGarrison `006F5CC0` (678)
- **script**: GameSettings_LoadFromLuaGlobals `0083B5E0` (6,444), VehicleClass_ReadLuaFields `00960230` (2,999), GlobalConfig_LoadFromLuaGlobals `0087D7B0` (2,177), PlaneClass_ReadLuaFields `007D1F70` (1,853), MovieCameraKeyframe_ParseLua `007A0EB0` (1,347), AwardTracker_TriggerHint `00690FD0` (1,284)
- **shared by all / not assigned**:  `00C58EB0` (1,729), TakeoffStateTakeoff_Step `009CE2C0` (1,332), Application_Initialize `0073D410` (1,158),  `00CD6290` (644),  `00C48683` (450), Settings_ApplyAll `008D5B50` (434)
- **ships**: LandingTroop_DisembarkSoldiers `004A0D20` (2,199), UnitInstance_SEntityInit `00822C20` (2,069), ShipClass_BindModelData_Provisional `0082FE30` (1,732), HudShipStatusScreen_LoadLayout `0064C0F0` (1,636), TroopTransport_LaunchLandingCraft `008206F0` (1,556), LandingTroop_TickMembers `0048B120` (1,014)
- **sound**: SoundSystem_InitializeLuaConfiguration `00A7FF80` (1,335), SoundOverlay_Draw `0093FF10` (924), SoundResourceCache_LoadOrClone_Provisional `00A84740` (453), EffectSound_ReadLua `0086EF60` (315), SoundStream_Construct `00A877D0` (294), VoiceLine_Construct `005BABB0` (284)
- **weapons**: TurningGun_SetAnglesImmediate `0085B0F0` (508), GunPlatform_SplitInsertArc `007F5A10` (483), WeaponDirector_Step `00836920` (409), BulletClass_GetOrCreate `006EA910` (375), PlaneHudScreen_UpdateBombFire `006082D0` (357),  `00957BD0` (346)
