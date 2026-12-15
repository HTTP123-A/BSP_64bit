// game_calls.h - every function and variable of the game this module uses, by name. The only place with addresses (and the tables *.inc: what we replace).
// Functions we replaced are called through the game's address too: a switched-off one then still works. Arguments go over as they are given, so pass what the game takes.
#pragma once
#include "gui_abi.h"

namespace gui {
struct StockRow;
template <class Node> struct TreeIterator;
namespace movcam_listbox { struct AiController; }
namespace pick_counters { struct BriefingPageNode; }
namespace movcam_listbox { struct CameraRef; }
namespace tactical_library { struct ClassGroup; }
namespace frame_font_scanner { struct ContextNode; }
namespace library_hints { struct CooldownNode; }
namespace widget_icon_text { struct DelayedLoads; }
namespace support_rings { struct DeviceClass; }
namespace frame_font_scanner { struct GlyphEntry; }
namespace widget_icon_text { struct GuiButton; }
struct Colour;
struct GuiWidget;
namespace library_hints { struct HintDefinitionIterator; }
namespace tactical_library { struct LoadingQueue; }
namespace support_rings { struct LoadoutRecord; }
namespace map_minimap { struct MinimapMarker; }
namespace pause_options { struct OptionRow; }
namespace screens_core { struct PaletteIterator; }
namespace movcam_listbox { struct PathRecord; }
namespace pause_options { struct PauseMapNode; }
namespace pick_counters { struct PickCursor; }
namespace support_rings { struct PictureIterator; }
namespace frame_font_scanner { struct PooledText; }
namespace menu_parts { struct PromptNode; }
namespace support_rings { struct Property; }
namespace movcam_listbox { struct PropertyNode; }
namespace hud_frame { struct ReconSlot; }
namespace hud_frame { struct Ring; }
namespace hud_frame { struct RowId; }
namespace movcam_listbox { struct SceneTextWriter; }
namespace markers_support { struct Selection; }
namespace screens_core { struct SequenceEntry; }
namespace screens_core { struct SequenceIterator; }
namespace library_hints { struct StringListNode; }
namespace widget_icon_text { struct Subtitle; }
namespace map_minimap {
struct IconNode;
struct TextNode;
using IconIterator = TreeIterator<IconNode>;
using TextIterator = TreeIterator<TextNode>;
}
namespace movie_tracks { struct TimedSample; }
namespace pick_counters { struct UnitDistanceRecord; }
namespace markers_support { struct UnitMarkerWidgets; }
namespace hud_frame { struct UnitRefNode; }
namespace hud_frame { struct Viewport; }
struct WidgetListNode;
}  // namespace gui

