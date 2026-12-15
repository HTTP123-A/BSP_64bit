// effects_calls.h - addresses of the game that the effects need: functions they call, globals they read, tables of virtual functions.
#pragma once
#include "../shared/containers.h"

namespace effects::calls {
using game::u32;
// basics
constexpr u32 kEndCounted = 0xBD30F0, kRandomBetween = 0xBD2F10, kRandomFraction = 0xBD2F40, kRandomWhole = 0xBD2FC0;
constexpr u32 kCurvePool = 0xF8D344, kWind = 0xE13028;
// files and textures
constexpr u32 kFileSystem = 0x109CEEC, kResolveName = 0xBDF4C0;
constexpr u32 kAtlas = 0xF8C26C, kFindPicture = 0xAEFB20;                 // kAtlas: the object; (object, name)
constexpr u32 kRenderer = 0xF8D394, kToHalf = 0xC2DFCE;                   // (to, from, count)
constexpr u32 kResources = 0x4C1400, kLoadResource = 0xB80720, kLoadDefaultResource = 0xB80D70, kResourceKind = 0xF8D31C;
// particles
constexpr u32 kSceneLock = 0x72B740, kNewLight = 0xB7BD30, kLightConstruct = 0xB7C710, kSetRoot = 0xB6D890, kEndNode = 0xB6DFA0;
constexpr u32 kRefreshWorld = 0xB6DB70, kSwitchOffLight = 0xB7C160, kViewOfCamera = 0xB6FCB0;
constexpr u32 kClock = 0x1090AB0, kSetTracePoint = 0xAF2630;
constexpr u32 kParticleWorld = 0xF8C274, kForgetModel = 0xAF0AE0, kModelPool = 0xF8D2D0, kModelCount = 0xF8D2C8, kModelTypes = 0xF8D308;
constexpr u32 kResizeLayers = 0xAF6180, kEndModel = 0xB750C0, kModelFade = 0xAF6300;
constexpr u32 kVertexStream = 0xB73260, kGeometry = 0xB74640, kPart = 0xB732C0, kRenderService = 0xF8D39C, kShowDistortion = 0xB0D170;
constexpr u32 kTracerResources = 0xF8D38C, kShaderSetEnd = 0xAF11E0;
// effects in the world and their parts
constexpr u32 kWorld = 0xE188A8;                                          // the running game
constexpr u32 kEffectLock = 0x866440, kJobLock = 0x866500, kAllEffects = 0x4D1100, kNewLock = 0xBD1860, kEndLock = 0x41CC80;
constexpr u32 kEffectConstruct = 0x8680B0, kIsNearEnough = 0x86A650, kRefreshPose = 0x414DB0, kShakeCamera = 0x42C3D0;
constexpr u32 kSystemFade = 0xAF4130, kSystemIsSeen = 0xAF3F80, kModelOptions = 0x51F6B0, kEffectKinds = 0x4C1650, kEffectById = 0x8700E0, kIdOfEffect = 0x871750;
constexpr u32 kModelPartConstruct = 0x8742A0, kStormPartConstruct = 0x873EB0, kDropsPartConstruct = 0x873090;
constexpr u32 kStopModel = 0xAF5F20, kModelIsDone = 0xAF6BE0, kStopWaterTracer = 0xBA9820, kUpdateFlare = 0xB8D150, kFlareIsDone = 0xB8B670, kDropsAreDone = 0xBC1150;
constexpr u32 kAddLight = 0xB7B090, kLightColour = 0x4B62E0, kRemoveRing = 0xB9E4A0, kStartForce = 0xA95BF0, kDropsAreOn = 0xF889FC;
constexpr u32 kEndTrace = 0xAF1980, kGiveNode = 0xB748C0, kParticleFiles = 0x871BD0, kForgetFile = 0x8714E0;
constexpr u32 kNewTrace = 0xAF3430, kTraceConstruct = 0x858260, kTracerResourcesOf = 0xB0B5D0;
// kinds of effects and loaded files
constexpr u32 kNormalizePath = 0xBEE690, kFileDate = 0xBDD340, kPumpMessages = 0xBECCD0, kSystem = 0x109CF04;   // kSystem: where the address of the system object stands
// weather
constexpr u32 kGeneratedModel = 0xB75030, kShowNode = 0xB6DA70, kRightOfCamera = 0xB70FE0, kAddLightTo = 0xB7B090, kLightScale = 0xB7AF90;
constexpr u32 kNumberOfMaterial = 0xB18B20, kColourOfMaterial = 0xB18AA0, kVectorOfMaterial = 0xB18AE0, kTextureOfMaterial = 0xB189F0, kMapShadow = 0xB0D140, kShipShadow = 0xB0D130;
constexpr u32 kInverseWorld = 0xB6E0D0, kLookAt = 0xB63F10, kIsInView = 0xB71530, kPuffFactory = 0x10909B0;
// tables
constexpr u32 kStoreBaseTable = 0xD5DF20, kStoreTable = 0xD5DF24, kLayerGroupTable = 0xD5DCB4, kModelTable = 0xD5DA50;
constexpr u32 kCountedTable = 0xCEB130, kEffectLockTable = 0xD0D3CC, kJobLockTable = 0xD0D3D0, kAllEffectsTable = 0xCE789C;
constexpr u32 kPartKindTable = 0xD0D570, kPartTable = 0xD0C88C, kPartEventTable = 0xD0C888, kNewPartEventTable = 0xD0C8C0;
constexpr u32 kTraceLookTable = 0xD0D4A4, kTraceTable = 0xD0C928, kTracerResourcesTable = 0xD5E074, kSingletonTable = 0xCE3818, kShaderSetTable = 0xD5D844;
constexpr u32 kCurvePoolTable = 0xD5DCBC;
constexpr u32 kSystemTable = 0xD5D958, kLayerTable = 0xD5DC38, kEmitterTable = 0xD5DBC4, kParticleTable = 0xD5DDC0;
constexpr u32 kConeTable = 0xD5DEBC, kSphereTable = 0xD5DE88, kAreaTable = 0xD5DE48;
constexpr u32 kSpriteTable = 0xD5DD18, kSpriteBaseTable = 0xD5DFF4, kAxialTable = 0xD5DCC0, kAxialBaseTable = 0xD5DF30;
constexpr u32 kFloatingTable = 0xD5DCEC, kFloatingBaseTable = 0xD5DFB0, kObjectTable = 0xD5DB00, kTracerTable = 0xD5E048;
}  // namespace effects::calls