namespace gui::game {
// ---- variables, tables and vtables
constexpr uint32_t kAcceptedInvite = 0xE19880;
constexpr uint32_t kActivePriority = 0xE08310;
constexpr uint32_t kAddClock = 0x647B60;
constexpr uint32_t kAddPowerUpIcon = 0x43DB60;
constexpr uint32_t kAllLayersShowOnePage = 0xE18D91;
constexpr uint32_t kAllocateButton = 0xF8BD00;
constexpr uint32_t kAllocateLayer = 0xAC4070;
constexpr uint32_t kAllocateSection = 0xABE890;
constexpr uint32_t kAlpha = 0xF88A00;
constexpr uint32_t kAntiAliasing = 0xF889D8;
constexpr uint32_t kAssignClassList = 0x668290;
constexpr uint32_t kAssignSlotList = 0x668350;
constexpr uint32_t kAssignUnitList = 0x6681D0;
constexpr uint32_t kAudioPageHelp = 0xE08ADC;
constexpr uint32_t kBlocked = 0xE188AE;
constexpr uint32_t kBriefingVtable = 0xCEC948;
constexpr uint32_t kBriefingVtable08 = 0xCEC934;
constexpr uint32_t kBriefingVtable0C = 0xCEC914;
constexpr uint32_t kBuffer = 0xF89458;
constexpr uint32_t kCellSizeName = 0xD5CE0C;
constexpr uint32_t kClassFound = 0xE19318;
constexpr uint32_t kClassListGrow = 0x663230;
constexpr uint32_t kClockSource = 0x1090AB0;
constexpr uint32_t kCloneFlags = 0xD5C0B8;
constexpr uint32_t kCommandBar = 0xE1930C;
constexpr uint32_t kConstructClipBoxPool = 0xD5D0D4;
constexpr uint32_t kConstructFrameBoxPool = 0xD5D0FC;
constexpr uint32_t kControlBindingScreenConstruct = 0x555770;
constexpr uint32_t kControlLayoutScreenConstruct = 0x527D00;
constexpr uint32_t kControlLayoutScreenVtable = 0xCECF14;
constexpr uint32_t kControlLayoutScreenVtableCECF34 = 0xCECF34;
constexpr uint32_t kControlLayoutScreenVtableCECF48 = 0xCECF48;
constexpr uint32_t kControlledUnit = 0xE188D8;
constexpr uint32_t kControllerPageHelp = 0xE08B9C;
constexpr uint32_t kCopyCurve = 0x454970;
constexpr uint32_t kDefaultDelimiters = 0xE15338;
constexpr uint32_t kDelayedLoadsInstance = 0xF8BD98;
constexpr uint32_t kDelayedLoadsVtable = 0xD5C4B8;
constexpr uint32_t kDevice = 0xF8D39C;
constexpr uint32_t kDisplay = 0x109CF04;
constexpr uint32_t kEmptyDigits = 0xE19605;
constexpr uint32_t kEmptyPlayerName = 0xF8AF01;
constexpr uint32_t kEmptyPropertyName = 0xF89450;
constexpr uint32_t kEmptyText = 0xE18D78;
constexpr uint32_t kEmptyTextA = 0xE19476;
constexpr uint32_t kEmptyTextB = 0xE194B0;
constexpr uint32_t kEmptyTextF8BE4C = 0xF8BE4C;
constexpr uint32_t kEmptyWideRowText = 0xE19688;
constexpr uint32_t kEmptyWideSource = 0xCE3A0C;
constexpr uint32_t kEmptyWideText = 0xF8BE50;
constexpr uint32_t kEndOfFirstUnits = 0xF89A10;
constexpr uint32_t kEntryTexts = 0xE0889C;
constexpr uint32_t kFalseText = 0xE0C97C;
constexpr uint32_t kFile = 0xE084B8;
constexpr uint32_t kFileName = 0xE0CF60;
constexpr uint32_t kFileSystem = 0x109CEEC;
constexpr uint32_t kFilter = 0xE19430;
constexpr uint32_t kFirstSecondHandle = 0xF89A60;
constexpr uint32_t kFirstTitleRow = 0xE08494;
constexpr uint32_t kFirstUnitHandle = 0xF89A0C;
constexpr uint32_t kFirstUnitTable = 0xF89A54;
constexpr uint32_t kFirstUpdate = 0xE082E8;
constexpr uint32_t kFontRegistryVtable = 0xD5CA84;
constexpr uint32_t kFreePictureTree = 0x616920;
constexpr uint32_t kFreePresenceTree = 0x4DE3E0;
constexpr uint32_t kFreeProviderTree = 0x4DC4E0;
constexpr uint32_t kFreeSmallTree = 0x616060;
constexpr uint32_t kFrontEndManagerVtable = 0xCF76D0;
constexpr uint32_t kFrontEndManagers = 0xE198AC;
constexpr uint32_t kFullScreen = 0xF8899E;
constexpr uint32_t kGame = 0xE188A8;
constexpr uint32_t kGameClock = 0xF876A4;
constexpr uint32_t kGamePageHelp = 0xE08A68;
constexpr uint32_t kGameUpdateDeviceWaitScreenVtable = 0xCE74C8;
constexpr uint32_t kGamepadPresent = 0xF88A30;
constexpr uint32_t kGuiCurveVtable = 0xD5C7F8;
constexpr uint32_t kGuiFrameBoxCopyVtable = 0xD5D130;
constexpr uint32_t kGuiGridCopyVtable = 0xD5CE60;
constexpr uint32_t kGuiIconDelayedLoadsOnFileLoaded = 0xAB58D0;
constexpr uint32_t kGuiIconPool = 0xF8BDA0;
constexpr uint32_t kGuiIconVtable = 0xD5C4C0;
constexpr uint32_t kGuiLayerVtable = 0xD5BE38;
constexpr uint32_t kGuiListboxVtable = 0xD5BBF8;
constexpr uint32_t kGuiMovieVtable = 0xD5C270;
constexpr uint32_t kGuiScrollbarPoolVtable = 0xD5CD78;
constexpr uint32_t kGuiSectionPoolVtable = 0xD5C880;
constexpr uint32_t kGuiSoundSetVtable = 0xD198F8;
constexpr uint32_t kGuiTextVtable = 0xD5C6C8;
constexpr uint32_t kGuiTimedEntryVtable = 0xD5D210;
constexpr uint32_t kGuiWidgetCopyVtable = 0xD5C130;
constexpr uint32_t kGuiWidgetD5BBF8PoolVtable = 0xD5BBA4;
constexpr uint32_t kGuiWidgetPool = 0xF8BC94;
constexpr uint32_t kHangarListGrow = 0x6630F0;
constexpr uint32_t kHeight = 0xE12FCC;
constexpr uint32_t kHelp = 0xE0896C;
constexpr uint32_t kHighestY = 0xE197C4;
constexpr uint32_t kHintsObserverVtable = 0xCE3CF0;
constexpr uint32_t kHitTest = 0xF8BC70;
constexpr uint32_t kHorizontalScrollbar = 0xD5CE34;
constexpr uint32_t kHudColourIconSetVtable = 0xCF575C;
constexpr uint32_t kHudCountersSendDisplayUnitHPVtable = 0xCED098;
constexpr uint32_t kHudHintsScreenVtable = 0xCEE290;
constexpr uint32_t kHudMapArrowWidgetVtable = 0xCEFFE4;
constexpr uint32_t kHudMinimapIconEntryVtable = 0xCF1158;
constexpr uint32_t kHudMinimapMarkerVtable = 0xCF1154;
constexpr uint32_t kHudMovieScreenVtable = 0xCF17A8;
constexpr uint32_t kHudPauseScreenVtable = 0xCF3EF4;
constexpr uint32_t kHudPowerupManagerScreenVtable = 0xCF4DE8;
constexpr uint32_t kHudPowerupManagerScreenVtableCF4DEC = 0xCF4DEC;
constexpr uint32_t kHudRootListenerVtable = 0xCF5A84;
constexpr uint32_t kHudScoringScreenVtable = 0xCF4B64;
constexpr uint32_t kHudScoringScreenVtableCF4B84 = 0xCF4B84;
constexpr uint32_t kHudScoringScreenVtableCF4B98 = 0xCF4B98;
constexpr uint32_t kHudUnitMarkerWidgetsVtable = 0xCF5758;
constexpr uint32_t kHudUnitPickScreenVtable = 0xCECCD4;
constexpr uint32_t kHudUnitPickScreenVtableCECCEC = 0xCECCEC;
constexpr uint32_t kHudUnitPickScreenVtableCECCF8 = 0xCECCF8;
constexpr uint32_t kIconAspectRatio = 0xE12FC0;
constexpr uint32_t kIconNames = 0xE08C5C;
constexpr uint32_t kIconPoolVtable = 0xD5C3B0;
constexpr uint32_t kImportBinkClose = 0xCE23CC;
constexpr uint32_t kImportBinkGetRealtime = 0xCE23B8;
constexpr uint32_t kImportBinkGoto = 0xCE23B4;
constexpr uint32_t kImportBinkWait = 0xCE23B0;
constexpr uint32_t kImportDeleteCriticalSection = 0xCE2214;
constexpr uint32_t kImportEnterCriticalSection = 0xCE2218;
constexpr uint32_t kImportInterlockedDecrement = 0xCE2220;
constexpr uint32_t kImportInterlockedIncrement = 0xCE221C;
constexpr uint32_t kImportLeaveCriticalSection = 0xCE2210;
constexpr uint32_t kInGameHudRootScreenVtable = 0xCF5A9C;
constexpr uint32_t kInGameInterfaceScreenVtable = 0xCF0134;
constexpr uint32_t kInGameManagers = 0xE198C4;
constexpr uint32_t kInitializeSection = 0xCE220C;
constexpr uint32_t kInputManager = 0xF8BBF4;
constexpr uint32_t kInterfaceRequestVtable = 0xCE3C8C;
constexpr uint32_t kLabelNames = 0xE08674;
constexpr uint32_t kLanguagePageHelp = 0xE08C10;
constexpr uint32_t kLastKnownInput = 0xF8BC6C;
constexpr uint32_t kLastPointerX = 0xF8BC64;
constexpr uint32_t kLastPool = 0xE188B4;
constexpr uint32_t kLastSelected = 0xE19550;
constexpr uint32_t kLastTopRow = 0xE194C4;
constexpr uint32_t kLastUpdate = 0xE18B30;
constexpr uint32_t kLeftEdgeX = 0xE197D0;
constexpr uint32_t kLeftLimitX = 0xE197D8;
constexpr uint32_t kLensFlare = 0xE081A0;
constexpr uint32_t kLibrarySceneVtable = 0xCEB9B0;
constexpr uint32_t kLineAspect = 0xE12FF4;
constexpr uint32_t kLineBuffer = 0xF8C2C8;
constexpr uint32_t kLoadAtlas = 0xF8C26C;
constexpr uint32_t kLoadingQueue = 0xE18D4C;
constexpr uint32_t kLoadingQueueOnFileStoreReady = 0x504850;
constexpr uint32_t kLoadingQueueVtable = 0xCEB198;
constexpr uint32_t kLoadingScreen = 0xE194B4;
constexpr uint32_t kLoadingSingletonVtable = 0xCEF260;
constexpr uint32_t kLocalization = 0xF8BC4C;
constexpr uint32_t kLocked = 0xE19894;
constexpr uint32_t kLogicErrorThrowInfo = 0xD863A8;
constexpr uint32_t kLogicErrorVtable = 0xD6926C;
constexpr uint32_t kLowestY = 0xE197C8;
constexpr uint32_t kMainMenuListVtable = 0xCEFC48;
constexpr uint32_t kMainMenuOnAsyncTextRequestDone = 0x590E40;
constexpr uint32_t kMainMenuOnMissionDetailPromptResult = 0x58F540;
constexpr uint32_t kMainMenuOnPlayMissionPromptResultThunk = 0x592AD0;
constexpr uint32_t kMainMenuPageVtable = 0xCEFC04;
constexpr uint32_t kMainMenuScreenVtable = 0xCEFC5C;
constexpr uint32_t kMainMenuTextVtable = 0xCEFC24;
constexpr uint32_t kMakeClassNode = 0x659CF0;
constexpr uint32_t kMakeHangarNode = 0x659C90;
constexpr uint32_t kMakeMarkerListHead = 0x613860;
constexpr uint32_t kMakePictureTreeHead = 0x613AE0;
constexpr uint32_t kMakeRowListHead = 0x4870F0;
constexpr uint32_t kMakeSlotNode = 0x659D40;
constexpr uint32_t kMakeSmallTreeHead = 0x613B30;
constexpr uint32_t kMakeUnitNode = 0x4C2220;
constexpr uint32_t kMakeValueNode = 0x4857F0;
constexpr uint32_t kManagerSet = 0xE19898;
constexpr uint32_t kMapNoticePromptResult = 0x57D3A0;
constexpr uint32_t kMapObserverVtable = 0xCF0118;
constexpr uint32_t kMapOriginX = 0xE08890;
constexpr uint32_t kMapOriginY = 0xE08894;
constexpr uint32_t kMapSceneVtable = 0xCF0130;
constexpr uint32_t kMenu = 0xE198B8;
constexpr uint32_t kMenuPromptScreenVtable = 0xCED3C4;
constexpr uint32_t kMenuState = 0xE08874;
constexpr uint32_t kMiles = 0xF88988;
constexpr uint32_t kPromptScreen = 0xE18E6C;
constexpr uint32_t kMissionTitle = 0xE08790;
constexpr uint32_t kMovCamReceivePathPointsVtable = 0xD043D8;
constexpr uint32_t kMovCamVtable = 0xD04660;
constexpr uint32_t kMovCamVtableD04B1C = 0xD04B1C;
constexpr uint32_t kMovCamVtableD04B34 = 0xD04B34;
constexpr uint32_t kMovCamVtableD04B3C = 0xD04B3C;
constexpr uint32_t kMovCamVtableD04B58 = 0xD04B58;
constexpr uint32_t kMovieActionBinocularConstruct = 0x466250;
constexpr uint32_t kMovieActionBlackOutConstruct = 0x466080;
constexpr uint32_t kMovieActionCameraShakeConstruct = 0x466220;
constexpr uint32_t kMovieActionDontMoveConstruct = 0x4661C0;
constexpr uint32_t kMovieActionEngineFailureConstruct = 0x465CD0;
constexpr uint32_t kMovieActionFOVConstruct = 0x466020;
constexpr uint32_t kMovieActionFOVNowConstruct = 0x466050;
constexpr uint32_t kMovieActionForceAAFlakConstruct = 0x465FF0;
constexpr uint32_t kMovieActionForceArtilleryAngleConstruct = 0x465E70;
constexpr uint32_t kMovieActionForceArtilleryTargetConstruct = 0x465EA0;
constexpr uint32_t kMovieActionForceDepthChargeConstruct = 0x465DE0;
constexpr uint32_t kMovieActionForceReleaseConstruct = 0x465DB0;
constexpr uint32_t kMovieActionForceTorpedoConstruct = 0x465ED0;
constexpr uint32_t kMovieActionHideEntityConstruct = 0x466370;
constexpr uint32_t kMovieActionHideEntityVtable = 0xCE55A8;
constexpr uint32_t kMovieActionMoveToPointConstruct = 0x4662E0;
constexpr uint32_t kMovieActionParticleEffectConstruct = 0x466170;
constexpr uint32_t kMovieActionSetDepthConstruct = 0x465FC0;
constexpr uint32_t kMovieActionSetGearConstruct = 0x4661F0;
constexpr uint32_t kMovieActionSetGunFireConstruct = 0x465E10;
constexpr uint32_t kMovieActionSetGunFireDisabledConstruct = 0x465F30;
constexpr uint32_t kMovieActionSetGunFireEnabledConstruct = 0x465F00;
constexpr uint32_t kMovieActionSetGunFireTargetOnlyConstruct = 0x465F60;
constexpr uint32_t kMovieActionSetParentConstruct = 0x465C70;
constexpr uint32_t kMovieActionSetTargetConstruct = 0x465C40;
constexpr uint32_t kMovieActionTakeOffHackConstruct = 0x466280;
constexpr uint32_t kMovieActionTogglePeriscopeConstruct = 0x465E40;
constexpr uint32_t kMovieActionTurnGunConstruct = 0x465F90;
constexpr uint32_t kMovieActionUnParentConstruct = 0x465CA0;
constexpr uint32_t kMovieActionUseCatapultConstruct = 0x466340;
constexpr uint32_t kMovieActionVtable = 0xCE5498;
constexpr uint32_t kMovieActionWideBlackBarsConstruct = 0x466310;
constexpr uint32_t kMovieActionWingTipEffectConstruct = 0x4662B0;
constexpr uint32_t kMovieDecoderVtable = 0xD24E78;
constexpr uint32_t kMoviePlayer = 0xE18D48;
constexpr uint32_t kMoviePlayerSecondVtable = 0xCEAE7C;
constexpr uint32_t kMoviePlayerVtable = 0xCEAE94;
constexpr uint32_t kMovieScreenCallbackVtable = 0xCF1790;
constexpr uint32_t kMultiGameLobbyScreenConstruct = 0x5E3290;
constexpr uint32_t kMultiMainMenuScreenConstruct = 0x5E6D90;
constexpr uint32_t kMultiModeSelectorScreenConstruct = 0x5EA8C0;
constexpr uint32_t kMultiSessionBrowserScreenConstruct = 0x574240;
constexpr uint32_t kMultiSessionBrowserScreenGetSelectedXuid = 0x568D40;
constexpr uint32_t kNativeStringRangeDestroy = 0x432050;
constexpr uint32_t kNearPlaneBefore = 0xE18DA8;
constexpr uint32_t kNextRepeatTimes = 0xE18A7C;
constexpr uint32_t kNextTip = 0xE08780;
constexpr uint32_t kNoText = 0xE17BFB;
constexpr uint32_t kNumberBuffer = 0xF89F80;
constexpr uint32_t kOnlineEntry = 0xF8A304;
constexpr uint32_t kOnlineMenu = 0xE198B4;
constexpr uint32_t kOnlineService = 0xF8A2FC;
constexpr uint32_t kOptionRowIsThere = 0xE19544;
constexpr uint32_t kOptionsPage = 0xE19650;
constexpr uint32_t kOptionsScreenConstruct = 0x5F6030;
constexpr uint32_t kOrderList = 0xF89B3C;
constexpr uint32_t kOrderRecords = 0xE08F10;
constexpr uint32_t kOtherMenuRow = 0xE194D4;
constexpr uint32_t kPanelSequenceEntryVtable = 0xCE4B40;
constexpr uint32_t kPassName = 0xCE9A38;
constexpr uint32_t kPauseListListenerVtable = 0xCF3EC0;
constexpr uint32_t kPauseWidgetListenerVtable = 0xCF3EE0;
constexpr uint32_t kPickCandidateVtable = 0xCE75CC;
constexpr uint32_t kPickObserverVtable = 0xCE74FC;
constexpr uint32_t kPlaneRocketRoundCount = 0x7C1DE0;
constexpr uint32_t kPleaseWait = 0xE19698;
constexpr uint32_t kTypeInfoMade = 0xF8BC80;
constexpr uint32_t kPoolBaseVtable = 0xD7A0C0;
constexpr uint32_t kPowerUpManager = 0xF88C30;
constexpr uint32_t kPresenceInstance = 0xE198D0;
constexpr uint32_t kPressStartScreenOnStorageComplete = 0x67CA40;
constexpr uint32_t kPriorityLists = 0xE18CE8;
constexpr uint32_t kPriorityName = 0xD5CB00;
constexpr uint32_t kPromptListListenerVtable = 0xCED3AC;
constexpr uint32_t kPromptThirdVtable = 0xCED38C;
constexpr uint32_t kPromptWidgetListenerVtable = 0xCED3B0;
constexpr uint32_t kQueue = 0xE194E4;
constexpr uint32_t kRed = 0xE194F0;
constexpr uint32_t kRedMade = 0xE19500;
constexpr uint32_t kRefCountedVtable = 0xD5C104;
constexpr uint32_t kRegistry = 0xF8BF44;
constexpr uint32_t kRenderDevice = 0xF8D394;
constexpr uint32_t kRenderOrderName = 0xD5CAF4;
constexpr uint32_t kRepeatKey = 0xE18DC0;
constexpr uint32_t kRequestsChanged = 0xE18CDC;
constexpr uint32_t kRightEdgeX = 0xE197CC;
constexpr uint32_t kRightLimitX = 0xE197D4;
constexpr uint32_t kRowOfPage1 = 0xE194C8;
constexpr uint32_t kRowOfPage2 = 0xE194CC;
constexpr uint32_t kRowOfPage3 = 0xE194D0;
constexpr uint32_t kRowTexts = 0xE087B8;
constexpr uint32_t kRowTextsE087F0 = 0xE087F0;
constexpr uint32_t kRowTextsE08830 = 0xE08830;
constexpr uint32_t kRowUsable = 0xCEF77C;
constexpr uint32_t kRowUsableCEF784 = 0xCEF784;
constexpr uint32_t kSampleNames = 0xE08698;
constexpr uint32_t kSavedMission = 0xE18B24;
constexpr uint32_t kSavedMode = 0xE18B20;
constexpr uint32_t kSavedUserHigh = 0xE18B2C;
constexpr uint32_t kSavedUserLow = 0xE18B28;
constexpr uint32_t kSceneOption1 = 0xF88A0C;
constexpr uint32_t kSceneOption2 = 0xF88A0D;
constexpr uint32_t kRootTypeInfo = 0x109DB84;
constexpr uint32_t kScreenHeight = 0xF88998;
constexpr uint32_t kScreenWidth = 0xF88994;
constexpr uint32_t kScreens = 0xE18B60;
constexpr uint32_t kSecondUnitTable = 0xF89AA8;
constexpr uint32_t kSelectedCampaign = 0xE194D8;
constexpr uint32_t kSelectedMission = 0xE194DC;
constexpr uint32_t kSelectedXuid = 0x61D710;
constexpr uint32_t kSeparator = 0xCE3A70;
constexpr uint32_t kSessionPictures = 0xE08884;
constexpr uint32_t kSettings = 0xF88980;
constexpr uint32_t kShowFriendRequest = 0xA4D470;
constexpr uint32_t kShowLeadMarkers = 0xF889CA;
constexpr uint32_t kShownSession = 0xE08878;
constexpr uint32_t kSideFrameFlag = 0xE08798;
constexpr uint32_t kSimpleColorFormat = 0xCF0078;
constexpr uint32_t kSingletonBaseVtable = 0xCE3818;
constexpr uint32_t kSlotListGrow = 0x6632D0;
constexpr uint32_t kSlots = 0xF8A8C8;
constexpr uint32_t kSlotsChanged = 0xF8AB6A;
constexpr uint32_t kSoundClass = 0xE19314;
constexpr uint32_t kSoundManager = 0xF8BBD8;
constexpr uint32_t kSoundSamples = 0xF8BBE8;
constexpr uint32_t kStageShares = 0xE08764;
constexpr uint32_t kStateTexts = 0xE089F4;
constexpr uint32_t kUnitLibrarySceneVtable = 0xCF6E4C;
constexpr uint32_t kUnitLibrarySecondListenerVtable = 0xCF6E18;
constexpr uint32_t kUnitLibraryVtable = 0xCF6E50;
constexpr uint32_t kUnitLibraryWidgetListenerVtable = 0xCF6E38;
constexpr uint32_t kStorage = 0x109CECC;
constexpr uint32_t kStorageOperationEmptyContinuation = 0xBD53C0;
constexpr uint32_t kStreamedDialogs = 0xF8BBCC;
constexpr uint32_t kStringScalarTreeEraseRangeN1C = 0x444B10;
constexpr uint32_t kSubtitlesOn = 0xF88989;
constexpr uint32_t kTacticalLibraryScreenVtable = 0xCEB0FC;
constexpr uint32_t kTacticalLibraryScreenVtableCEB97C = 0xCEB97C;
constexpr uint32_t kTacticalLibraryScreenVtableCEB99C = 0xCEB99C;
constexpr uint32_t kTacticalLibraryScreenVtableCEB9B4 = 0xCEB9B4;
constexpr uint32_t kTacticalLibraryStopMovie = 0x4FE7A0;
constexpr uint32_t kTextCursorOff = 0xE12F34;
constexpr uint32_t kTextSpaceBar = 0xCF58FC;
constexpr uint32_t kTextTwoExclamationMarks = 0xCE4C2C;
constexpr uint32_t kTitles = 0xE196BC;
constexpr uint32_t kTmplRec2CDestroyRange = 0x5052B0;
constexpr uint32_t kTrueText = 0xE0C980;
constexpr uint32_t kTypes = 0xE18554;
constexpr uint32_t kUnitCountRemainingOrdnanceRounds = 0x7C1DB0;
constexpr uint32_t kUnitListGrow = 0x4CEE30;
constexpr uint32_t kUnitTorpedoStockTotal = 0x815850;
constexpr uint32_t kUserSoundNames = 0xE0865C;
constexpr uint32_t kUsers = 0xF8ABE8;
constexpr uint32_t kValueListGrow = 0x48FC80;
constexpr uint32_t kVertical = 0xE12FC4;
constexpr uint32_t kVerticalScrollbar = 0xD5CE4C;
constexpr uint32_t kVerticalSync = 0xF889E0;
constexpr uint32_t kVideoPageHelp = 0xE08B38;
constexpr uint32_t kWaterQuality = 0xF88A04;
constexpr uint32_t kWaterRenderer = 0xF8BBF0;
constexpr uint32_t kWhite = 0xE18E50;
constexpr uint32_t kWhiteMade = 0xE18E60;
constexpr uint32_t kXenonSystemManagerGetActiveXuid = 0xA3EB00;
constexpr uint32_t kXenonSystemManagerGetOnlineXuid = 0xA3E5D0;
constexpr uint32_t kShowGamerCard = 0xA4D440;

// functions the game's library calls back
constexpr uint32_t kDestroyVector = 0x41F5D0;
constexpr uint32_t kDestroyPromptSlot = 0x530F90;
constexpr uint32_t kDestroyStringVector = 0x4324A0;
constexpr uint32_t kConstructSoundSample = 0x4BA0D0;
constexpr uint32_t kDestroySoundSample = 0x4C3810;
constexpr uint32_t kConstructPlayingSound = 0x54D440;
constexpr uint32_t kDestroyPlayingSound = 0x524180;
constexpr uint32_t kDestroyString = 0x41DD20;
constexpr uint32_t kLoadingScreenWorkerTick = 0x57CA00;

// ---- functions
template <class... A> inline void addOnes(const void* self, A... a) { return thiscall<void, 0x43DCA0>(self, a...); }
template <class... A> inline void aiClearTree00F8A744(A... a) { return cdecl_<void, 0xA03A60>(a...); }
template <class... A> inline movcam_listbox::AiController* aiControllerConstruct(const void* self, A... a) { return thiscall<movcam_listbox::AiController*, 0xA31730>(self, a...); }
template <class... A> inline float airFieldHealthFraction(const void* self, A... a) { return thiscall<float, 0x6D2560>(self, a...); }
template <class R, class... A> inline R allocate(A... a) { return cdecl_<R, 0xBF681B>(a...); }
template <class R, class... A> inline R allocateArray(A... a) { return cdecl_<R, 0xBF55BE>(a...); }
template <class... A> inline pause_options::OptionRow* allocateOptionRows(const void* first, Word second, A... a) { return fastcall<pause_options::OptionRow*, 0x5EF810>(first, second, a...); }
template <class... A> inline void ambientLightSetAmbient(const void* self, A... a) { return thiscall<void, 0xB7AF20>(self, a...); }
template <class... A> inline void ambientLightSetCubeFace(const void* self, A... a) { return thiscall<void, 0xB7AF60>(self, a...); }
template <class... A> inline void assignOptionRows(A... a) { return cdecl_<void, 0x5F1A90>(a...); }
template <class... A> inline void assignScreenList(const void* self, A... a) { return thiscall<void, 0x4F81D0>(self, a...); }
template <class R, class... A> inline R autoTestStep(const void* self, A... a) { return thiscall<R, 0x427190>(self, a...); }
template <class... A> inline bool awardHintIsActive(const void* self, A... a) { return thiscall<bool, 0x5B5D50>(self, a...); }
template <class... A> inline void awardIndexListDestroyActualStorage(const void* self, A... a) { return thiscall<void, 0x487110>(self, a...); }
template <class... A> inline const NativeString* awardTableFindRecord(const void* self, A... a) { return thiscall<const NativeString*, 0x50FC30>(self, a...); }
template <class R, class... A> inline R awardTrackerCopyActiveHintName(const void* self, A... a) { return thiscall<R, 0x68E5B0>(self, a...); }
template <class... A> inline void awardTrackerDrainHintDeque(const void* self, A... a) { return thiscall<void, 0x4D0140>(self, a...); }
template <class... A> inline const library_hints::HintDefinitionIterator* awardTrackerFindHintDefinition(const void* self, A... a) { return thiscall<const library_hints::HintDefinitionIterator*, 0x68E450>(self, a...); }
template <class... A> inline void awardTrackerFinishActiveHint(const void* self, A... a) { return thiscall<void, 0x68E420>(self, a...); }
template <class R, class... A> inline R awardTrackerGetSingleton(A... a) { return cdecl_<R, 0x4E1CA0>(a...); }
template <class... A> inline bool awardTrackerHasHintBeenShown(const void* self, A... a) { return thiscall<bool, 0x68E600>(self, a...); }
template <class... A> inline bool awardTrackerIsActiveHintBlocking(const void* self, A... a) { return thiscall<bool, 0x690B00>(self, a...); }
template <class... A> inline bool awardTrackerStoredHintListContains(const void* self, A... a) { return thiscall<bool, 0x7F8E00>(self, a...); }
template <class... A> inline void awardTrackerStoredHintListPushBack(const void* self, A... a) { return thiscall<void, 0x7FAE20>(self, a...); }
template <class... A> inline void awardTrackerTriggerHint(const void* self, A... a) { return thiscall<void, 0x690FD0>(self, a...); }
template <class... A> inline void briefingMissionDataDestroy(const void* self, A... a) { return thiscall<void, 0x51CBB0>(self, a...); }
template <class... A> inline Ptr32<GuiWidget>* briefingPageMapIndex(const void* self, A... a) { return thiscall<Ptr32<GuiWidget>*, 0x51CC90>(self, a...); }
template <class... A> inline void callbackOwnerDestroy(const void* self, A... a) { return thiscall<void, 0x695870>(self, a...); }
template <class... A> inline const void* cameraGetViewMatrix(const void* self, A... a) { return thiscall<const void*, 0xB6FCB0>(self, a...); }
template <class... A> inline const hud_frame::Viewport* cameraGetViewport(const void* self, A... a) { return thiscall<const hud_frame::Viewport*, 0xB6FDE0>(self, a...); }
template <class... A> inline void cameraMoverConstructBase(const void* self, A... a) { return thiscall<void, 0x432750>(self, a...); }
template <class... A> inline bool cameraMoverTurnTowardAngles(const void* self, A... a) { return thiscall<bool, 0x42C750>(self, a...); }
template <class... A> inline uint8_t cameraPickWorldPointOnHorizontalPlane(const void* first, Word second, A... a) { return fastcall<uint8_t, 0x43A290>(first, second, a...); }
template <class R, class... A> inline R cameraProjectWorldToScreen(const void* first, Word second, A... a) { return fastcall<R, 0x43A660>(first, second, a...); }
template <class... A> inline const movcam_listbox::CameraRef* cameraRefConstructPoint(const void* self, A... a) { return thiscall<const movcam_listbox::CameraRef*, 0x793920>(self, a...); }
template <class... A> inline const Vec3* cameraRefResolve(const void* self, A... a) { return thiscall<const Vec3*, 0x793AC0>(self, a...); }
template <class... A> inline void cameraSetClearFlags(const void* self, A... a) { return thiscall<void, 0xB6FE10>(self, a...); }
template <class... A> inline void cameraSetGuiOrthoProjection(const void* self, A... a) { return thiscall<void, 0xAA2020>(self, a...); }
template <class... A> inline void cameraSetNearPlane(const void* self, A... a) { return thiscall<void, 0xB6FBF0>(self, a...); }
template <class... A> inline void cameraSetRenderModeAndMask(const void* self, A... a) { return thiscall<void, 0xB6FDF0>(self, a...); }
template <class... A> inline void cameraSetViewMatrix(const void* self, A... a) { return thiscall<void, 0xB71490>(self, a...); }
template <class... A> inline void candidatesPushBack(const void* self, A... a) { return thiscall<void, 0x525ED0>(self, a...); }
template <class... A> inline void characterStringAssignCString(const void* self, A... a) { return thiscall<void, 0x429FD0>(self, a...); }
template <class... A> inline void characterStringAssignCounted(const void* self, A... a) { return thiscall<void, 0x408720>(self, a...); }
template <class... A> inline void cheatMenuScreenDestroyMembers(const void* self, A... a) { return thiscall<void, 0x51F910>(self, a...); }
template <class... A> inline void checkedDwordVectorEraseRange(const void* self, A... a) { return thiscall<void, 0x4685A0>(self, a...); }
template <class... A> inline void checkedNativeStringVectorAppend(const void* self, A... a) { return thiscall<void, 0x450540>(self, a...); }
template <class... A> inline void checkedNativeStringVectorEraseRange(const void* self, A... a) { return thiscall<void, 0x4954F0>(self, a...); }
template <class... A> inline void childListInsert(const void* self, A... a) { return thiscall<void, 0xA9D6C0>(self, a...); }
template <class... A> inline const support_rings::LoadoutRecord* classLoadoutRecord(const void* self, A... a) { return thiscall<const support_rings::LoadoutRecord*, 0x9552E0>(self, a...); }
template <class... A> inline void clearMarkedUnits(const void* self, A... a) { return thiscall<void, 0x63BCD0>(self, a...); }
template <class... A> inline void clearMarkerList258(const void* self, A... a) { return thiscall<void, 0x613DF0>(self, a...); }
template <class... A> inline void clearSessionResult(const void* self, A... a) { return thiscall<void, 0xA44840>(self, a...); }
template <class... A> inline void closeMissionMapObject(const void* self, A... a) { return thiscall<void, 0x5822A0>(self, a...); }
template <class... A> inline void collectChildren(const void* self, A... a) { return thiscall<void, 0x4D6790>(self, a...); }
template <class... A> inline void colorLinearizeRgbGamma22(const void* self, A... a) { return thiscall<void, 0x4E5C00>(self, a...); }
template <class... A> inline void commandRegistryCollectByCategory(const void* first, Word second, A... a) { return fastcall<void, 0x6F9110>(first, second, a...); }
template <class... A> inline void constructElements(A... a) { return stdcall_<void, 0xBF7CD1>(a...); }
template <class... A> inline int32_t controlBindingScreenSliderValueFromRow(const void* self, A... a) { return thiscall<int32_t, 0x5F2290>(self, a...); }
template <class R, class... A> inline R controlledTarget(const void* self, A... a) { return thiscall<R, 0x927880>(self, a...); }
template <class... A> inline void copyConstructElements(A... a) { return stdcall_<void, 0x453ED0>(a...); }
template <class... A> inline void copyIconStates(const void* self, A... a) { return thiscall<void, 0xAB58F0>(self, a...); }
template <class R, class... A> inline R copyOptionRowsBehind(const void* self, A... a) { return thiscall<R, 0x5F5FD0>(self, a...); }
template <class... A> inline pause_options::OptionRow* copyOptionRowsToRaw(const void* first, Word second, A... a) { return fastcall<pause_options::OptionRow*, 0x5F3AA0>(first, second, a...); }
template <class R, class... A> inline R copyPages(const void* self, A... a) { return thiscall<R, 0x4D35D0>(self, a...); }
template <class... A> inline void copySample(const void* self, A... a) { return thiscall<void, 0x457FF0>(self, a...); }
template <class... A> inline int32_t copyTextChecked(A... a) { return cdecl_<int32_t, 0xBF93A4>(a...); }
template <class... A> inline uint32_t countInRange(const void* self, A... a) { return thiscall<uint32_t, 0x519D50>(self, a...); }
template <class... A> inline void creditsScreenPushWidget(const void* self, A... a) { return thiscall<void, 0x52ED20>(self, a...); }
template <class... A> inline void curveAddPoint(const void* self, A... a) { return thiscall<void, 0xAC2DC0>(self, a...); }
template <class... A> inline void d3D9RendererChangePresentationMode(const void* self, A... a) { return thiscall<void, 0xB29E60>(self, a...); }
template <class... A> inline float damageAmountA(const void* self, A... a) { return thiscall<float, 0x939F70>(self, a...); }
template <class... A> inline float damageAmountB(const void* self, A... a) { return thiscall<float, 0x939F80>(self, a...); }
template <class... A> inline float damageCostA(const void* self, A... a) { return thiscall<float, 0x939FC0>(self, a...); }
template <class... A> inline float damageCostB(const void* self, A... a) { return thiscall<float, 0x939FB0>(self, a...); }
template <class... A> inline void debugTextListClear(const void* self, A... a) { return thiscall<void, 0x544A70>(self, a...); }
template <class... A> inline void debugTextListDeleteRows(const void* self, A... a) { return thiscall<void, 0x542620>(self, a...); }
template <class... A> inline void debugTextListDestroyRows(const void* self, A... a) { return thiscall<void, 0x543E00>(self, a...); }
template <class... A> inline void debugTextListDestruct(const void* self, A... a) { return thiscall<void, 0x590250>(self, a...); }
template <class... A> inline void debugTextListNextEnabled(const void* self, A... a) { return thiscall<void, 0x5427E0>(self, a...); }
template <class... A> inline void debugTextListPreviousEnabled(const void* self, A... a) { return thiscall<void, 0x542890>(self, a...); }
template <class... A> inline void debugTextListRender(const void* self, A... a) { return thiscall<void, 0x542380>(self, a...); }
template <class... A> inline void dequeNativeStringPopFront(const void* self, A... a) { return thiscall<void, 0x68E780>(self, a...); }
template <class... A> inline void destroyElements(A... a) { return stdcall_<void, 0xBF7C6E>(a...); }
template <class... A> inline void destroyIconStates(const void* self, A... a) { return thiscall<void, 0xAB5850>(self, a...); }
template <class... A> inline void destroyOptionRows(const void* self, A... a) { return thiscall<void, 0x5F5B30>(self, a...); }
template <class... A> inline void destroyOverlays(const void* first, Word second, A... a) { return fastcall<void, 0xAAF120>(first, second, a...); }
template <class... A> inline void destroySubtitles(const void* first, Word second, A... a) { return fastcall<void, 0xAAF0E0>(first, second, a...); }
template <class... A> inline const support_rings::DeviceClass* deviceClassResolveAndActivate(const void* first, Word second, A... a) { return fastcall<const support_rings::DeviceClass*, 0x443490>(first, second, a...); }
template <class... A> inline uint32_t deviceOutput(const void* self, A... a) { return thiscall<uint32_t, 0xB0D0D0>(self, a...); }
template <class R, class... A> inline R directionalLightCreateShadowOwner(const void* first, Word second, A... a) { return fastcall<R, 0xA8FD30>(first, second, a...); }
template <class... A> inline void directionalLightSetShadowOwner(const void* self, A... a) { return thiscall<void, 0xB7BDF0>(self, a...); }
template <class... A> inline void drawSectionRebuildVertexLayout(const void* self, A... a) { return thiscall<void, 0xB865A0>(self, a...); }
template <class... A> inline const NativeString* effectGetName(const void* self, A... a) { return thiscall<const NativeString*, 0xB172D0>(self, a...); }
template <class R, class... A> inline R entityAncestor(const void* self, A... a) { return thiscall<R, 0x923810>(self, a...); }
template <class... A> inline void entityInheritRaceAndActivate(const void* self, A... a) { return thiscall<void, 0x923840>(self, a...); }
template <class... A> inline bool entityIsBelowAltitudeThird(const void* self, A... a) { return thiscall<bool, 0x852860>(self, a...); }
template <class... A> inline void entityPlaceAndCommit(const void* self, A... a) { return thiscall<void, 0x923870>(self, a...); }
template <class... A> inline const Vec3* entityPoseGetWorldPositionRefreshed(const void* self, A... a) { return thiscall<const Vec3*, 0x427EB0>(self, a...); }
template <class... A> inline void entityPoseRefreshWorld(const void* self, A... a) { return thiscall<void, 0x414DB0>(self, a...); }
template <class R, class... A> inline R entityRegistryFindByName(const void* self, A... a) { return thiscall<R, 0x925180>(self, a...); }
template <class... A> inline const Vec3* entityTrackEvalPosition(const void* self, A... a) { return thiscall<const Vec3*, 0x4581E0>(self, a...); }
template <class... A> inline void entityTrackFindSampleBefore(const void* self, A... a) { return thiscall<void, 0x455BC0>(self, a...); }
template <class... A> inline float entityTrackLastSampleTime(const void* self, A... a) { return thiscall<float, 0x458160>(self, a...); }
template <class... A> inline void eraseBriefingPages(const void* self, A... a) { return thiscall<void, 0x51CA90>(self, a...); }
template <class... A> inline void eraseIcon(const void* self, A... a) { return thiscall<void, 0x537F20>(self, a...); }
template <class... A> inline void eraseMinimapIcon(const void* self, A... a) { return thiscall<void, 0x5BF810>(self, a...); }
template <class... A> inline void erasePowerUpIcons(const void* self, A... a) { return thiscall<void, 0x5A0B20>(self, a...); }
template <class... A> inline void eraseProperties(const void* self, A... a) { return thiscall<void, 0x8F6D50>(self, a...); }
template <class... A> inline void eraseUnitMarker(const void* self, A... a) { return thiscall<void, 0x662750>(self, a...); }
template <class... A> inline void errorContextMapIteratorAdvance(const void* self, A... a) { return thiscall<void, 0xBF1450>(self, a...); }
template <class... A> inline frame_font_scanner::ContextNode* errorContextMapMaximum(const void* self, A... a) { return thiscall<frame_font_scanner::ContextNode*, 0xBF1400>(self, a...); }
template <class... A> inline frame_font_scanner::ContextNode* errorContextMapMinimum(const void* self, A... a) { return thiscall<frame_font_scanner::ContextNode*, 0xBF1420>(self, a...); }
template <class... A> inline void errorContextMapRotateLeft(const void* self, A... a) { return thiscall<void, 0xBF15E0>(self, a...); }
template <class... A> inline void errorContextMapRotateRight(const void* self, A... a) { return thiscall<void, 0xBF1630>(self, a...); }
template <class... A> inline void fileBlockConstruct(const void* self, A... a) { return thiscall<void, 0xBE0A30>(self, a...); }
template <class... A> inline void fileBlockDestroy(const void* self, A... a) { return thiscall<void, 0xBDCB30>(self, a...); }
template <class... A> inline void fileBlockScopeConstruct(const void* self, A... a) { return thiscall<void, 0xBE0AE0>(self, a...); }
template <class R, class... A> inline R fileStoreFactoryGetOrCreate(const void* self, A... a) { return thiscall<R, 0xBE80B0>(self, a...); }
template <class R, class... A> inline R fileStoreFactoryGetSingleton(A... a) { return cdecl_<R, 0x4FC150>(a...); }
template <class... A> inline uint8_t fileStoreRequestFile(const void* self, A... a) { return thiscall<uint8_t, 0xBE7CD0>(self, a...); }
template <class... A> inline pause_options::OptionRow* fillRawOptionRows(const void* self, A... a) { return thiscall<pause_options::OptionRow*, 0x5F5AF0>(self, a...); }
template <class... A> inline void findIcon(const void* self, A... a) { return thiscall<void, 0x5A1800>(self, a...); }
template <class... A> inline const Vec3* float3LerpRounded(const void* first, Word second, A... a) { return fastcall<const Vec3*, 0x5803E0>(first, second, a...); }
template <class... A> inline void floatArrayResize(const void* self, A... a) { return thiscall<void, 0x818030>(self, a...); }
template <class... A> inline float floatClampByPointer(const void* first, Word second, A... a) { return fastcall<float, 0x4155B0>(first, second, a...); }
template <class... A> inline void fontDestroy(const void* self, A... a) { return thiscall<void, 0xAD53A0>(self, a...); }
template <class... A> inline void* fontRegistryConstruct(const void* self, A... a) { return thiscall<void*, 0xAC3690>(self, a...); }
template <class R, class... A> inline R fontSelectGlyph(const void* self, A... a) { return thiscall<R, 0xAD4480>(self, a...); }
template <class... A> inline void formatString256(A... a) { return cdecl_<void, 0x4B8490>(a...); }
template <class... A> inline void formatString512(A... a) { return cdecl_<void, 0x4B7F70>(a...); }
template <class... A> inline uint32_t formationSize(const void* self, A... a) { return thiscall<uint32_t, 0x644270>(self, a...); }
template <class R, class... A> inline R formationUnitAt(const void* self, A... a) { return thiscall<R, 0x644290>(self, a...); }
template <class... A> inline void freeArray(A... a) { return cdecl_<void, 0xBF6989>(a...); }
template <class... A> inline void freeMarkedUnitsSubtree(const void* self, A... a) { return thiscall<void, 0x5356E0>(self, a...); }
template <class... A> inline void freeMarkerMapSubtree(const void* self, A... a) { return thiscall<void, 0x659810>(self, a...); }
template <class... A> inline void freeMinimapMarkerSubtree(const void* self, A... a) { return thiscall<void, 0x5BDC20>(self, a...); }
template <class... A> inline void freeObject(A... a) { return cdecl_<void, 0xBF65AC>(a...); }
template <class... A> inline void freeRowNames(const void* self, A... a) { return thiscall<void, 0x5FE9E0>(self, a...); }
template <class... A> inline void freeTextEntries(const void* self, A... a) { return thiscall<void, 0x58AA60>(self, a...); }
template <class... A> inline bool frontEndActionEdgeOrRepeat(const void* self, A... a) { return thiscall<bool, 0x4D92B0>(self, a...); }
template <class... A> inline void* frontEndFrameGetOrCreate(A... a) { return cdecl_<void*, 0x4C1AC0>(a...); }
template <class... A> inline void frontEndFrameSelect(const void* first, Word second, A... a) { return fastcall<void, 0x518D60>(first, second, a...); }
template <class... A> inline void frontEndFrameSelectLayoutSet(const void* self, A... a) { return thiscall<void, 0x518250>(self, a...); }
template <class... A> inline void frontEndFrameSetFlag(const void* self, A... a) { return thiscall<void, 0x518B90>(self, a...); }
template <class... A> inline void frontEndFrameSetSelection(const void* self, A... a) { return thiscall<void, 0x518DA0>(self, a...); }
template <class... A> inline void frontEndManagerActivate(const void* self, A... a) { return thiscall<void, 0x684700>(self, a...); }
template <class... A> inline uint32_t frontEndManagerApplyInterfaceRequest(const void* self, A... a) { return thiscall<uint32_t, 0x684600>(self, a...); }
template <class... A> inline void frontEndManagerPushInterfaceRequest(const void* self, A... a) { return thiscall<void, 0x4CC460>(self, a...); }
template <class... A> inline void frontEndPromptFocusLastNavigation(const void* self, A... a) { return thiscall<void, 0x530C20>(self, a...); }
template <class... A> inline void frontEndScreenCollectVisiblePages(const void* self, A... a) { return thiscall<void, 0x5329C0>(self, a...); }
template <class... A> inline void frontEndScreenCommitVisibility(const void* self, A... a) { return thiscall<void, 0x4F83B0>(self, a...); }
template <class... A> inline void frontEndScreenConstruct(const void* self, A... a) { return thiscall<void, 0x4F7180>(self, a...); }
template <class... A> inline void frontEndScreenDestruct(const void* self, A... a) { return thiscall<void, 0x4F71A0>(self, a...); }
template <class... A> inline void frontEndScreenRegister(const void* self, A... a) { return thiscall<void, 0x4F71D0>(self, a...); }
template <class... A> inline void frontEndScreensRecomputeRequests(A... a) { return cdecl_<void, 0x4F7620>(a...); }
template <class... A> inline bool gGameNearWorldEdge(const void* self, A... a) { return thiscall<bool, 0x681F40>(self, a...); }
template <class... A> inline void gameAcceptPendingInvite(A... a) { return cdecl_<void, 0x67D6E0>(a...); }
template <class... A> inline void gameBeginLeaderboardRead(const void* self, A... a) { return thiscall<void, 0x4BC6D0>(self, a...); }
template <class... A> inline void gameEnterMissionState(const void* self, A... a) { return thiscall<void, 0x4DA6C0>(self, a...); }
template <class... A> inline void gameEntityUnlinkFromParentList(const void* self, A... a) { return thiscall<void, 0x928570>(self, a...); }
template <class R, class... A> inline R gameGetControlledVehicle(A... a) { return cdecl_<R, 0x4B4B00>(a...); }
template <class R, class... A> inline R gameGetEffectiveGameMode(const void* self, A... a) { return thiscall<R, 0x4BCA50>(self, a...); }
template <class... A> inline uint32_t gameGetMissionCampaignKind(const void* self, A... a) { return thiscall<uint32_t, 0x4BFFA0>(self, a...); }
template <class... A> inline const void* gameOptions(A... a) { return cdecl_<const void*, 0x4C1710>(a...); }
template <class... A> inline void gameRaiseMultiplayerMenu(const void* self, A... a) { return thiscall<void, 0x4BFC70>(self, a...); }
template <class... A> inline void gameRequestReturnToTitle(const void* self, A... a) { return thiscall<void, 0x4D7F90>(self, a...); }
template <class... A> inline void gameRequestState(const void* self, A... a) { return thiscall<void, 0x4D7920>(self, a...); }
template <class... A> inline void gameSetCameraMover(const void* self, A... a) { return thiscall<void, 0x4BC410>(self, a...); }
template <class... A> inline void gameSetCinematicMode(const void* self, A... a) { return thiscall<void, 0x4CD0F0>(self, a...); }
template <class... A> inline void gameSetControlledUnit(const void* self, A... a) { return thiscall<void, 0x4C0890>(self, a...); }
template <class... A> inline void gameSetGuiLayersVisible(const void* self, A... a) { return thiscall<void, 0x4D9830>(self, a...); }
template <class... A> inline void gameSetHintPause(const void* self, A... a) { return thiscall<void, 0x4D94F0>(self, a...); }
template <class... A> inline void* gameSettingsGetSingleton(A... a) { return cdecl_<void*, 0x424C40>(a...); }
template <class... A> inline float gameplayModifiersPowerupMultiplier(const void* self, A... a) { return thiscall<float, 0x470440>(self, a...); }
template <class... A> inline uint32_t generatedModelGetCurrentType(A... a) { return cdecl_<uint32_t, 0xB74310>(a...); }
template <class R, class... A> inline R generatedModelGetGeometry(const void* self, A... a) { return thiscall<R, 0xB74640>(self, a...); }
template <class... A> inline uint32_t generatedModelHasGeometry(const void* self, A... a) { return thiscall<uint32_t, 0xB74650>(self, a...); }
template <class... A> inline void generatedModelSetGeometry(const void* self, A... a) { return thiscall<void, 0xB75170>(self, a...); }
template <class... A> inline float geometryAsinClamped(A... a) { return stdcall_<float, 0x42CF10>(a...); }
template <class R, class... A> inline R geometryGetVertexStream(const void* self, A... a) { return thiscall<R, 0xB73260>(self, a...); }
template <class... A> inline void geometryNormalizeVectorWithFloor(const void* self, A... a) { return thiscall<void, 0x42B260>(self, a...); }
template <class... A> inline void geometrySetIndexStream(const void* self, A... a) { return thiscall<void, 0xB73B70>(self, a...); }
template <class... A> inline void geometrySetVertexStream(const void* self, A... a) { return thiscall<void, 0xB73BB0>(self, a...); }
template <class R, class... A> inline R globalConfigGetSingleton(A... a) { return cdecl_<R, 0x432650>(a...); }
template <class... A> inline frame_font_scanner::GlyphEntry* glyphIteratorValue(const void* self, A... a) { return thiscall<frame_font_scanner::GlyphEntry*, 0xAD3E70>(self, a...); }
template <class... A> inline void gridColumnVectorCopyConstruct(const void* self, A... a) { return thiscall<void, 0xACB290>(self, a...); }
template <class... A> inline tactical_library::ClassGroup* groupAtIndex(const void* self, A... a) { return thiscall<tactical_library::ClassGroup*, 0x4F9360>(self, a...); }
template <class... A> inline void* groupConstruct(const void* self, A... a) { return thiscall<void*, 0xB8F5E0>(self, a...); }
template <class... A> inline void* groupPoolAllocateStaticRawSlot(const void* self, A... a) { return thiscall<void*, 0xB8F450>(self, a...); }
template <class R, class... A> inline R guiAlphaTimedEntryConstruct(const void* self, A... a) { return thiscall<R, 0xAC2ED0>(self, a...); }
template <class... A> inline widget_icon_text::GuiButton* guiButtonPoolAllocate(const void* self, A... a) { return thiscall<widget_icon_text::GuiButton*, 0xAABF80>(self, a...); }
template <class R, class... A> inline R guiButtonPoolInitBlock(const void* self, A... a) { return thiscall<R, 0xAAB680>(self, a...); }
template <class... A> inline void guiCurveSetTexture(const void* self, A... a) { return thiscall<void, 0xABDD80>(self, a...); }
template <class... A> inline void guiElementApplyHighlightPulse(const void* first, Word second, A... a) { return fastcall<void, 0x6DBAC0>(first, second, a...); }
template <class... A> inline void guiElementCollectDescendants(const void* first, Word second, A... a) { return fastcall<void, 0x6DB3F0>(first, second, a...); }
template <class... A> inline void guiFrameBoxConstructedHook(const void* self, A... a) { return thiscall<void, 0xACF8F0>(self, a...); }
template <class... A> inline void* guiFrameBoxPoolInitBlock(const void* self, A... a) { return thiscall<void*, 0xACED50>(self, a...); }
template <class... A> inline void guiFrameBoxSetIconExtent(const void* self, A... a) { return thiscall<void, 0xAC0970>(self, a...); }
template <class... A> inline void guiGetAspectExtent(const void* self, A... a) { return thiscall<void, 0xAA1FE0>(self, a...); }
template <class R, class... A> inline R guiIconAddState(const void* self, A... a) { return thiscall<R, 0xAB64C0>(self, a...); }
template <class... A> inline void* guiIconAllocatePoolBlock(const void* self, A... a) { return thiscall<void*, 0xAB2B60>(self, a...); }
template <class... A> inline void* guiIconCopyConstruct(const void* self, A... a) { return thiscall<void*, 0xAB5D30>(self, a...); }
template <class... A> inline void guiIconDelayedLoadsCancelOwner(const void* self, A... a) { return thiscall<void, 0xAB50E0>(self, a...); }
template <class... A> inline widget_icon_text::DelayedLoads* guiIconDelayedLoadsGetSingleton(A... a) { return cdecl_<widget_icon_text::DelayedLoads*, 0xAB5700>(a...); }
template <class... A> inline void guiIconDestroy(const void* self, A... a) { return thiscall<void, 0xAB5E70>(self, a...); }
template <class... A> inline const Vec2* guiIconNativeSizeFromTexture(const void* first, Word second, A... a) { return fastcall<const Vec2*, 0xAB17B0>(first, second, a...); }
template <class... A> inline void guiIconPoolFree(const void* self, A... a) { return thiscall<void, 0xAB2150>(self, a...); }
template <class... A> inline uint8_t guiIconPrefersBilinearFilter(const void* self, A... a) { return thiscall<uint8_t, 0xAB2600>(self, a...); }
template <class... A> inline uint8_t guiIconStateDiffersFromNativeSize(const void* self, A... a) { return thiscall<uint8_t, 0xAB24B0>(self, a...); }
template <class... A> inline void guiIconStateSetDelayedPlaceholder(const void* self, A... a) { return thiscall<void, 0xAB3B30>(self, a...); }
template <class... A> inline void guiIconStateSetResolvedUV(const void* self, A... a) { return thiscall<void, 0xAB1680>(self, a...); }
template <class... A> inline void guiLayerAcquireCameraStore(const void* self, A... a) { return thiscall<void, 0xAC59A0>(self, a...); }
template <class... A> inline void* guiLayerAllocateInstance(const void* self, A... a) { return thiscall<void*, 0xAC51A0>(self, a...); }
template <class... A> inline void* guiLayerConstruct(const void* self, A... a) { return thiscall<void*, 0xAA3840>(self, a...); }
template <class... A> inline GuiWidget* guiLayerConstructFromScript(const void* self, A... a) { return thiscall<GuiWidget*, 0xAC6600>(self, a...); }
template <class... A> inline void* guiLayerCopyConstruct(const void* self, A... a) { return thiscall<void*, 0xAC6040>(self, a...); }
template <class... A> inline GuiWidget* guiLayoutCreateWidgetOfType(const void* first, Word second, A... a) { return fastcall<GuiWidget*, 0xAA6560>(first, second, a...); }
template <class... A> inline void guiLineEnsureCapacity(const void* self, A... a) { return thiscall<void, 0xAC2690>(self, a...); }
template <class... A> inline WidgetListNode* guiListAllocateSentinel(const void* self, A... a) { return thiscall<WidgetListNode*, 0xA9B720>(self, a...); }
template <class... A> inline void guiListboxClearItems(const void* self, A... a) { return thiscall<void, 0xA9BF90>(self, a...); }
template <class... A> inline void guiListboxClearOtherTwo(const void* first, Word second, A... a) { return fastcall<void, 0xA9CDF0>(first, second, a...); }
template <class... A> inline void guiListboxClearRows(const void* self, A... a) { return thiscall<void, 0xA9BEC0>(self, a...); }
template <class... A> inline void guiListboxEnablePaging(const void* self, A... a) { return thiscall<void, 0xA9E230>(self, a...); }
template <class R, class... A> inline R guiListboxGetSelectedData(const void* self, A... a) { return thiscall<R, 0xA9C990>(self, a...); }
template <class... A> inline int32_t guiListboxGetSelectedIndex(const void* self, A... a) { return thiscall<int32_t, 0xA9C920>(self, a...); }
template <class... A> inline void guiListboxInsertRow(const void* self, A... a) { return thiscall<void, 0xA9D750>(self, a...); }
template <class... A> inline void guiListboxRebuildPage(const void* self, A... a) { return thiscall<void, 0xA9D870>(self, a...); }
template <class... A> inline void guiListboxResetHighlight(const void* self, A... a) { return thiscall<void, 0xA9CF30>(self, a...); }
template <class... A> inline void guiListboxScrollBy(const void* self, A... a) { return thiscall<void, 0xA9CC50>(self, a...); }
template <class... A> inline void guiListboxSelectIndex(const void* self, A... a) { return thiscall<void, 0xA9C7C0>(self, a...); }
template <class... A> inline void guiListboxSelectIndexSilently(const void* self, A... a) { return thiscall<void, 0xA9C8F0>(self, a...); }
template <class... A> inline void guiListboxSelectRow(const void* self, A... a) { return thiscall<void, 0xA9C740>(self, a...); }
template <class... A> inline void guiListboxSetListener(const void* self, A... a) { return thiscall<void, 0xA9AC40>(self, a...); }
template <class... A> inline void guiManagerAdoptHoistedWidget(const void* self, A... a) { return thiscall<void, 0xAA59B0>(self, a...); }
template <class... A> inline GuiWidget* guiManagerFindPageByName(const void* self, A... a) { return thiscall<GuiWidget*, 0xAA3140>(self, a...); }
template <class R, class... A> inline R guiManagerGetOrCreate(A... a) { return cdecl_<R, 0x4C12B0>(a...); }
template <class... A> inline void guiManagerHitTestPointer(const void* self, A... a) { return thiscall<void, 0xAA2F10>(self, a...); }
template <class R, class... A> inline R guiManagerLoadPage(const void* self, A... a) { return thiscall<R, 0xAA5840>(self, a...); }
template <class... A> inline void guiManagerRegisterPageByPriority(const void* self, A... a) { return thiscall<void, 0xAA52A0>(self, a...); }
template <class... A> inline void guiManagerRemoveAndDestroyPage(const void* self, A... a) { return thiscall<void, 0xAA31F0>(self, a...); }
template <class... A> inline void guiManagerResetScreens(const void* self, A... a) { return thiscall<void, 0xAA0F70>(self, a...); }
template <class... A> inline void guiManagerSetEnabled(const void* self, A... a) { return thiscall<void, 0xAA0E00>(self, a...); }
template <class... A> inline void guiManagerUpdate(const void* self, A... a) { return thiscall<void, 0xAA4F80>(self, a...); }
template <class... A> inline void guiManagerUpdatePageList(const void* self, A... a) { return thiscall<void, 0xAA3F70>(self, a...); }
template <class... A> inline void guiManagerUpdatePointer(const void* self, A... a) { return thiscall<void, 0xAA3910>(self, a...); }
template <class... A> inline void guiNamedValueArrayPushBack(const void* self, A... a) { return thiscall<void, 0xAB4990>(self, a...); }
template <class... A> inline void guiNamedValueArrayResize(const void* self, A... a) { return thiscall<void, 0xAB4850>(self, a...); }
template <class... A> inline void guiNamedWidgetEntryCopyConstruct(const void* self, A... a) { return thiscall<void, 0xAA3D30>(self, a...); }
template <class... A> inline void guiRectDrawOutline(const void* first, Word second, A... a) { return fastcall<void, 0x554600>(first, second, a...); }
template <class... A> inline void guiResetRenderCommandQueue(const void* self, A... a) { return thiscall<void, 0xAA2B80>(self, a...); }
template <class R, class... A> inline R guiResolveTextureAndAtlasUV(const void* self, A... a) { return thiscall<R, 0xAA2660>(self, a...); }
template <class... A> inline bool guiScreenHasLiveEntries(const void* self, A... a) { return thiscall<bool, 0xAA7EF0>(self, a...); }
template <class... A> inline void guiScrollbarSetMaximum(const void* self, A... a) { return thiscall<void, 0xAC7DE0>(self, a...); }
template <class... A> inline void guiScrollbarSetValue(const void* self, A... a) { return thiscall<void, 0xAC7D00>(self, a...); }
template <class... A> inline void guiScrollerAttachContent(const void* self, A... a) { return thiscall<void, 0x683790>(self, a...); }
template <class... A> inline void guiScrollerBeginThumbDrag(const void* self, A... a) { return thiscall<void, 0x683A40>(self, a...); }
template <class... A> inline void guiScrollerConstruct(const void* self, A... a) { return thiscall<void, 0x683610>(self, a...); }
template <class... A> inline void guiScrollerEndThumbDrag(const void* self, A... a) { return thiscall<void, 0x683320>(self, a...); }
template <class... A> inline void guiScrollerSetAutoScroll(const void* self, A... a) { return thiscall<void, 0x683300>(self, a...); }
template <class... A> inline void guiScrollerSetScrollRange(const void* self, A... a) { return thiscall<void, 0x6834A0>(self, a...); }
template <class... A> inline void guiScrollerUpdate(const void* self, A... a) { return thiscall<void, 0x683820>(self, a...); }
template <class... A> inline void guiSetStateTextureAndUV(const void* self, A... a) { return thiscall<void, 0xAB2690>(self, a...); }
template <class... A> inline void* guiStatefulImageConstruct(const void* self, A... a) { return thiscall<void*, 0xAB5C60>(self, a...); }
template <class... A> inline void guiTextConfigureShadow(const void* self, A... a) { return thiscall<void, 0xAB6C30>(self, a...); }
template <class... A> inline void guiTextEnsureCursorModel(const void* self, A... a) { return thiscall<void, 0xAB8910>(self, a...); }
template <class... A> inline const void* guiTextGetClassDescriptor(A... a) { return cdecl_<const void*, 0xAB6A30>(a...); }
template <class... A> inline void guiTextPositionCursor(const void* self, A... a) { return thiscall<void, 0xAB9240>(self, a...); }
template <class... A> inline void guiTextSetCursorMode(const void* self, A... a) { return thiscall<void, 0xAB95F0>(self, a...); }
template <class... A> inline void guiTextSetEllipsizedSource(const void* self, A... a) { return thiscall<void, 0xABB000>(self, a...); }
template <class... A> inline void guiTextSetLocalisedCString(const void* self, A... a) { return thiscall<void, 0xABBE50>(self, a...); }
template <class... A> inline void guiTextSetLocalisedSource(const void* self, A... a) { return thiscall<void, 0xABAED0>(self, a...); }
template <class... A> inline void guiTextWidgetReleaseGlyphNode(const void* self, A... a) { return thiscall<void, 0xAB73B0>(self, a...); }
template <class... A> inline void guiTextureRefRelease(const void* self, A... a) { return thiscall<void, 0xAB3280>(self, a...); }
template <class... A> inline void guiTimedEntryBaseResetProfile(const void* self, A... a) { return thiscall<void, 0xAD3990>(self, a...); }
template <class R, class... A> inline R guiTimedEntryGetOrCreate(const void* self, A... a) { return thiscall<R, 0xAA8B00>(self, a...); }
template <class... A> inline void guiWidgetApplyWideScreenLayout(const void* self, A... a) { return thiscall<void, 0xAA8710>(self, a...); }
template <class... A> inline void guiWidgetAttachChild(const void* self, A... a) { return thiscall<void, 0xAAA5A0>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetCloneSubtree(const void* self, A... a) { return thiscall<GuiWidget*, 0xAAB4C0>(self, a...); }
template <class... A> inline void guiWidgetCopyConstruct(const void* self, A... a) { return thiscall<void, 0xAA9520>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetCreateWithSceneNode(const void* first, Word second, A... a) { return fastcall<GuiWidget*, 0xAA6640>(first, second, a...); }
template <class... A> inline void guiWidgetDeactivateAndRefreshBounds(const void* self, A... a) { return thiscall<void, 0xAA7170>(self, a...); }
template <class... A> inline void guiWidgetDeleteTimedEntry(const void* self, A... a) { return thiscall<void, 0xAA8B80>(self, a...); }
template <class... A> inline void guiWidgetDescribeProperties(const void* self, A... a) { return thiscall<void, 0xAAAED0>(self, a...); }
template <class... A> inline void guiWidgetDestroyBase(const void* self, A... a) { return thiscall<void, 0xAA9730>(self, a...); }
template <class... A> inline void guiWidgetDetachChild(const void* self, A... a) { return thiscall<void, 0xAA83A0>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetFindChildByName(const void* self, A... a) { return thiscall<GuiWidget*, 0xAA7E00>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetFindChildByNameSuffix(const void* self, A... a) { return thiscall<GuiWidget*, 0xAAA2B0>(self, a...); }
template <class... A> inline const Vec3* guiWidgetGetLocalPosition(const void* self, A... a) { return thiscall<const Vec3*, 0xAA67F0>(self, a...); }
template <class... A> inline const NativeString* guiWidgetGetQualifiedName(const void* self, A... a) { return thiscall<const NativeString*, 0xAA9AB0>(self, a...); }
template <class... A> inline const Vec3* guiWidgetGetResolvedPosition(const void* self, A... a) { return thiscall<const Vec3*, 0xAA6750>(self, a...); }
template <class R, class... A> inline R guiWidgetGetSize(const void* self, A... a) { return thiscall<R, 0xAA6740>(self, a...); }
template <class... A> inline void guiWidgetHitTestRecursive(const void* self, A... a) { return thiscall<void, 0xAA8BD0>(self, a...); }
template <class... A> inline void guiWidgetHoistFlaggedChildren(const void* self, A... a) { return thiscall<void, 0xAA9C90>(self, a...); }
template <class... A> inline WidgetListNode* guiWidgetListAllocateNode(const void* self, A... a) { return thiscall<WidgetListNode*, 0xA9B790>(self, a...); }
template <class... A> inline void guiWidgetListRemoveMatchingValues(const void* self, A... a) { return thiscall<void, 0xA9BD50>(self, a...); }
template <class... A> inline void guiWidgetMeasurePaddedRelativeBounds(const void* first, Word second, A... a) { return fastcall<void, 0xAC06C0>(first, second, a...); }
template <class... A> inline void guiWidgetPoolFree(const void* self, A... a) { return thiscall<void, 0xAA75F0>(self, a...); }
template <class... A> inline void guiWidgetReadPropertiesAndChildren(const void* self, A... a) { return thiscall<void, 0xAAA710>(self, a...); }
template <class... A> inline void guiWidgetRecomposeLocalTransform(const void* self, A... a) { return thiscall<void, 0xAA7220>(self, a...); }
template <class... A> inline void guiWidgetRefreshLocalBounds(const void* self, A... a) { return thiscall<void, 0xAA70E0>(self, a...); }
template <class... A> inline void guiWidgetReleaseSceneNodes(const void* self, A... a) { return thiscall<void, 0xAA8320>(self, a...); }
template <class... A> inline void guiWidgetSetAlpha(const void* self, A... a) { return thiscall<void, 0xAA6980>(self, a...); }
template <class... A> inline void guiWidgetSetAlphaRecursive(const void* self, A... a) { return thiscall<void, 0xAA8610>(self, a...); }
template <class... A> inline void guiWidgetSetColor(const void* self, A... a) { return thiscall<void, 0xAA6870>(self, a...); }
template <class... A> inline void guiWidgetSetListenerFields(const void* self, A... a) { return thiscall<void, 0xAA6BC0>(self, a...); }
template <class... A> inline void guiWidgetSetLocalPositionAndBounds(const void* self, A... a) { return thiscall<void, 0xAA7DC0>(self, a...); }
template <class... A> inline void guiWidgetSetLocalX(const void* self, A... a) { return thiscall<void, 0xAA78D0>(self, a...); }
template <class... A> inline void guiWidgetSetLocalXYAndBounds(const void* self, A... a) { return thiscall<void, 0xAA7D00>(self, a...); }
template <class... A> inline void guiWidgetSetLocalY(const void* self, A... a) { return thiscall<void, 0xAA78F0>(self, a...); }
template <class... A> inline void guiWidgetSetLocalZAndBounds(const void* self, A... a) { return thiscall<void, 0xAA7D40>(self, a...); }
template <class... A> inline void guiWidgetSetQuadFloats(const void* self, A... a) { return thiscall<void, 0xABE6E0>(self, a...); }
template <class... A> inline void guiWidgetSetResolvedPosition(const void* self, A... a) { return thiscall<void, 0xAA8240>(self, a...); }
template <class... A> inline void guiWidgetSetRotate(const void* self, A... a) { return thiscall<void, 0xAA7930>(self, a...); }
template <class... A> inline void guiWidgetSetScale(const void* self, A... a) { return thiscall<void, 0xAA7950>(self, a...); }
template <class... A> inline void guiWidgetSetSize(const void* self, A... a) { return thiscall<void, 0xAA7970>(self, a...); }
template <class... A> inline void guiWidgetSetVisibilityRecursive(const void* self, A... a) { return thiscall<void, 0xAA6820>(self, a...); }
template <class... A> inline void guiWidgetUpdate(const void* self, A... a) { return thiscall<void, 0xAA87B0>(self, a...); }
template <class... A> inline void gunBotInterceptSolution(const void* first, Word second, A... a) { return fastcall<void, 0x901C20>(first, second, a...); }
template <class... A> inline bool hasCheckpoint(const void* self, A... a) { return thiscall<bool, 0x7F8D60>(self, a...); }
template <class... A> inline uint32_t hintCount(const void* self, A... a) { return thiscall<uint32_t, 0x439180>(self, a...); }
template <class... A> inline const void* hintDefinitionAt(const void* self, A... a) { return thiscall<const void*, 0x5FFB20>(self, a...); }
template <class... A> inline void hintDefinitionCopyConstruct(const void* self, A... a) { return thiscall<void, 0x5FE010>(self, a...); }
template <class... A> inline void hintDefinitionDestruct(const void* self, A... a) { return thiscall<void, 0x4C8F00>(self, a...); }
template <class... A> inline bool hintIteratorEquals(const void* self, A... a) { return thiscall<bool, 0x4487D0>(self, a...); }
template <class... A> inline const NativeString* hintQueueFront(const void* self, A... a) { return thiscall<const NativeString*, 0x68E730>(self, a...); }
template <class... A> inline void hintWidgetsInsert(const void* self, A... a) { return thiscall<void, 0x52EB90>(self, a...); }
template <class... A> inline void hitRecordDestroy(const void* self, A... a) { return thiscall<void, 0x4704B0>(self, a...); }
template <class... A> inline void hitRecordReset(const void* self, A... a) { return thiscall<void, 0x470470>(self, a...); }
template <class R, class... A> inline R hudBefogoMarkerConstruct(const void* self, A... a) { return thiscall<R, 0x63E950>(self, a...); }
template <class... A> inline void hudBinocularsAddClampedPitch(const void* self, A... a) { return thiscall<void, 0x51E650>(self, a...); }
template <class... A> inline void hudBinocularsApplyFov(const void* self, A... a) { return thiscall<void, 0x51E6E0>(self, a...); }
template <class... A> inline void hudBinocularsStepInputAxes(const void* first, Word second, A... a) { return fastcall<void, 0x51EAA0>(first, second, a...); }
template <class... A> inline void hudBinocularsTurnMover(const void* first, Word second, A... a) { return fastcall<void, 0x51F050>(first, second, a...); }
template <class... A> inline void hudBinocularsUpdateRaise(const void* self, A... a) { return thiscall<void, 0x51EF00>(self, a...); }
template <class... A> inline void hudBinocularsUpdateZoom(const void* self, A... a) { return thiscall<void, 0x51E7E0>(self, a...); }
template <class R, class... A> inline R hudCounterEntryConstruct(const void* self, A... a) { return thiscall<R, 0x52C1B0>(self, a...); }
template <class R, class... A> inline R hudCounterEntryConstructClone(const void* self, A... a) { return thiscall<R, 0x52C640>(self, a...); }
template <class... A> inline void hudCounterFormatTime(const void* self, A... a) { return thiscall<void, 0x528B00>(self, a...); }
template <class... A> inline void hudCounterLayoutScore(const void* self, A... a) { return thiscall<void, 0x52BB10>(self, a...); }
template <class... A> inline void hudCounterSetTexts(const void* self, A... a) { return thiscall<void, 0x52A470>(self, a...); }
template <class... A> inline void hudCounterTick(const void* self, A... a) { return thiscall<void, 0x52B080>(self, a...); }
template <class... A> inline void hudCounterUpdateBar(const void* self, A... a) { return thiscall<void, 0x528E90>(self, a...); }
template <class... A> inline void hudCountersHideAllA6(const void* self, A... a) { return thiscall<void, 0x5290D0>(self, a...); }
template <class... A> inline void hudCountersHideUnderManagerPanel(const void* self, A... a) { return thiscall<void, 0x528F70>(self, a...); }
template <class... A> inline void hudCountersHideUnderScreen54(const void* self, A... a) { return thiscall<void, 0x5293B0>(self, a...); }
template <class... A> inline void hudCountersHideUnderScreen58(const void* self, A... a) { return thiscall<void, 0x529200>(self, a...); }
template <class... A> inline void hudCountersRelayout(const void* self, A... a) { return thiscall<void, 0x529A30>(self, a...); }
template <class... A> inline void hudCountersRemoveCounterA(const void* self, A... a) { return thiscall<void, 0x52AB40>(self, a...); }
template <class... A> inline void hudCountersRestoreHiddenA6(const void* self, A... a) { return thiscall<void, 0x529350>(self, a...); }
template <class... A> inline void hudCountersRestoreHiddenA7(const void* self, A... a) { return thiscall<void, 0x5292E0>(self, a...); }
template <class... A> inline void hudCountersRestoreHiddenA8(const void* self, A... a) { return thiscall<void, 0x529490>(self, a...); }
template <class... A> inline void hudCountersScreenRemoveEntryWidget(const void* self, A... a) { return thiscall<void, 0x52CF00>(self, a...); }
template <class... A> inline void hudCountersShowScore(const void* self, A... a) { return thiscall<void, 0x52C990>(self, a...); }
template <class... A> inline void hudCountersShowScorePair(const void* self, A... a) { return thiscall<void, 0x52CAC0>(self, a...); }
template <class... A> inline void hudCountersShowUnitHP(const void* self, A... a) { return thiscall<void, 0x52BFA0>(self, a...); }
template <class... A> inline void hudCountersUpdateOcclusion(const void* self, A... a) { return thiscall<void, 0x529810>(self, a...); }
template <class... A> inline float hudDigitGaugeRoundValue(const void* self, A... a) { return thiscall<float, 0x4396F0>(self, a...); }
template <class... A> inline void hudDigitGaugeWriteDigits(const void* self, A... a) { return thiscall<void, 0x43B2F0>(self, a...); }
template <class... A> inline void hudDigitIconRollUv(const void* first, Word second, A... a) { return fastcall<void, 0x43ABA0>(first, second, a...); }
template <class... A> inline void hudHintsScreenDismiss(const void* self, A... a) { return thiscall<void, 0x54E610>(self, a...); }
template <class... A> inline void hudHintsScreenPlayCue(const void* self, A... a) { return thiscall<void, 0x54DE90>(self, a...); }
template <class... A> inline void* hudMapArrowWidgetConstruct(const void* self, A... a) { return thiscall<void*, 0x5A3610>(self, a...); }
template <class... A> inline int32_t hudMapClassifyOffscreenEdge(const void* self, A... a) { return thiscall<int32_t, 0x59A910>(self, a...); }
template <class... A> inline void hudMapIconArrayReserve(const void* self, A... a) { return thiscall<void, 0x59E690>(self, a...); }
template <class... A> inline bool hudMapIsPointInsideMapArea(A... a) { return stdcall_<bool, 0x59D410>(a...); }
template <class... A> inline void hudMapScreenDeleteMarkerObjects(const void* self, A... a) { return thiscall<void, 0x5A3AA0>(self, a...); }
template <class... A> inline void hudMapScreenReleaseIconArray(const void* self, A... a) { return thiscall<void, 0x5A09A0>(self, a...); }
template <class... A> inline void hudMarkerClampToScreenMargins(const void* first, Word second, A... a) { return fastcall<void, 0x638B90>(first, second, a...); }
template <class... A> inline void hudMarkerEmitBoxMarker(const void* self, A... a) { return thiscall<void, 0x63C620>(self, a...); }
template <class... A> inline void hudMarkerEntryHideAllWidgets(const void* self, A... a) { return thiscall<void, 0x6374B0>(self, a...); }
template <class... A> inline bool hudMarkerProjectAndClip(const void* first, Word second, A... a) { return fastcall<bool, 0x638E50>(first, second, a...); }
template <class... A> inline void hudMarkersScreenSetViewCentre(const void* self, A... a) { return thiscall<void, 0x637620>(self, a...); }
template <class... A> inline map_minimap::IconIterator* hudMinimapIconMapFind(const void* self, A... a) { return thiscall<map_minimap::IconIterator*, 0x5BE110>(self, a...); }
template <class... A> inline map_minimap::MinimapMarker* hudMinimapMarkerConstruct(const void* self, A... a) { return thiscall<map_minimap::MinimapMarker*, 0x5BCAC0>(self, a...); }
template <class... A> inline void hudMinimapScreenHideUnusedMarkers(const void* self, A... a) { return thiscall<void, 0x5C0BD0>(self, a...); }
template <class... A> inline void hudNarrativeScreenUpdateBlackoutFade(const void* self, A... a) { return thiscall<void, 0x5B9800>(self, a...); }
template <class... A> inline void hudPanelSetVisible3(const void* self, A... a) { return thiscall<void, 0x5BCA30>(self, a...); }
template <class... A> inline void hudPauseMultiScreenBuildMenuRows(const void* first, Word second, A... a) { return fastcall<void, 0x5D39A0>(first, second, a...); }
template <class... A> inline int32_t hudPayloadIconFrame(const void* self, A... a) { return thiscall<int32_t, 0x653200>(self, a...); }
template <class... A> inline void hudPowerupManagerScreenFillSecondRows(const void* self, A... a) { return thiscall<void, 0x616C70>(self, a...); }
template <class... A> inline void hudPowerupManagerScreenRefreshSecondRows(const void* self, A... a) { return thiscall<void, 0x619AE0>(self, a...); }
template <class... A> inline void hudRadialIconSetLargeIconAlpha(const void* self, A... a) { return thiscall<void, 0x65E870>(self, a...); }
template <class... A> inline void hudScoreRowCopyConstruct(const void* self, A... a) { return thiscall<void, 0x60F020>(self, a...); }
template <class... A> inline void hudScoreRowDestroy(const void* self, A... a) { return thiscall<void, 0x60DE10>(self, a...); }
template <class R, class... A> inline R hudScoreRowVectorAllocate(const void* first, Word second, A... a) { return fastcall<R, 0x60D8E0>(first, second, a...); }
template <class... A> inline void hudScoreRowVectorCopyBackwardThunk(A... a) { return cdecl_<void, 0x60F6B0>(a...); }
template <class... A> inline void hudScoreRowVectorDestroyRange(const void* self, A... a) { return thiscall<void, 0x60F900>(self, a...); }
template <class... A> inline void hudScoreRowVectorFillAssign(A... a) { return cdecl_<void, 0x60F500>(a...); }
template <class... A> inline void hudScoreRowVectorInsert(const void* self, A... a) { return thiscall<void, 0x60FEF0>(self, a...); }
template <class... A> inline uint32_t hudScoreRowVectorSize(const void* self, A... a) { return thiscall<uint32_t, 0x60D760>(self, a...); }
template <class... A> inline void hudScoreRowVectorTidy(const void* self, A... a) { return thiscall<void, 0x60F9E0>(self, a...); }
template <class R, class... A> inline R hudScoreRowVectorUninitializedCopy(const void* first, Word second, A... a) { return fastcall<R, 0x60F5B0>(first, second, a...); }
template <class R, class... A> inline R hudScoreRowVectorUninitializedCopyThunk(const void* self, A... a) { return thiscall<R, 0x60FA30>(self, a...); }
template <class... A> inline void hudScoreRowVectorUninitializedFill(const void* first, Word second, A... a) { return fastcall<void, 0x60F6E0>(first, second, a...); }
template <class R, class... A> inline R hudScoreRowVectorUninitializedFillThunk(const void* self, A... a) { return thiscall<R, 0x60F8C0>(self, a...); }
template <class... A> inline void hudSupportManagerBuildHangarLoadoutRing(const void* self, A... a) { return thiscall<void, 0x666DC0>(self, a...); }
template <class... A> inline void hudSupportManagerBuildLoadoutRing(const void* self, A... a) { return thiscall<void, 0x665F30>(self, a...); }
template <class... A> inline void hudSupportManagerCollectCatalog(const void* self, A... a) { return thiscall<void, 0x6697E0>(self, a...); }
template <class R, class... A> inline R hudSupportManagerGetCatalogEntry2E4AtIndex(const void* self, A... a) { return thiscall<R, 0x65AE90>(self, a...); }
template <class... A> inline void hudSupportManagerHighlightHangarLoadout(const void* self, A... a) { return thiscall<void, 0x662210>(self, a...); }
template <class... A> inline void hudSupportManagerHighlightLoadout(const void* self, A... a) { return thiscall<void, 0x662020>(self, a...); }
template <class... A> inline void hudSupportManagerRefreshInfoPanel(const void* self, A... a) { return thiscall<void, 0x66B6C0>(self, a...); }
template <class... A> inline int32_t hudSupportManagerScreenBuildEntries(const void* self, A... a) { return thiscall<int32_t, 0x66A130>(self, a...); }
template <class... A> inline bool hudSupportManagerScreenHasAvailableEntries(const void* self, A... a) { return thiscall<bool, 0x66FFA0>(self, a...); }
template <class... A> inline void hudSupportManagerScreenRebuildUnitMarkers(const void* self, A... a) { return thiscall<void, 0x668770>(self, a...); }
template <class... A> inline void hudSupportManagerScreenRefreshSiteIcons(const void* self, A... a) { return thiscall<void, 0x66FB00>(self, a...); }
template <class... A> inline void hudSupportManagerScreenSelectWeaponValue(const void* self, A... a) { return thiscall<void, 0x669170>(self, a...); }
template <class... A> inline void hudSupportManagerScreenSyncCatalogCursor(const void* self, A... a) { return thiscall<void, 0x65EE90>(self, a...); }
template <class... A> inline void hudSupportManagerScreenSyncWeaponCursor(const void* self, A... a) { return thiscall<void, 0x65EFA0>(self, a...); }
template <class... A> inline void hudSupportManagerScreenUpdatePayloadStrip(const void* self, A... a) { return thiscall<void, 0x65A740>(self, a...); }
template <class... A> inline void hudSupportManagerScreenWorldToMap(const void* self, A... a) { return thiscall<void, 0x658580>(self, a...); }
template <class... A> inline void hudSupportManagerSyncCursorIterators(const void* self, A... a) { return thiscall<void, 0x65A2B0>(self, a...); }
template <class... A> inline markers_support::UnitMarkerWidgets* hudUnitMarkerWidgetsConstruct(const void* self, A... a) { return thiscall<markers_support::UnitMarkerWidgets*, 0x63C110>(self, a...); }
template <class... A> inline void* hudUnitPickAttackMoveColour(const void* self, A... a) { return thiscall<void*, 0x522680>(self, a...); }
template <class... A> inline bool hudUnitPickIsCommandCandidate(const void* self, A... a) { return thiscall<bool, 0x5226D0>(self, a...); }
template <class R, class... A> inline R hudUnitPickScreenFindMemberTarget(const void* self, A... a) { return thiscall<R, 0x523020>(self, a...); }
template <class... A> inline void hudUnitPickScreenResetSelection(const void* self, A... a) { return thiscall<void, 0x5251C0>(self, a...); }
template <class... A> inline float hudUnitPickScreenScreenCentreDistanceSq(const void* self, A... a) { return thiscall<float, 0x522050>(self, a...); }
template <class... A> inline bool hudUnitPickUnitInLineOfSight(const void* self, A... a) { return thiscall<bool, 0x5220C0>(self, a...); }
template <class... A> inline void hudWarningScreenShowExitZone(const void* self, A... a) { return thiscall<void, 0x682E10>(self, a...); }
template <class... A> inline void hudWarningScreenShowOxygen(const void* self, A... a) { return thiscall<void, 0x682CB0>(self, a...); }
template <class... A> inline void hudWarningScreenShowShallowWater(const void* self, A... a) { return thiscall<void, 0x682D60>(self, a...); }
template <class... A> inline void hudWarningScreenShowStall(const void* self, A... a) { return thiscall<void, 0x682ED0>(self, a...); }
template <class... A> inline const void* iconStateAt(const void* self, A... a) { return thiscall<const void*, 0xAB1230>(self, a...); }
template <class... A> inline void iconStatesPushBack(const void* self, A... a) { return thiscall<void, 0xAB63A0>(self, a...); }
template <class... A> inline markers_support::UnitMarkerWidgets* inGameHudMarkersAcquireMarkerWidgets(const void* self, A... a) { return thiscall<markers_support::UnitMarkerWidgets*, 0x6407A0>(self, a...); }
template <class... A> inline void inGameHudMarkersAddCommandUnitMarker(const void* self, A... a) { return thiscall<void, 0x642C20>(self, a...); }
template <class... A> inline void inGameHudMarkersAddGroupMemberMarker(const void* self, A... a) { return thiscall<void, 0x6434E0>(self, a...); }
template <class... A> inline void inGameHudMarkersAddKind1CMarker(const void* self, A... a) { return thiscall<void, 0x641910>(self, a...); }
template <class... A> inline void inGameHudMarkersAddObjectiveMarker(const void* self, A... a) { return thiscall<void, 0x643360>(self, a...); }
template <class... A> inline void inGameHudMarkersAddSquadronMemberMarkers(const void* self, A... a) { return thiscall<void, 0x642960>(self, a...); }
template <class... A> inline void inGameHudMarkersAddSubUnitMarkers(const void* self, A... a) { return thiscall<void, 0x642B80>(self, a...); }
template <class... A> inline void inGameHudMarkersAddUnitMarker(const void* self, A... a) { return thiscall<void, 0x6430C0>(self, a...); }
template <class... A> inline void inGameHudMarkersAddUnitPartMarkers(const void* self, A... a) { return thiscall<void, 0x641E30>(self, a...); }
template <class... A> inline void inGameHudMarkersBuildUnitMarker(const void* self, A... a) { return thiscall<void, 0x642040>(self, a...); }
template <class... A> inline bool inGameHudMarkersContainsMarkedUnit(const void* self, A... a) { return thiscall<bool, 0x63ABD0>(self, a...); }
template <class... A> inline void inGameHudMarkersProjectPartBounds(const void* self, A... a) { return thiscall<void, 0x6395E0>(self, a...); }
template <class... A> inline void inGameHudMarkersResetMarkerPools(const void* self, A... a) { return thiscall<void, 0x640620>(self, a...); }
template <class... A> inline void inGameHudMarkersScreenUpdateScreenHeading(const void* self, A... a) { return thiscall<void, 0x6394B0>(self, a...); }
template <class... A> inline void inGameHudMarkersUpdateTargetSectionCallout(const void* self, A... a) { return thiscall<void, 0x640D70>(self, a...); }
template <class... A> inline void inGameHudRootForceSelectUnit(const void* self, A... a) { return thiscall<void, 0x6485A0>(self, a...); }
template <class... A> inline void inGameHudRootScreenAdvanceAwardTicker(const void* self, A... a) { return thiscall<void, 0x648060>(self, a...); }
template <class... A> inline void inGameHudRootScreenClampSelection(const void* self, A... a) { return thiscall<void, 0x645710>(self, a...); }
template <class R, class... A> inline R inGameHudRootScreenFindPrimaryUnitSelection(const void* self, A... a) { return thiscall<R, 0x644C20>(self, a...); }
template <class R, class... A> inline R inGameHudRootScreenFindUnitSelection(const void* self, A... a) { return thiscall<R, 0x644CC0>(self, a...); }
template <class R, class... A> inline R inGameHudRootScreenGetSelectedListUnit(const void* self, A... a) { return thiscall<R, 0x644A60>(self, a...); }
template <class... A> inline void inGameHudRootScreenPollUnitSelection(const void* self, A... a) { return thiscall<void, 0x644DB0>(self, a...); }
template <class... A> inline void inGameHudRootScreenRebuildUnitLists(const void* self, A... a) { return thiscall<void, 0x648290>(self, a...); }
template <class... A> inline void inGameHudRootScreenToggleClosedRows(const void* self, A... a) { return thiscall<void, 0x647080>(self, a...); }
template <class... A> inline void inGameHudRootScreenUpdateUnitRowWidgets(const void* self, A... a) { return thiscall<void, 0x648C20>(self, a...); }
template <class... A> inline void inGameHudRootSetControlledUnit(const void* self, A... a) { return thiscall<void, 0x645600>(self, a...); }
template <class... A> inline void inGameHudTickerSetRange(const void* self, A... a) { return thiscall<void, 0xAC2F20>(self, a...); }
template <class... A> inline bool inGameInterfaceIsBaseScreenActive(const void* self, A... a) { return thiscall<bool, 0x68A140>(self, a...); }
template <class... A> inline bool inGameInterfaceManagerTransitionPending(const void* self, A... a) { return thiscall<bool, 0x5B66D0>(self, a...); }
template <class... A> inline void inGameInterfaceStoreField1C(const void* self, A... a) { return thiscall<void, 0x644220>(self, a...); }
template <class... A> inline void incrementNativeSoldierLoopIterator(const void* self, A... a) { return thiscall<void, 0x443880>(self, a...); }
template <class... A> inline bool inputActionAnyBindingForcesUnitScale(const void* self, A... a) { return thiscall<bool, 0xA92050>(self, a...); }
template <class... A> inline bool inputActionHasDeviceQuery1C(const void* self, A... a) { return thiscall<bool, 0xA92090>(self, a...); }
template <class R, class... A> inline R inputActionWasPressedThisFrame(const void* self, A... a) { return thiscall<R, 0x4C43C0>(self, a...); }
template <class... A> inline bool inputActionWasReleasedThisFrame(A... a) { return stdcall_<bool, 0x535EE0>(a...); }
template <class... A> inline void* inputBackendGetDeviceByClassAndIndex(const void* self, A... a) { return thiscall<void*, 0x4BA6D0>(self, a...); }
template <class... A> inline void inputConfigurationLoad(const void* self, A... a) { return thiscall<void, 0x698A10>(self, a...); }
template <class... A> inline uint8_t inputDeviceTableAnyDynamicDeviceButtonDown(const void* self, A... a) { return thiscall<uint8_t, 0xA91020>(self, a...); }
template <class R, class... A> inline R inputManagerGetSingleton(A... a) { return cdecl_<R, 0x4BEC00>(a...); }
template <class... A> inline void inputManagerSetContextLevel(const void* self, A... a) { return thiscall<void, 0xA933F0>(self, a...); }
template <class... A> inline void inputManagerSetContextLevel5(A... a) { return stdcall_<void, 0x4C5140>(a...); }
template <class... A> inline void inputManagerUpdate(const void* self, A... a) { return thiscall<void, 0xA92C40>(self, a...); }
template <class... A> inline void* inputSettingsGetSingleton(A... a) { return cdecl_<void*, 0x5547D0>(a...); }
template <class... A> inline void inputSettingsLoadForCurrentProfile(const void* self, A... a) { return thiscall<void, 0x6AC030>(self, a...); }
template <class... A> inline const map_minimap::TextIterator* insertTextEntry(const void* self, A... a) { return thiscall<const map_minimap::TextIterator*, 0x58D130>(self, a...); }
template <class... A> inline const support_rings::PictureIterator* intMapFind(const void* self, A... a) { return thiscall<const support_rings::PictureIterator*, 0x614060>(self, a...); }
template <class... A> inline char* integerToText(A... a) { return cdecl_<char*, 0xBF9010>(a...); }
template <class... A> inline const uint32_t* iteratorValue(const void* self, A... a) { return thiscall<const uint32_t*, 0x4FA890>(self, a...); }
template <class... A> inline uint64_t multiSessionBrowserScreenGetSelectedXuid(const void* self, A... a) { return thiscall<uint64_t, 0x568D40>(self, a...); }
template <class... A> inline void nativeStringRangeDestroy(const void* first, Word second, A... a) { return fastcall<void, 0x432050>(first, second, a...); }
template <class... A> inline uint64_t xenonSystemManagerGetActiveXuid(const void* self, A... a) { return thiscall<uint64_t, 0xA3EB00>(self, a...); }
template <class... A> inline void keyedUnitsInsert(const void* self, A... a) { return thiscall<void, 0x63F1E0>(self, a...); }
template <class R, class... A> inline R leadMarkerAt(const void* self, A... a) { return thiscall<R, 0x6377B0>(self, a...); }
template <class... A> inline uint32_t leadMarkerCount(const void* self, A... a) { return thiscall<uint32_t, 0x637790>(self, a...); }
template <class... A> inline void leadMarkersPushBack(const void* self, A... a) { return thiscall<void, 0x640340>(self, a...); }
template <class... A> inline void legacySboStringAssignSubstring(const void* self, A... a) { return thiscall<void, 0x408120>(self, a...); }
template <class... A> inline void lensFlareSetEnabled(const void* self, A... a) { return thiscall<void, 0x452B80>(self, a...); }
template <class... A> inline void lensFlareUpdateFromCamera(const void* self, A... a) { return thiscall<void, 0x452BD0>(self, a...); }
template <class... A> inline void lightSetBaseDiffuse(const void* self, A... a) { return thiscall<void, 0x4B62E0>(self, a...); }
template <class... A> inline void lightSetDiffuseScale(const void* self, A... a) { return thiscall<void, 0xB7AF90>(self, a...); }
template <class... A> inline void lightSetSpecularScale(const void* self, A... a) { return thiscall<void, 0xB7B010>(self, a...); }
template <class... A> inline const Vec3* lightingDirectionFromAngles(const void* self, A... a) { return thiscall<const Vec3*, 0x4B4D80>(self, a...); }
template <class... A> inline void listAssign(const void* self, A... a) { return thiscall<void, 0x669EE0>(self, a...); }
template <class... A> inline void listPushFront(const void* self, A... a) { return thiscall<void, 0x6652C0>(self, a...); }
template <class R, class... A> inline R listRowWidget(const void* self, A... a) { return thiscall<R, 0xA9BE00>(self, a...); }
template <class... A> inline uint32_t listSelectedIndex(const void* self, A... a) { return thiscall<uint32_t, 0x425E50>(self, a...); }
template <class... A> inline void* listSelectedRow(const void* self, A... a) { return thiscall<void*, 0xA9AC50>(self, a...); }
template <class... A> inline GuiWidget* listSelectedRowNumber(const void* self, A... a) { return thiscall<GuiWidget*, 0xA9CA00>(self, a...); }
template <class... A> inline void loadingJobEnsureFileBlock(const void* self, A... a) { return thiscall<void, 0x504790>(self, a...); }
template <class... A> inline tactical_library::LoadingQueue* loadingQueueConstruct(const void* self, A... a) { return thiscall<tactical_library::LoadingQueue*, 0x4FDBA0>(self, a...); }
template <class... A> inline tactical_library::LoadingQueue* loadingQueueGetInstance(A... a) { return cdecl_<tactical_library::LoadingQueue*, 0x4FDE20>(a...); }
template <class... A> inline void loadingQueueRetireFront(const void* self, A... a) { return thiscall<void, 0x506BF0>(self, a...); }
template <class... A> inline void loadingQueueStartWork(const void* self, A... a) { return thiscall<void, 0x501620>(self, a...); }
template <class... A> inline void loadingQueueStopAndWait(const void* self, A... a) { return thiscall<void, 0x5092E0>(self, a...); }
template <class... A> inline void loadingScreenConstruct(const void* self, A... a) { return thiscall<void, 0x57C1C0>(self, a...); }
template <class... A> inline void loadingScreenReportProgress(A... a) { return stdcall_<void, 0x57BEC0>(a...); }
template <class... A> inline void loadingScreenResetHints(const void* self, A... a) { return thiscall<void, 0x57C990>(self, a...); }
template <class... A> inline void loadingWorkItemsErase(const void* self, A... a) { return thiscall<void, 0x501670>(self, a...); }
template <class... A> inline const hud_frame::Ring* localObjectives(const void* self, A... a) { return thiscall<const hud_frame::Ring*, 0x8DA180>(self, a...); }
template <class... A> inline void localisedEntryVectorEraseRange(const void* self, A... a) { return thiscall<void, 0x4D6EA0>(self, a...); }
template <class... A> inline void localizationRegisterTableName(const void* self, A... a) { return thiscall<void, 0xAA0D30>(self, a...); }
template <class... A> inline void localizationResolveKey(const void* self, A... a) { return thiscall<void, 0xA9F4B0>(self, a...); }
template <class... A> inline void localizationResolveKeyList(const void* self, A... a) { return thiscall<void, 0xA9FAD0>(self, a...); }
template <class... A> inline void localizationUppercaseWideStringInPlace(const void* self, A... a) { return thiscall<void, 0xA9EC30>(self, a...); }
template <class... A> inline void logText(A... a) { return cdecl_<void, 0x4254B0>(a...); }
template <class R, class... A> inline R luaObjectAssign(const void* self, A... a) { return thiscall<R, 0xB67690>(self, a...); }
template <class... A> inline void luaObjectConstruct(const void* self, A... a) { return thiscall<void, 0xB65F50>(self, a...); }
template <class R, class... A> inline R luaObjectDestruct(const void* self, A... a) { return thiscall<R, 0xB67700>(self, a...); }
template <class... A> inline uint8_t luaObjectGetBoolean(const void* self, A... a) { return thiscall<uint8_t, 0xB66250>(self, a...); }
template <class R, class... A> inline R luaObjectGetByIndex(const void* self, A... a) { return thiscall<R, 0xB67720>(self, a...); }
template <class R, class... A> inline R luaObjectGetByName(const void* self, A... a) { return thiscall<R, 0xB67800>(self, a...); }
template <class... A> inline int32_t luaObjectGetInteger(const void* self, A... a) { return thiscall<int32_t, 0xB66290>(self, a...); }
template <class... A> inline const char* luaObjectGetString(const void* self, A... a) { return thiscall<const char*, 0xB662B0>(self, a...); }
template <class... A> inline bool luaObjectIsBoolean(const void* self, A... a) { return thiscall<bool, 0xB66000>(self, a...); }
template <class... A> inline bool luaObjectIsNil(const void* self, A... a) { return thiscall<bool, 0xB65FB0>(self, a...); }
template <class... A> inline bool luaObjectIsString(const void* self, A... a) { return thiscall<bool, 0xB660A0>(self, a...); }
template <class... A> inline bool luaObjectIsTable(const void* self, A... a) { return thiscall<bool, 0xB661B0>(self, a...); }
template <class... A> inline void luaObjectSetNativeStringInteger(const void* self, A... a) { return thiscall<void, 0xB67460>(self, a...); }
template <class R, class... A> inline R luaStateOwnerGetGlobals(const void* self, A... a) { return thiscall<R, 0xB67980>(self, a...); }
template <class... A> inline void luaStateOwnerRunScriptWithOverrides(const void* self, A... a) { return thiscall<void, 0xB69D40>(self, a...); }
template <class... A> inline void luaVariantVectorResize(const void* self, A... a) { return thiscall<void, 0x6B88E0>(self, a...); }
template <class... A> inline void mainMenuActivateTopLevelItem(const void* self, A... a) { return thiscall<void, 0x588A80>(self, a...); }
template <class... A> inline void mainMenuBuildMissionDetailPage(const void* self, A... a) { return thiscall<void, 0x58C010>(self, a...); }
template <class... A> inline void mainMenuBuildTopLevelPage(const void* self, A... a) { return thiscall<void, 0x584AE0>(self, a...); }
template <class... A> inline bool mainMenuCheckAccountGate(const void* first, Word second, A... a) { return fastcall<bool, 0x585810>(first, second, a...); }
template <class... A> inline bool mainMenuCheckConnectionGate(A... a) { return cdecl_<bool, 0x585B40>(a...); }
template <class... A> inline void mainMenuCheckLiveConnection(const void* self, A... a) { return thiscall<void, 0x5E74B0>(self, a...); }
template <class... A> inline void mainMenuCheckLiveSignIn(const void* self, A... a) { return thiscall<void, 0x5E76D0>(self, a...); }
template <class... A> inline void mainMenuCommandBarRebuild(const void* self, A... a) { return thiscall<void, 0x54B530>(self, a...); }
template <class... A> inline void mainMenuCommandBarSetHelpLine(const void* self, A... a) { return thiscall<void, 0x54A0C0>(self, a...); }
template <class... A> inline void mainMenuFinishAsyncTextRequest(const void* self, A... a) { return thiscall<void, 0x590A00>(self, a...); }
template <class R, class... A> inline R mainMenuGetSelectedMission(const void* self, A... a) { return thiscall<R, 0x5806A0>(self, a...); }
template <class... A> inline bool mainMenuIsVehicleClassUnlocked(const void* self, A... a) { return thiscall<bool, 0x584750>(self, a...); }
template <class... A> inline void mainMenuOpenTacticalLibrary(const void* self, A... a) { return thiscall<void, 0x5886C0>(self, a...); }
template <class... A> inline void mainMenuPlaySelectedMission(const void* self, A... a) { return thiscall<void, 0x5922F0>(self, a...); }
template <class... A> inline void mainMenuRequestSessionStates(const void* self, A... a) { return thiscall<void, 0x5E6F70>(self, a...); }
template <class... A> inline void mainMenuScreenBuildMissionListPage(const void* self, A... a) { return thiscall<void, 0x597870>(self, a...); }
template <class... A> inline void mainMenuScreenReleaseMissionPreview(const void* self, A... a) { return thiscall<void, 0x5830A0>(self, a...); }
template <class... A> inline void mainMenuStartTitleMusic(const void* self, A... a) { return thiscall<void, 0x5884A0>(self, a...); }
template <class... A> inline pick_counters::BriefingPageNode* makeBriefingPageHead(const void* self, A... a) { return thiscall<pick_counters::BriefingPageNode*, 0x51ACB0>(self, a...); }
template <class... A> inline uint32_t makeIconTreeHead(const void* self, A... a) { return thiscall<uint32_t, 0x5359A0>(self, a...); }
template <class... A> inline void** makeMapListHead(const void* self, A... a) { return thiscall<void**, 0x5356C0>(self, a...); }
template <class... A> inline uint32_t makeMapTree600Head(const void* self, A... a) { return thiscall<uint32_t, 0x5A0270>(self, a...); }
template <class... A> inline hud_frame::UnitRefNode* makeNewUnitNode(const void* self, A... a) { return thiscall<hud_frame::UnitRefNode*, 0x659C30>(self, a...); }
template <class... A> inline uint32_t makePathListHead(const void* self, A... a) { return thiscall<uint32_t, 0x796770>(self, a...); }
template <class... A> inline menu_parts::PromptNode* makePromptNode(const void* self, A... a) { return thiscall<menu_parts::PromptNode*, 0x531FC0>(self, a...); }
template <class... A> inline movcam_listbox::PropertyNode* makePropertyHead(const void* self, A... a) { return thiscall<movcam_listbox::PropertyNode*, 0x8F0AB0>(self, a...); }
template <class... A> inline pause_options::PauseMapNode* makeRowNameHead(const void* self, A... a) { return thiscall<pause_options::PauseMapNode*, 0x5FD1B0>(self, a...); }
template <class R, class... A> inline R makeSampleNode(const void* self, A... a) { return thiscall<R, 0x459EA0>(self, a...); }
template <class R, class... A> inline R makeUnitListHead(const void* self, A... a) { return thiscall<R, 0x4C1630>(self, a...); }
template <class... A> inline uint32_t* mapSubscript(const void* self, A... a) { return thiscall<uint32_t*, 0x6171B0>(self, a...); }
template <class... A> inline Ptr32<GuiWidget>* markerOfUnit(const void* self, A... a) { return thiscall<Ptr32<GuiWidget>*, 0x667E30>(self, a...); }
template <class... A> inline void markerWidgetsPushBack(const void* self, A... a) { return thiscall<void, 0x6401E0>(self, a...); }
template <class... A> inline Colour* materialGetDiffuseColor(const void* self, A... a) { return thiscall<Colour*, 0xB179F0>(self, a...); }
template <class... A> inline void materialRegisterFloat2Parameter(const void* self, A... a) { return thiscall<void, 0xB18B00>(self, a...); }
template <class... A> inline uint32_t materialRegisterFloat4ArrayParameter(const void* self, A... a) { return thiscall<uint32_t, 0xB18AC0>(self, a...); }
template <class... A> inline void materialRegisterFloatParameter(const void* self, A... a) { return thiscall<void, 0xB18B20>(self, a...); }
template <class... A> inline void materialSetTextureSlot(const void* self, A... a) { return thiscall<void, 0xB189F0>(self, a...); }
template <class... A> inline float mathAddWrappedAngle(A... a) { return stdcall_<float, 0x438AA0>(a...); }
template <class... A> inline void mathClampInPlace(const void* first, Word second, A... a) { return fastcall<void, 0x415690>(first, second, a...); }
template <class... A> inline void mathStepTowards(const void* self, A... a) { return thiscall<void, 0x42AC60>(self, a...); }
template <class... A> inline float mathSubtractWrappedAngle(A... a) { return stdcall_<float, 0x438B10>(a...); }
template <class... A> inline float mathTangentX87Float(A... a) { return stdcall_<float, 0x412E20>(a...); }
template <class R, class... A> inline R matrixBuildLookAt(const void* first, Word second, A... a) { return fastcall<R, 0xB63F10>(first, second, a...); }
template <class R, class... A> inline R matrixBuildRotationZ(const void* first, Word second, A... a) { return fastcall<R, 0xB64780>(first, second, a...); }
template <class... A> inline void* matrixCopy4x4X87(const void* self, A... a) { return thiscall<void*, 0x4134F0>(self, a...); }
template <class R, class... A> inline R matrixMultiply4x4(const void* self, A... a) { return thiscall<R, 0x413920>(self, a...); }
template <class... A> inline uint32_t memberCount(const void* self, A... a) { return thiscall<uint32_t, 0x6377E0>(self, a...); }
template <class... A> inline void memmoveS(A... a) { return cdecl_<void, 0xBF67A7>(a...); }
template <class... A> inline bool menuManagerHasScreen(const void* self, A... a) { return thiscall<bool, 0x687860>(self, a...); }
template <class... A> inline void menuPromptRecordDestroy(const void* self, A... a) { return thiscall<void, 0x530F90>(self, a...); }
template <class... A> inline void menuPromptRecordListClear(const void* self, A... a) { return thiscall<void, 0x531F80>(self, a...); }
template <class... A> inline void menuPromptScreenComplete(const void* self, A... a) { return thiscall<void, 0x532C50>(self, a...); }
template <class... A> inline uint8_t* menuPromptScreenConstruct(const void* self, A... a) { return thiscall<uint8_t*, 0x533120>(self, a...); }
template <class... A> inline void menuPromptScreenDismissAll(const void* self, A... a) { return thiscall<void, 0x530650>(self, a...); }
template <class R, class... A> inline R menuPromptScreenGetSingleton(A... a) { return cdecl_<R, 0x425D10>(a...); }
template <class... A> inline void menuPromptScreenRaise(const void* self, A... a) { return thiscall<void, 0x531B00>(self, a...); }
template <class... A> inline void menuPromptScreenRefresh(const void* self, A... a) { return thiscall<void, 0x532360>(self, a...); }
template <class... A> inline void meshElementSetBounds(const void* self, A... a) { return thiscall<void, 0xB855B0>(self, a...); }
template <class... A> inline void* meshObjectAllocationContextEntry(const void* self, A... a) { return thiscall<void*, 0xB73B60>(self, a...); }
template <class R, class... A> inline R meshObjectConstruct(const void* self, A... a) { return thiscall<R, 0xB73D70>(self, a...); }
template <class... A> inline uint32_t meshObjectGetCount58(const void* self, A... a) { return thiscall<uint32_t, 0xB72B40>(self, a...); }
template <class... A> inline void* meshObjectGetElement(const void* self, A... a) { return thiscall<void*, 0xB732C0>(self, a...); }
template <class... A> inline const Ptr32<map_minimap::MinimapMarker>* minimapMarkerAt(const void* self, A... a) { return thiscall<const Ptr32<map_minimap::MinimapMarker>*, 0x5BCBD0>(self, a...); }
template <class... A> inline void minimapMarkersPushBack(const void* self, A... a) { return thiscall<void, 0x5C0790>(self, a...); }
template <class... A> inline void missionEntityKill(const void* self, A... a) { return thiscall<void, 0x926D90>(self, a...); }
template <class... A> inline void missionLuaHostCallNamedThreadSafe(const void* self, A... a) { return thiscall<void, 0x887E50>(self, a...); }
template <class... A> inline void missionNarrativeUpdate(const void* self, A... a) { return thiscall<void, 0x735100>(self, a...); }
template <class... A> inline int32_t missionRecordSideIndex(const void* self, A... a) { return thiscall<int32_t, 0x5C27E0>(self, a...); }
template <class... A> inline void missionTreeAppendBriefingLayerNames(const void* self, A... a) { return thiscall<void, 0x5C5B40>(self, a...); }
template <class... A> inline bool missionTreeHasIjnDlcMissions(const void* self, A... a) { return thiscall<bool, 0x5805A0>(self, a...); }
template <class... A> inline bool missionTreeHasUsnDlcMissions(const void* self, A... a) { return thiscall<bool, 0x580530>(self, a...); }
template <class... A> inline void* missionTreeScreenGetSelectedMission(const void* self, A... a) { return thiscall<void*, 0x5C3870>(self, a...); }
template <class... A> inline bool missionTreeScreenIsGroupCompleted(const void* self, A... a) { return thiscall<bool, 0x5C3BE0>(self, a...); }
template <class... A> inline int32_t missionTreeScreenMissionIndexOf(const void* self, A... a) { return thiscall<int32_t, 0x5C3850>(self, a...); }
template <class... A> inline void missionTreeSelectById(const void* self, A... a) { return thiscall<void, 0x5C35D0>(self, a...); }
template <class... A> inline void movCamBeginPathWalk(const void* self, A... a) { return thiscall<void, 0x7A5A00>(self, a...); }
template <class... A> inline void movCamClearPathRecords(const void* self, A... a) { return thiscall<void, 0x79C830>(self, a...); }
template <class... A> inline void* movCamConstruct(const void* self, A... a) { return thiscall<void*, 0x79F480>(self, a...); }
template <class... A> inline void* movCamEnsureTarget(const void* self, A... a) { return thiscall<void*, 0x5CD160>(self, a...); }
template <class... A> inline void movCamEnterMode(const void* self, A... a) { return thiscall<void, 0x7A5110>(self, a...); }
template <class... A> inline uint32_t movCamPickRandomDeckCamera(const void* self, A... a) { return thiscall<uint32_t, 0x7A49A0>(self, a...); }
template <class... A> inline void movCamResetAccelTime(const void* self, A... a) { return thiscall<void, 0x5CB9C0>(self, a...); }
template <class... A> inline void movCamResetDeviationFactor(const void* self, A... a) { return thiscall<void, 0x5CAFB0>(self, a...); }
template <class... A> inline void movCamResetOverviewHeight(const void* self, A... a) { return thiscall<void, 0x5CAFC0>(self, a...); }
template <class... A> inline void movCamResetSpeedLimits(const void* self, A... a) { return thiscall<void, 0x5CB970>(self, a...); }
template <class... A> inline void movCamSetLinearSpeedLimit(const void* self, A... a) { return thiscall<void, 0x5CB9F0>(self, a...); }
template <class... A> inline void movCamSetLookTarget(const void* self, A... a) { return thiscall<void, 0x797070>(self, a...); }
template <class... A> inline void movCamSetRefPosPointImpl(const void* self, A... a) { return thiscall<void, 0x7A63B0>(self, a...); }
template <class... A> inline void movCamSetTarget(const void* self, A... a) { return thiscall<void, 0x7A6910>(self, a...); }
template <class... A> inline void* moveOptionRowsBackward(A... a) { return cdecl_<void*, 0x5F4AD0>(a...); }
template <class... A> inline void moveUnitListRange(const void* self, A... a) { return thiscall<void, 0x645CA0>(self, a...); }
template <class... A> inline void movieActionConstructBase(const void* self, A... a) { return thiscall<void, 0x465B60>(self, a...); }
template <class... A> inline void movieDecoderDestructBases(const void* self, A... a) { return thiscall<void, 0xA4C770>(self, a...); }
template <class... A> inline void movieDecoderDestructState(const void* self, A... a) { return thiscall<void, 0xA4CF30>(self, a...); }
template <class... A> inline void movieDecoderEnsureFrameSeconds(const void* self, A... a) { return thiscall<void, 0xA4CC10>(self, a...); }
template <class... A> inline bool moviePlayerIsPlaying(const void* self, A... a) { return thiscall<bool, 0x4F89A0>(self, a...); }
template <class... A> inline void moviePlayerPlay(const void* self, A... a) { return thiscall<void, 0x4F8A20>(self, a...); }
template <class... A> inline void moviePlayerSetCompletion(const void* self, A... a) { return thiscall<void, 0x4F8970>(self, a...); }
template <class... A> inline void moviePlayerStop(const void* self, A... a) { return thiscall<void, 0x4F8AC0>(self, a...); }
template <class... A> inline const movie_tracks::TimedSample* movieTimedRecordConstruct(const void* self, A... a) { return thiscall<const movie_tracks::TimedSample*, 0x465A40>(self, a...); }
template <class... A> inline void movieTrackBindEntities(const void* self, A... a) { return thiscall<void, 0x456DD0>(self, a...); }
template <class... A> inline void movieTrackRunDueActions(const void* self, A... a) { return thiscall<void, 0x4560E0>(self, a...); }
template <class... A> inline void multiMainMenuScreenSetButtonsVisible(const void* self, A... a) { return thiscall<void, 0x5E6B10>(self, a...); }
template <class... A> inline void multiMainMenuScreenUpdateSessionList(const void* self, A... a) { return thiscall<void, 0x5E9BE0>(self, a...); }
template <class... A> inline void multiMenuPopRequestInterface(const void* self, A... a) { return thiscall<void, 0x6881F0>(self, a...); }
template <class... A> inline void multiMenuPopRequestInterfaceUpTo(const void* self, A... a) { return thiscall<void, 0x688B20>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenApplyFilterEdit(const void* self, A... a) { return thiscall<void, 0x57A910>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenBackFromResults(const void* self, A... a) { return thiscall<void, 0x568CB0>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenBeginFilterEdit(const void* self, A... a) { return thiscall<void, 0x56E360>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenBuildRows(const void* self, A... a) { return thiscall<void, 0x5789C0>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenFilterValueDown(const void* self, A... a) { return thiscall<void, 0x56EE00>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenFilterValueUp(const void* self, A... a) { return thiscall<void, 0x56EFB0>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenJoinSelected(const void* self, A... a) { return thiscall<void, 0x57AE50>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenReturnToList(const void* self, A... a) { return thiscall<void, 0x56AAD0>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenSetPage(const void* self, A... a) { return thiscall<void, 0x57A0F0>(self, a...); }
template <class... A> inline void nativeAliasListGrowCount(const void* self, A... a) { return thiscall<void, 0x4CE780>(self, a...); }
template <class... A> inline void nativeLegacyLogicErrorConstruct(const void* self, A... a) { return thiscall<void, 0x411700>(self, a...); }
template <class... A> inline void nativePooledTextAssign(const void* self, A... a) { return thiscall<void, 0xAF56C0>(self, a...); }
template <class... A> inline uint32_t nativePooledTextAssignSuffix(const void* self, A... a) { return thiscall<uint32_t, 0xAF4450>(self, a...); }
template <class... A> inline void nativePooledTextClear(const void* self, A... a) { return thiscall<void, 0xAEE2A0>(self, a...); }
template <class... A> inline const frame_font_scanner::PooledText* nativePooledTextConstruct(const void* self, A... a) { return thiscall<const frame_font_scanner::PooledText*, 0xAF5660>(self, a...); }
template <class... A> inline void nativePooledTextCopyConstruct(const void* self, A... a) { return thiscall<void, 0xAEE2E0>(self, a...); }
template <class... A> inline void nativePooledTextReleaseBytes(A... a) { return stdcall_<void, 0xAEE1E0>(a...); }
template <class... A> inline void nativeQwordVectorReserve(const void* self, A... a) { return thiscall<void, 0x86A350>(self, a...); }
template <class... A> inline library_hints::StringListNode* nativeRenderResourceAliasNodeAllocateCopy(const void* self, A... a) { return thiscall<library_hints::StringListNode*, 0x4CE6F0>(self, a...); }
template <class... A> inline void* nativeResourceManagerLoadDefaultFactory(const void* self, A... a) { return thiscall<void*, 0xB80D70>(self, a...); }
template <class R, class... A> inline R nativeStringAssign(const void* self, A... a) { return thiscall<R, 0x41E870>(self, a...); }
template <class... A> inline void nativeStringAssignCString(const void* self, A... a) { return thiscall<void, 0x41E350>(self, a...); }
template <class... A> inline void nativeStringAssignHeader(const void* self, A... a) { return thiscall<void, 0x425F40>(self, a...); }
template <class... A> inline void nativeStringAt4DestroyStorage(const void* self, A... a) { return thiscall<void, 0x456D10>(self, a...); }
template <class R, class... A> inline R nativeStringConcat(const void* self, A... a) { return thiscall<R, 0x4261A0>(self, a...); }
template <class R, class... A> inline R nativeStringConcatInt(const void* self, A... a) { return thiscall<R, 0x4263B0>(self, a...); }
template <class... A> inline void* nativeStringConstructFromWideLowBytes(const void* self, A... a) { return thiscall<void*, 0x436630>(self, a...); }
template <class R, class... A> inline R nativeStringConstructPrefixedHeader(const void* first, Word second, A... a) { return fastcall<R, 0x43C130>(first, second, a...); }
template <class R, class... A> inline R nativeStringCopyConstruct(const void* self, A... a) { return thiscall<R, 0x426060>(self, a...); }
template <class R, class... A> inline R nativeStringEqualsCStringInsensitive(const void* self, A... a) { return thiscall<R, 0x425850>(self, a...); }
template <class... A> inline bool nativeStringEqualsInsensitive(const void* self, A... a) { return thiscall<bool, 0x435C40>(self, a...); }
template <class R, class... A> inline R nativeStringFromInt(const void* self, A... a) { return thiscall<R, 0x4260B0>(self, a...); }
template <class... A> inline bool nativeStringLessCaseInsensitive(const void* self, A... a) { return thiscall<bool, 0x443D00>(self, a...); }
template <class... A> inline bool nativeStringNotEqualCaseInsensitive(const void* self, A... a) { return thiscall<bool, 0x449AF0>(self, a...); }
template <class... A> inline void nativeStringResize(const void* self, A... a) { return thiscall<void, 0x41DD40>(self, a...); }
template <class... A> inline int32_t nativeStringReverseFindHeader(const void* self, A... a) { return thiscall<int32_t, 0x467CF0>(self, a...); }
template <class R, class... A> inline R nativeStringSubstring(const void* self, A... a) { return thiscall<R, 0x469840>(self, a...); }
template <class... A> inline void nativeStringTrimLeftSet(const void* self, A... a) { return thiscall<void, 0x585EB0>(self, a...); }
template <class... A> inline void nativeStringTrimRightSet(const void* self, A... a) { return thiscall<void, 0x584110>(self, a...); }
template <class... A> inline void nativeStringVectorCopyContents(const void* self, A... a) { return thiscall<void, 0x543E50>(self, a...); }
template <class... A> inline void nativeStringVectorResize(const void* self, A... a) { return thiscall<void, 0x427110>(self, a...); }
template <class... A> inline void nearestUnitsPushBack(const void* self, A... a) { return thiscall<void, 0x525D90>(self, a...); }
template <class... A> inline bool networkSessionCountsMissionStart(const void* self, A... a) { return thiscall<bool, 0x4B6260>(self, a...); }
template <class... A> inline void newUnitsGrow(const void* self, A... a) { return thiscall<void, 0x663050>(self, a...); }
template <class... A> inline void nextAward(const void* self, A... a) { return thiscall<void, 0x4B7DE0>(self, a...); }
template <class... A> inline void nextBriefingPage(const void* self, A... a) { return thiscall<void, 0x51A850>(self, a...); }
template <class... A> inline void nextHint(const void* self, A... a) { return thiscall<void, 0x448C10>(self, a...); }
template <class... A> inline void nextMarkedUnit(const void* self, A... a) { return thiscall<void, 0x535110>(self, a...); }
template <class... A> inline void nextMinimapMarker(const void* self, A... a) { return thiscall<void, 0x5BCF70>(self, a...); }
template <class... A> inline void nextProperty(const void* self, A... a) { return thiscall<void, 0x8EFF30>(self, a...); }
template <class... A> inline void nextSample(const void* self, A... a) { return thiscall<void, 0x4552F0>(self, a...); }
template <class... A> inline void nextTextEntry(const void* self, A... a) { return thiscall<void, 0x581080>(self, a...); }
template <class... A> inline void nextUnitNode(const void* self, A... a) { return thiscall<void, 0x654650>(self, a...); }
template <class R, class... A> inline R nodeGetInverseWorldMatrix(const void* self, A... a) { return thiscall<R, 0xB6E0D0>(self, a...); }
template <class... A> inline const NativeString* nodeGetNameHeader(const void* self, A... a) { return thiscall<const NativeString*, 0xB6D800>(self, a...); }
template <class... A> inline uint32_t nodePropagateRootRegistration(const void* self, A... a) { return thiscall<uint32_t, 0xB6D890>(self, a...); }
template <class... A> inline void nodeSetParent(const void* self, A... a) { return thiscall<void, 0xB6E680>(self, a...); }
template <class... A> inline void nodeUnlinkAndRelease(const void* self, A... a) { return thiscall<void, 0xB6DFA0>(self, a...); }
template <class... A> inline void nodeUnlinkChild(const void* self, A... a) { return thiscall<void, 0xB6D940>(self, a...); }
template <class... A> inline void noseArtPushBack(const void* self, A... a) { return thiscall<void, 0x50AD00>(self, a...); }
template <class... A> inline void objectiveEntryGetPosition(const void* self, A... a) { return thiscall<void, 0x8DAD30>(self, a...); }
template <class... A> inline bool objectiveEntryIsRevealedToLocalSide(const void* self, A... a) { return thiscall<bool, 0x8DACD0>(self, a...); }
template <class... A> inline bool objectiveIsActive(const void* self, A... a) { return thiscall<bool, 0x8DA130>(self, a...); }
template <class... A> inline bool objectiveIsShownInHud(const void* self, A... a) { return thiscall<bool, 0x8DA140>(self, a...); }
template <class... A> inline uint32_t objectiveWidgetListAllocateSentinel(A... a) { return cdecl_<uint32_t, 0x582280>(a...); }
template <class... A> inline void observerRegisterPair(const void* first, Word second, A... a) { return fastcall<void, 0x694A60>(first, second, a...); }
template <class R, class... A> inline R observerUnregisterPair(const void* first, Word second, A... a) { return fastcall<R, 0x6952A0>(first, second, a...); }
template <class... A> inline void optionRowDestruct(const void* self, A... a) { return thiscall<void, 0x5EFDC0>(self, a...); }
template <class... A> inline void* optionValueCopyConstruct(const void* self, A... a) { return thiscall<void*, 0x5F19E0>(self, a...); }
template <class... A> inline void optionsScreenAdjustFocusedValue(const void* self, A... a) { return thiscall<void, 0x5F42D0>(self, a...); }
template <class... A> inline void optionsScreenCommitSettings(const void* self, A... a) { return thiscall<void, 0x5F65C0>(self, a...); }
template <class... A> inline void optionsScreenRefreshHelpLine(const void* self, A... a) { return thiscall<void, 0x5F0CD0>(self, a...); }
template <class... A> inline void optionsScreenRevertVideoSettings(const void* self, A... a) { return thiscall<void, 0x5EFCF0>(self, a...); }
template <class... A> inline const NativeString* optionsScreenRowLabelAt(const void* first, Word second, A... a) { return fastcall<const NativeString*, 0x5F0220>(first, second, a...); }
template <class... A> inline void optionsScreenSetRowValueText(const void* self, A... a) { return thiscall<void, 0x5F0800>(self, a...); }
template <class... A> inline void panelOwnerStopVoice(const void* self, A... a) { return thiscall<void, 0x5B68D0>(self, a...); }
template <class... A> inline void panelPaletteDestroySubtree(const void* self, A... a) { return thiscall<void, 0x44AC90>(self, a...); }
template <class... A> inline const screens_core::PaletteIterator* panelPaletteInsertUnique(const void* self, A... a) { return thiscall<const screens_core::PaletteIterator*, 0x44E090>(self, a...); }
template <class... A> inline void panelPaletteIteratorNext(const void* self, A... a) { return thiscall<void, 0x4491F0>(self, a...); }
template <class... A> inline void panelPaletteIteratorPrevious(const void* self, A... a) { return thiscall<void, 0x449160>(self, a...); }
template <class... A> inline void panelPaletteLinkAndRebalance(const void* self, A... a) { return thiscall<void, 0x44D2C0>(self, a...); }
template <class... A> inline void panelSequenceConsumeCommands(const void* self, A... a) { return thiscall<void, 0x452360>(self, a...); }
template <class... A> inline void panelSequenceMapDestroySubtree(const void* self, A... a) { return thiscall<void, 0x4512E0>(self, a...); }
template <class... A> inline void panelSequenceMapEraseIterator(const void* self, A... a) { return thiscall<void, 0x451020>(self, a...); }
template <class... A> inline const screens_core::SequenceIterator* panelSequenceMapFind(const void* self, A... a) { return thiscall<const screens_core::SequenceIterator*, 0x44BA00>(self, a...); }
template <class... A> inline screens_core::SequenceEntry* panelSequenceMapLookupOrInsert(const void* self, A... a) { return thiscall<screens_core::SequenceEntry*, 0x451920>(self, a...); }
template <class... A> inline void panelSequencePairCopyConstruct(const void* self, A... a) { return thiscall<void, 0x450450>(self, a...); }
template <class... A> inline void panelSequenceSelectCurrent(const void* self, A... a) { return thiscall<void, 0x44C390>(self, a...); }
template <class... A> inline void panelSequenceSlotDestroy(const void* self, A... a) { return thiscall<void, 0x44B530>(self, a...); }
template <class... A> inline void panelSequenceStep(const void* self, A... a) { return thiscall<void, 0x452740>(self, a...); }
template <class... A> inline bool partySlotIsAiHeld(const void* self, A... a) { return thiscall<bool, 0x927F10>(self, a...); }
template <class... A> inline bool partySlotIsAiHeldPlain(A... a) { return stdcall_<bool, 0x927F10>(a...); }
template <class... A> inline int32_t planeOrdnanceIconKind(const void* self, A... a) { return thiscall<int32_t, 0x7BCA50>(self, a...); }
template <class... A> inline int32_t planeSquadronAmmoType(const void* self, A... a) { return thiscall<int32_t, 0x7EDAD0>(self, a...); }
template <class... A> inline int32_t planeStallWarningLevel(const void* self, A... a) { return thiscall<int32_t, 0x7C6E10>(self, a...); }
template <class... A> inline void platformPopTextEvent(const void* self, A... a) { return thiscall<void, 0xBECE90>(self, a...); }
template <class... A> inline bool playerProfileCheckpointVehicleClassValid(const void* self, A... a) { return thiscall<bool, 0x7FC370>(self, a...); }
template <class... A> inline void playerProfileCommitContentState(const void* self, A... a) { return thiscall<void, 0x7FAE70>(self, a...); }
template <class... A> inline const NativeString* playerProfileCopyMissionId68(const void* self, A... a) { return thiscall<const NativeString*, 0x586150>(self, a...); }
template <class... A> inline void playerProfileRequestRead(const void* self, A... a) { return thiscall<void, 0x7FF100>(self, a...); }
template <class... A> inline void playerProfileRequestWrite(const void* self, A... a) { return thiscall<void, 0x7FA710>(self, a...); }
template <class... A> inline void playerProfileResetToDefaults(const void* self, A... a) { return thiscall<void, 0x7FDB20>(self, a...); }
template <class... A> inline void playerProfileSaveThenCall(const void* self, A... a) { return thiscall<void, 0x7FA1B0>(self, a...); }
template <class... A> inline void playerProfileSetDisplayName(const void* self, A... a) { return thiscall<void, 0x7F9340>(self, a...); }
template <class... A> inline void playerProfileSetName(const void* self, A... a) { return thiscall<void, 0x7F9290>(self, a...); }
template <class... A> inline float playerSupportPoints(const void* self, A... a) { return thiscall<float, 0x946F00>(self, a...); }
template <class... A> inline void pleaseWaitScreenRenderFrameNow(A... a) { return cdecl_<void, 0x60D570>(a...); }
template <class... A> inline void pointerArrayReserve(const void* self, A... a) { return thiscall<void, 0x59E5E0>(self, a...); }
template <class... A> inline void pointerArrayResize(const void* self, A... a) { return thiscall<void, 0x59FCE0>(self, a...); }
template <class... A> inline void pointerListAssignRange(const void* self, A... a) { return thiscall<void, 0xA9D9D0>(self, a...); }
template <class... A> inline void pointerVectorPushBack(const void* self, A... a) { return thiscall<void, 0x4323D0>(self, a...); }
template <class... A> inline library_hints::StringListNode* pooledStringListAllocateSentinel(const void* self, A... a) { return thiscall<library_hints::StringListNode*, 0x4C3020>(self, a...); }
template <class... A> inline uint32_t pooledStringListAllocateSentinelPlain(A... a) { return cdecl_<uint32_t, 0x4C3020>(a...); }
template <class... A> inline void pooledStringListClearStorage(const void* self, A... a) { return thiscall<void, 0x4D05E0>(self, a...); }
template <class... A> inline bool powerUpAppliesToUnit(const void* self, A... a) { return thiscall<bool, 0x8E62A0>(self, a...); }
template <class... A> inline void powerUpManagerCollectActive(const void* self, A... a) { return thiscall<void, 0x8E9AF0>(self, a...); }
template <class... A> inline uint8_t powerUpManagerLocalPlayerHasUsableItem(const void* self, A... a) { return thiscall<uint8_t, 0x8ED9C0>(self, a...); }
template <class... A> inline void previousSample(const void* self, A... a) { return thiscall<void, 0x454340>(self, a...); }
template <class... A> inline void profileCheckpointMapGetCopy(const void* self, A... a) { return thiscall<void, 0x7FC490>(self, a...); }
template <class... A> inline void* profileHintsOwnerGetSingleton(A... a) { return cdecl_<void*, 0x4C1E90>(a...); }
template <class... A> inline bool profileIsUnlockSatisfied(const void* self, A... a) { return thiscall<bool, 0x7FC4C0>(self, a...); }
template <class... A> inline void* profileManagerGetSingleton(A... a) { return cdecl_<void*, 0x425C20>(a...); }
template <class... A> inline void profileManagerRefreshCheckpointState(const void* self, A... a) { return thiscall<void, 0x4374F0>(self, a...); }
template <class... A> inline void promptQueueGrow(const void* self, A... a) { return thiscall<void, 0x531E10>(self, a...); }
template <class... A> inline const hud_frame::ReconSlot* reconEnsureSlot(const void* self, A... a) { return thiscall<const hud_frame::ReconSlot*, 0x8053C0>(self, a...); }
template <class... A> inline void refCountedDestroyBase(const void* self, A... a) { return thiscall<void, 0xBD30F0>(self, a...); }
template <class... A> inline void refreshUnitScreen(const void* self, A... a) { return thiscall<void, 0x59DA80>(self, a...); }
template <class... A> inline void releaseNativeResourceSlot(const void* self, A... a) { return thiscall<void, 0x483850>(self, a...); }
template <class... A> inline void renderAliasListAppendCopiedString(const void* self, A... a) { return thiscall<void, 0x4D2660>(self, a...); }
template <class... A> inline void* renderCommandQueueGetSingleton(A... a) { return cdecl_<void*, 0x4C11F0>(a...); }
template <class... A> inline void renderCommandQueueSubmitScene(const void* self, A... a) { return thiscall<void, 0xB1F4D0>(self, a...); }
template <class... A> inline void renderModePrepareAndStartWorker(const void* self, A... a) { return thiscall<void, 0xAA4040>(self, a...); }
template <class... A> inline void renderResourcesInitializeMembersPartialEntry(const void* self, A... a) { return thiscall<void, 0xB107F0>(self, a...); }
template <class... A> inline void renderResourcesResetRemapTextures(const void* self, A... a) { return thiscall<void, 0xB0FEB0>(self, a...); }
template <class... A> inline void renderServiceSetValue224(const void* self, A... a) { return thiscall<void, 0xB0D0B0>(self, a...); }
template <class... A> inline float* repeatTimeOfKey(const void* self, A... a) { return thiscall<float*, 0x4D6900>(self, a...); }
template <class... A> inline uint32_t requestCount(const void* self, A... a) { return thiscall<uint32_t, 0x4F7210>(self, a...); }
template <class... A> inline void reserveNativeLoadingJobPointers(const void* self, A... a) { return thiscall<void, 0x4FB310>(self, a...); }
template <class... A> inline void resetMovieArray(const void* self, A... a) { return thiscall<void, 0x505E60>(self, a...); }
template <class... A> inline void resizeMinimapMarkers(const void* self, A... a) { return thiscall<void, 0x5C0390>(self, a...); }
template <class... A> inline void resizeNativeLoadingJobPointers(const void* self, A... a) { return thiscall<void, 0x4FB4B0>(self, a...); }
template <class... A> inline void resizeObjectiveMarkers(const void* self, A... a) { return thiscall<void, 0x63FFC0>(self, a...); }
template <class... A> inline void resizePath(const void* self, A... a) { return thiscall<void, 0x79EB10>(self, a...); }
template <class... A> inline uint32_t resourceLoadWithGameFactory(const void* self, A... a) { return thiscall<uint32_t, 0x7188A0>(self, a...); }
template <class... A> inline void* resourceManagerGetSingleton(A... a) { return cdecl_<void*, 0x4C1400>(a...); }
template <class... A> inline void rewardsScreenContinue(const void* self, A... a) { return thiscall<void, 0x62B110>(self, a...); }
template <class... A> inline bool rewardsScreenIsSelectedEntryFlagged(const void* self, A... a) { return thiscall<bool, 0x61D8B0>(self, a...); }
template <class... A> inline void rewardsScreenStepPage(const void* self, A... a) { return thiscall<void, 0x622E30>(self, a...); }
template <class... A> inline NativeString* rowNameAt(const void* self, A... a) { return thiscall<NativeString*, 0x5FF5D0>(self, a...); }
template <class... A> inline const void* sampleAtIterator(const void* self, A... a) { return thiscall<const void*, 0x454310>(self, a...); }
template <class... A> inline void sampleListGrow(const void* self, A... a) { return thiscall<void, 0x459900>(self, a...); }
template <class... A> inline void sampleListInsert(const void* self, A... a) { return thiscall<void, 0x45B0A0>(self, a...); }
template <class... A> inline const movie_tracks::TimedSample* sampleOfIterator(const void* self, A... a) { return thiscall<const movie_tracks::TimedSample*, 0x4552C0>(self, a...); }
template <class... A> inline const char* sceneEnumDeclFindNameByValue(const void* self, A... a) { return thiscall<const char*, 0x8F0D80>(self, a...); }
template <class... A> inline void* sceneGetLightingOwner(const void* self, A... a) { return thiscall<void*, 0xB72110>(self, a...); }
template <class... A> inline void sceneNodeInvalidateSubtreePose(const void* self, A... a) { return thiscall<void, 0x42ED50>(self, a...); }
template <class... A> inline void sceneNodeSetVisibilityFactor(const void* self, A... a) { return thiscall<void, 0xB6DA70>(self, a...); }
template <class... A> inline uint32_t scenePropertyArrayElementCount(const void* self, A... a) { return thiscall<uint32_t, 0x8EF7F0>(self, a...); }
template <class... A> inline const support_rings::Property* scenePropertyBagFind(const void* self, A... a) { return thiscall<const support_rings::Property*, 0x8F2260>(self, a...); }
template <class... A> inline void scenePropertyBagIteratorBegin(const void* self, A... a) { return thiscall<void, 0x480690>(self, a...); }
template <class... A> inline void scenePropertyBagIteratorNext(const void* self, A... a) { return thiscall<void, 0x47E480>(self, a...); }
template <class... A> inline void scenePropertyBagWriteTextBlock(const void* self, A... a) { return thiscall<void, 0x8F71E0>(self, a...); }
template <class... A> inline void scenePropertyTreeInsertUnique(const void* self, A... a) { return thiscall<void, 0x8F6BA0>(self, a...); }
template <class... A> inline void scenePropertyWriteText(const void* self, A... a) { return thiscall<void, 0x8F1CA0>(self, a...); }
template <class... A> inline void sceneRendererSetHdrParams(const void* self, A... a) { return thiscall<void, 0xB0E9B0>(self, a...); }
template <class... A> inline void sceneRendererSetMotionBlurParams(const void* self, A... a) { return thiscall<void, 0xB0EA20>(self, a...); }
template <class... A> inline void sceneTextWriterManipulator(const void* self, A... a) { return thiscall<void, 0x94FFA0>(self, a...); }
template <class... A> inline void sceneTextWriterWriteIndent(const void* self, A... a) { return thiscall<void, 0x94FDC0>(self, a...); }
template <class... A> inline movcam_listbox::SceneTextWriter* sceneTextWriterWriteString(const void* self, A... a) { return thiscall<movcam_listbox::SceneTextWriter*, 0x94FF10>(self, a...); }
template <class... A> inline uint32_t screenCount(const void* self, A... a) { return thiscall<uint32_t, 0x415450>(self, a...); }
template <class... A> inline void screenListPushBack(const void* self, A... a) { return thiscall<void, 0x4F8480>(self, a...); }
template <class... A> inline void selectionBack(const void* self, A... a) { return thiscall<void, 0xA9AF60>(self, a...); }
template <class... A> inline void selectionNext(const void* self, A... a) { return thiscall<void, 0xA9B430>(self, a...); }
template <class... A> inline void sensorGuiRangeListReserve(const void* self, A... a) { return thiscall<void, 0x807C60>(self, a...); }
template <class... A> inline void sessionBroadcastLoadingBegin(const void* self, A... a) { return thiscall<void, 0x76C190>(self, a...); }
template <class... A> inline void sessionBroadcastLoadingEnd(const void* self, A... a) { return thiscall<void, 0x76C230>(self, a...); }
template <class... A> inline void sessionClientSendLocalScore(const void* self, A... a) { return thiscall<void, 0x772A40>(self, a...); }
template <class... A> inline void sessionMessage35Destroy(const void* self, A... a) { return thiscall<void, 0x52AF50>(self, a...); }
template <class... A> inline void sessionMessageConstructBase(const void* self, A... a) { return thiscall<void, 0x75B430>(self, a...); }
template <class... A> inline void sessionSend(const void* self, A... a) { return thiscall<void, 0x76A9F0>(self, a...); }
template <class... A> inline void sessionSendPlayerUnlockUnit(const void* self, A... a) { return thiscall<void, 0x4FADC0>(self, a...); }
template <class... A> inline void sessionSendToPlayerSlot(const void* self, A... a) { return thiscall<void, 0x772330>(self, a...); }
template <class... A> inline void sessionTransportFlushPeerBuffers(const void* self, A... a) { return thiscall<void, 0x7848F0>(self, a...); }
template <class... A> inline uint32_t setUserContext(A... a) { return stdcall_<uint32_t, 0xA4D3F2>(a...); }
template <class... A> inline uint32_t setUserContextEx(A... a) { return stdcall_<uint32_t, 0xA4D41C>(a...); }
template <class... A> inline void settingsApplyAll(const void* self, A... a) { return thiscall<void, 0x8D5B50>(self, a...); }
template <class... A> inline void settingsSetXboxCompatibilityMode(const void* self, A... a) { return thiscall<void, 0x8D44C0>(self, a...); }
template <class... A> inline void showGamerCard(A... a) { return stdcall_<void, 0xA4D440>(a...); }
template <class... A> inline void simple3dSceneConstruct(const void* self, A... a) { return thiscall<void, 0x93CB10>(self, a...); }
template <class... A> inline void simple3dSceneDestruct(const void* self, A... a) { return thiscall<void, 0x93CC80>(self, a...); }
template <class... A> inline void simple3dSceneInit(const void* self, A... a) { return thiscall<void, 0x93CCC0>(self, a...); }
template <class R, class... A> inline R singletonLifetimeGetManager(A... a) { return cdecl_<R, 0x415350>(a...); }
template <class... A> inline void singletonLifetimeRegister(const void* self, A... a) { return thiscall<void, 0xBD0C30>(self, a...); }
template <class... A> inline void singletonLifetimeUnregister(const void* self, A... a) { return thiscall<void, 0xBCFCA0>(self, a...); }
template <class... A> inline char* sizedStoragePoolAllocateBlock(const void* self, A... a) { return thiscall<char*, 0xBD1120>(self, a...); }
template <class... A> inline void* sizedStoragePoolGetSingleton(A... a) { return cdecl_<void*, 0x419CC0>(a...); }
template <class... A> inline uint32_t sizedStoragePoolReturnBlock(const void* self, A... a) { return thiscall<uint32_t, 0xBD1510>(self, a...); }
template <class R, class... A> inline R soundManagerCreateTrackedSound(const void* self, A... a) { return thiscall<R, 0xA7E490>(self, a...); }
template <class R, class... A> inline R soundManagerFindClassByName(const void* self, A... a) { return thiscall<R, 0xA7ACF0>(self, a...); }
template <class R, class... A> inline R soundManagerFindTypeByName(const void* self, A... a) { return thiscall<R, 0xA7B0A0>(self, a...); }
template <class... A> inline void soundManagerPushPopSpeechDuck(const void* self, A... a) { return thiscall<void, 0xA7D120>(self, a...); }
template <class... A> inline void soundReferenceAdopt(const void* self, A... a) { return thiscall<void, 0x54D510>(self, a...); }
template <class... A> inline void* soundRequestQueueGetSingleton(A... a) { return cdecl_<void*, 0x4C1B90>(a...); }
template <class R, class... A> inline R soundSampleCacheAcquireByName(const void* self, A... a) { return thiscall<R, 0xA83FD0>(self, a...); }
template <class... A> inline void soundStreamRequestFade(const void* self, A... a) { return thiscall<void, 0xA85C00>(self, a...); }
template <class... A> inline bool spatialIndexQuerySegmentExcluding(A... a) { return stdcall_<bool, 0x9043A0>(a...); }
template <class... A> inline void sprintf(A... a) { return cdecl_<void, 0xBF7A6A>(a...); }
template <class... A> inline StockRow* stockRowAt(const void* self, A... a) { return thiscall<StockRow*, 0x653490>(self, a...); }
template <class... A> inline uint32_t stockRowCount(const void* self, A... a) { return thiscall<uint32_t, 0x653470>(self, a...); }
template <class... A> inline void storageOperationResetAvailability(const void* self, A... a) { return thiscall<void, 0xBD3450>(self, a...); }
template <class... A> inline void streamedDialogManagerClearChannels(const void* self, A... a) { return thiscall<void, 0xA77C10>(self, a...); }
template <class... A> inline int32_t stricmp(A... a) { return cdecl_<int32_t, 0xBF7FBF>(a...); }
template <class... A> inline void* stringBuilderAppendCString(const void* self, A... a) { return thiscall<void*, 0xBD1A60>(self, a...); }
template <class... A> inline void* stringBuilderConstruct(const void* self, A... a) { return thiscall<void*, 0x426500>(self, a...); }
template <class... A> inline void stringBuilderDestroy(const void* self, A... a) { return thiscall<void, 0x425F80>(self, a...); }
template <class... A> inline void stringFloatMapEraseIterator(const void* self, A... a) { return thiscall<void, 0x444490>(self, a...); }
template <class... A> inline const char* stringFormatStatic(A... a) { return cdecl_<const char*, 0x439AC0>(a...); }
template <class... A> inline const uint16_t* stringMapCISubscript(const void* self, A... a) { return thiscall<const uint16_t*, 0x617870>(self, a...); }
template <class... A> inline void stringVectorAssign(const void* self, A... a) { return thiscall<void, 0x506C80>(self, a...); }
template <class... A> inline char* strncpy(A... a) { return cdecl_<char*, 0xBF9280>(a...); }
template <class... A> inline const widget_icon_text::Subtitle* subtitleAt(const void* self, A... a) { return thiscall<const widget_icon_text::Subtitle*, 0xAAC930>(self, a...); }
template <class... A> inline bool supportManagerFlag8(const void* self, A... a) { return thiscall<bool, 0x652A30>(self, a...); }
template <class... A> inline bool supportPanelIsOpen(const void* self, A... a) { return thiscall<bool, 0x6529E0>(self, a...); }
template <class... A> inline void supportSitesRebuildAndFilter(const void* first, Word second, A... a) { return fastcall<void, 0x66E3C0>(first, second, a...); }
template <class... A> inline bool szurkeNyilContainsUnit(const void* self, A... a) { return thiscall<bool, 0x8DDF90>(self, a...); }
template <class... A> inline void tacticalLibraryEntryDestruct(const void* self, A... a) { return thiscall<void, 0x4FD1D0>(self, a...); }
template <class... A> inline void tacticalLibraryPreviewClearRotors(const void* self, A... a) { return thiscall<void, 0x50A950>(self, a...); }
template <class... A> inline void tacticalLibraryPreviewLoadVehicleModel(const void* self, A... a) { return thiscall<void, 0x50AA10>(self, a...); }
template <class... A> inline void tacticalLibraryScreenBuildOrderOfBattleList(const void* self, A... a) { return thiscall<void, 0x506660>(self, a...); }
template <class... A> inline bool tacticalLibraryScreenCountAcademyEntries(const void* self, A... a) { return thiscall<bool, 0x4FAE70>(self, a...); }
template <class... A> inline void tacticalLibraryScreenLeave(const void* self, A... a) { return thiscall<void, 0x515BC0>(self, a...); }
template <class... A> inline void tacticalLibraryScreenRefreshEntryDetail(const void* self, A... a) { return thiscall<void, 0x510C20>(self, a...); }
template <class... A> inline void tacticalLibraryScreenResetVehicleClassOrder(const void* self, A... a) { return thiscall<void, 0x506510>(self, a...); }
template <class... A> inline void tacticalLibraryScreenShowOrderOfBattlePage(const void* self, A... a) { return thiscall<void, 0x4FFF20>(self, a...); }
template <class... A> inline void tacticalLibraryScreenShowUnlocksPage(const void* self, A... a) { return thiscall<void, 0x4FFD00>(self, a...); }
template <class... A> inline void tacticalLibraryScreenToggleView(const void* self, A... a) { return thiscall<void, 0x511B40>(self, a...); }
template <class... A> inline bool taggedValueEquals(const void* self, A... a) { return thiscall<bool, 0xBD5680>(self, a...); }
template <class... A> inline void targetObserverDestruct(const void* self, A... a) { return thiscall<void, 0x42BCA0>(self, a...); }
template <class... A> inline float teamSupportPointsCap(const void* self, A... a) { return thiscall<float, 0x942130>(self, a...); }
template <class... A> inline void textContextClearGlyphChildren(const void* self, A... a) { return thiscall<void, 0xAB80C0>(self, a...); }
template <class R, class... A> inline R textContextEllipsizeUtf16ToWidth(const void* self, A... a) { return thiscall<R, 0xAB8F00>(self, a...); }
template <class... A> inline void textContextEnsureDrawSections(const void* self, A... a) { return thiscall<void, 0xAB8530>(self, a...); }
template <class... A> inline float textContextGetNormalizedTextHeight(const void* self, A... a) { return thiscall<float, 0xAB6BD0>(self, a...); }
template <class... A> inline void textContextRebuildCurrentText(const void* self, A... a) { return thiscall<void, 0xABB1D0>(self, a...); }
template <class... A> inline void textContextUpdateUtf16Geometry(const void* self, A... a) { return thiscall<void, 0xABA8D0>(self, a...); }
template <class... A> inline void textContextWriteGlyphQuad(const void* self, A... a) { return thiscall<void, 0xAB98F0>(self, a...); }
template <class... A> inline void textEditorSetActive(const void* self, A... a) { return thiscall<void, 0xA966E0>(self, a...); }
template <class... A> inline map_minimap::TextNode* textEntryLowerBound(const void* self, A... a) { return thiscall<map_minimap::TextNode*, 0x582400>(self, a...); }
template <class... A> inline void textListenerBaseDestroy(const void* self, A... a) { return thiscall<void, 0xA97140>(self, a...); }
template <class... A> inline void textOwnerHandleKeyFallback(const void* self, A... a) { return thiscall<void, 0xA96750>(self, a...); }
template <class... A> inline const char* textScannerPeekToken(const void* self, A... a) { return thiscall<const char*, 0xBEE8E0>(self, a...); }
template <class... A> inline void textScannerSkipWhitespace(const void* self, A... a) { return thiscall<void, 0xBEEDB0>(self, a...); }
template <class R, class... A> inline R textToLong(A... a) { return cdecl_<R, 0xBF8417>(a...); }
template <class... A> inline void textureAtlasLoad(const void* self, A... a) { return thiscall<void, 0xAF0060>(self, a...); }
template <class... A> inline void throwException(A... a) { return stdcall_<void, 0xBF6885>(a...); }
template <class... A> inline void throwOptionRowsTooLong(A... a) { return cdecl_<void, 0x5F4A60>(a...); }
template <class... A> inline void throwScoreRowsTooLong(A... a) { return cdecl_<void, 0x60F640>(a...); }
template <class... A> inline const int64_t* timestampSubtract(const void* self, A... a) { return thiscall<const int64_t*, 0x530890>(self, a...); }
template <class... A> inline void titleScreenSkip(A... a) { return cdecl_<void, 0x68D8A0>(a...); }
template <class... A> inline void tmplByteSboPairVectorResize(const void* self, A... a) { return thiscall<void, 0x544E60>(self, a...); }
template <class... A> inline void tmplNodeListClear(const void* self, A... a) { return thiscall<void, 0x5234F0>(self, a...); }
template <class... A> inline void tmplPointerArrayPushBack(const void* self, A... a) { return thiscall<void, 0x59FAD0>(self, a...); }
template <class... A> inline void tmplPtrArrayPushBack(const void* self, A... a) { return thiscall<void, 0x529900>(self, a...); }
template <class... A> inline void tmplPtrArrayReserve(const void* self, A... a) { return thiscall<void, 0x529760>(self, a...); }
template <class... A> inline void tmplPtrArrayResize(const void* self, A... a) { return thiscall<void, 0x5297C0>(self, a...); }
template <class... A> inline void tmplPtrFloatIntroSortLoop(const void* first, Word second, A... a) { return fastcall<void, 0x524E90>(first, second, a...); }
template <class... A> inline void tmplRec18ArrayRemoveAtSwapLast(const void* self, A... a) { return thiscall<void, 0x52ADD0>(self, a...); }
template <class... A> inline void tmplRefPtrArrayResize(const void* self, A... a) { return thiscall<void, 0x504960>(self, a...); }
template <class... A> inline void transformRefreshWorldMatrix(const void* self, A... a) { return thiscall<void, 0xB6DB70>(self, a...); }
template <class... A> inline void treeEraseKey(const void* self, A... a) { return thiscall<void, 0x684EF0>(self, a...); }
template <class... A> inline void treeIteratorIncrement(const void* self, A... a) { return thiscall<void, 0x683D10>(self, a...); }
template <class... A> inline void* treeLboundU16(const void* self, A... a) { return thiscall<void*, 0xAD4370>(self, a...); }
template <class... A> inline void tutorialHintAdvanceBasicStep(const void* self, A... a) { return thiscall<void, 0x54E440>(self, a...); }
template <class R, class... A> inline R typeIdGetCounterSingleton(A... a) { return cdecl_<R, 0x6FAC20>(a...); }
template <class... A> inline void typeInfoInitializeRoot(const void* self, A... a) { return thiscall<void, 0xBEA780>(self, a...); }
template <class... A> inline void uiContextConstruct(const void* self, A... a) { return thiscall<void, 0xAA9390>(self, a...); }
template <class... A> inline void unitAimTurningGunsToRest(const void* self, A... a) { return thiscall<void, 0x80E290>(self, a...); }
template <class R, class... A> inline R unitAtCursor(const void* self, A... a) { return thiscall<R, 0x658A60>(self, a...); }
template <class... A> inline void unitBroadcastControlledAudioFlag(const void* self, A... a) { return thiscall<void, 0x954990>(self, a...); }
template <class... A> inline void unitBroadcastControlledPartFlag(const void* self, A... a) { return thiscall<void, 0x817380>(self, a...); }
template <class... A> inline pick_counters::UnitDistanceRecord* unitDistanceRecordSet(const void* self, A... a) { return thiscall<pick_counters::UnitDistanceRecord*, 0x522860>(self, a...); }
template <class R, class... A> inline R unitFormationLeader(const void* self, A... a) { return thiscall<R, 0x7788D0>(self, a...); }
template <class R, class... A> inline R unitGroupMemberAt(const void* self, A... a) { return thiscall<R, 0x70D060>(self, a...); }
template <class... A> inline float unitInstanceGetHealth(const void* self, A... a) { return thiscall<float, 0x923BE0>(self, a...); }
template <class... A> inline void* unitInstanceGetPartsObject(const void* self, A... a) { return thiscall<void*, 0x80E490>(self, a...); }
template <class... A> inline bool unitInstanceIsAliveAndVisible(const void* self, A... a) { return thiscall<bool, 0x43F080>(self, a...); }
template <class... A> inline bool unitInstanceIsLocalPlayerRole(const void* self, A... a) { return thiscall<bool, 0x927F30>(self, a...); }
template <class... A> inline void unitInstanceIssueOrder(const void* self, A... a) { return thiscall<void, 0x816A40>(self, a...); }
template <class... A> inline void unitInstanceSendRoleTransfer(const void* self, A... a) { return thiscall<void, 0x77C470>(self, a...); }
template <class... A> inline bool unitIsFormationFollower(const void* self, A... a) { return thiscall<bool, 0x7788B0>(self, a...); }
template <class... A> inline bool unitIsLocalPlayerUnit(const void* self, A... a) { return thiscall<bool, 0x645180>(self, a...); }
template <class... A> inline bool unitIsRoleOpenToSlot(const void* self, A... a) { return thiscall<bool, 0x59BBD0>(self, a...); }
template <class... A> inline bool unitIsSelectableForControl(const void* first, Word second, A... a) { return fastcall<bool, 0x645060>(first, second, a...); }
template <class... A> inline bool unitIsSquadronFlightLeader(const void* self, A... a) { return thiscall<bool, 0x7B8AD0>(self, a...); }
template <class... A> inline void unitLibraryScreenReleaseModelParts(const void* self, A... a) { return thiscall<void, 0x67ED30>(self, a...); }
template <class... A> inline void unitLibraryScreenResetSelection(const void* self, A... a) { return thiscall<void, 0x67E580>(self, a...); }
template <class... A> inline void unitLibraryScreenToggleDescription(const void* self, A... a) { return thiscall<void, 0x67E9A0>(self, a...); }
template <class... A> inline void unitListEraseNode(const void* self, A... a) { return thiscall<void, 0x4837D0>(self, a...); }
template <class... A> inline int32_t unitLossCountingSlot(const void* self, A... a) { return thiscall<int32_t, 0x9FFD20>(self, a...); }
template <class... A> inline void unitPickSelectionConstruct(const void* self, A... a) { return thiscall<void, 0x525A10>(self, a...); }
template <class... A> inline bool unitSensorsDetectUnit(const void* first, Word second, A... a) { return fastcall<bool, 0x804350>(first, second, a...); }
template <class... A> inline void unitVectorPushBack(const void* self, A... a) { return thiscall<void, 0x647C20>(self, a...); }
template <class... A> inline uint32_t unmatched(A... a) { return cdecl_<uint32_t, 0xBF6713>(a...); }
template <class... A> inline void updateCallout(const void* self, A... a) { return thiscall<void, 0x63B5E0>(self, a...); }
template <class... A> inline float vector2fLength(const void* self, A... a) { return thiscall<float, 0x419210>(self, a...); }
template <class... A> inline float vector2fLengthWithCutoff(const void* self, A... a) { return thiscall<float, 0x414C60>(self, a...); }
template <class... A> inline const Vec2* vector2fScaleToLength(const void* first, Word second, A... a) { return fastcall<const Vec2*, 0x793800>(first, second, a...); }
template <class... A> inline bool vector3ExactEquals(const void* self, A... a) { return thiscall<bool, 0x453F40>(self, a...); }
template <class... A> inline float vector3LengthFloatThreshold(const void* self, A... a) { return thiscall<float, 0x42B2F0>(self, a...); }
template <class... A> inline float vector3fLength(const void* self, A... a) { return thiscall<float, 0x419440>(self, a...); }
template <class... A> inline float vector3fLengthSquared(const void* self, A... a) { return thiscall<float, 0x427E30>(self, a...); }
template <class... A> inline const Vec3* vector3fNormalize(const void* first, Word second, A... a) { return fastcall<const Vec3*, 0x419510>(first, second, a...); }
template <class... A> inline const Vec3* vector3fScaleToLength(const void* first, Word second, A... a) { return fastcall<const Vec3*, 0x793730>(first, second, a...); }
template <class... A> inline const Vec3* vector3fSubtractTo(const void* self, A... a) { return thiscall<const Vec3*, 0x427C90>(self, a...); }
template <class R, class... A> inline R vector3fTransformAffinePoint(const void* self, A... a) { return thiscall<R, 0x4142E0>(self, a...); }
template <class... A> inline void vectorCopyConstruct(const void* self, A... a) { return thiscall<void, 0xAD2230>(self, a...); }
template <class R, class... A> inline R vehicleClassGetOrCreate(const void* first, Word second, A... a) { return fastcall<R, 0x964790>(first, second, a...); }
template <class... A> inline void vehicleClassLuaGetNameOrNoUnlock(const void* self, A... a) { return thiscall<void, 0x4FDA50>(self, a...); }
template <class... A> inline bool vfsResolveExistingName(const void* self, A... a) { return thiscall<bool, 0xBDF4C0>(self, a...); }
template <class... A> inline void voiceManagerUpdate(const void* self, A... a) { return thiscall<void, 0x5BC640>(self, a...); }
template <class... A> inline void voiceManagerUpdateSoundFade(const void* self, A... a) { return thiscall<void, 0x5B8C30>(self, a...); }
template <class... A> inline void voiceManagerUpdateTimedSequence(const void* self, A... a) { return thiscall<void, 0x5BBF10>(self, a...); }
template <class... A> inline void voicePanelResetRows(const void* self, A... a) { return thiscall<void, 0x5B9490>(self, a...); }
template <class... A> inline uint32_t warningTree20AllocateBlankNode(const void* self, A... a) { return thiscall<uint32_t, 0x5A0220>(self, a...); }
template <class... A> inline bool weaponControllerHasDepthChargeOrdnance(const void* self, A... a) { return thiscall<bool, 0x7B94F0>(self, a...); }
template <class... A> inline bool weaponControllerHasGeneralBombOrdnance(const void* self, A... a) { return thiscall<bool, 0x7B9320>(self, a...); }
template <class... A> inline bool weaponControllerHasRocketKind33(const void* self, A... a) { return thiscall<bool, 0x7B9400>(self, a...); }
template <class... A> inline bool weaponControllerHasTorpedoOrdnance(const void* self, A... a) { return thiscall<bool, 0x7B93F0>(self, a...); }
template <class... A> inline uint32_t weaponDirectorCurrentCommand(const void* self, A... a) { return thiscall<uint32_t, 0x71BE40>(self, a...); }
template <class... A> inline float* weatherFloatMapLookupOrInsert(const void* self, A... a) { return thiscall<float*, 0x444BE0>(self, a...); }
template <class... A> inline library_hints::CooldownNode* weatherFloatMapLowerBound(const void* self, A... a) { return thiscall<library_hints::CooldownNode*, 0x443D60>(self, a...); }
template <class R, class... A> inline R wideStringConcat(const void* self, A... a) { return thiscall<R, 0x5CF570>(self, a...); }
template <class R, class... A> inline R wideStringConstructFromCString(const void* self, A... a) { return thiscall<R, 0x4C5E60>(self, a...); }
template <class... A> inline void wideStringCopyConstruct(const void* self, A... a) { return thiscall<void, 0x4C8DD0>(self, a...); }
template <class... A> inline void wideStringResize(const void* self, A... a) { return thiscall<void, 0x4C53E0>(self, a...); }
template <class... A> inline const void* wideStringSubstring(const void* self, A... a) { return thiscall<const void*, 0x770E50>(self, a...); }
template <class... A> inline void wordArrayReserve(const void* self, A... a) { return thiscall<void, 0x5296A0>(self, a...); }
template <class... A> inline uint32_t xenonSystemManagerFindSlotForInvitee(const void* self, A... a) { return thiscall<uint32_t, 0xA3E470>(self, a...); }
template <class... A> inline uint32_t xenonSystemManagerGetAcceptedInviteInfo(const void* self, A... a) { return thiscall<uint32_t, 0xA3E460>(self, a...); }
template <class R, class... A> inline R xenonSystemManagerGetActiveUserSlot(const void* self, A... a) { return thiscall<R, 0xA3EAC0>(self, a...); }
template <class... A> inline const char* xenonSystemManagerGetSelectedUsername(const void* self, A... a) { return thiscall<const char*, 0xA3EAE0>(self, a...); }
template <class... A> inline bool xenonSystemManagerHasSelectedUser(const void* self, A... a) { return thiscall<bool, 0xA3E510>(self, a...); }
template <class... A> inline void xlenThrow(const void* self, A... a) { return thiscall<void, 0xA9D480>(self, a...); }
template <class... A> inline uint64_t rewardsScreenGetSelectedXuid(const void* self, A... a) { return thiscall<uint64_t, 0x61D710>(self, a...); }
template <class... A> inline uint64_t xenonSystemManagerGetOnlineXuid(const void* self, A... a) { return thiscall<uint64_t, 0xA3E5D0>(self, a...); }
}  // namespace gui::game
