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
constexpr uint32_t kAcceptedInvite = ::game::exe::var::data::acceptedInvite;
constexpr uint32_t kActivePriority = ::game::exe::var::data::activePriority;
constexpr uint32_t kAddClock = ::game::exe::fn::other::addClock;
constexpr uint32_t kAddPowerUpIcon = ::game::exe::fn::other::addPowerUpIcon;
constexpr uint32_t kAllLayersShowOnePage = ::game::exe::var::data::allLayersShowOnePage;
constexpr uint32_t kAllocateButton = ::game::exe::var::data::allocateButton;
constexpr uint32_t kAllocateLayer = ::game::exe::fn::hud::BSP_GuiObjectPool_InitializeSlab;
constexpr uint32_t kAllocateSection = ::game::exe::fn::hud::BSP_GuiSectionPool_InitBlock;
constexpr uint32_t kAlpha = ::game::exe::var::data::alpha;
constexpr uint32_t kAntiAliasing = ::game::exe::var::data::antiAliasing;
constexpr uint32_t kAssignClassList = ::game::exe::fn::menu::function_668290;
constexpr uint32_t kAssignSlotList = ::game::exe::fn::menu::function_668350;
constexpr uint32_t kAssignUnitList = ::game::exe::fn::menu::function_6681D0;
constexpr uint32_t kAudioPageHelp = ::game::exe::var::data::audioPageHelp;
constexpr uint32_t kBlocked = ::game::exe::var::mission::windowIsAway;
constexpr uint32_t kBriefingVtable = ::game::exe::var::rdata::briefingVtable;
constexpr uint32_t kBriefingVtable08 = ::game::exe::var::rdata::briefingVtable08;
constexpr uint32_t kBriefingVtable0C = ::game::exe::var::rdata::briefingVtable0C;
constexpr uint32_t kBuffer = ::game::exe::var::data::buffer;
constexpr uint32_t kCellSizeName = ::game::exe::var::rdata::cellSizeName;
constexpr uint32_t kClassFound = ::game::exe::var::data::classFound;
constexpr uint32_t kClassListGrow = ::game::exe::fn::other::classListGrow;
constexpr uint32_t kClockSource = ::game::exe::var::timer;
constexpr uint32_t kCloneFlags = ::game::exe::var::rdata::cloneFlags;
constexpr uint32_t kCommandBar = ::game::exe::var::helpBar;
constexpr uint32_t kConstructClipBoxPool = ::game::exe::var::rdata::constructClipBoxPool;
constexpr uint32_t kConstructFrameBoxPool = ::game::exe::var::rdata::constructFrameBoxPool;
constexpr uint32_t kControlBindingScreenConstruct = ::game::exe::fn::menu::ControlBindingScreen_Construct;
constexpr uint32_t kControlLayoutScreenConstruct = ::game::exe::fn::other::BSP_ControlLayoutScreen_Construct;
constexpr uint32_t kControlLayoutScreenVtable = ::game::exe::var::rdata::controlLayoutScreenVtable;
constexpr uint32_t kControlLayoutScreenVtableCECF34 = ::game::exe::var::rdata::controlLayoutScreenVtableCECF34;
constexpr uint32_t kControlLayoutScreenVtableCECF48 = ::game::exe::var::rdata::controlLayoutScreenVtableCECF48;
constexpr uint32_t kControlledUnit = ::game::exe::var::playerObject;
constexpr uint32_t kControllerPageHelp = ::game::exe::var::data::controllerPageHelp;
constexpr uint32_t kCopyCurve = ::game::exe::fn::mixed::function_454970;
constexpr uint32_t kDefaultDelimiters = ::game::exe::var::data::defaultDelimiters;
constexpr uint32_t kDelayedLoadsInstance = ::game::exe::var::data::delayedLoadsInstance;
constexpr uint32_t kDelayedLoadsVtable = ::game::exe::var::rdata::delayedLoadsVtable;
constexpr uint32_t kDevice = ::game::exe::var::ship::updateSubmarine;
constexpr uint32_t kDisplay = ::game::exe::var::application;
constexpr uint32_t kEmptyDigits = ::game::exe::var::data::emptyDigits;
constexpr uint32_t kEmptyPlayerName = ::game::exe::var::data::emptyPlayerName;
constexpr uint32_t kEmptyPropertyName = ::game::exe::var::data::emptyPropertyName;
constexpr uint32_t kEmptyText = ::game::exe::var::data::emptyText;
constexpr uint32_t kEmptyTextA = ::game::exe::var::strings::limboMessage;
constexpr uint32_t kEmptyTextB = ::game::exe::var::data::emptyTextB;
constexpr uint32_t kEmptyTextF8BE4C = ::game::exe::var::data::emptyTextF8BE4C;
constexpr uint32_t kEmptyWideRowText = ::game::exe::var::data::emptyWideRowText;
constexpr uint32_t kEmptyWideSource = ::game::exe::var::strings::empty;
constexpr uint32_t kEmptyWideText = ::game::exe::var::data::emptyWideText;
constexpr uint32_t kEndOfFirstUnits = ::game::exe::var::data::endOfFirstUnits;
constexpr uint32_t kEntryTexts = ::game::exe::var::data::entryTexts;
constexpr uint32_t kFalseText = ::game::exe::var::data::falseText;
constexpr uint32_t kFile = ::game::exe::var::data::file;
constexpr uint32_t kFileName = ::game::exe::var::data::fileName;
constexpr uint32_t kFileSystem = ::game::exe::var::mission::fileSystem;
constexpr uint32_t kFilter = ::game::exe::var::data::filter;
constexpr uint32_t kFirstSecondHandle = ::game::exe::var::planes::highNumbers;
constexpr uint32_t kFirstTitleRow = ::game::exe::var::data::firstTitleRow;
constexpr uint32_t kFirstUnitHandle = ::game::exe::var::planes::lowNumbers;
constexpr uint32_t kFirstUnitTable = ::game::exe::var::data::firstUnitTable;
constexpr uint32_t kFirstUpdate = ::game::exe::var::data::firstUpdate;
constexpr uint32_t kFontRegistryVtable = ::game::exe::var::rdata::fontRegistryVtable;
constexpr uint32_t kFreePictureTree = ::game::exe::fn::other::freePictureTree;
constexpr uint32_t kFreePresenceTree = ::game::exe::fn::other::freePresenceTree;
constexpr uint32_t kFreeProviderTree = ::game::exe::fn::other::freeProviderTree;
constexpr uint32_t kFreeSmallTree = ::game::exe::fn::other::freeSmallTree;
constexpr uint32_t kFrontEndManagerVtable = ::game::exe::var::text::Ph;
constexpr uint32_t kFrontEndManagers = ::game::exe::var::menus::main;
constexpr uint32_t kFullScreen = ::game::exe::var::menu::fullScreen;
constexpr uint32_t kGame = ::game::exe::var::theGame;
constexpr uint32_t kGameClock = ::game::exe::var::gameTime;
constexpr uint32_t kGamePageHelp = ::game::exe::var::data::gamePageHelp;
constexpr uint32_t kGameUpdateDeviceWaitScreenVtable = ::game::exe::var::rdata::gameUpdateDeviceWaitScreenVtable;
constexpr uint32_t kGamepadPresent = ::game::exe::var::data::gamepadPresent;
constexpr uint32_t kGuiCurveVtable = ::game::exe::vtable::GuiCurve;
constexpr uint32_t kGuiFrameBoxCopyVtable = ::game::exe::vtable::GuiFrameBoxCopy;
constexpr uint32_t kGuiGridCopyVtable = ::game::exe::vtable::GuiGridCopy;
constexpr uint32_t kGuiIconDelayedLoadsOnFileLoaded = ::game::exe::fn::hud::BSP_GuiIconDelayedLoads_OnFileLoaded;
constexpr uint32_t kGuiIconPool = ::game::exe::var::data::guiIconPool;
constexpr uint32_t kGuiIconVtable = ::game::exe::vtable::GuiIcon;
constexpr uint32_t kGuiLayerVtable = ::game::exe::vtable::GuiLayer;
constexpr uint32_t kGuiListboxVtable = ::game::exe::vtable::MenuList;
constexpr uint32_t kGuiMovieVtable = ::game::exe::var::rdata::guiMovieVtable;
constexpr uint32_t kGuiScrollbarPoolVtable = ::game::exe::var::rdata::guiScrollbarPoolVtable;
constexpr uint32_t kGuiSectionPoolVtable = ::game::exe::var::rdata::guiSectionPoolVtable;
constexpr uint32_t kGuiSoundSetVtable = ::game::exe::var::rdata::guiSoundSetVtable;
constexpr uint32_t kGuiTextVtable = ::game::exe::var::rdata::guiTextVtable;
constexpr uint32_t kGuiTimedEntryVtable = ::game::exe::var::rdata::guiTimedEntryVtable;
constexpr uint32_t kGuiWidgetCopyVtable = ::game::exe::var::rdata::guiWidgetCopyVtable;
constexpr uint32_t kGuiWidgetD5BBF8PoolVtable = ::game::exe::var::rdata::guiWidgetD5BBF8PoolVtable;
constexpr uint32_t kGuiWidgetPool = ::game::exe::var::data::guiWidgetPool;
constexpr uint32_t kHangarListGrow = ::game::exe::fn::other::hangarListGrow;
constexpr uint32_t kHeight = ::game::exe::var::data::height;
constexpr uint32_t kHelp = ::game::exe::var::data::help;
constexpr uint32_t kHighestY = ::game::exe::var::data::highestY;
constexpr uint32_t kHintsObserverVtable = ::game::exe::vtable::EntityWatcherC;
constexpr uint32_t kHitTest = ::game::exe::var::data::hitTest;
constexpr uint32_t kHorizontalScrollbar = ::game::exe::var::text::Horizontal_Scrollbar;
constexpr uint32_t kHudColourIconSetVtable = ::game::exe::var::rdata::hudColourIconSetVtable;
constexpr uint32_t kHudCountersSendDisplayUnitHPVtable = ::game::exe::var::rdata::hudCountersSendDisplayUnitHPVtable;
constexpr uint32_t kHudHintsScreenVtable = ::game::exe::var::rdata::hudHintsScreenVtable;
constexpr uint32_t kHudMapArrowWidgetVtable = ::game::exe::var::rdata::hudMapArrowWidgetVtable;
constexpr uint32_t kHudMinimapIconEntryVtable = ::game::exe::var::rdata::hudMinimapIconEntryVtable;
constexpr uint32_t kHudMinimapMarkerVtable = ::game::exe::var::rdata::hudMinimapMarkerVtable;
constexpr uint32_t kHudMovieScreenVtable = ::game::exe::vtable::HudMovieScreen;
constexpr uint32_t kHudPauseScreenVtable = ::game::exe::var::rdata::hudPauseScreenVtable;
constexpr uint32_t kHudPowerupManagerScreenVtable = ::game::exe::var::rdata::hudPowerupManagerScreenVtable;
constexpr uint32_t kHudPowerupManagerScreenVtableCF4DEC = ::game::exe::var::rdata::hudPowerupManagerScreenVtableCF4DEC;
constexpr uint32_t kHudRootListenerVtable = ::game::exe::var::rdata::hudRootListenerVtable;
constexpr uint32_t kHudScoringScreenVtable = ::game::exe::var::rdata::hudScoringScreenVtable;
constexpr uint32_t kHudScoringScreenVtableCF4B84 = ::game::exe::var::rdata::hudScoringScreenVtableCF4B84;
constexpr uint32_t kHudScoringScreenVtableCF4B98 = ::game::exe::var::rdata::hudScoringScreenVtableCF4B98;
constexpr uint32_t kHudUnitMarkerWidgetsVtable = ::game::exe::vtable::Marker;
constexpr uint32_t kHudUnitPickScreenVtable = ::game::exe::var::text::n0MR;
constexpr uint32_t kHudUnitPickScreenVtableCECCEC = ::game::exe::var::text::MR;
constexpr uint32_t kHudUnitPickScreenVtableCECCF8 = ::game::exe::var::rdata::hudUnitPickScreenVtableCECCF8;
constexpr uint32_t kIconAspectRatio = ::game::exe::var::data::iconAspectRatio;
constexpr uint32_t kIconNames = ::game::exe::var::data::iconNames;
constexpr uint32_t kIconPoolVtable = ::game::exe::var::rdata::iconPoolVtable;
constexpr uint32_t kImportBinkClose = ::game::exe::var::import::binkw32_BinkClose_4;
constexpr uint32_t kImportBinkGetRealtime = ::game::exe::var::import::binkw32_BinkGetRealtime_12;
constexpr uint32_t kImportBinkGoto = ::game::exe::var::import::binkw32_BinkGoto_12;
constexpr uint32_t kImportBinkWait = ::game::exe::var::import::binkw32_BinkWait_4;
constexpr uint32_t kImportDeleteCriticalSection = ::game::exe::var::imports::deleteCriticalSection;
constexpr uint32_t kImportEnterCriticalSection = ::game::exe::var::imports::enterCriticalSection;
constexpr uint32_t kImportInterlockedDecrement = ::game::exe::var::imports::interlockedDecrement;
constexpr uint32_t kImportInterlockedIncrement = ::game::exe::var::imports::interlockedIncrement;
constexpr uint32_t kImportLeaveCriticalSection = ::game::exe::var::imports::leaveCriticalSection;
constexpr uint32_t kInGameHudRootScreenVtable = ::game::exe::var::rdata::inGameHudRootScreenVtable;
constexpr uint32_t kInGameInterfaceScreenVtable = ::game::exe::var::rdata::inGameInterfaceScreenVtable;
constexpr uint32_t kInGameManagers = ::game::exe::var::view;
constexpr uint32_t kInitializeSection = ::game::exe::var::scene::startLock;
constexpr uint32_t kInputManager = ::game::exe::var::inputDevices;
constexpr uint32_t kInterfaceRequestVtable = ::game::exe::var::rdata::interfaceRequestVtable;
constexpr uint32_t kLabelNames = ::game::exe::var::data::labelNames;
constexpr uint32_t kLanguagePageHelp = ::game::exe::var::data::languagePageHelp;
constexpr uint32_t kLastKnownInput = ::game::exe::var::data::lastKnownInput;
constexpr uint32_t kLastPointerX = ::game::exe::var::data::lastPointerX;
constexpr uint32_t kLastPool = ::game::exe::var::scene::newestPool;
constexpr uint32_t kLastSelected = ::game::exe::var::pause::networkRow;
constexpr uint32_t kLastTopRow = ::game::exe::var::data::lastTopRow;
constexpr uint32_t kLastUpdate = ::game::exe::var::data::lastUpdate;
constexpr uint32_t kLeftEdgeX = ::game::exe::var::data::leftEdgeX;
constexpr uint32_t kLeftLimitX = ::game::exe::var::data::leftLimitX;
constexpr uint32_t kLensFlare = ::game::exe::var::sky::sunFlareState;
constexpr uint32_t kLibrarySceneVtable = ::game::exe::var::rdata::librarySceneVtable;
constexpr uint32_t kLineAspect = ::game::exe::var::data::lineAspect;
constexpr uint32_t kLineBuffer = ::game::exe::var::data::lineBuffer;
constexpr uint32_t kLoadAtlas = ::game::exe::var::effects::atlas;
constexpr uint32_t kLoadingQueue = ::game::exe::var::data::loadingQueue;
constexpr uint32_t kLoadingQueueOnFileStoreReady = ::game::exe::fn::scene::LoadingQueue_OnFileStoreReady;
constexpr uint32_t kLoadingQueueVtable = ::game::exe::var::rdata::loadingQueueVtable;
constexpr uint32_t kLoadingScreen = ::game::exe::var::data::loadingScreen;
constexpr uint32_t kLoadingSingletonVtable = ::game::exe::var::rdata::loadingSingletonVtable;
constexpr uint32_t kLocalization = ::game::exe::var::mission::translator;
constexpr uint32_t kLocked = ::game::exe::var::data::locked;
constexpr uint32_t kLogicErrorThrowInfo = ::game::exe::var::rdata::logicErrorThrowInfo;
constexpr uint32_t kLogicErrorVtable = ::game::exe::var::rdata::logicErrorVtable;
constexpr uint32_t kLowestY = ::game::exe::var::data::lowestY;
constexpr uint32_t kMainMenuListVtable = ::game::exe::var::rdata::mainMenuListVtable;
constexpr uint32_t kMainMenuOnAsyncTextRequestDone = ::game::exe::fn::hud::BSP_MainMenu_OnAsyncTextRequestDone;
constexpr uint32_t kMainMenuOnMissionDetailPromptResult = ::game::exe::fn::script::BSP_MainMenu_OnMissionDetailPromptResult;
constexpr uint32_t kMainMenuOnPlayMissionPromptResultThunk = ::game::exe::fn::script::BSP_MainMenu_OnPlayMissionPromptResultThunk;
constexpr uint32_t kMainMenuPageVtable = ::game::exe::var::rdata::mainMenuPageVtable;
constexpr uint32_t kMainMenuScreenVtable = ::game::exe::var::rdata::mainMenuScreenVtable;
constexpr uint32_t kMainMenuTextVtable = ::game::exe::var::rdata::mainMenuTextVtable;
constexpr uint32_t kMakeClassNode = ::game::exe::fn::effects::function_659CF0;
constexpr uint32_t kMakeHangarNode = ::game::exe::fn::effects::function_659C90;
constexpr uint32_t kMakeMarkerListHead = ::game::exe::fn::other::makeMarkerListHead;
constexpr uint32_t kMakePictureTreeHead = ::game::exe::fn::other::makePictureTreeHead;
constexpr uint32_t kMakeRowListHead = ::game::exe::fn::other::makeRowListHead;
constexpr uint32_t kMakeSlotNode = ::game::exe::fn::other::STL_List_BuyNode_00659D40;
constexpr uint32_t kMakeSmallTreeHead = ::game::exe::fn::other::makeSmallTreeHead;
constexpr uint32_t kMakeUnitNode = ::game::exe::fn::shared::makeUnitNode;
constexpr uint32_t kMakeValueNode = ::game::exe::fn::shared::makeValueNode;
constexpr uint32_t kManagerSet = ::game::exe::var::data::managerSet;
constexpr uint32_t kMapNoticePromptResult = ::game::exe::fn::shared::function_57D3A0;
constexpr uint32_t kMapObserverVtable = ::game::exe::var::rdata::mapObserverVtable;
constexpr uint32_t kMapOriginX = ::game::exe::var::data::mapOriginX;
constexpr uint32_t kMapOriginY = ::game::exe::var::data::mapOriginY;
constexpr uint32_t kMapSceneVtable = ::game::exe::var::rdata::mapSceneVtable;
constexpr uint32_t kMenu = ::game::exe::var::menus::options;
constexpr uint32_t kMenuPromptScreenVtable = ::game::exe::var::rdata::menuPromptScreenVtable;
constexpr uint32_t kMenuState = ::game::exe::var::menu::menuState;
constexpr uint32_t kMiles = ::game::exe::var::script::miles;
constexpr uint32_t kPromptScreen = ::game::exe::var::data::promptScreen;
constexpr uint32_t kMissionTitle = ::game::exe::var::data::missionTitle;
constexpr uint32_t kMovCamReceivePathPointsVtable = ::game::exe::var::rdata::movCamReceivePathPointsVtable;
constexpr uint32_t kMovCamVtable = ::game::exe::var::rdata::movCamVtable;
constexpr uint32_t kMovCamVtableD04B1C = ::game::exe::var::rdata::movCamVtableD04B1C;
constexpr uint32_t kMovCamVtableD04B34 = ::game::exe::var::rdata::movCamVtableD04B34;
constexpr uint32_t kMovCamVtableD04B3C = ::game::exe::var::rdata::movCamVtableD04B3C;
constexpr uint32_t kMovCamVtableD04B58 = ::game::exe::var::rdata::movCamVtableD04B58;
constexpr uint32_t kMovieActionBinocularConstruct = ::game::exe::fn::menu::MovieAction_Binocular_Construct;
constexpr uint32_t kMovieActionBlackOutConstruct = ::game::exe::fn::menu::MovieAction_BlackOut_Construct;
constexpr uint32_t kMovieActionCameraShakeConstruct = ::game::exe::fn::menu::MovieAction_CameraShake_Construct;
constexpr uint32_t kMovieActionDontMoveConstruct = ::game::exe::fn::menu::MovieAction_DontMove_Construct;
constexpr uint32_t kMovieActionEngineFailureConstruct = ::game::exe::fn::menu::MovieAction_EngineFailure_Construct;
constexpr uint32_t kMovieActionFOVConstruct = ::game::exe::fn::other::BSP_MovieAction_FOV_Construct;
constexpr uint32_t kMovieActionFOVNowConstruct = ::game::exe::fn::menu::MovieAction_FOVNow_Construct;
constexpr uint32_t kMovieActionForceAAFlakConstruct = ::game::exe::fn::weapons::MovieAction_ForceAAFlak_Construct;
constexpr uint32_t kMovieActionForceArtilleryAngleConstruct = ::game::exe::fn::other::BSP_MovieAction_ForceArtilleryAngle_Construct;
constexpr uint32_t kMovieActionForceArtilleryTargetConstruct = ::game::exe::fn::ai::BSP_MovieAction_ForceArtilleryTarget_Construct;
constexpr uint32_t kMovieActionForceDepthChargeConstruct = ::game::exe::fn::other::BSP_MovieAction_ForceDepthCharge_Construct;
constexpr uint32_t kMovieActionForceReleaseConstruct = ::game::exe::fn::menu::MovieAction_ForceRelease_Construct;
constexpr uint32_t kMovieActionForceTorpedoConstruct = ::game::exe::fn::weapons::BSP_MovieAction_ForceTorpedo_Construct;
constexpr uint32_t kMovieActionHideEntityConstruct = ::game::exe::fn::other::BSP_MovieAction_HideEntity_Construct;
constexpr uint32_t kMovieActionHideEntityVtable = ::game::exe::var::rdata::movieActionHideEntityVtable;
constexpr uint32_t kMovieActionMoveToPointConstruct = ::game::exe::fn::menu::MovieAction_MoveToPoint_Construct;
constexpr uint32_t kMovieActionParticleEffectConstruct = ::game::exe::fn::effects::MovieAction_ParticleEffect_Construct;
constexpr uint32_t kMovieActionSetDepthConstruct = ::game::exe::fn::menu::MovieAction_SetDepth_Construct;
constexpr uint32_t kMovieActionSetGearConstruct = ::game::exe::fn::menu::MovieAction_SetGear_Construct;
constexpr uint32_t kMovieActionSetGunFireConstruct = ::game::exe::fn::weapons::BSP_MovieAction_SetGunFire_Construct;
constexpr uint32_t kMovieActionSetGunFireDisabledConstruct = ::game::exe::fn::weapons::BSP_MovieAction_SetGunFireDisabled_Construct;
constexpr uint32_t kMovieActionSetGunFireEnabledConstruct = ::game::exe::fn::weapons::BSP_MovieAction_SetGunFireEnabled_Construct;
constexpr uint32_t kMovieActionSetGunFireTargetOnlyConstruct = ::game::exe::fn::weapons::BSP_MovieAction_SetGunFireTargetOnly_Construct;
constexpr uint32_t kMovieActionSetParentConstruct = ::game::exe::fn::menu::MovieAction_SetParent_Construct;
constexpr uint32_t kMovieActionSetTargetConstruct = ::game::exe::fn::menu::MovieAction_SetTarget_Construct;
constexpr uint32_t kMovieActionTakeOffHackConstruct = ::game::exe::fn::menu::MovieAction_TakeOffHack_Construct;
constexpr uint32_t kMovieActionTogglePeriscopeConstruct = ::game::exe::fn::menu::MovieAction_TogglePeriscope_Construct;
constexpr uint32_t kMovieActionTurnGunConstruct = ::game::exe::fn::weapons::BSP_MovieAction_TurnGun_Construct;
constexpr uint32_t kMovieActionUnParentConstruct = ::game::exe::fn::menu::MovieAction_UnParent_Construct;
constexpr uint32_t kMovieActionUseCatapultConstruct = ::game::exe::fn::other::BSP_MovieAction_UseCatapult_Construct;
constexpr uint32_t kMovieActionVtable = ::game::exe::var::rdata::movieActionVtable;
constexpr uint32_t kMovieActionWideBlackBarsConstruct = ::game::exe::fn::menu::MovieAction_WideBlackBars_Construct;
constexpr uint32_t kMovieActionWingTipEffectConstruct = ::game::exe::fn::effects::MovieAction_WingTipEffect_Construct;
constexpr uint32_t kMovieDecoderVtable = ::game::exe::var::rdata::movieDecoderVtable;
constexpr uint32_t kMoviePlayer = ::game::exe::var::moviePlayer;
constexpr uint32_t kMoviePlayerSecondVtable = ::game::exe::var::rdata::moviePlayerSecondVtable;
constexpr uint32_t kMoviePlayerVtable = ::game::exe::var::rdata::moviePlayerVtable;
constexpr uint32_t kMovieScreenCallbackVtable = ::game::exe::vtable::MovieScreenCallback;
constexpr uint32_t kMultiGameLobbyScreenConstruct = ::game::exe::fn::network::BSP_MultiGameLobbyScreen_Construct;
constexpr uint32_t kMultiMainMenuScreenConstruct = ::game::exe::fn::hud::BSP_MultiMainMenuScreen_Construct;
constexpr uint32_t kMultiModeSelectorScreenConstruct = ::game::exe::fn::other::BSP_MultiModeSelectorScreen_Construct;
constexpr uint32_t kMultiSessionBrowserScreenConstruct = ::game::exe::fn::network::BSP_MultiSessionBrowserScreen_Construct;
constexpr uint32_t kMultiSessionBrowserScreenGetSelectedXuid = ::game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedXuid;
constexpr uint32_t kNativeStringRangeDestroy = ::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050;
constexpr uint32_t kNearPlaneBefore = ::game::exe::var::data::nearPlaneBefore;
constexpr uint32_t kNextRepeatTimes = ::game::exe::var::data::nextRepeatTimes;
constexpr uint32_t kNextTip = ::game::exe::var::data::nextTip;
constexpr uint32_t kNoText = ::game::exe::var::data::noText;
constexpr uint32_t kNumberBuffer = ::game::exe::var::data::numberBuffer;
constexpr uint32_t kOnlineEntry = ::game::exe::var::data::onlineEntry;
constexpr uint32_t kOnlineMenu = ::game::exe::var::menus::network;
constexpr uint32_t kOnlineService = ::game::exe::var::networkSession;
constexpr uint32_t kOptionRowIsThere = ::game::exe::var::data::optionRowIsThere;
constexpr uint32_t kOptionsPage = ::game::exe::var::data::optionsPage;
constexpr uint32_t kOptionsScreenConstruct = ::game::exe::fn::menu::OptionsScreen_Construct;
constexpr uint32_t kOrderList = ::game::exe::var::units::spawnManager;
constexpr uint32_t kOrderRecords = ::game::exe::var::data::orderRecords;
constexpr uint32_t kOtherMenuRow = ::game::exe::var::data::otherMenuRow;
constexpr uint32_t kPanelSequenceEntryVtable = ::game::exe::var::rdata::panelSequenceEntryVtable;
constexpr uint32_t kPassName = ::game::exe::var::rdata::passName;
constexpr uint32_t kPauseListListenerVtable = ::game::exe::var::rdata::pauseListListenerVtable;
constexpr uint32_t kPauseWidgetListenerVtable = ::game::exe::var::rdata::pauseWidgetListenerVtable;
constexpr uint32_t kPickCandidateVtable = ::game::exe::vtable::EntityWatcherB;
constexpr uint32_t kPickObserverVtable = ::game::exe::vtable::EntityWatcher;
constexpr uint32_t kPlaneRocketRoundCount = ::game::exe::fn::weapons::BSP_Plane_RocketRoundCount;
constexpr uint32_t kPleaseWait = ::game::exe::var::menu::pleaseWait;
constexpr uint32_t kTypeInfoMade = ::game::exe::var::data::typeInfoMade;
constexpr uint32_t kPoolBaseVtable = ::game::exe::var::scene::poolBase;
constexpr uint32_t kPowerUpManager = ::game::exe::var::modifiers;
constexpr uint32_t kPresenceInstance = ::game::exe::var::data::presenceInstance;
constexpr uint32_t kPressStartScreenOnStorageComplete = ::game::exe::fn::other::BSP_PressStartScreen_OnStorageComplete;
constexpr uint32_t kPriorityLists = ::game::exe::var::menu::priorityLists;
constexpr uint32_t kPriorityName = ::game::exe::var::text::Priority;
constexpr uint32_t kPromptListListenerVtable = ::game::exe::var::rdata::promptListListenerVtable;
constexpr uint32_t kPromptThirdVtable = ::game::exe::var::rdata::promptThirdVtable;
constexpr uint32_t kPromptWidgetListenerVtable = ::game::exe::var::rdata::promptWidgetListenerVtable;
constexpr uint32_t kQueue = ::game::exe::var::data::queue;
constexpr uint32_t kRed = ::game::exe::var::data::red;
constexpr uint32_t kRedMade = ::game::exe::var::data::redMade;
constexpr uint32_t kRefCountedVtable = ::game::exe::vtable::CountedObject;
constexpr uint32_t kRegistry = ::game::exe::var::data::registry;
constexpr uint32_t kRenderDevice = ::game::exe::var::mission::renderer;
constexpr uint32_t kRenderOrderName = ::game::exe::var::rdata::renderOrderName;
constexpr uint32_t kRepeatKey = ::game::exe::var::data::repeatKey;
constexpr uint32_t kRequestsChanged = ::game::exe::var::screens::tableEnd;
constexpr uint32_t kRightEdgeX = ::game::exe::var::data::rightEdgeX;
constexpr uint32_t kRightLimitX = ::game::exe::var::data::rightLimitX;
constexpr uint32_t kRowOfPage1 = ::game::exe::var::data::rowOfPage1;
constexpr uint32_t kRowOfPage2 = ::game::exe::var::data::rowOfPage2;
constexpr uint32_t kRowOfPage3 = ::game::exe::var::data::rowOfPage3;
constexpr uint32_t kRowTexts = ::game::exe::var::data::rowTexts;
constexpr uint32_t kRowTextsE087F0 = ::game::exe::var::data::rowTextsE087F0;
constexpr uint32_t kRowTextsE08830 = ::game::exe::var::data::rowTextsE08830;
constexpr uint32_t kRowUsable = ::game::exe::var::rdata::rowUsable;
constexpr uint32_t kRowUsableCEF784 = ::game::exe::var::rdata::rowUsableCEF784;
constexpr uint32_t kSampleNames = ::game::exe::var::data::sampleNames;
constexpr uint32_t kSavedMission = ::game::exe::var::data::savedMission;
constexpr uint32_t kSavedMode = ::game::exe::var::data::savedMode;
constexpr uint32_t kSavedUserHigh = ::game::exe::var::data::savedUserHigh;
constexpr uint32_t kSavedUserLow = ::game::exe::var::data::savedUserLow;
constexpr uint32_t kSceneOption1 = ::game::exe::var::data::sceneOption1;
constexpr uint32_t kSceneOption2 = ::game::exe::var::data::sceneOption2;
constexpr uint32_t kRootTypeInfo = ::game::exe::var::scene::rootTypeId;
constexpr uint32_t kScreenHeight = ::game::exe::var::menu::screenHeight;
constexpr uint32_t kScreenWidth = ::game::exe::var::menu::cam4ScreenH;
constexpr uint32_t kScreens = ::game::exe::var::screens::table;
constexpr uint32_t kSecondUnitTable = ::game::exe::var::data::secondUnitTable;
constexpr uint32_t kSelectedCampaign = ::game::exe::var::data::selectedCampaign;
constexpr uint32_t kSelectedMission = ::game::exe::var::data::selectedMission;
constexpr uint32_t kSelectedXuid = ::game::exe::fn::menu::selectedXuid;
constexpr uint32_t kSeparator = ::game::exe::var::strings::dot;
constexpr uint32_t kSessionPictures = ::game::exe::var::data::sessionPictures;
constexpr uint32_t kSettings = ::game::exe::var::settingsObject;
constexpr uint32_t kShowFriendRequest = ::game::exe::fn::menu::showFriendRequest;
constexpr uint32_t kShowLeadMarkers = ::game::exe::var::data::showLeadMarkers;
constexpr uint32_t kShownSession = ::game::exe::var::data::shownSession;
constexpr uint32_t kSideFrameFlag = ::game::exe::var::data::sideFrameFlag;
constexpr uint32_t kSimpleColorFormat = ::game::exe::var::text::SimpleColor_mvfm;
constexpr uint32_t kSingletonBaseVtable = ::game::exe::vtable::NoTable;
constexpr uint32_t kSlotListGrow = ::game::exe::fn::other::slotListGrow;
constexpr uint32_t kSlots = ::game::exe::var::ai::slots;
constexpr uint32_t kSlotsChanged = ::game::exe::var::ai::slotsChanged;
constexpr uint32_t kSoundClass = ::game::exe::var::data::soundClass;
constexpr uint32_t kSoundManager = ::game::exe::var::mission::sounds;
constexpr uint32_t kSoundSamples = ::game::exe::var::data::soundSamples;
constexpr uint32_t kStageShares = ::game::exe::var::data::stageShares;
constexpr uint32_t kStateTexts = ::game::exe::var::data::stateTexts;
constexpr uint32_t kUnitLibrarySceneVtable = ::game::exe::var::rdata::unitLibrarySceneVtable;
constexpr uint32_t kUnitLibrarySecondListenerVtable = ::game::exe::var::rdata::unitLibrarySecondListenerVtable;
constexpr uint32_t kUnitLibraryVtable = ::game::exe::var::rdata::unitLibraryVtable;
constexpr uint32_t kUnitLibraryWidgetListenerVtable = ::game::exe::var::rdata::unitLibraryWidgetListenerVtable;
constexpr uint32_t kStorage = ::game::exe::var::mission::storage;
constexpr uint32_t kStorageOperationEmptyContinuation = ::game::exe::fn::session::nothingToDo;
constexpr uint32_t kStreamedDialogs = ::game::exe::var::mission::dialogs;
constexpr uint32_t kStringScalarTreeEraseRangeN1C = ::game::exe::fn::stl::stringScalarTreeEraseRangeN1C;
constexpr uint32_t kSubtitlesOn = ::game::exe::var::data::subtitlesOn;
constexpr uint32_t kTacticalLibraryScreenVtable = ::game::exe::vtable::ListListener;
constexpr uint32_t kTacticalLibraryScreenVtableCEB97C = ::game::exe::var::rdata::tacticalLibraryScreenVtableCEB97C;
constexpr uint32_t kTacticalLibraryScreenVtableCEB99C = ::game::exe::var::rdata::tacticalLibraryScreenVtableCEB99C;
constexpr uint32_t kTacticalLibraryScreenVtableCEB9B4 = ::game::exe::var::rdata::tacticalLibraryScreenVtableCEB9B4;
constexpr uint32_t kTacticalLibraryStopMovie = ::game::exe::fn::menu::TacticalLibrary_StopMovie;
constexpr uint32_t kTextCursorOff = ::game::exe::var::data::textCursorOff;
constexpr uint32_t kTextSpaceBar = ::game::exe::var::strings::bar;
constexpr uint32_t kTextTwoExclamationMarks = ::game::exe::var::rdata::textTwoExclamationMarks;
constexpr uint32_t kTitles = ::game::exe::var::data::titles;
constexpr uint32_t kTmplRec2CDestroyRange = ::game::exe::fn::other::TMPL_Rec2C_DestroyRange_005052b0;
constexpr uint32_t kTrueText = ::game::exe::var::data::trueText;
constexpr uint32_t kTypes = ::game::exe::var::data::types;
constexpr uint32_t kUnitCountRemainingOrdnanceRounds = ::game::exe::fn::other::BSP_Unit_CountRemainingOrdnanceRounds;
constexpr uint32_t kUnitListGrow = ::game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount;
constexpr uint32_t kUnitTorpedoStockTotal = ::game::exe::fn::weapons::BSP_Unit_TorpedoStockTotal;
constexpr uint32_t kUserSoundNames = ::game::exe::var::data::userSoundNames;
constexpr uint32_t kUsers = ::game::exe::var::users;
constexpr uint32_t kValueListGrow = ::game::exe::fn::other::valueListGrow;
constexpr uint32_t kVertical = ::game::exe::var::data::vertical;
constexpr uint32_t kVerticalScrollbar = ::game::exe::var::text::Vertical_Scrollbar;
constexpr uint32_t kVerticalSync = ::game::exe::var::data::verticalSync;
constexpr uint32_t kVideoPageHelp = ::game::exe::var::data::videoPageHelp;
constexpr uint32_t kWaterQuality = ::game::exe::var::data::waterQuality;
constexpr uint32_t kWaterRenderer = ::game::exe::var::data::waterRenderer;
constexpr uint32_t kWhite = ::game::exe::var::data::white;
constexpr uint32_t kWhiteMade = ::game::exe::var::data::whiteMade;
constexpr uint32_t kXenonSystemManagerGetActiveXuid = ::game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid;
constexpr uint32_t kXenonSystemManagerGetOnlineXuid = ::game::exe::fn::network::XenonSystemManager_GetOnlineXuid;
constexpr uint32_t kShowGamerCard = ::game::exe::fn::network::showGamerCard;

// functions the game's library calls back
constexpr uint32_t kDestroyVector = ::game::exe::fn::other::destroyVector;
constexpr uint32_t kDestroyPromptSlot = ::game::exe::fn::hud::BSP_MenuPromptRecord_Destroy;
constexpr uint32_t kDestroyStringVector = ::game::exe::fn::other::BSP_NativeStringVector_DestroyStorage;
constexpr uint32_t kConstructSoundSample = ::game::exe::fn::other::BSP_PointerSlot_ConstructNull_004ba0d0;
constexpr uint32_t kDestroySoundSample = ::game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr uint32_t kConstructPlayingSound = ::game::exe::fn::other::BSP_PointerSlot_ConstructNull_0054d440;
constexpr uint32_t kDestroyPlayingSound = ::game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
constexpr uint32_t kDestroyString = ::game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr uint32_t kLoadingScreenWorkerTick = ::game::exe::fn::menu::LoadingScreen_WorkerTick;

// ---- functions
template <class... A> inline void addOnes(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_43DCA0)>(self, a...); }
template <class... A> inline void aiClearTree00F8A744(A... a) { return cdecl_<void, int(::game::exe::fn::ai::BSP_Ai_ClearTree00F8A744)>(a...); }
template <class... A> inline movcam_listbox::AiController* aiControllerConstruct(const void* self, A... a) { return thiscall<movcam_listbox::AiController*, int(::game::exe::fn::ai::AiController_Construct)>(self, a...); }
template <class... A> inline float airFieldHealthFraction(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::planes::BSP_AirField_HealthFraction)>(self, a...); }
template <class R, class... A> inline R allocate(A... a) { return cdecl_<R, int(::game::exe::fn::crt::newMemory)>(a...); }
template <class R, class... A> inline R allocateArray(A... a) { return cdecl_<R, int(::game::exe::fn::memory::takeBytes)>(a...); }
template <class... A> inline pause_options::OptionRow* allocateOptionRows(const void* first, Word second, A... a) { return fastcall<pause_options::OptionRow*, int(::game::exe::fn::menu::function_5EF810)>(first, second, a...); }
template <class... A> inline void ambientLightSetAmbient(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_AmbientLight_SetAmbient)>(self, a...); }
template <class... A> inline void ambientLightSetCubeFace(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_AmbientLight_SetCubeFace)>(self, a...); }
template <class... A> inline void assignOptionRows(A... a) { return cdecl_<void, int(::game::exe::fn::menu::function_5F1A90)>(a...); }
template <class... A> inline void assignScreenList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::screenList::assign)>(self, a...); }
template <class R, class... A> inline R autoTestStep(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::autoTest::step)>(self, a...); }
template <class... A> inline bool awardHintIsActive(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_AwardHint_IsActive)>(self, a...); }
template <class... A> inline void awardIndexListDestroyActualStorage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_AwardIndexList_DestroyActualStorage)>(self, a...); }
template <class... A> inline const NativeString* awardTableFindRecord(const void* self, A... a) { return thiscall<const NativeString*, int(::game::exe::fn::mission::findAward)>(self, a...); }
template <class R, class... A> inline R awardTrackerCopyActiveHintName(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::awardTracker::copyActiveHintName)>(self, a...); }
template <class... A> inline void awardTrackerDrainHintDeque(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_AwardTracker_DrainHintDeque)>(self, a...); }
template <class... A> inline const library_hints::HintDefinitionIterator* awardTrackerFindHintDefinition(const void* self, A... a) { return thiscall<const library_hints::HintDefinitionIterator*, int(::game::exe::fn::app::BSP_AwardTracker_FindHintDefinition)>(self, a...); }
template <class... A> inline void awardTrackerFinishActiveHint(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_AwardTracker_FinishActiveHint)>(self, a...); }
template <class R, class... A> inline R awardTrackerGetSingleton(A... a) { return cdecl_<R, int(::game::exe::fn::hud::awards)>(a...); }
template <class... A> inline bool awardTrackerHasHintBeenShown(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::awardTracker::hasHintBeenShown)>(self, a...); }
template <class... A> inline bool awardTrackerIsActiveHintBlocking(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::awardTracker::isActiveHintBlocking)>(self, a...); }
template <class... A> inline bool awardTrackerStoredHintListContains(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_AwardTracker_StoredHintListContains)>(self, a...); }
template <class... A> inline void awardTrackerStoredHintListPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_AwardTracker_StoredHintList_PushBack)>(self, a...); }
template <class... A> inline void awardTrackerTriggerHint(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::awardTracker::triggerHint)>(self, a...); }
template <class... A> inline void briefingMissionDataDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::BriefingMissionData_Destroy)>(self, a...); }
template <class... A> inline Ptr32<GuiWidget>* briefingPageMapIndex(const void* self, A... a) { return thiscall<Ptr32<GuiWidget>*, int(::game::exe::fn::other::STL_BriefingPageMap_Index_0051cc90)>(self, a...); }
template <class... A> inline void callbackOwnerDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::observer::end)>(self, a...); }
template <class... A> inline const void* cameraGetViewMatrix(const void* self, A... a) { return thiscall<const void*, int(::game::exe::fn::cameraInput::viewOfCamera)>(self, a...); }
template <class... A> inline const hud_frame::Viewport* cameraGetViewport(const void* self, A... a) { return thiscall<const hud_frame::Viewport*, int(::game::exe::fn::render::viewport)>(self, a...); }
template <class... A> inline void cameraMoverConstructBase(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera::BSP_CameraMover_ConstructBase)>(self, a...); }
template <class... A> inline bool cameraMoverTurnTowardAngles(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::camera::BSP_CameraMover_TurnTowardAngles)>(self, a...); }
template <class... A> inline uint8_t cameraPickWorldPointOnHorizontalPlane(const void* first, Word second, A... a) { return fastcall<uint8_t, int(::game::exe::fn::planes::Camera_PickWorldPointOnHorizontalPlane)>(first, second, a...); }
template <class R, class... A> inline R cameraProjectWorldToScreen(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen)>(first, second, a...); }
template <class... A> inline const movcam_listbox::CameraRef* cameraRefConstructPoint(const void* self, A... a) { return thiscall<const movcam_listbox::CameraRef*, int(::game::exe::fn::camera::BSP_CameraRef_ConstructPoint)>(self, a...); }
template <class... A> inline const Vec3* cameraRefResolve(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::camera::BSP_CameraRef_Resolve)>(self, a...); }
template <class... A> inline void cameraSetClearFlags(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::clearFlags)>(self, a...); }
template <class... A> inline void cameraSetGuiOrthoProjection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera::BSP_Camera_SetGuiOrthoProjection)>(self, a...); }
template <class... A> inline void cameraSetNearPlane(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera::setValue1D4)>(self, a...); }
template <class... A> inline void cameraSetRenderModeAndMask(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_Camera_SetRenderModeAndMask)>(self, a...); }
template <class... A> inline void cameraSetViewMatrix(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::setView)>(self, a...); }
template <class... A> inline void candidatesPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_525ED0)>(self, a...); }
template <class... A> inline void characterStringAssignCString(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_CharacterString_AssignCString)>(self, a...); }
template <class... A> inline void characterStringAssignCounted(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_CharacterString_AssignCounted)>(self, a...); }
template <class... A> inline void cheatMenuScreenDestroyMembers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::cheatMenuScreen::destroyMembers)>(self, a...); }
template <class... A> inline void checkedDwordVectorEraseRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0)>(self, a...); }
template <class... A> inline void checkedNativeStringVectorAppend(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540)>(self, a...); }
template <class... A> inline void checkedNativeStringVectorEraseRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f)>(self, a...); }
template <class... A> inline void childListInsert(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::fn_A9D6C0)>(self, a...); }
template <class... A> inline const support_rings::LoadoutRecord* classLoadoutRecord(const void* self, A... a) { return thiscall<const support_rings::LoadoutRecord*, int(::game::exe::fn::rack::loadoutOf)>(self, a...); }
template <class... A> inline void clearMarkedUnits(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::AI::fn_63BCD0)>(self, a...); }
template <class... A> inline void clearMarkerList258(const void* self, A... a) { return thiscall<void, 0x613DF0>(self, a...); }
template <class... A> inline void clearSessionResult(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::function_A44840)>(self, a...); }
template <class... A> inline void closeMissionMapObject(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_5822A0)>(self, a...); }
template <class... A> inline void collectChildren(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::gui::addPage)>(self, a...); }
template <class... A> inline void colorLinearizeRgbGamma22(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_Color_LinearizeRgbGamma22)>(self, a...); }
template <class... A> inline void commandRegistryCollectByCategory(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::mission::CommandRegistry_CollectByCategory)>(first, second, a...); }
template <class... A> inline void constructElements(A... a) { return stdcall_<void, int(::game::exe::fn::other::fn_BF7CD1)>(a...); }
template <class... A> inline int32_t controlBindingScreenSliderValueFromRow(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::controlBindingScreen::sliderValueFromRow)>(self, a...); }
template <class R, class... A> inline R controlledTarget(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::ai::BSP_ControlledTarget)>(self, a...); }
template <class... A> inline void copyConstructElements(A... a) { return stdcall_<void, int(::game::exe::fn::ocean::vector_copy_constructor_iterator)>(a...); }
template <class... A> inline void copyIconStates(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::function_AB58F0)>(self, a...); }
template <class R, class... A> inline R copyOptionRowsBehind(const void* self, A... a) { return thiscall<R, 0x5F5FD0>(self, a...); }
template <class... A> inline pause_options::OptionRow* copyOptionRowsToRaw(const void* first, Word second, A... a) { return fastcall<pause_options::OptionRow*, 0x5F3AA0>(first, second, a...); }
template <class R, class... A> inline R copyPages(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::fn_4D35D0)>(self, a...); }
template <class... A> inline void copySample(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::fn_457FF0)>(self, a...); }
template <class... A> inline int32_t copyTextChecked(A... a) { return cdecl_<int32_t, int(::game::exe::fn::other::fn_BF93A4)>(a...); }
template <class... A> inline uint32_t countInRange(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::menu::fn_519D50)>(self, a...); }
template <class... A> inline void creditsScreenPushWidget(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_CreditsScreen_PushWidget)>(self, a...); }
template <class... A> inline void curveAddPoint(const void* self, A... a) { return thiscall<void, 0xAC2DC0>(self, a...); }
template <class... A> inline void d3D9RendererChangePresentationMode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_D3D9Renderer_ChangePresentationMode)>(self, a...); }
template <class... A> inline float damageAmountA(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::shared::fn_939F70)>(self, a...); }
template <class... A> inline float damageAmountB(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::shared::fn_939F80)>(self, a...); }
template <class... A> inline float damageCostA(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::menu::fn_939FC0)>(self, a...); }
template <class... A> inline float damageCostB(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::menu::fn_939FB0)>(self, a...); }
template <class... A> inline void debugTextListClear(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_DebugTextList_Clear)>(self, a...); }
template <class... A> inline void debugTextListDeleteRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_DebugTextList_DeleteRows)>(self, a...); }
template <class... A> inline void debugTextListDestroyRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_DebugTextList_DestroyRows)>(self, a...); }
template <class... A> inline void debugTextListDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::DebugTextList_Destruct)>(self, a...); }
template <class... A> inline void debugTextListNextEnabled(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::DebugTextList_NextEnabled)>(self, a...); }
template <class... A> inline void debugTextListPreviousEnabled(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::DebugTextList_PreviousEnabled)>(self, a...); }
template <class... A> inline void debugTextListRender(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_DebugTextList_Render)>(self, a...); }
template <class... A> inline void dequeNativeStringPopFront(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::STL_Deque_NativeString_PopFront)>(self, a...); }
template <class... A> inline void destroyElements(A... a) { return stdcall_<void, int(::game::exe::fn::other::fn_BF7C6E)>(a...); }
template <class... A> inline void destroyIconStates(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::function_AB5850)>(self, a...); }
template <class... A> inline void destroyOptionRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::function_5F5B30)>(self, a...); }
template <class... A> inline void destroyOverlays(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::other::STL_inst_00aaf120)>(first, second, a...); }
template <class... A> inline void destroySubtitles(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::other::STL_inst_00aaf0e0)>(first, second, a...); }
template <class... A> inline const support_rings::DeviceClass* deviceClassResolveAndActivate(const void* first, Word second, A... a) { return fastcall<const support_rings::DeviceClass*, int(::game::exe::fn::gun::loadedClass)>(first, second, a...); }
template <class... A> inline uint32_t deviceOutput(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::fn_B0D0D0)>(self, a...); }
template <class R, class... A> inline R directionalLightCreateShadowOwner(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::render::BSP_DirectionalLight_CreateShadowOwner)>(first, second, a...); }
template <class... A> inline void directionalLightSetShadowOwner(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_DirectionalLight_SetShadowOwner)>(self, a...); }
template <class... A> inline void drawSectionRebuildVertexLayout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::rebuildLayout)>(self, a...); }
template <class... A> inline const NativeString* effectGetName(const void* self, A... a) { return thiscall<const NativeString*, int(::game::exe::fn::render::effectName)>(self, a...); }
template <class R, class... A> inline R entityAncestor(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::entity::ancestor)>(self, a...); }
template <class... A> inline void entityInheritRaceAndActivate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::physics::wakeThing)>(self, a...); }
template <class... A> inline bool entityIsBelowAltitudeThird(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::entity::isBelowAltitudeThird)>(self, a...); }
template <class... A> inline void entityPlaceAndCommit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::entity::enterScene)>(self, a...); }
template <class... A> inline const Vec3* entityPoseGetWorldPositionRefreshed(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::entity::worldPosition)>(self, a...); }
template <class... A> inline void entityPoseRefreshWorld(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::entity::refreshWorld)>(self, a...); }
template <class R, class... A> inline R entityRegistryFindByName(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_EntityRegistryFindByName)>(self, a...); }
template <class... A> inline const Vec3* entityTrackEvalPosition(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::other::BSP_EntityTrack_EvalPosition)>(self, a...); }
template <class... A> inline void entityTrackFindSampleBefore(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::EntityTrack_FindSampleBefore)>(self, a...); }
template <class... A> inline float entityTrackLastSampleTime(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::other::BSP_EntityTrack_LastSampleTime)>(self, a...); }
template <class... A> inline void eraseBriefingPages(const void* self, A... a) { return thiscall<void, 0x51CA90>(self, a...); }
template <class... A> inline void eraseIcon(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_537F20)>(self, a...); }
template <class... A> inline void eraseMinimapIcon(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_5BF810)>(self, a...); }
template <class... A> inline void erasePowerUpIcons(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_5A0B20)>(self, a...); }
template <class... A> inline void eraseProperties(const void* self, A... a) { return thiscall<void, 0x8F6D50>(self, a...); }
template <class... A> inline void eraseUnitMarker(const void* self, A... a) { return thiscall<void, 0x662750>(self, a...); }
template <class... A> inline void errorContextMapIteratorAdvance(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_ErrorContextMapIterator_Advance)>(self, a...); }
template <class... A> inline frame_font_scanner::ContextNode* errorContextMapMaximum(const void* self, A... a) { return thiscall<frame_font_scanner::ContextNode*, int(::game::exe::fn::hud::BSP_ErrorContextMap_Maximum)>(self, a...); }
template <class... A> inline frame_font_scanner::ContextNode* errorContextMapMinimum(const void* self, A... a) { return thiscall<frame_font_scanner::ContextNode*, int(::game::exe::fn::hud::BSP_ErrorContextMap_Minimum)>(self, a...); }
template <class... A> inline void errorContextMapRotateLeft(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_ErrorContextMap_RotateLeft)>(self, a...); }
template <class... A> inline void errorContextMapRotateRight(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_ErrorContextMap_RotateRight)>(self, a...); }
template <class... A> inline void fileBlockConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_FileBlock_Construct)>(self, a...); }
template <class... A> inline void fileBlockDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_FileBlock_Destroy)>(self, a...); }
template <class... A> inline void fileBlockScopeConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_FileBlockScope_Construct)>(self, a...); }
template <class R, class... A> inline R fileStoreFactoryGetOrCreate(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::fileStore)>(self, a...); }
template <class R, class... A> inline R fileStoreFactoryGetSingleton(A... a) { return cdecl_<R, int(::game::exe::fn::menu::files)>(a...); }
template <class... A> inline uint8_t fileStoreRequestFile(const void* self, A... a) { return thiscall<uint8_t, int(::game::exe::fn::files::BSP_FileStore_RequestFile)>(self, a...); }
template <class... A> inline pause_options::OptionRow* fillRawOptionRows(const void* self, A... a) { return thiscall<pause_options::OptionRow*, int(::game::exe::fn::menu::function_5F5AF0)>(self, a...); }
template <class... A> inline void findIcon(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::fn_5A1800)>(self, a...); }
template <class... A> inline const Vec3* float3LerpRounded(const void* first, Word second, A... a) { return fastcall<const Vec3*, int(::game::exe::fn::other::BSP_Float3_LerpRounded)>(first, second, a...); }
template <class... A> inline void floatArrayResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::floatArray::resize)>(self, a...); }
template <class... A> inline float floatClampByPointer(const void* first, Word second, A... a) { return fastcall<float, int(::game::exe::fn::other::BSP_Float_ClampByPointer)>(first, second, a...); }
template <class... A> inline void fontDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_Font_Destroy)>(self, a...); }
template <class... A> inline void* fontRegistryConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::menu::FontRegistry_Construct)>(self, a...); }
template <class R, class... A> inline R fontSelectGlyph(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::glyph)>(self, a...); }
template <class... A> inline void formatString256(A... a) { return cdecl_<void, int(::game::exe::fn::other::BSP_FormatString256)>(a...); }
template <class... A> inline void formatString512(A... a) { return cdecl_<void, int(::game::exe::fn::other::BSP_FormatString512)>(a...); }
template <class... A> inline uint32_t formationSize(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::mission::function_644270)>(self, a...); }
template <class R, class... A> inline R formationUnitAt(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::fn_644290)>(self, a...); }
template <class... A> inline void freeArray(A... a) { return cdecl_<void, int(::game::exe::fn::crt::free)>(a...); }
template <class... A> inline void freeMarkedUnitsSubtree(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_5356E0)>(self, a...); }
template <class... A> inline void freeMarkerMapSubtree(const void* self, A... a) { return thiscall<void, 0x659810>(self, a...); }
template <class... A> inline void freeMinimapMarkerSubtree(const void* self, A... a) { return thiscall<void, 0x5BDC20>(self, a...); }
template <class... A> inline void freeObject(A... a) { return cdecl_<void, int(::game::exe::fn::ship::deleteSlot)>(a...); }
template <class... A> inline void freeRowNames(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_5FE9E0)>(self, a...); }
template <class... A> inline void freeTextEntries(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_58AA60)>(self, a...); }
template <class... A> inline bool frontEndActionEdgeOrRepeat(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::input::actionRepeats)>(self, a...); }
template <class... A> inline void* frontEndFrameGetOrCreate(A... a) { return cdecl_<void*, int(::game::exe::fn::menu::frameOwner)>(a...); }
template <class... A> inline void frontEndFrameSelect(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::app::BSP_FrontEndFrame_Select)>(first, second, a...); }
template <class... A> inline void frontEndFrameSelectLayoutSet(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_FrontEndFrame_SelectLayoutSet)>(self, a...); }
template <class... A> inline void frontEndFrameSetFlag(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_FrontEndFrame_SetFlag)>(self, a...); }
template <class... A> inline void frontEndFrameSetSelection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_FrontEndFrame_SetSelection)>(self, a...); }
template <class... A> inline void frontEndManagerActivate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::activateManager)>(self, a...); }
template <class... A> inline uint32_t frontEndManagerApplyInterfaceRequest(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::BSP_FrontEndManager_ApplyInterfaceRequest)>(self, a...); }
template <class... A> inline void frontEndManagerPushInterfaceRequest(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::screen::open)>(self, a...); }
template <class... A> inline void frontEndPromptFocusLastNavigation(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::frontEndPrompt::focusLastNavigation)>(self, a...); }
template <class... A> inline void frontEndScreenCollectVisiblePages(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_FrontEndScreen_CollectVisiblePages_005329c0)>(self, a...); }
template <class... A> inline void frontEndScreenCommitVisibility(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::screen::commitVisibility)>(self, a...); }
template <class... A> inline void frontEndScreenConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_FrontEndScreen_Construct)>(self, a...); }
template <class... A> inline void frontEndScreenDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::weaponGroups::endScreen)>(self, a...); }
template <class... A> inline void frontEndScreenRegister(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::weaponGroups::beginScreen)>(self, a...); }
template <class... A> inline void frontEndScreensRecomputeRequests(A... a) { return cdecl_<void, int(::game::exe::fn::frontEndScreens::recomputeRequests)>(a...); }
template <class... A> inline bool gGameNearWorldEdge(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_GGame_NearWorldEdge)>(self, a...); }
template <class... A> inline void gameAcceptPendingInvite(A... a) { return cdecl_<void, int(::game::exe::fn::other::BSP_Game_AcceptPendingInvite)>(a...); }
template <class... A> inline void gameBeginLeaderboardRead(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::Game_BeginLeaderboardRead)>(self, a...); }
template <class... A> inline void gameEnterMissionState(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_Game_EnterMissionState)>(self, a...); }
template <class... A> inline void gameEntityUnlinkFromParentList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::entity::leaveWorld)>(self, a...); }
template <class R, class... A> inline R gameGetControlledVehicle(A... a) { return cdecl_<R, int(::game::exe::fn::hud::playerUnit)>(a...); }
template <class R, class... A> inline R gameGetEffectiveGameMode(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::session::gameMode)>(self, a...); }
template <class... A> inline uint32_t gameGetMissionCampaignKind(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::script::BSP_Game_GetMissionCampaignKind)>(self, a...); }
template <class... A> inline const void* gameOptions(A... a) { return cdecl_<const void*, int(::game::exe::fn::menu::soundAnswerCall2)>(a...); }
template <class... A> inline void gameRaiseMultiplayerMenu(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_Game_RaiseMultiplayerMenu)>(self, a...); }
template <class... A> inline void gameRequestReturnToTitle(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_Game_RequestReturnToTitle)>(self, a...); }
template <class... A> inline void gameRequestState(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::requestState)>(self, a...); }
template <class... A> inline void gameSetCameraMover(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera::BSP_Game_SetCameraMover)>(self, a...); }
template <class... A> inline void gameSetCinematicMode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::session::setCinematic)>(self, a...); }
template <class... A> inline void gameSetControlledUnit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::planes::setControlledUnit)>(self, a...); }
template <class... A> inline void gameSetGuiLayersVisible(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_Game_SetGuiLayersVisible)>(self, a...); }
template <class... A> inline void gameSetHintPause(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::game::setHintPause)>(self, a...); }
template <class... A> inline void* gameSettingsGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::settings::get)>(a...); }
template <class... A> inline float gameplayModifiersPowerupMultiplier(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::sea::scatterModifier)>(self, a...); }
template <class... A> inline uint32_t generatedModelGetCurrentType(A... a) { return cdecl_<uint32_t, int(::game::exe::fn::render::modelType)>(a...); }
template <class R, class... A> inline R generatedModelGetGeometry(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::effects::geometry)>(self, a...); }
template <class... A> inline uint32_t generatedModelHasGeometry(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::menu::hasGeometry)>(self, a...); }
template <class... A> inline void generatedModelSetGeometry(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::setMesh)>(self, a...); }
template <class... A> inline float geometryAsinClamped(A... a) { return stdcall_<float, int(::game::exe::fn::other::BSP_Geometry_AsinClamped)>(a...); }
template <class R, class... A> inline R geometryGetVertexStream(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::effects::vertexStream)>(self, a...); }
template <class... A> inline void geometryNormalizeVectorWithFloor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::math::normalize)>(self, a...); }
template <class... A> inline void geometrySetIndexStream(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::setNumbers)>(self, a...); }
template <class... A> inline void geometrySetVertexStream(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::setCorners)>(self, a...); }
template <class R, class... A> inline R globalConfigGetSingleton(A... a) { return cdecl_<R, int(::game::exe::fn::score::settings)>(a...); }
template <class... A> inline frame_font_scanner::GlyphEntry* glyphIteratorValue(const void* self, A... a) { return thiscall<frame_font_scanner::GlyphEntry*, int(::game::exe::fn::script::function_AD3E70)>(self, a...); }
template <class... A> inline void gridColumnVectorCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::STL_GridColumnVector_CopyConstruct)>(self, a...); }
template <class... A> inline tactical_library::ClassGroup* groupAtIndex(const void* self, A... a) { return thiscall<tactical_library::ClassGroup*, int(::game::exe::fn::menu::fn_4F9360)>(self, a...); }
template <class... A> inline void* groupConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_Group_Construct)>(self, a...); }
template <class... A> inline void* groupPoolAllocateStaticRawSlot(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_GroupPool_AllocateStaticRawSlot)>(self, a...); }
template <class R, class... A> inline R guiAlphaTimedEntryConstruct(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_GuiAlphaTimedEntry_Construct)>(self, a...); }
template <class... A> inline widget_icon_text::GuiButton* guiButtonPoolAllocate(const void* self, A... a) { return thiscall<widget_icon_text::GuiButton*, int(::game::exe::fn::hud::BSP_GuiButtonPool_Allocate)>(self, a...); }
template <class R, class... A> inline R guiButtonPoolInitBlock(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_GuiButtonPool_InitBlock)>(self, a...); }
template <class... A> inline void guiCurveSetTexture(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_GuiCurve_SetTexture)>(self, a...); }
template <class... A> inline void guiElementApplyHighlightPulse(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse)>(first, second, a...); }
template <class... A> inline void guiElementCollectDescendants(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::BSP_GuiElement_CollectDescendants)>(first, second, a...); }
template <class... A> inline void guiFrameBoxConstructedHook(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiFrameBox_ConstructedHook)>(self, a...); }
template <class... A> inline void* guiFrameBoxPoolInitBlock(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::hud::BSP_GuiFrameBoxPool_InitBlock)>(self, a...); }
template <class... A> inline void guiFrameBoxSetIconExtent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiFrameBox_SetIconExtent)>(self, a...); }
template <class... A> inline void guiGetAspectExtent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::shapeOf)>(self, a...); }
template <class R, class... A> inline R guiIconAddState(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_GuiIcon_AddState)>(self, a...); }
template <class... A> inline void* guiIconAllocatePoolBlock(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::hud::BSP_GuiIcon_AllocatePoolBlock)>(self, a...); }
template <class... A> inline void* guiIconCopyConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::menu::copyIcon)>(self, a...); }
template <class... A> inline void guiIconDelayedLoadsCancelOwner(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiIconDelayedLoads_CancelOwner)>(self, a...); }
template <class... A> inline widget_icon_text::DelayedLoads* guiIconDelayedLoadsGetSingleton(A... a) { return cdecl_<widget_icon_text::DelayedLoads*, int(::game::exe::fn::guiIconDelayedLoads::getSingleton)>(a...); }
template <class... A> inline void guiIconDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::destroyIcon)>(self, a...); }
template <class... A> inline const Vec2* guiIconNativeSizeFromTexture(const void* first, Word second, A... a) { return fastcall<const Vec2*, int(::game::exe::fn::render::BSP_GuiIcon_NativeSizeFromTexture)>(first, second, a...); }
template <class... A> inline void guiIconPoolFree(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiIconPool_Free)>(self, a...); }
template <class... A> inline uint8_t guiIconPrefersBilinearFilter(const void* self, A... a) { return thiscall<uint8_t, int(::game::exe::fn::guiIcon::prefersBilinearFilter)>(self, a...); }
template <class... A> inline uint8_t guiIconStateDiffersFromNativeSize(const void* self, A... a) { return thiscall<uint8_t, int(::game::exe::fn::hud::BSP_GuiIconState_DiffersFromNativeSize)>(self, a...); }
template <class... A> inline void guiIconStateSetDelayedPlaceholder(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiIconState_SetDelayedPlaceholder)>(self, a...); }
template <class... A> inline void guiIconStateSetResolvedUV(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiIconState_SetResolvedUV)>(self, a...); }
template <class... A> inline void guiLayerAcquireCameraStore(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiLayer_AcquireCameraStore)>(self, a...); }
template <class... A> inline void* guiLayerAllocateInstance(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::hud::BSP_GuiLayer_AllocateInstance)>(self, a...); }
template <class... A> inline void* guiLayerConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::hud::BSP_GuiLayer_Construct)>(self, a...); }
template <class... A> inline GuiWidget* guiLayerConstructFromScript(const void* self, A... a) { return thiscall<GuiWidget*, int(::game::exe::fn::script::BSP_GuiLayer_ConstructFromScript)>(self, a...); }
template <class... A> inline void* guiLayerCopyConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::hud::BSP_GuiLayer_CopyConstruct)>(self, a...); }
template <class... A> inline GuiWidget* guiLayoutCreateWidgetOfType(const void* first, Word second, A... a) { return fastcall<GuiWidget*, int(::game::exe::fn::guiLayout::createWidgetOfType)>(first, second, a...); }
template <class... A> inline void guiLineEnsureCapacity(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiLine::ensureCapacity)>(self, a...); }
template <class... A> inline WidgetListNode* guiListAllocateSentinel(const void* self, A... a) { return thiscall<WidgetListNode*, int(::game::exe::fn::hud::BSP_GuiList_AllocateSentinel)>(self, a...); }
template <class... A> inline void guiListboxClearItems(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_ClearItems)>(self, a...); }
template <class... A> inline void guiListboxClearOtherTwo(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::BSP_GuiListbox_ClearOtherTwo)>(first, second, a...); }
template <class... A> inline void guiListboxClearRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_ClearRows)>(self, a...); }
template <class... A> inline void guiListboxEnablePaging(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_EnablePaging)>(self, a...); }
template <class R, class... A> inline R guiListboxGetSelectedData(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::listbox::rowData)>(self, a...); }
template <class... A> inline int32_t guiListboxGetSelectedIndex(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::listbox::selectedRow)>(self, a...); }
template <class... A> inline void guiListboxInsertRow(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiListbox::insertRow)>(self, a...); }
template <class... A> inline void guiListboxRebuildPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_RebuildPage)>(self, a...); }
template <class... A> inline void guiListboxResetHighlight(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_GuiListbox_ResetHighlight)>(self, a...); }
template <class... A> inline void guiListboxScrollBy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_ScrollBy)>(self, a...); }
template <class... A> inline void guiListboxSelectIndex(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::listbox::selectRow)>(self, a...); }
template <class... A> inline void guiListboxSelectIndexSilently(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_SelectIndexSilently)>(self, a...); }
template <class... A> inline void guiListboxSelectRow(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_SelectRow)>(self, a...); }
template <class... A> inline void guiListboxSetListener(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiListbox_SetListener)>(self, a...); }
template <class... A> inline void guiManagerAdoptHoistedWidget(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiManager_AdoptHoistedWidget)>(self, a...); }
template <class... A> inline GuiWidget* guiManagerFindPageByName(const void* self, A... a) { return thiscall<GuiWidget*, int(::game::exe::fn::hud::BSP_GuiManager_FindPageByName)>(self, a...); }
template <class R, class... A> inline R guiManagerGetOrCreate(A... a) { return cdecl_<R, int(::game::exe::fn::gui::managerOf)>(a...); }
template <class... A> inline void guiManagerHitTestPointer(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiManager_HitTestPointer)>(self, a...); }
template <class R, class... A> inline R guiManagerLoadPage(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::weaponGroups::loadPage)>(self, a...); }
template <class... A> inline void guiManagerRegisterPageByPriority(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiManager_RegisterPageByPriority)>(self, a...); }
template <class... A> inline void guiManagerRemoveAndDestroyPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::gui::removePage)>(self, a...); }
template <class... A> inline void guiManagerResetScreens(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiManager::resetScreens)>(self, a...); }
template <class... A> inline void guiManagerSetEnabled(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiManager::setEnabled)>(self, a...); }
template <class... A> inline void guiManagerUpdate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiManager_Update)>(self, a...); }
template <class... A> inline void guiManagerUpdatePageList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiManager_UpdatePageList)>(self, a...); }
template <class... A> inline void guiManagerUpdatePointer(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiManager_UpdatePointer)>(self, a...); }
template <class... A> inline void guiNamedValueArrayPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiNamedValueArray_PushBack)>(self, a...); }
template <class... A> inline void guiNamedValueArrayResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::GuiNamedValueArray_Resize)>(self, a...); }
template <class... A> inline void guiNamedWidgetEntryCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera_and_input::GuiNamedWidgetEntry_CopyConstruct)>(self, a...); }
template <class... A> inline void guiRectDrawOutline(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::menu::GuiRect_DrawOutline)>(first, second, a...); }
template <class... A> inline void guiResetRenderCommandQueue(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::gui::resetRenderCommandQueue)>(self, a...); }
template <class R, class... A> inline R guiResolveTextureAndAtlasUV(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::gui::textureOf)>(self, a...); }
template <class... A> inline bool guiScreenHasLiveEntries(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::BSP_GuiScreen_HasLiveEntries)>(self, a...); }
template <class... A> inline void guiScrollbarSetMaximum(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScrollbar_SetMaximum)>(self, a...); }
template <class... A> inline void guiScrollbarSetValue(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiScrollbar::setValue)>(self, a...); }
template <class... A> inline void guiScrollerAttachContent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScroller_AttachContent)>(self, a...); }
template <class... A> inline void guiScrollerBeginThumbDrag(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag)>(self, a...); }
template <class... A> inline void guiScrollerConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::constructScroller)>(self, a...); }
template <class... A> inline void guiScrollerEndThumbDrag(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag)>(self, a...); }
template <class... A> inline void guiScrollerSetAutoScroll(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll)>(self, a...); }
template <class... A> inline void guiScrollerSetScrollRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScroller_SetScrollRange)>(self, a...); }
template <class... A> inline void guiScrollerUpdate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiScroller_Update)>(self, a...); }
template <class... A> inline void guiSetStateTextureAndUV(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_GUI_SetStateTextureAndUV)>(self, a...); }
template <class... A> inline void* guiStatefulImageConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::menu::constructIcon)>(self, a...); }
template <class... A> inline void guiTextConfigureShadow(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::setShadow)>(self, a...); }
template <class... A> inline void guiTextEnsureCursorModel(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiText::ensureCursorModel)>(self, a...); }
template <class... A> inline const void* guiTextGetClassDescriptor(A... a) { return cdecl_<const void*, int(::game::exe::fn::script::BSP_GuiText_GetClassDescriptor)>(a...); }
template <class... A> inline void guiTextPositionCursor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiText::positionCursor)>(self, a...); }
template <class... A> inline void guiTextSetCursorMode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiText::setCursorMode)>(self, a...); }
template <class... A> inline void guiTextSetEllipsizedSource(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource)>(self, a...); }
template <class... A> inline void guiTextSetLocalisedCString(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::widget::setText)>(self, a...); }
template <class... A> inline void guiTextSetLocalisedSource(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::widget::setTextSource)>(self, a...); }
template <class... A> inline void guiTextWidgetReleaseGlyphNode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiTextWidget_ReleaseGlyphNode)>(self, a...); }
template <class... A> inline void guiTextureRefRelease(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_GuiTextureRef_Release_00ab3280)>(self, a...); }
template <class... A> inline void guiTimedEntryBaseResetProfile(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiTimedEntryBase_ResetProfile)>(self, a...); }
template <class R, class... A> inline R guiTimedEntryGetOrCreate(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate)>(self, a...); }
template <class... A> inline void guiWidgetApplyWideScreenLayout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_ApplyWideScreenLayout)>(self, a...); }
template <class... A> inline void guiWidgetAttachChild(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::attach)>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetCloneSubtree(const void* self, A... a) { return thiscall<GuiWidget*, int(::game::exe::fn::widget::clone)>(self, a...); }
template <class... A> inline void guiWidgetCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::copyWidget)>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetCreateWithSceneNode(const void* first, Word second, A... a) { return fastcall<GuiWidget*, int(::game::exe::fn::guiWidget::createWithSceneNode)>(first, second, a...); }
template <class... A> inline void guiWidgetDeactivateAndRefreshBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_DeactivateAndRefreshBounds)>(self, a...); }
template <class... A> inline void guiWidgetDeleteTimedEntry(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_DeleteTimedEntry)>(self, a...); }
template <class... A> inline void guiWidgetDescribeProperties(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::writeWidget)>(self, a...); }
template <class... A> inline void guiWidgetDestroyBase(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::destroyWidget)>(self, a...); }
template <class... A> inline void guiWidgetDetachChild(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_DetachChild)>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetFindChildByName(const void* self, A... a) { return thiscall<GuiWidget*, int(::game::exe::fn::widget::findChild)>(self, a...); }
template <class... A> inline GuiWidget* guiWidgetFindChildByNameSuffix(const void* self, A... a) { return thiscall<GuiWidget*, int(::game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix)>(self, a...); }
template <class... A> inline const Vec3* guiWidgetGetLocalPosition(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition)>(self, a...); }
template <class... A> inline const NativeString* guiWidgetGetQualifiedName(const void* self, A... a) { return thiscall<const NativeString*, int(::game::exe::fn::hud::BSP_GuiWidget_GetQualifiedName)>(self, a...); }
template <class... A> inline const Vec3* guiWidgetGetResolvedPosition(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::widget::place)>(self, a...); }
template <class R, class... A> inline R guiWidgetGetSize(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_GuiWidget_GetSize)>(self, a...); }
template <class... A> inline void guiWidgetHitTestRecursive(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_HitTestRecursive)>(self, a...); }
template <class... A> inline void guiWidgetHoistFlaggedChildren(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_HoistFlaggedChildren)>(self, a...); }
template <class... A> inline WidgetListNode* guiWidgetListAllocateNode(const void* self, A... a) { return thiscall<WidgetListNode*, int(::game::exe::fn::planes::BSP_GuiWidget_ListAllocateNode)>(self, a...); }
template <class... A> inline void guiWidgetListRemoveMatchingValues(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_ListRemoveMatchingValues)>(self, a...); }
template <class... A> inline void guiWidgetMeasurePaddedRelativeBounds(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::BSP_GuiWidget_MeasurePaddedRelativeBounds)>(first, second, a...); }
template <class... A> inline void guiWidgetPoolFree(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidgetPool_Free)>(self, a...); }
template <class... A> inline void guiWidgetReadPropertiesAndChildren(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::readWidget)>(self, a...); }
template <class... A> inline void guiWidgetRecomposeLocalTransform(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::widget::recompose)>(self, a...); }
template <class... A> inline void guiWidgetRefreshLocalBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::widget::refreshBounds)>(self, a...); }
template <class... A> inline void guiWidgetReleaseSceneNodes(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_ReleaseSceneNodes)>(self, a...); }
template <class... A> inline void guiWidgetSetAlpha(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetAlpha)>(self, a...); }
template <class... A> inline void guiWidgetSetAlphaRecursive(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetAlphaRecursive)>(self, a...); }
template <class... A> inline void guiWidgetSetColor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetColor)>(self, a...); }
template <class... A> inline void guiWidgetSetListenerFields(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::setListener)>(self, a...); }
template <class... A> inline void guiWidgetSetLocalPositionAndBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::widget::setLocalPlace)>(self, a...); }
template <class... A> inline void guiWidgetSetLocalX(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetLocalX)>(self, a...); }
template <class... A> inline void guiWidgetSetLocalXYAndBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds)>(self, a...); }
template <class... A> inline void guiWidgetSetLocalY(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetLocalY)>(self, a...); }
template <class... A> inline void guiWidgetSetLocalZAndBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetLocalZAndBounds)>(self, a...); }
template <class... A> inline void guiWidgetSetQuadFloats(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats)>(self, a...); }
template <class... A> inline void guiWidgetSetResolvedPosition(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::widget::setPlace)>(self, a...); }
template <class... A> inline void guiWidgetSetRotate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetRotate)>(self, a...); }
template <class... A> inline void guiWidgetSetScale(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetScale)>(self, a...); }
template <class... A> inline void guiWidgetSetSize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::guiWidget::setSize)>(self, a...); }
template <class... A> inline void guiWidgetSetVisibilityRecursive(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_GuiWidget_SetVisibilityRecursive)>(self, a...); }
template <class... A> inline void guiWidgetUpdate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::updateWidget)>(self, a...); }
template <class... A> inline void gunBotInterceptSolution(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::crew::leadTarget)>(first, second, a...); }
template <class... A> inline bool hasCheckpoint(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::hasCheckpointCall)>(self, a...); }
template <class... A> inline uint32_t hintCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::weapons::function_439180)>(self, a...); }
template <class... A> inline const void* hintDefinitionAt(const void* self, A... a) { return thiscall<const void*, int(::game::exe::fn::menu::fn_5FFB20)>(self, a...); }
template <class... A> inline void hintDefinitionCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_HintDefinition_CopyConstruct_005fe010)>(self, a...); }
template <class... A> inline void hintDefinitionDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00)>(self, a...); }
template <class... A> inline bool hintIteratorEquals(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::STL_inst_004487d0)>(self, a...); }
template <class... A> inline const NativeString* hintQueueFront(const void* self, A... a) { return thiscall<const NativeString*, int(::game::exe::fn::menu::function_68E730)>(self, a...); }
template <class... A> inline void hintWidgetsInsert(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_52EB90)>(self, a...); }
template <class... A> inline void hitRecordDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hit::letGo)>(self, a...); }
template <class... A> inline void hitRecordReset(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hit::reset)>(self, a...); }
template <class R, class... A> inline R hudBefogoMarkerConstruct(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::render::BSP_HudBefogoMarker_Construct)>(self, a...); }
template <class... A> inline void hudBinocularsAddClampedPitch(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudBinoculars_AddClampedPitch)>(self, a...); }
template <class... A> inline void hudBinocularsApplyFov(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudBinoculars_ApplyFov)>(self, a...); }
template <class... A> inline void hudBinocularsStepInputAxes(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::camera::BSP_HudBinoculars_StepInputAxes)>(first, second, a...); }
template <class... A> inline void hudBinocularsTurnMover(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::BSP_HudBinoculars_TurnMover)>(first, second, a...); }
template <class... A> inline void hudBinocularsUpdateRaise(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudBinoculars_UpdateRaise)>(self, a...); }
template <class... A> inline void hudBinocularsUpdateZoom(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudBinoculars_UpdateZoom)>(self, a...); }
template <class R, class... A> inline R hudCounterEntryConstruct(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::HudCounterEntry_Construct)>(self, a...); }
template <class R, class... A> inline R hudCounterEntryConstructClone(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_HudCounterEntry_ConstructClone)>(self, a...); }
template <class... A> inline void hudCounterFormatTime(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounter_FormatTime)>(self, a...); }
template <class... A> inline void hudCounterLayoutScore(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCounter_LayoutScore)>(self, a...); }
template <class... A> inline void hudCounterSetTexts(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounter_SetTexts)>(self, a...); }
template <class... A> inline void hudCounterTick(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounter_Tick)>(self, a...); }
template <class... A> inline void hudCounterUpdateBar(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounter_UpdateBar)>(self, a...); }
template <class... A> inline void hudCountersHideAllA6(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_HideAllA6)>(self, a...); }
template <class... A> inline void hudCountersHideUnderManagerPanel(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_HideUnderManagerPanel)>(self, a...); }
template <class... A> inline void hudCountersHideUnderScreen54(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_HideUnderScreen54)>(self, a...); }
template <class... A> inline void hudCountersHideUnderScreen58(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_HideUnderScreen58)>(self, a...); }
template <class... A> inline void hudCountersRelayout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_Relayout)>(self, a...); }
template <class... A> inline void hudCountersRemoveCounterA(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCounters_RemoveCounterA)>(self, a...); }
template <class... A> inline void hudCountersRestoreHiddenA6(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_RestoreHiddenA6)>(self, a...); }
template <class... A> inline void hudCountersRestoreHiddenA7(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCounters_RestoreHiddenA7)>(self, a...); }
template <class... A> inline void hudCountersRestoreHiddenA8(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCounters_RestoreHiddenA8)>(self, a...); }
template <class... A> inline void hudCountersScreenRemoveEntryWidget(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCountersScreen_RemoveEntryWidget)>(self, a...); }
template <class... A> inline void hudCountersShowScore(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCounters_ShowScore)>(self, a...); }
template <class... A> inline void hudCountersShowScorePair(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudCounters_ShowScorePair)>(self, a...); }
template <class... A> inline void hudCountersShowUnitHP(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_ShowUnitHP)>(self, a...); }
template <class... A> inline void hudCountersUpdateOcclusion(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudCounters_UpdateOcclusion)>(self, a...); }
template <class... A> inline float hudDigitGaugeRoundValue(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::hud::BSP_HudDigitGauge_RoundValue)>(self, a...); }
template <class... A> inline void hudDigitGaugeWriteDigits(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudDigitGauge_WriteDigits)>(self, a...); }
template <class... A> inline void hudDigitIconRollUv(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::BSP_HudDigitIcon_RollUv)>(first, second, a...); }
template <class... A> inline void hudHintsScreenDismiss(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hudHintsScreen::dismiss)>(self, a...); }
template <class... A> inline void hudHintsScreenPlayCue(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudHintsScreen_PlayCue)>(self, a...); }
template <class... A> inline void* hudMapArrowWidgetConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::hud::BSP_HudMapArrowWidget_Construct)>(self, a...); }
template <class... A> inline int32_t hudMapClassifyOffscreenEdge(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::menu::HudMap_ClassifyOffscreenEdge)>(self, a...); }
template <class... A> inline void hudMapIconArrayReserve(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudMapIconArray_Reserve)>(self, a...); }
template <class... A> inline bool hudMapIsPointInsideMapArea(A... a) { return stdcall_<bool, int(::game::exe::fn::hud::BSP_HudMap_IsPointInsideMapArea)>(a...); }
template <class... A> inline void hudMapScreenDeleteMarkerObjects(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudMapScreen_DeleteMarkerObjects)>(self, a...); }
template <class... A> inline void hudMapScreenReleaseIconArray(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudMapScreen_ReleaseIconArray)>(self, a...); }
template <class... A> inline void hudMarkerClampToScreenMargins(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::clamp)>(first, second, a...); }
template <class... A> inline void hudMarkerEmitBoxMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::emitBox)>(self, a...); }
template <class... A> inline void hudMarkerEntryHideAllWidgets(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudMarkerEntry_HideAllWidgets)>(self, a...); }
template <class... A> inline bool hudMarkerProjectAndClip(const void* first, Word second, A... a) { return fastcall<bool, int(::game::exe::fn::hud::project)>(first, second, a...); }
template <class... A> inline void hudMarkersScreenSetViewCentre(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudMarkersScreen_SetViewCentre)>(self, a...); }
template <class... A> inline map_minimap::IconIterator* hudMinimapIconMapFind(const void* self, A... a) { return thiscall<map_minimap::IconIterator*, int(::game::exe::fn::hud::BSP_HudMinimapIconMap_Find)>(self, a...); }
template <class... A> inline map_minimap::MinimapMarker* hudMinimapMarkerConstruct(const void* self, A... a) { return thiscall<map_minimap::MinimapMarker*, int(::game::exe::fn::hud::BSP_HudMinimapMarker_Construct)>(self, a...); }
template <class... A> inline void hudMinimapScreenHideUnusedMarkers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudMinimapScreen_HideUnusedMarkers)>(self, a...); }
template <class... A> inline void hudNarrativeScreenUpdateBlackoutFade(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudNarrativeScreen_UpdateBlackoutFade)>(self, a...); }
template <class... A> inline void hudPanelSetVisible3(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudPanel_SetVisible3)>(self, a...); }
template <class... A> inline void hudPauseMultiScreenBuildMenuRows(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::BSP_HudPauseMultiScreen_BuildMenuRows)>(first, second, a...); }
template <class... A> inline int32_t hudPayloadIconFrame(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::weapons::BSP_Hud_PayloadIconFrame)>(self, a...); }
template <class... A> inline void hudPowerupManagerScreenFillSecondRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows)>(self, a...); }
template <class... A> inline void hudPowerupManagerScreenRefreshSecondRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudPowerupManagerScreen_RefreshSecondRows)>(self, a...); }
template <class... A> inline void hudRadialIconSetLargeIconAlpha(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha)>(self, a...); }
template <class... A> inline void hudScoreRowCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudScoreRow_CopyConstruct)>(self, a...); }
template <class... A> inline void hudScoreRowDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudScoreRow_Destroy)>(self, a...); }
template <class R, class... A> inline R hudScoreRowVectorAllocate(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::hud::STL_HudScoreRowVector_Allocate)>(first, second, a...); }
template <class... A> inline void hudScoreRowVectorCopyBackwardThunk(A... a) { return cdecl_<void, int(::game::exe::fn::hud::STL_HudScoreRowVector_CopyBackwardThunk)>(a...); }
template <class... A> inline void hudScoreRowVectorDestroyRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::STL_HudScoreRowVector_DestroyRange)>(self, a...); }
template <class... A> inline void hudScoreRowVectorFillAssign(A... a) { return cdecl_<void, int(::game::exe::fn::network::STL_HudScoreRowVector_FillAssign)>(a...); }
template <class... A> inline void hudScoreRowVectorInsert(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::STL_HudScoreRowVector_Insert)>(self, a...); }
template <class... A> inline uint32_t hudScoreRowVectorSize(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::hud::STL_HudScoreRowVector_Size)>(self, a...); }
template <class... A> inline void hudScoreRowVectorTidy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera_and_input::STL_HudScoreRowVector_Tidy)>(self, a...); }
template <class R, class... A> inline R hudScoreRowVectorUninitializedCopy(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::hud::STL_HudScoreRowVector_UninitializedCopy)>(first, second, a...); }
template <class R, class... A> inline R hudScoreRowVectorUninitializedCopyThunk(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::STL_HudScoreRowVector_UninitializedCopyThunk)>(self, a...); }
template <class... A> inline void hudScoreRowVectorUninitializedFill(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::hud::STL_HudScoreRowVector_UninitializedFill)>(first, second, a...); }
template <class R, class... A> inline R hudScoreRowVectorUninitializedFillThunk(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::network::STL_HudScoreRowVector_UninitializedFillThunk)>(self, a...); }
template <class... A> inline void hudSupportManagerBuildHangarLoadoutRing(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManager_BuildHangarLoadoutRing)>(self, a...); }
template <class... A> inline void hudSupportManagerBuildLoadoutRing(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManager_BuildLoadoutRing)>(self, a...); }
template <class... A> inline void hudSupportManagerCollectCatalog(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudSupportManager_CollectCatalog)>(self, a...); }
template <class R, class... A> inline R hudSupportManagerGetCatalogEntry2E4AtIndex(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntry2E4AtIndex)>(self, a...); }
template <class... A> inline void hudSupportManagerHighlightHangarLoadout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_HudSupportManager_HighlightHangarLoadout)>(self, a...); }
template <class... A> inline void hudSupportManagerHighlightLoadout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_HudSupportManager_HighlightLoadout)>(self, a...); }
template <class... A> inline void hudSupportManagerRefreshInfoPanel(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel)>(self, a...); }
template <class... A> inline int32_t hudSupportManagerScreenBuildEntries(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::hud::BSP_HudSupportManagerScreen_BuildEntries)>(self, a...); }
template <class... A> inline bool hudSupportManagerScreenHasAvailableEntries(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::BSP_HudSupportManagerScreen_HasAvailableEntries)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenRebuildUnitMarkers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManagerScreen_RebuildUnitMarkers)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenRefreshSiteIcons(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSiteIcons)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenSelectWeaponValue(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::weapons::BSP_HudSupportManagerScreen_SelectWeaponValue)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenSyncCatalogCursor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::HudSupportManagerScreen_SyncCatalogCursor)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenSyncWeaponCursor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::HudSupportManagerScreen_SyncWeaponCursor)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenUpdatePayloadStrip(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip)>(self, a...); }
template <class... A> inline void hudSupportManagerScreenWorldToMap(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManagerScreen_WorldToMap)>(self, a...); }
template <class... A> inline void hudSupportManagerSyncCursorIterators(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators)>(self, a...); }
template <class... A> inline markers_support::UnitMarkerWidgets* hudUnitMarkerWidgetsConstruct(const void* self, A... a) { return thiscall<markers_support::UnitMarkerWidgets*, int(::game::exe::fn::hud::BSP_HudUnitMarkerWidgets_Construct)>(self, a...); }
template <class... A> inline void* hudUnitPickAttackMoveColour(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::ai::BSP_HudUnitPick_AttackMoveColour)>(self, a...); }
template <class... A> inline bool hudUnitPickIsCommandCandidate(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::BSP_HudUnitPick_IsCommandCandidate)>(self, a...); }
template <class R, class... A> inline R hudUnitPickScreenFindMemberTarget(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::ai::BSP_HudUnitPickScreen_FindMemberTarget)>(self, a...); }
template <class... A> inline void hudUnitPickScreenResetSelection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::unitPick::push)>(self, a...); }
template <class... A> inline float hudUnitPickScreenScreenCentreDistanceSq(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::hud::BSP_HudUnitPickScreen_ScreenCentreDistanceSq)>(self, a...); }
template <class... A> inline bool hudUnitPickUnitInLineOfSight(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::entity::isInSight)>(self, a...); }
template <class... A> inline void hudWarningScreenShowExitZone(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudWarningScreen_ShowExitZone)>(self, a...); }
template <class... A> inline void hudWarningScreenShowOxygen(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_HudWarningScreen_ShowOxygen)>(self, a...); }
template <class... A> inline void hudWarningScreenShowShallowWater(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ocean::BSP_HudWarningScreen_ShowShallowWater)>(self, a...); }
template <class... A> inline void hudWarningScreenShowStall(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::planes::BSP_HudWarningScreen_ShowStall)>(self, a...); }
template <class... A> inline const void* iconStateAt(const void* self, A... a) { return thiscall<const void*, int(::game::exe::fn::scene::function_AB1230)>(self, a...); }
template <class... A> inline void iconStatesPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_AB63A0)>(self, a...); }
template <class... A> inline markers_support::UnitMarkerWidgets* inGameHudMarkersAcquireMarkerWidgets(const void* self, A... a) { return thiscall<markers_support::UnitMarkerWidgets*, int(::game::exe::fn::hud::BSP_InGameHudMarkers_AcquireMarkerWidgets)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddCommandUnitMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::InGameHudMarkers_AddCommandUnitMarker)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddGroupMemberMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkers_AddGroupMemberMarker)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddKind1CMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkers_AddKind1CMarker)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddObjectiveMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_InGameHudMarkers_AddObjectiveMarker)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddSquadronMemberMarkers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ai::BSP_InGameHudMarkers_AddSquadronMemberMarkers)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddSubUnitMarkers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkers_AddSubUnitMarkers)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddUnitMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::addUnitMarker)>(self, a...); }
template <class... A> inline void inGameHudMarkersAddUnitPartMarkers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkers_AddUnitPartMarkers)>(self, a...); }
template <class... A> inline void inGameHudMarkersBuildUnitMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkers_BuildUnitMarker)>(self, a...); }
template <class... A> inline bool inGameHudMarkersContainsMarkedUnit(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::BSP_InGameHudMarkers_ContainsMarkedUnit)>(self, a...); }
template <class... A> inline void inGameHudMarkersProjectPartBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds)>(self, a...); }
template <class... A> inline void inGameHudMarkersResetMarkerPools(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkers_ResetMarkerPools)>(self, a...); }
template <class... A> inline void inGameHudMarkersScreenUpdateScreenHeading(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudMarkersScreen_UpdateScreenHeading)>(self, a...); }
template <class... A> inline void inGameHudMarkersUpdateTargetSectionCallout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout)>(self, a...); }
template <class... A> inline void inGameHudRootForceSelectUnit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::inGameHudRoot::forceSelectUnit)>(self, a...); }
template <class... A> inline void inGameHudRootScreenAdvanceAwardTicker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::InGameHudRootScreen_AdvanceAwardTicker)>(self, a...); }
template <class... A> inline void inGameHudRootScreenClampSelection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudRootScreen_ClampSelection)>(self, a...); }
template <class R, class... A> inline R inGameHudRootScreenFindPrimaryUnitSelection(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_InGameHudRootScreen_FindPrimaryUnitSelection)>(self, a...); }
template <class R, class... A> inline R inGameHudRootScreenFindUnitSelection(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::InGameHudRootScreen_FindUnitSelection)>(self, a...); }
template <class R, class... A> inline R inGameHudRootScreenGetSelectedListUnit(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit)>(self, a...); }
template <class... A> inline void inGameHudRootScreenPollUnitSelection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudRootScreen_PollUnitSelection)>(self, a...); }
template <class... A> inline void inGameHudRootScreenRebuildUnitLists(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudRootScreen_RebuildUnitLists)>(self, a...); }
template <class... A> inline void inGameHudRootScreenToggleClosedRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::InGameHudRootScreen_ToggleClosedRows)>(self, a...); }
template <class... A> inline void inGameHudRootScreenUpdateUnitRowWidgets(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::InGameHudRootScreen_UpdateUnitRowWidgets)>(self, a...); }
template <class... A> inline void inGameHudRootSetControlledUnit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudRoot_SetControlledUnit)>(self, a...); }
template <class... A> inline void inGameHudTickerSetRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_InGameHudTicker_SetRange)>(self, a...); }
template <class... A> inline bool inGameInterfaceIsBaseScreenActive(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_InGameInterface_IsBaseScreenActive)>(self, a...); }
template <class... A> inline bool inGameInterfaceManagerTransitionPending(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_InGameInterfaceManager_TransitionPending)>(self, a...); }
template <class... A> inline void inGameInterfaceStoreField1C(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_InGameInterface_StoreField1C)>(self, a...); }
template <class... A> inline void incrementNativeSoldierLoopIterator(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443)>(self, a...); }
template <class... A> inline bool inputActionAnyBindingForcesUnitScale(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::camera::BSP_InputAction_AnyBindingForcesUnitScale)>(self, a...); }
template <class... A> inline bool inputActionHasDeviceQuery1C(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C)>(self, a...); }
template <class R, class... A> inline R inputActionWasPressedThisFrame(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::input::actionPressed)>(self, a...); }
template <class... A> inline bool inputActionWasReleasedThisFrame(A... a) { return stdcall_<bool, int(::game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame)>(a...); }
template <class... A> inline void* inputBackendGetDeviceByClassAndIndex(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::menu::device)>(self, a...); }
template <class... A> inline void inputConfigurationLoad(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::inputConfiguration::load)>(self, a...); }
template <class... A> inline uint8_t inputDeviceTableAnyDynamicDeviceButtonDown(const void* self, A... a) { return thiscall<uint8_t, int(::game::exe::fn::inputDeviceTable::anyDynamicDeviceButtonDown)>(self, a...); }
template <class R, class... A> inline R inputManagerGetSingleton(A... a) { return cdecl_<R, int(::game::exe::fn::input::get)>(a...); }
template <class... A> inline void inputManagerSetContextLevel(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::input::setContext)>(self, a...); }
template <class... A> inline void inputManagerSetContextLevel5(A... a) { return stdcall_<void, int(::game::exe::fn::camera::BSP_InputManager_SetContextLevel5)>(a...); }
template <class... A> inline void inputManagerUpdate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::input::update)>(self, a...); }
template <class... A> inline void* inputSettingsGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::mission::inputSettings)>(a...); }
template <class... A> inline void inputSettingsLoadForCurrentProfile(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera::BSP_InputSettings_LoadForCurrentProfile)>(self, a...); }
template <class... A> inline const map_minimap::TextIterator* insertTextEntry(const void* self, A... a) { return thiscall<const map_minimap::TextIterator*, 0x58D130>(self, a...); }
template <class... A> inline const support_rings::PictureIterator* intMapFind(const void* self, A... a) { return thiscall<const support_rings::PictureIterator*, int(::game::exe::fn::other::STL_IntMap_Find)>(self, a...); }
template <class... A> inline char* integerToText(A... a) { return cdecl_<char*, int(::game::exe::fn::other::fn_BF9010)>(a...); }
template <class... A> inline const uint32_t* iteratorValue(const void* self, A... a) { return thiscall<const uint32_t*, int(::game::exe::fn::menu::fn_4FA890)>(self, a...); }
template <class... A> inline uint64_t multiSessionBrowserScreenGetSelectedXuid(const void* self, A... a) { return thiscall<uint64_t, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedXuid)>(self, a...); }
template <class... A> inline void nativeStringRangeDestroy(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050)>(first, second, a...); }
template <class... A> inline uint64_t xenonSystemManagerGetActiveXuid(const void* self, A... a) { return thiscall<uint64_t, int(::game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid)>(self, a...); }
template <class... A> inline void keyedUnitsInsert(const void* self, A... a) { return thiscall<void, 0x63F1E0>(self, a...); }
template <class R, class... A> inline R leadMarkerAt(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::script::function_6377B0)>(self, a...); }
template <class... A> inline uint32_t leadMarkerCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::script::function_637790)>(self, a...); }
template <class... A> inline void leadMarkersPushBack(const void* self, A... a) { return thiscall<void, 0x640340>(self, a...); }
template <class... A> inline void legacySboStringAssignSubstring(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_LegacySboString_AssignSubstring)>(self, a...); }
template <class... A> inline void lensFlareSetEnabled(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sky::sunFlares)>(self, a...); }
template <class... A> inline void lensFlareUpdateFromCamera(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera::BSP_LensFlare_UpdateFromCamera)>(self, a...); }
template <class... A> inline void lightSetBaseDiffuse(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::effects::lightColour)>(self, a...); }
template <class... A> inline void lightSetDiffuseScale(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::effects::lightScale)>(self, a...); }
template <class... A> inline void lightSetSpecularScale(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_Light_SetSpecularScale)>(self, a...); }
template <class... A> inline const Vec3* lightingDirectionFromAngles(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::math::direction)>(self, a...); }
template <class... A> inline void listAssign(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::effects::STL_List_Assign)>(self, a...); }
template <class... A> inline void listPushFront(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ships::STL_List_PushFront)>(self, a...); }
template <class R, class... A> inline R listRowWidget(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::STL_inst_00a9be00)>(self, a...); }
template <class... A> inline uint32_t listSelectedIndex(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::STL_inst_00425e50)>(self, a...); }
template <class... A> inline void* listSelectedRow(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::fn_A9AC50)>(self, a...); }
template <class... A> inline GuiWidget* listSelectedRowNumber(const void* self, A... a) { return thiscall<GuiWidget*, int(::game::exe::fn::other::fn_A9CA00)>(self, a...); }
template <class... A> inline void loadingJobEnsureFileBlock(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::LoadingJob_EnsureFileBlock)>(self, a...); }
template <class... A> inline tactical_library::LoadingQueue* loadingQueueConstruct(const void* self, A... a) { return thiscall<tactical_library::LoadingQueue*, int(::game::exe::fn::other::BSP_LoadingQueue_Construct)>(self, a...); }
template <class... A> inline tactical_library::LoadingQueue* loadingQueueGetInstance(A... a) { return cdecl_<tactical_library::LoadingQueue*, int(::game::exe::fn::other::BSP_LoadingQueue_GetInstance)>(a...); }
template <class... A> inline void loadingQueueRetireFront(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::LoadingQueue_RetireFront)>(self, a...); }
template <class... A> inline void loadingQueueStartWork(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::LoadingQueue_StartWork)>(self, a...); }
template <class... A> inline void loadingQueueStopAndWait(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_LoadingQueue_StopAndWait)>(self, a...); }
template <class... A> inline void loadingScreenConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::LoadingScreen_Construct)>(self, a...); }
template <class... A> inline void loadingScreenReportProgress(A... a) { return stdcall_<void, int(::game::exe::fn::other::BSP_LoadingScreen_ReportProgress)>(a...); }
template <class... A> inline void loadingScreenResetHints(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::LoadingScreen_ResetHints)>(self, a...); }
template <class... A> inline void loadingWorkItemsErase(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::LoadingWorkItems_Erase)>(self, a...); }
template <class... A> inline const hud_frame::Ring* localObjectives(const void* self, A... a) { return thiscall<const hud_frame::Ring*, int(::game::exe::fn::menu::fn_8DA180)>(self, a...); }
template <class... A> inline void localisedEntryVectorEraseRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_LocalisedEntryVector_EraseRange_004d6ea0)>(self, a...); }
template <class... A> inline void localizationRegisterTableName(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::localization::registerTableName)>(self, a...); }
template <class... A> inline void localizationResolveKey(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::Localization_ResolveKey)>(self, a...); }
template <class... A> inline void localizationResolveKeyList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::translate)>(self, a...); }
template <class... A> inline void localizationUppercaseWideStringInPlace(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::upperCase)>(self, a...); }
template <class... A> inline void logText(A... a) { return cdecl_<void, int(::game::exe::fn::planes::complain)>(a...); }
template <class R, class... A> inline R luaObjectAssign(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::mission::valueAssign)>(self, a...); }
template <class... A> inline void luaObjectConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::luaObject::construct)>(self, a...); }
template <class R, class... A> inline R luaObjectDestruct(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::lua::end)>(self, a...); }
template <class... A> inline uint8_t luaObjectGetBoolean(const void* self, A... a) { return thiscall<uint8_t, int(::game::exe::fn::mission::yesNo)>(self, a...); }
template <class R, class... A> inline R luaObjectGetByIndex(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::lua::byIndex)>(self, a...); }
template <class R, class... A> inline R luaObjectGetByName(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::lua::byName)>(self, a...); }
template <class... A> inline int32_t luaObjectGetInteger(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::scriptArgs::toInteger)>(self, a...); }
template <class... A> inline const char* luaObjectGetString(const void* self, A... a) { return thiscall<const char*, int(::game::exe::fn::lua::text)>(self, a...); }
template <class... A> inline bool luaObjectIsBoolean(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::luaObject::isBoolean)>(self, a...); }
template <class... A> inline bool luaObjectIsNil(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::planes::luaIsNil)>(self, a...); }
template <class... A> inline bool luaObjectIsString(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::BSP_LuaObject_IsString)>(self, a...); }
template <class... A> inline bool luaObjectIsTable(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::luaObject::isTable)>(self, a...); }
template <class... A> inline void luaObjectSetNativeStringInteger(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scriptArgs::setField)>(self, a...); }
template <class R, class... A> inline R luaStateOwnerGetGlobals(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::lua::globals)>(self, a...); }
template <class... A> inline void luaStateOwnerRunScriptWithOverrides(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::runFile)>(self, a...); }
template <class... A> inline void luaVariantVectorResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_LuaVariantVector_Resize)>(self, a...); }
template <class... A> inline void mainMenuActivateTopLevelItem(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MainMenu_ActivateTopLevelItem)>(self, a...); }
template <class... A> inline void mainMenuBuildMissionDetailPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mainMenu::buildMissionDetailPage)>(self, a...); }
template <class... A> inline void mainMenuBuildTopLevelPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MainMenu_BuildTopLevelPage)>(self, a...); }
template <class... A> inline bool mainMenuCheckAccountGate(const void* first, Word second, A... a) { return fastcall<bool, int(::game::exe::fn::hud::BSP_MainMenu_CheckAccountGate)>(first, second, a...); }
template <class... A> inline bool mainMenuCheckConnectionGate(A... a) { return cdecl_<bool, int(::game::exe::fn::hud::BSP_MainMenu_CheckConnectionGate)>(a...); }
template <class... A> inline void mainMenuCheckLiveConnection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::MainMenu_CheckLiveConnection)>(self, a...); }
template <class... A> inline void mainMenuCheckLiveSignIn(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::MainMenu_CheckLiveSignIn)>(self, a...); }
template <class... A> inline void mainMenuCommandBarRebuild(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild)>(self, a...); }
template <class... A> inline void mainMenuCommandBarSetHelpLine(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine)>(self, a...); }
template <class... A> inline void mainMenuFinishAsyncTextRequest(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mainMenu::finishAsyncTextRequest)>(self, a...); }
template <class R, class... A> inline R mainMenuGetSelectedMission(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::script::BSP_MainMenu_GetSelectedMission)>(self, a...); }
template <class... A> inline bool mainMenuIsVehicleClassUnlocked(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::BSP_MainMenu_IsVehicleClassUnlocked)>(self, a...); }
template <class... A> inline void mainMenuOpenTacticalLibrary(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MainMenu_OpenTacticalLibrary)>(self, a...); }
template <class... A> inline void mainMenuPlaySelectedMission(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_MainMenu_PlaySelectedMission)>(self, a...); }
template <class... A> inline void mainMenuRequestSessionStates(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MainMenu_RequestSessionStates)>(self, a...); }
template <class... A> inline void mainMenuScreenBuildMissionListPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage)>(self, a...); }
template <class... A> inline void mainMenuScreenReleaseMissionPreview(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_MainMenuScreen_ReleaseMissionPreview)>(self, a...); }
template <class... A> inline void mainMenuStartTitleMusic(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mainMenu::startTitleMusic)>(self, a...); }
template <class... A> inline pick_counters::BriefingPageNode* makeBriefingPageHead(const void* self, A... a) { return thiscall<pick_counters::BriefingPageNode*, 0x51ACB0>(self, a...); }
template <class... A> inline uint32_t makeIconTreeHead(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::fn_5359A0)>(self, a...); }
template <class... A> inline void** makeMapListHead(const void* self, A... a) { return thiscall<void**, int(::game::exe::fn::other::fn_5356C0)>(self, a...); }
template <class... A> inline uint32_t makeMapTree600Head(const void* self, A... a) { return thiscall<uint32_t, 0x5A0270>(self, a...); }
template <class... A> inline hud_frame::UnitRefNode* makeNewUnitNode(const void* self, A... a) { return thiscall<hud_frame::UnitRefNode*, int(::game::exe::fn::menu::fn_659C30)>(self, a...); }
template <class... A> inline uint32_t makePathListHead(const void* self, A... a) { return thiscall<uint32_t, 0x796770>(self, a...); }
template <class... A> inline menu_parts::PromptNode* makePromptNode(const void* self, A... a) { return thiscall<menu_parts::PromptNode*, int(::game::exe::fn::menu::function_531FC0)>(self, a...); }
template <class... A> inline movcam_listbox::PropertyNode* makePropertyHead(const void* self, A... a) { return thiscall<movcam_listbox::PropertyNode*, 0x8F0AB0>(self, a...); }
template <class... A> inline pause_options::PauseMapNode* makeRowNameHead(const void* self, A... a) { return thiscall<pause_options::PauseMapNode*, int(::game::exe::fn::other::fn_5FD1B0)>(self, a...); }
template <class R, class... A> inline R makeSampleNode(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::fn_459EA0)>(self, a...); }
template <class R, class... A> inline R makeUnitListHead(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::fn_4C1630)>(self, a...); }
template <class... A> inline uint32_t* mapSubscript(const void* self, A... a) { return thiscall<uint32_t*, int(::game::exe::fn::script::STL_Map_Subscript_006171B0)>(self, a...); }
template <class... A> inline Ptr32<GuiWidget>* markerOfUnit(const void* self, A... a) { return thiscall<Ptr32<GuiWidget>*, int(::game::exe::fn::menu::function_667E30)>(self, a...); }
template <class... A> inline void markerWidgetsPushBack(const void* self, A... a) { return thiscall<void, 0x6401E0>(self, a...); }
template <class... A> inline Colour* materialGetDiffuseColor(const void* self, A... a) { return thiscall<Colour*, int(::game::exe::fn::menu::materialColour)>(self, a...); }
template <class... A> inline void materialRegisterFloat2Parameter(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::material::registerFloat2Parameter)>(self, a...); }
template <class... A> inline uint32_t materialRegisterFloat4ArrayParameter(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::render::floats4)>(self, a...); }
template <class... A> inline void materialRegisterFloatParameter(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::effects::numberOfMaterial)>(self, a...); }
template <class... A> inline void materialSetTextureSlot(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::material::setTextureSlot)>(self, a...); }
template <class... A> inline float mathAddWrappedAngle(A... a) { return stdcall_<float, int(::game::exe::fn::math::addWrappedAngle)>(a...); }
template <class... A> inline void mathClampInPlace(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::other::BSP_Math_ClampInPlace)>(first, second, a...); }
template <class... A> inline void mathStepTowards(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::math::stepTowards)>(self, a...); }
template <class... A> inline float mathSubtractWrappedAngle(A... a) { return stdcall_<float, int(::game::exe::fn::math::turnBetween)>(a...); }
template <class... A> inline float mathTangentX87Float(A... a) { return stdcall_<float, int(::game::exe::fn::other::BSP_Math_TangentX87Float)>(a...); }
template <class R, class... A> inline R matrixBuildLookAt(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::cameraInput::lookAt)>(first, second, a...); }
template <class R, class... A> inline R matrixBuildRotationZ(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::matrix::buildRotationZ)>(first, second, a...); }
template <class... A> inline void* matrixCopy4x4X87(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_Matrix_Copy4x4X87)>(self, a...); }
template <class R, class... A> inline R matrixMultiply4x4(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::ship::multiplied)>(self, a...); }
template <class... A> inline uint32_t memberCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::menu::function_6377E0)>(self, a...); }
template <class... A> inline void memmoveS(A... a) { return cdecl_<void, int(::game::exe::fn::other::memmove_s)>(a...); }
template <class... A> inline bool menuManagerHasScreen(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::BSP_MenuManager_HasScreen)>(self, a...); }
template <class... A> inline void menuPromptRecordDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MenuPromptRecord_Destroy)>(self, a...); }
template <class... A> inline void menuPromptRecordListClear(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MenuPromptRecordList_Clear)>(self, a...); }
template <class... A> inline void menuPromptScreenComplete(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::finishPrompt)>(self, a...); }
template <class... A> inline uint8_t* menuPromptScreenConstruct(const void* self, A... a) { return thiscall<uint8_t*, int(::game::exe::fn::menu::MenuPromptScreen_Construct)>(self, a...); }
template <class... A> inline void menuPromptScreenDismissAll(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MenuPromptScreen_DismissAll)>(self, a...); }
template <class R, class... A> inline R menuPromptScreenGetSingleton(A... a) { return cdecl_<R, int(::game::exe::fn::mission::promptScreen)>(a...); }
template <class... A> inline void menuPromptScreenRaise(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menuPromptScreen::raise)>(self, a...); }
template <class... A> inline void menuPromptScreenRefresh(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MenuPromptScreen_Refresh)>(self, a...); }
template <class... A> inline void meshElementSetBounds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::models::BSP_MeshElement_SetBounds)>(self, a...); }
template <class... A> inline void* meshObjectAllocationContextEntry(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::menu::allocateMesh)>(self, a...); }
template <class R, class... A> inline R meshObjectConstruct(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::constructMesh)>(self, a...); }
template <class... A> inline uint32_t meshObjectGetCount58(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::menu::elements)>(self, a...); }
template <class... A> inline void* meshObjectGetElement(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::effects::part)>(self, a...); }
template <class... A> inline const Ptr32<map_minimap::MinimapMarker>* minimapMarkerAt(const void* self, A... a) { return thiscall<const Ptr32<map_minimap::MinimapMarker>*, int(::game::exe::fn::camera_and_input::function_5BCBD0)>(self, a...); }
template <class... A> inline void minimapMarkersPushBack(const void* self, A... a) { return thiscall<void, 0x5C0790>(self, a...); }
template <class... A> inline void missionEntityKill(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::entity::remove)>(self, a...); }
template <class... A> inline void missionLuaHostCallNamedThreadSafe(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::callLua)>(self, a...); }
template <class... A> inline void missionNarrativeUpdate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::MissionNarrative_Update)>(self, a...); }
template <class... A> inline int32_t missionRecordSideIndex(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::script::BSP_MissionRecord_SideIndex)>(self, a...); }
template <class... A> inline void missionTreeAppendBriefingLayerNames(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::MissionTree_AppendBriefingLayerNames)>(self, a...); }
template <class... A> inline bool missionTreeHasIjnDlcMissions(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::scene::MissionTree_HasIjnDlcMissions)>(self, a...); }
template <class... A> inline bool missionTreeHasUsnDlcMissions(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::scene::MissionTree_HasUsnDlcMissions)>(self, a...); }
template <class... A> inline void* missionTreeScreenGetSelectedMission(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::script::BSP_MissionTreeScreen_GetSelectedMission)>(self, a...); }
template <class... A> inline bool missionTreeScreenIsGroupCompleted(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::BSP_MissionTreeScreen_IsGroupCompleted)>(self, a...); }
template <class... A> inline int32_t missionTreeScreenMissionIndexOf(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::script::BSP_MissionTreeScreen_MissionIndexOf)>(self, a...); }
template <class... A> inline void missionTreeSelectById(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_MissionTree_SelectById)>(self, a...); }
template <class... A> inline void movCamBeginPathWalk(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MovCam_BeginPathWalk)>(self, a...); }
template <class... A> inline void movCamClearPathRecords(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MovCam_ClearPathRecords)>(self, a...); }
template <class... A> inline void* movCamConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_MovCam_Construct)>(self, a...); }
template <class... A> inline void* movCamEnsureTarget(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::movCam::ensureTarget)>(self, a...); }
template <class... A> inline void movCamEnterMode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MovCam_EnterMode)>(self, a...); }
template <class... A> inline uint32_t movCamPickRandomDeckCamera(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::camera::BSP_MovCam_PickRandomDeckCamera)>(self, a...); }
template <class... A> inline void movCamResetAccelTime(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::movCam::resetAccelTime)>(self, a...); }
template <class... A> inline void movCamResetDeviationFactor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::movCam::resetDeviationFactor)>(self, a...); }
template <class... A> inline void movCamResetOverviewHeight(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::movCam::resetOverviewHeight)>(self, a...); }
template <class... A> inline void movCamResetSpeedLimits(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera_and_input::MovCam_ResetSpeedLimits)>(self, a...); }
template <class... A> inline void movCamSetLinearSpeedLimit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MovCam_SetLinearSpeedLimit)>(self, a...); }
template <class... A> inline void movCamSetLookTarget(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ai::BSP_MovCam_SetLookTarget)>(self, a...); }
template <class... A> inline void movCamSetRefPosPointImpl(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::camera_and_input::MovCam_SetRefPosPointImpl)>(self, a...); }
template <class... A> inline void movCamSetTarget(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ai::BSP_MovCam_SetTarget)>(self, a...); }
template <class... A> inline void* moveOptionRowsBackward(A... a) { return cdecl_<void*, int(::game::exe::fn::menu::function_5F4AD0)>(a...); }
template <class... A> inline void moveUnitListRange(const void* self, A... a) { return thiscall<void, 0x645CA0>(self, a...); }
template <class... A> inline void movieActionConstructBase(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::movie::newAction)>(self, a...); }
template <class... A> inline void movieDecoderDestructBases(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::MovieDecoder_DestructBases)>(self, a...); }
template <class... A> inline void movieDecoderDestructState(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MovieDecoder_DestructState)>(self, a...); }
template <class... A> inline void movieDecoderEnsureFrameSeconds(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_MovieDecoder_EnsureFrameSeconds)>(self, a...); }
template <class... A> inline bool moviePlayerIsPlaying(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_MoviePlayer_IsPlaying)>(self, a...); }
template <class... A> inline void moviePlayerPlay(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::playFilm)>(self, a...); }
template <class... A> inline void moviePlayerSetCompletion(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::whenFilmEnds)>(self, a...); }
template <class... A> inline void moviePlayerStop(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MoviePlayer_Stop)>(self, a...); }
template <class... A> inline const movie_tracks::TimedSample* movieTimedRecordConstruct(const void* self, A... a) { return thiscall<const movie_tracks::TimedSample*, int(::game::exe::fn::menu::MovieTimedRecord_Construct)>(self, a...); }
template <class... A> inline void movieTrackBindEntities(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_MovieTrack_BindEntities)>(self, a...); }
template <class... A> inline void movieTrackRunDueActions(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::MovieTrack_RunDueActions)>(self, a...); }
template <class... A> inline void multiMainMenuScreenSetButtonsVisible(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MultiMainMenuScreen_SetButtonsVisible)>(self, a...); }
template <class... A> inline void multiMainMenuScreenUpdateSessionList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MultiMainMenuScreen_UpdateSessionList)>(self, a...); }
template <class... A> inline void multiMenuPopRequestInterface(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::popNetworkScreen)>(self, a...); }
template <class... A> inline void multiMenuPopRequestInterfaceUpTo(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenApplyFilterEdit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_ApplyFilterEdit)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenBackFromResults(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_BackFromResults)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenBeginFilterEdit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_BeginFilterEdit)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenBuildRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildRows)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenFilterValueDown(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_FilterValueDown)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenFilterValueUp(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_FilterValueUp)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenJoinSelected(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_JoinSelected)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenReturnToList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_ReturnToList)>(self, a...); }
template <class... A> inline void multiSessionBrowserScreenSetPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_MultiSessionBrowserScreen_SetPage)>(self, a...); }
template <class... A> inline void nativeAliasListGrowCount(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeAliasList_GrowCount)>(self, a...); }
template <class... A> inline void nativeLegacyLogicErrorConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeLegacyLogicError_Construct)>(self, a...); }
template <class... A> inline void nativePooledTextAssign(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_NativePooledText_Assign)>(self, a...); }
template <class... A> inline uint32_t nativePooledTextAssignSuffix(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::hud::BSP_NativePooledText_AssignSuffix)>(self, a...); }
template <class... A> inline void nativePooledTextClear(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::endText)>(self, a...); }
template <class... A> inline const frame_font_scanner::PooledText* nativePooledTextConstruct(const void* self, A... a) { return thiscall<const frame_font_scanner::PooledText*, int(::game::exe::fn::hud::BSP_NativePooledText_Construct)>(self, a...); }
template <class... A> inline void nativePooledTextCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_NativePooledText_CopyConstruct)>(self, a...); }
template <class... A> inline void nativePooledTextReleaseBytes(A... a) { return stdcall_<void, int(::game::exe::fn::menu::NativePooledText_ReleaseBytes)>(a...); }
template <class... A> inline void nativeQwordVectorReserve(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeQwordVector_Reserve_0086A350)>(self, a...); }
template <class... A> inline library_hints::StringListNode* nativeRenderResourceAliasNodeAllocateCopy(const void* self, A... a) { return thiscall<library_hints::StringListNode*, int(::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy)>(self, a...); }
template <class... A> inline void* nativeResourceManagerLoadDefaultFactory(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::effects::loadDefaultResource)>(self, a...); }
template <class R, class... A> inline R nativeStringAssign(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_NativeString_Assign)>(self, a...); }
template <class... A> inline void nativeStringAssignCString(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeString_AssignCString)>(self, a...); }
template <class... A> inline void nativeStringAssignHeader(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeString_AssignHeader)>(self, a...); }
template <class... A> inline void nativeStringAt4DestroyStorage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::NativeStringAt4_DestroyStorage)>(self, a...); }
template <class R, class... A> inline R nativeStringConcat(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_NativeString_Concat)>(self, a...); }
template <class R, class... A> inline R nativeStringConcatInt(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_NativeString_ConcatInt)>(self, a...); }
template <class... A> inline void* nativeStringConstructFromWideLowBytes(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes)>(self, a...); }
template <class R, class... A> inline R nativeStringConstructPrefixedHeader(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader)>(first, second, a...); }
template <class R, class... A> inline R nativeStringCopyConstruct(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_NativeString_CopyConstruct)>(self, a...); }
template <class R, class... A> inline R nativeStringEqualsCStringInsensitive(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::nativeString::equalsCStringInsensitive)>(self, a...); }
template <class... A> inline bool nativeStringEqualsInsensitive(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::menu::equalNames)>(self, a...); }
template <class R, class... A> inline R nativeStringFromInt(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_NativeString_FromInt)>(self, a...); }
template <class... A> inline bool nativeStringLessCaseInsensitive(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_NativeString_LessCaseInsensitive)>(self, a...); }
template <class... A> inline bool nativeStringNotEqualCaseInsensitive(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive)>(self, a...); }
template <class... A> inline void nativeStringResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeString_Resize)>(self, a...); }
template <class... A> inline int32_t nativeStringReverseFindHeader(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::other::BSP_NativeString_ReverseFindHeader)>(self, a...); }
template <class R, class... A> inline R nativeStringSubstring(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_NativeString_Substring)>(self, a...); }
template <class... A> inline void nativeStringTrimLeftSet(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeString_TrimLeftSet)>(self, a...); }
template <class... A> inline void nativeStringTrimRightSet(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeString_TrimRightSet)>(self, a...); }
template <class... A> inline void nativeStringVectorCopyContents(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_NativeStringVector_CopyContents)>(self, a...); }
template <class... A> inline void nativeStringVectorResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::stringArray::resize)>(self, a...); }
template <class... A> inline void nearestUnitsPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_525D90)>(self, a...); }
template <class... A> inline bool networkSessionCountsMissionStart(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::BSP_NetworkSession_CountsMissionStart)>(self, a...); }
template <class... A> inline void newUnitsGrow(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_663050)>(self, a...); }
template <class... A> inline void nextAward(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_4B7DE0)>(self, a...); }
template <class... A> inline void nextBriefingPage(const void* self, A... a) { return thiscall<void, 0x51A850>(self, a...); }
template <class... A> inline void nextHint(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_448C10)>(self, a...); }
template <class... A> inline void nextMarkedUnit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_535110)>(self, a...); }
template <class... A> inline void nextMinimapMarker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_5BCF70)>(self, a...); }
template <class... A> inline void nextProperty(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_8EFF30)>(self, a...); }
template <class... A> inline void nextSample(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::function_4552F0)>(self, a...); }
template <class... A> inline void nextTextEntry(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_581080)>(self, a...); }
template <class... A> inline void nextUnitNode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_654650)>(self, a...); }
template <class R, class... A> inline R nodeGetInverseWorldMatrix(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::physics::matrixToPart)>(self, a...); }
template <class... A> inline const NativeString* nodeGetNameHeader(const void* self, A... a) { return thiscall<const NativeString*, int(::game::exe::fn::node::nameOf)>(self, a...); }
template <class... A> inline uint32_t nodePropagateRootRegistration(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::ship::initModel)>(self, a...); }
template <class... A> inline void nodeSetParent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::node::putBelow)>(self, a...); }
template <class... A> inline void nodeUnlinkAndRelease(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::effects::endNode)>(self, a...); }
template <class... A> inline void nodeUnlinkChild(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::unlinkChild)>(self, a...); }
template <class... A> inline void noseArtPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_50AD00)>(self, a...); }
template <class... A> inline void objectiveEntryGetPosition(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_ObjectiveEntry_GetPosition)>(self, a...); }
template <class... A> inline bool objectiveEntryIsRevealedToLocalSide(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::BSP_ObjectiveEntry_IsRevealedToLocalSide_Provisi)>(self, a...); }
template <class... A> inline bool objectiveIsActive(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::BSP_Objective_IsActive)>(self, a...); }
template <class... A> inline bool objectiveIsShownInHud(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::script::BSP_Objective_IsShownInHud)>(self, a...); }
template <class... A> inline uint32_t objectiveWidgetListAllocateSentinel(A... a) { return cdecl_<uint32_t, int(::game::exe::fn::script::STL_ObjectiveWidgetList_AllocateSentinel_0058228)>(a...); }
template <class... A> inline void observerRegisterPair(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::entity::watch)>(first, second, a...); }
template <class R, class... A> inline R observerUnregisterPair(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::entity::watchEnds)>(first, second, a...); }
template <class... A> inline void optionRowDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_OptionRow_Destruct)>(self, a...); }
template <class... A> inline void* optionValueCopyConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_OptionValue_CopyConstruct)>(self, a...); }
template <class... A> inline void optionsScreenAdjustFocusedValue(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_OptionsScreen_AdjustFocusedValue)>(self, a...); }
template <class... A> inline void optionsScreenCommitSettings(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::optionsScreen::commitSettings)>(self, a...); }
template <class... A> inline void optionsScreenRefreshHelpLine(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::optionsScreen::refreshHelpLine)>(self, a...); }
template <class... A> inline void optionsScreenRevertVideoSettings(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_OptionsScreen_RevertVideoSettings)>(self, a...); }
template <class... A> inline const NativeString* optionsScreenRowLabelAt(const void* first, Word second, A... a) { return fastcall<const NativeString*, int(::game::exe::fn::other::BSP_OptionsScreen_RowLabelAt)>(first, second, a...); }
template <class... A> inline void optionsScreenSetRowValueText(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_OptionsScreen_SetRowValueText)>(self, a...); }
template <class... A> inline void panelOwnerStopVoice(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::BSP_PanelOwner_StopVoice)>(self, a...); }
template <class... A> inline void panelPaletteDestroySubtree(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelPalette_DestroySubtree)>(self, a...); }
template <class... A> inline const screens_core::PaletteIterator* panelPaletteInsertUnique(const void* self, A... a) { return thiscall<const screens_core::PaletteIterator*, int(::game::exe::fn::other::BSP_PanelPalette_InsertUnique)>(self, a...); }
template <class... A> inline void panelPaletteIteratorNext(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelPalette_IteratorNext)>(self, a...); }
template <class... A> inline void panelPaletteIteratorPrevious(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelPalette_IteratorPrevious)>(self, a...); }
template <class... A> inline void panelPaletteLinkAndRebalance(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelPalette_LinkAndRebalance)>(self, a...); }
template <class... A> inline void panelSequenceConsumeCommands(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelSequence_ConsumeCommands)>(self, a...); }
template <class... A> inline void panelSequenceMapDestroySubtree(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelSequenceMap_DestroySubtree)>(self, a...); }
template <class... A> inline void panelSequenceMapEraseIterator(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelSequenceMap_EraseIterator)>(self, a...); }
template <class... A> inline const screens_core::SequenceIterator* panelSequenceMapFind(const void* self, A... a) { return thiscall<const screens_core::SequenceIterator*, int(::game::exe::fn::other::BSP_PanelSequenceMap_Find)>(self, a...); }
template <class... A> inline screens_core::SequenceEntry* panelSequenceMapLookupOrInsert(const void* self, A... a) { return thiscall<screens_core::SequenceEntry*, int(::game::exe::fn::other::BSP_PanelSequenceMap_LookupOrInsert)>(self, a...); }
template <class... A> inline void panelSequencePairCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::PanelSequencePair_CopyConstruct)>(self, a...); }
template <class... A> inline void panelSequenceSelectCurrent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::PanelSequence_SelectCurrent)>(self, a...); }
template <class... A> inline void panelSequenceSlotDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PanelSequenceSlot_Destroy)>(self, a...); }
template <class... A> inline void panelSequenceStep(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::PanelSequence_Step)>(self, a...); }
template <class... A> inline bool partySlotIsAiHeld(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::entity::isComputerPlayer)>(self, a...); }
template <class... A> inline bool partySlotIsAiHeldPlain(A... a) { return stdcall_<bool, int(::game::exe::fn::entity::isComputerPlayer)>(a...); }
template <class... A> inline int32_t planeOrdnanceIconKind(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::planes::BSP_Plane_OrdnanceIconKind)>(self, a...); }
template <class... A> inline int32_t planeSquadronAmmoType(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::planes::ammunition)>(self, a...); }
template <class... A> inline int32_t planeStallWarningLevel(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::render::Plane_StallWarningLevel)>(self, a...); }
template <class... A> inline void platformPopTextEvent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::Platform_PopTextEvent)>(self, a...); }
template <class... A> inline bool playerProfileCheckpointVehicleClassValid(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::files::BSP_PlayerProfile_CheckpointVehicleClassValid)>(self, a...); }
template <class... A> inline void playerProfileCommitContentState(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_PlayerProfile_CommitContentState)>(self, a...); }
template <class... A> inline const NativeString* playerProfileCopyMissionId68(const void* self, A... a) { return thiscall<const NativeString*, int(::game::exe::fn::script::BSP_PlayerProfile_CopyMissionId68)>(self, a...); }
template <class... A> inline void playerProfileRequestRead(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_PlayerProfile_RequestRead)>(self, a...); }
template <class... A> inline void playerProfileRequestWrite(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_PlayerProfile_RequestWrite)>(self, a...); }
template <class... A> inline void playerProfileResetToDefaults(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_PlayerProfile_ResetToDefaults)>(self, a...); }
template <class... A> inline void playerProfileSaveThenCall(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::playerProfile::saveThenCall)>(self, a...); }
template <class... A> inline void playerProfileSetDisplayName(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_PlayerProfile_SetDisplayName)>(self, a...); }
template <class... A> inline void playerProfileSetName(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_PlayerProfile_SetName)>(self, a...); }
template <class... A> inline float playerSupportPoints(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::mission::supportPoints)>(self, a...); }
template <class... A> inline void pleaseWaitScreenRenderFrameNow(A... a) { return cdecl_<void, int(::game::exe::fn::render::BSP_PleaseWaitScreen_RenderFrameNow)>(a...); }
template <class... A> inline void pointerArrayReserve(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PointerArray_Reserve)>(self, a...); }
template <class... A> inline void pointerArrayResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PointerArray_Resize)>(self, a...); }
template <class... A> inline void pointerListAssignRange(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::PointerList_AssignRange)>(self, a...); }
template <class... A> inline void pointerVectorPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::planes::appendUnit)>(self, a...); }
template <class... A> inline library_hints::StringListNode* pooledStringListAllocateSentinel(const void* self, A... a) { return thiscall<library_hints::StringListNode*, int(::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel)>(self, a...); }
template <class... A> inline uint32_t pooledStringListAllocateSentinelPlain(A... a) { return cdecl_<uint32_t, int(::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel)>(a...); }
template <class... A> inline void pooledStringListClearStorage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PooledStringList_ClearStorage)>(self, a...); }
template <class... A> inline bool powerUpAppliesToUnit(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_PowerUp_AppliesToUnit)>(self, a...); }
template <class... A> inline void powerUpManagerCollectActive(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_PowerUpManager_CollectActive)>(self, a...); }
template <class... A> inline uint8_t powerUpManagerLocalPlayerHasUsableItem(const void* self, A... a) { return thiscall<uint8_t, int(::game::exe::fn::other::BSP_PowerUpManager_LocalPlayerHasUsableItem)>(self, a...); }
template <class... A> inline void previousSample(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::function_454340)>(self, a...); }
template <class... A> inline void profileCheckpointMapGetCopy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_ProfileCheckpointMap_GetCopy)>(self, a...); }
template <class... A> inline void* profileHintsOwnerGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::mission::hintsOwner)>(a...); }
template <class... A> inline bool profileIsUnlockSatisfied(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::profile::isUnlockSatisfied)>(self, a...); }
template <class... A> inline void* profileManagerGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::mission::checkpoints)>(a...); }
template <class... A> inline void profileManagerRefreshCheckpointState(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::refreshCheckpoint)>(self, a...); }
template <class... A> inline void promptQueueGrow(const void* self, A... a) { return thiscall<void, 0x531E10>(self, a...); }
template <class... A> inline const hud_frame::ReconSlot* reconEnsureSlot(const void* self, A... a) { return thiscall<const hud_frame::ReconSlot*, int(::game::exe::fn::entity::knowledgeOf)>(self, a...); }
template <class... A> inline void refCountedDestroyBase(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::counted::end)>(self, a...); }
template <class... A> inline void refreshUnitScreen(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::pushScreen54)>(self, a...); }
template <class... A> inline void releaseNativeResourceSlot(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_ReleaseNativeResourceSlot)>(self, a...); }
template <class... A> inline void renderAliasListAppendCopiedString(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_RenderAliasList_AppendCopiedString)>(self, a...); }
template <class... A> inline void* renderCommandQueueGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::render::commandQueue)>(a...); }
template <class... A> inline void renderCommandQueueSubmitScene(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::submitScene)>(self, a...); }
template <class... A> inline void renderModePrepareAndStartWorker(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::gui::addWorker)>(self, a...); }
template <class... A> inline void renderResourcesInitializeMembersPartialEntry(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_RenderResources_InitializeMembers_PartialEnt)>(self, a...); }
template <class... A> inline void renderResourcesResetRemapTextures(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_RenderResources_ResetRemapTextures)>(self, a...); }
template <class... A> inline void renderServiceSetValue224(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_RenderService_SetValue224)>(self, a...); }
template <class... A> inline float* repeatTimeOfKey(const void* self, A... a) { return thiscall<float*, int(::game::exe::fn::shared::fn_4D6900)>(self, a...); }
template <class... A> inline uint32_t requestCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::shared::function_4F7210)>(self, a...); }
template <class... A> inline void reserveNativeLoadingJobPointers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_ReserveNativeLoadingJobPointers)>(self, a...); }
template <class... A> inline void resetMovieArray(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::function_505E60)>(self, a...); }
template <class... A> inline void resizeMinimapMarkers(const void* self, A... a) { return thiscall<void, 0x5C0390>(self, a...); }
template <class... A> inline void resizeNativeLoadingJobPointers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_ResizeNativeLoadingJobPointers)>(self, a...); }
template <class... A> inline void resizeObjectiveMarkers(const void* self, A... a) { return thiscall<void, 0x63FFC0>(self, a...); }
template <class... A> inline void resizePath(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_79EB10)>(self, a...); }
template <class... A> inline uint32_t resourceLoadWithGameFactory(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::effect::load)>(self, a...); }
template <class... A> inline void* resourceManagerGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::effects::resources)>(a...); }
template <class... A> inline void rewardsScreenContinue(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_RewardsScreen_Continue)>(self, a...); }
template <class... A> inline bool rewardsScreenIsSelectedEntryFlagged(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_RewardsScreen_IsSelectedEntryFlagged)>(self, a...); }
template <class... A> inline void rewardsScreenStepPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_RewardsScreen_StepPage)>(self, a...); }
template <class... A> inline NativeString* rowNameAt(const void* self, A... a) { return thiscall<NativeString*, int(::game::exe::fn::menu::fn_5FF5D0)>(self, a...); }
template <class... A> inline const void* sampleAtIterator(const void* self, A... a) { return thiscall<const void*, int(::game::exe::fn::menu::function_454310)>(self, a...); }
template <class... A> inline void sampleListGrow(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_459900)>(self, a...); }
template <class... A> inline void sampleListInsert(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::function_45B0A0)>(self, a...); }
template <class... A> inline const movie_tracks::TimedSample* sampleOfIterator(const void* self, A... a) { return thiscall<const movie_tracks::TimedSample*, int(::game::exe::fn::scene::function_4552C0)>(self, a...); }
template <class... A> inline const char* sceneEnumDeclFindNameByValue(const void* self, A... a) { return thiscall<const char*, int(::game::exe::fn::other::BSP_SceneEnumDecl_FindNameByValue)>(self, a...); }
template <class... A> inline void* sceneGetLightingOwner(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::render::BSP_Scene_GetLightingOwner)>(self, a...); }
template <class... A> inline void sceneNodeInvalidateSubtreePose(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::entity::forgetWorld)>(self, a...); }
template <class... A> inline void sceneNodeSetVisibilityFactor(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::node::setVisibility)>(self, a...); }
template <class... A> inline uint32_t scenePropertyArrayElementCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::BSP_SceneProperty_ArrayElementCount)>(self, a...); }
template <class... A> inline const support_rings::Property* scenePropertyBagFind(const void* self, A... a) { return thiscall<const support_rings::Property*, int(::game::exe::fn::scenePropertyBag::find)>(self, a...); }
template <class... A> inline void scenePropertyBagIteratorBegin(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_ScenePropertyBag_IteratorBegin)>(self, a...); }
template <class... A> inline void scenePropertyBagIteratorNext(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_ScenePropertyBag_IteratorNext)>(self, a...); }
template <class... A> inline void scenePropertyBagWriteTextBlock(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_ScenePropertyBag_WriteTextBlock)>(self, a...); }
template <class... A> inline void scenePropertyTreeInsertUnique(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_ScenePropertyTree_InsertUnique)>(self, a...); }
template <class... A> inline void scenePropertyWriteText(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_SceneProperty_WriteText)>(self, a...); }
template <class... A> inline void sceneRendererSetHdrParams(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::render::BSP_SceneRenderer_SetHdrParams)>(self, a...); }
template <class... A> inline void sceneRendererSetMotionBlurParams(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sceneRenderer::setMotionBlurParams)>(self, a...); }
template <class... A> inline void sceneTextWriterManipulator(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::scene_text_writer_manipulator)>(self, a...); }
template <class... A> inline void sceneTextWriterWriteIndent(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::scene_text_writer_write_indent_0094fdc0)>(self, a...); }
template <class... A> inline movcam_listbox::SceneTextWriter* sceneTextWriterWriteString(const void* self, A... a) { return thiscall<movcam_listbox::SceneTextWriter*, int(::game::exe::fn::menu::scene_text_writer_write_string)>(self, a...); }
template <class... A> inline uint32_t screenCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::shared::fn_415450)>(self, a...); }
template <class... A> inline void screenListPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::fn_4F8480)>(self, a...); }
template <class... A> inline void selectionBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::function_A9AF60)>(self, a...); }
template <class... A> inline void selectionNext(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::function_A9B430)>(self, a...); }
template <class... A> inline void sensorGuiRangeListReserve(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_SensorGuiRangeList_Reserve)>(self, a...); }
template <class... A> inline void sessionBroadcastLoadingBegin(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::Session_BroadcastLoadingBegin)>(self, a...); }
template <class... A> inline void sessionBroadcastLoadingEnd(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::Session_BroadcastLoadingEnd)>(self, a...); }
template <class... A> inline void sessionClientSendLocalScore(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_Session_ClientSendLocalScore)>(self, a...); }
template <class... A> inline void sessionMessage35Destroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_SessionMessage35_Destroy)>(self, a...); }
template <class... A> inline void sessionMessageConstructBase(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::message::construct)>(self, a...); }
template <class... A> inline void sessionSend(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::sendToAll)>(self, a...); }
template <class... A> inline void sessionSendPlayerUnlockUnit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_Session_SendPlayerUnlockUnit)>(self, a...); }
template <class... A> inline void sessionSendToPlayerSlot(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_Session_SendToPlayerSlot)>(self, a...); }
template <class... A> inline void sessionTransportFlushPeerBuffers(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers)>(self, a...); }
template <class... A> inline uint32_t setUserContext(A... a) { return stdcall_<uint32_t, int(::game::exe::fn::network::fn_A4D3F2)>(a...); }
template <class... A> inline uint32_t setUserContextEx(A... a) { return stdcall_<uint32_t, int(::game::exe::fn::mission::function_A4D41C)>(a...); }
template <class... A> inline void settingsApplyAll(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::applySettings)>(self, a...); }
template <class... A> inline void settingsSetXboxCompatibilityMode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::setXboxCompatible)>(self, a...); }
template <class... A> inline void showGamerCard(A... a) { return stdcall_<void, int(::game::exe::fn::network::showGamerCard)>(a...); }
template <class... A> inline void simple3dSceneConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_Simple3dScene_Construct)>(self, a...); }
template <class... A> inline void simple3dSceneDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_Simple3dScene_Destruct)>(self, a...); }
template <class... A> inline void simple3dSceneInit(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::app::BSP_Simple3dScene_Init)>(self, a...); }
template <class R, class... A> inline R singletonLifetimeGetManager(A... a) { return cdecl_<R, int(::game::exe::fn::shared::getSingletons)>(a...); }
template <class... A> inline void singletonLifetimeRegister(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::endSingleton)>(self, a...); }
template <class... A> inline void singletonLifetimeUnregister(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::shared::forgetSingleton)>(self, a...); }
template <class... A> inline char* sizedStoragePoolAllocateBlock(const void* self, A... a) { return thiscall<char*, int(::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock)>(self, a...); }
template <class... A> inline void* sizedStoragePoolGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton)>(a...); }
template <class... A> inline uint32_t sizedStoragePoolReturnBlock(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock)>(self, a...); }
template <class R, class... A> inline R soundManagerCreateTrackedSound(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound)>(self, a...); }
template <class R, class... A> inline R soundManagerFindClassByName(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::mission::findSoundClass)>(self, a...); }
template <class R, class... A> inline R soundManagerFindTypeByName(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::sound::BSP_SoundManager_FindTypeByName)>(self, a...); }
template <class... A> inline void soundManagerPushPopSpeechDuck(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::BSP_SoundManager_PushPopSpeechDuck)>(self, a...); }
template <class... A> inline void soundReferenceAdopt(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::BSP_SoundReference_Adopt)>(self, a...); }
template <class... A> inline void* soundRequestQueueGetSingleton(A... a) { return cdecl_<void*, int(::game::exe::fn::sound::requests)>(a...); }
template <class R, class... A> inline R soundSampleCacheAcquireByName(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName)>(self, a...); }
template <class... A> inline void soundStreamRequestFade(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_SoundStream_RequestFade)>(self, a...); }
template <class... A> inline bool spatialIndexQuerySegmentExcluding(A... a) { return stdcall_<bool, int(::game::exe::fn::other::BSP_SpatialIndex_QuerySegmentExcluding)>(a...); }
template <class... A> inline void sprintf(A... a) { return cdecl_<void, int(::game::exe::fn::other::sprintf)>(a...); }
template <class... A> inline StockRow* stockRowAt(const void* self, A... a) { return thiscall<StockRow*, int(::game::exe::fn::menu::fn_653490)>(self, a...); }
template <class... A> inline uint32_t stockRowCount(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::menu::function_653470)>(self, a...); }
template <class... A> inline void storageOperationResetAvailability(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::storageCheckAgain)>(self, a...); }
template <class... A> inline void streamedDialogManagerClearChannels(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::files::BSP_StreamedDialogManager_ClearChannels)>(self, a...); }
template <class... A> inline int32_t stricmp(A... a) { return cdecl_<int32_t, int(::game::exe::fn::other::stricmp)>(a...); }
template <class... A> inline void* stringBuilderAppendCString(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_StringBuilder_AppendCString)>(self, a...); }
template <class... A> inline void* stringBuilderConstruct(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::BSP_StringBuilder_Construct)>(self, a...); }
template <class... A> inline void stringBuilderDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_StringBuilder_Destroy)>(self, a...); }
template <class... A> inline void stringFloatMapEraseIterator(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_StringFloatMap_EraseIterator_00444490)>(self, a...); }
template <class... A> inline const char* stringFormatStatic(A... a) { return cdecl_<const char*, int(::game::exe::fn::other::BSP_String_FormatStatic)>(a...); }
template <class... A> inline const uint16_t* stringMapCISubscript(const void* self, A... a) { return thiscall<const uint16_t*, int(::game::exe::fn::script::STL_StringMapCI_Subscript)>(self, a...); }
template <class... A> inline void stringVectorAssign(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_StringVector_Assign)>(self, a...); }
template <class... A> inline char* strncpy(A... a) { return cdecl_<char*, int(::game::exe::fn::other::strncpy)>(a...); }
template <class... A> inline const widget_icon_text::Subtitle* subtitleAt(const void* self, A... a) { return thiscall<const widget_icon_text::Subtitle*, int(::game::exe::fn::menu::function_AAC930)>(self, a...); }
template <class... A> inline bool supportManagerFlag8(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::menu::fn_652A30)>(self, a...); }
template <class... A> inline bool supportPanelIsOpen(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::shared::fn_6529E0)>(self, a...); }
template <class... A> inline void supportSitesRebuildAndFilter(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::other::BSP_SupportSites_RebuildAndFilter)>(first, second, a...); }
template <class... A> inline bool szurkeNyilContainsUnit(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::hud::isTarget)>(self, a...); }
template <class... A> inline void tacticalLibraryEntryDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct)>(self, a...); }
template <class... A> inline void tacticalLibraryPreviewClearRotors(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryPreview_ClearRotors)>(self, a...); }
template <class... A> inline void tacticalLibraryPreviewLoadVehicleModel(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::models::BSP_TacticalLibraryPreview_LoadVehicleModel)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenBuildOrderOfBattleList(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_BuildOrderOfBattleList)>(self, a...); }
template <class... A> inline bool tacticalLibraryScreenCountAcademyEntries(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::menu::TacticalLibraryScreen_CountAcademyEntries)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenLeave(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_Leave)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenRefreshEntryDetail(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenResetVehicleClassOrder(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_ResetVehicleClassOrder)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenShowOrderOfBattlePage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_ShowOrderOfBattlePage)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenShowUnlocksPage(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_ShowUnlocksPage)>(self, a...); }
template <class... A> inline void tacticalLibraryScreenToggleView(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_TacticalLibraryScreen_ToggleView)>(self, a...); }
template <class... A> inline bool taggedValueEquals(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::taggedValue::equals)>(self, a...); }
template <class... A> inline void targetObserverDestruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::ai::BSP_TargetObserver_Destruct)>(self, a...); }
template <class... A> inline float teamSupportPointsCap(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::units::highestPoints)>(self, a...); }
template <class... A> inline void textContextClearGlyphChildren(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::removeButtons)>(self, a...); }
template <class R, class... A> inline R textContextEllipsizeUtf16ToWidth(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::hud::BSP_TextContext_EllipsizeUtf16ToWidth)>(self, a...); }
template <class... A> inline void textContextEnsureDrawSections(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::ensureElements)>(self, a...); }
template <class... A> inline float textContextGetNormalizedTextHeight(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight)>(self, a...); }
template <class... A> inline void textContextRebuildCurrentText(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_TextContext_RebuildCurrentText)>(self, a...); }
template <class... A> inline void textContextUpdateUtf16Geometry(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::textContext::updateUtf16Geometry)>(self, a...); }
template <class... A> inline void textContextWriteGlyphQuad(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::textContext::writeGlyphQuad)>(self, a...); }
template <class... A> inline void textEditorSetActive(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::textEditor::setActive)>(self, a...); }
template <class... A> inline map_minimap::TextNode* textEntryLowerBound(const void* self, A... a) { return thiscall<map_minimap::TextNode*, 0x582400>(self, a...); }
template <class... A> inline void textListenerBaseDestroy(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_TextListenerBase_Destroy)>(self, a...); }
template <class... A> inline void textOwnerHandleKeyFallback(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::TextOwner_HandleKeyFallback)>(self, a...); }
template <class... A> inline const char* textScannerPeekToken(const void* self, A... a) { return thiscall<const char*, int(::game::exe::fn::mission::peekWord)>(self, a...); }
template <class... A> inline void textScannerSkipWhitespace(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::hud::BSP_TextScanner_SkipWhitespace)>(self, a...); }
template <class R, class... A> inline R textToLong(A... a) { return cdecl_<R, int(::game::exe::fn::other::fn_BF8417)>(a...); }
template <class... A> inline void textureAtlasLoad(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::loadAtlas)>(self, a...); }
template <class... A> inline void throwException(A... a) { return stdcall_<void, int(::game::exe::fn::other::fn_BF6885)>(a...); }
template <class... A> inline void throwOptionRowsTooLong(A... a) { return cdecl_<void, int(::game::exe::fn::menu::function_5F4A60)>(a...); }
template <class... A> inline void throwScoreRowsTooLong(A... a) { return cdecl_<void, int(::game::exe::fn::menu::function_60F640)>(a...); }
template <class... A> inline const int64_t* timestampSubtract(const void* self, A... a) { return thiscall<const int64_t*, int(::game::exe::fn::other::BSP_Timestamp_Subtract)>(self, a...); }
template <class... A> inline void titleScreenSkip(A... a) { return cdecl_<void, int(::game::exe::fn::other::BSP_TitleScreen_Skip)>(a...); }
template <class... A> inline void tmplByteSboPairVectorResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::TMPL_ByteSboPairVector_Resize)>(self, a...); }
template <class... A> inline void tmplNodeListClear(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::TMPL_NodeList_Clear_005234f0)>(self, a...); }
template <class... A> inline void tmplPointerArrayPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::TMPL_PointerArray_PushBack)>(self, a...); }
template <class... A> inline void tmplPtrArrayPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::TMPL_PtrArray_PushBack_00529900)>(self, a...); }
template <class... A> inline void tmplPtrArrayReserve(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::TMPL_PtrArray_Reserve_00529760)>(self, a...); }
template <class... A> inline void tmplPtrArrayResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::TMPL_PtrArray_Resize_005297c0)>(self, a...); }
template <class... A> inline void tmplPtrFloatIntroSortLoop(const void* first, Word second, A... a) { return fastcall<void, int(::game::exe::fn::other::TMPL_PtrFloat_IntroSortLoop_00524e90)>(first, second, a...); }
template <class... A> inline void tmplRec18ArrayRemoveAtSwapLast(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::TMPL_Rec18Array_RemoveAtSwapLast)>(self, a...); }
template <class... A> inline void tmplRefPtrArrayResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::TMPL_RefPtrArray_Resize_00504960)>(self, a...); }
template <class... A> inline void transformRefreshWorldMatrix(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::node::refreshWorld)>(self, a...); }
template <class... A> inline void treeEraseKey(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::STL_Tree_EraseKey)>(self, a...); }
template <class... A> inline void treeIteratorIncrement(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_TreeIterator_Increment)>(self, a...); }
template <class... A> inline void* treeLboundU16(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::other::STL_Tree_LboundU16_00ad4370)>(self, a...); }
template <class... A> inline void tutorialHintAdvanceBasicStep(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::mission::nextTutorialStep)>(self, a...); }
template <class R, class... A> inline R typeIdGetCounterSingleton(A... a) { return cdecl_<R, int(::game::exe::fn::scene::typeCounter)>(a...); }
template <class... A> inline void typeInfoInitializeRoot(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::rootType)>(self, a...); }
template <class... A> inline void uiContextConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::constructWidget)>(self, a...); }
template <class... A> inline void unitAimTurningGunsToRest(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::weapons::BSP_Unit_AimTurningGunsToRest)>(self, a...); }
template <class R, class... A> inline R unitAtCursor(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::menu::fn_658A60)>(self, a...); }
template <class... A> inline void unitBroadcastControlledAudioFlag(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::Unit_BroadcastControlledAudioFlag)>(self, a...); }
template <class... A> inline void unitBroadcastControlledPartFlag(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::Unit_BroadcastControlledPartFlag)>(self, a...); }
template <class... A> inline pick_counters::UnitDistanceRecord* unitDistanceRecordSet(const void* self, A... a) { return thiscall<pick_counters::UnitDistanceRecord*, int(::game::exe::fn::other::BSP_UnitDistanceRecord_Set)>(self, a...); }
template <class R, class... A> inline R unitFormationLeader(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::entity::leaderOf)>(self, a...); }
template <class R, class... A> inline R unitGroupMemberAt(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::unitGroup::memberAt)>(self, a...); }
template <class... A> inline float unitInstanceGetHealth(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::entity::health)>(self, a...); }
template <class... A> inline void* unitInstanceGetPartsObject(const void* self, A... a) { return thiscall<void*, int(::game::exe::fn::unitInstance::getPartsObject)>(self, a...); }
template <class... A> inline bool unitInstanceIsAliveAndVisible(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::entity::isAliveAndVisible)>(self, a...); }
template <class... A> inline bool unitInstanceIsLocalPlayerRole(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::unit::isLocalPlayersRole)>(self, a...); }
template <class... A> inline void unitInstanceIssueOrder(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_UnitInstance_IssueOrder)>(self, a...); }
template <class... A> inline void unitInstanceSendRoleTransfer(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::message::sendRole)>(self, a...); }
template <class... A> inline bool unitIsFormationFollower(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::unit::isFormationFollower)>(self, a...); }
template <class... A> inline bool unitIsLocalPlayerUnit(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_Unit_IsLocalPlayerUnit)>(self, a...); }
template <class... A> inline bool unitIsRoleOpenToSlot(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::unit::roleOpenToSlot)>(self, a...); }
template <class... A> inline bool unitIsSelectableForControl(const void* first, Word second, A... a) { return fastcall<bool, int(::game::exe::fn::entity::isSelectable)>(first, second, a...); }
template <class... A> inline bool unitIsSquadronFlightLeader(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::plane::isLeader)>(self, a...); }
template <class... A> inline void unitLibraryScreenReleaseModelParts(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::models::BSP_UnitLibraryScreen_ReleaseModelParts)>(self, a...); }
template <class... A> inline void unitLibraryScreenResetSelection(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_UnitLibraryScreen_ResetSelection)>(self, a...); }
template <class... A> inline void unitLibraryScreenToggleDescription(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::UnitLibraryScreen_ToggleDescription)>(self, a...); }
template <class... A> inline void unitListEraseNode(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::list::erase)>(self, a...); }
template <class... A> inline int32_t unitLossCountingSlot(const void* self, A... a) { return thiscall<int32_t, int(::game::exe::fn::mission::lossSlot)>(self, a...); }
template <class... A> inline void unitPickSelectionConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::UnitPickSelection_Construct)>(self, a...); }
template <class... A> inline bool unitSensorsDetectUnit(const void* first, Word second, A... a) { return fastcall<bool, int(::game::exe::fn::other::BSP_Unit_SensorsDetectUnit)>(first, second, a...); }
template <class... A> inline void unitVectorPushBack(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_PointerVector_PushBack_00647c20)>(self, a...); }
template <class... A> inline uint32_t unmatched(A... a) { return cdecl_<uint32_t, int(::game::exe::fn::crt::invalidParameter)>(a...); }
template <class... A> inline void updateCallout(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::function_63B5E0)>(self, a...); }
template <class... A> inline float vector2fLength(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::effects::Vector2f_Length)>(self, a...); }
template <class... A> inline float vector2fLengthWithCutoff(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff)>(self, a...); }
template <class... A> inline const Vec2* vector2fScaleToLength(const void* first, Word second, A... a) { return fastcall<const Vec2*, int(::game::exe::fn::other::BSP_Vector2f_ScaleToLength)>(first, second, a...); }
template <class... A> inline bool vector3ExactEquals(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_Vector3_ExactEquals)>(self, a...); }
template <class... A> inline float vector3LengthFloatThreshold(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::math::length)>(self, a...); }
template <class... A> inline float vector3fLength(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::other::BSP_Vector3f_Length)>(self, a...); }
template <class... A> inline float vector3fLengthSquared(const void* self, A... a) { return thiscall<float, int(::game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30)>(self, a...); }
template <class... A> inline const Vec3* vector3fNormalize(const void* first, Word second, A... a) { return fastcall<const Vec3*, int(::game::exe::fn::other::BSP_Vector3f_Normalize)>(first, second, a...); }
template <class... A> inline const Vec3* vector3fScaleToLength(const void* first, Word second, A... a) { return fastcall<const Vec3*, int(::game::exe::fn::other::BSP_Vector3f_ScaleToLength)>(first, second, a...); }
template <class... A> inline const Vec3* vector3fSubtractTo(const void* self, A... a) { return thiscall<const Vec3*, int(::game::exe::fn::other::BSP_Vector3f_SubtractTo)>(self, a...); }
template <class R, class... A> inline R vector3fTransformAffinePoint(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::ship::showImpact)>(self, a...); }
template <class... A> inline void vectorCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::scene::STL_Vector_CopyConstruct)>(self, a...); }
template <class R, class... A> inline R vehicleClassGetOrCreate(const void* first, Word second, A... a) { return fastcall<R, int(::game::exe::fn::unitClass::byNumber)>(first, second, a...); }
template <class... A> inline void vehicleClassLuaGetNameOrNoUnlock(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::script::BSP_VehicleClassLua_GetNameOrNoUnlock)>(self, a...); }
template <class... A> inline bool vfsResolveExistingName(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::effects::resolveName)>(self, a...); }
template <class... A> inline void voiceManagerUpdate(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::BSP_VoiceManager_Update)>(self, a...); }
template <class... A> inline void voiceManagerUpdateSoundFade(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::BSP_VoiceManager_UpdateSoundFade)>(self, a...); }
template <class... A> inline void voiceManagerUpdateTimedSequence(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::BSP_VoiceManager_UpdateTimedSequence)>(self, a...); }
template <class... A> inline void voicePanelResetRows(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::sound::VoicePanel_ResetRows)>(self, a...); }
template <class... A> inline uint32_t warningTree20AllocateBlankNode(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::STL_WarningTree20_AllocateBlankNode_005a0220)>(self, a...); }
template <class... A> inline bool weaponControllerHasDepthChargeOrdnance(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::armedPlane::carriesDepthCharge)>(self, a...); }
template <class... A> inline bool weaponControllerHasGeneralBombOrdnance(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::armedPlane::carriesBombs)>(self, a...); }
template <class... A> inline bool weaponControllerHasRocketKind33(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::armedPlane::carriesRocket)>(self, a...); }
template <class... A> inline bool weaponControllerHasTorpedoOrdnance(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::armedPlane::carriesTorpedo)>(self, a...); }
template <class... A> inline uint32_t weaponDirectorCurrentCommand(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::director::currentOrder)>(self, a...); }
template <class... A> inline float* weatherFloatMapLookupOrInsert(const void* self, A... a) { return thiscall<float*, int(::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert)>(self, a...); }
template <class... A> inline library_hints::CooldownNode* weatherFloatMapLowerBound(const void* self, A... a) { return thiscall<library_hints::CooldownNode*, int(::game::exe::fn::ocean::BSP_WeatherFloatMap_LowerBound)>(self, a...); }
template <class R, class... A> inline R wideStringConcat(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_WideString_Concat)>(self, a...); }
template <class R, class... A> inline R wideStringConstructFromCString(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_WideString_ConstructFromCString)>(self, a...); }
template <class... A> inline void wideStringCopyConstruct(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::copyWide)>(self, a...); }
template <class... A> inline void wideStringResize(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::menu::resizeWide)>(self, a...); }
template <class... A> inline const void* wideStringSubstring(const void* self, A... a) { return thiscall<const void*, int(::game::exe::fn::other::BSP_WideString_Substring)>(self, a...); }
template <class... A> inline void wordArrayReserve(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::BSP_WordArray_Reserve)>(self, a...); }
template <class... A> inline uint32_t xenonSystemManagerFindSlotForInvitee(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::BSP_XenonSystemManager_FindSlotForInvitee)>(self, a...); }
template <class... A> inline uint32_t xenonSystemManagerGetAcceptedInviteInfo(const void* self, A... a) { return thiscall<uint32_t, int(::game::exe::fn::other::BSP_XenonSystemManager_GetAcceptedInviteInfo)>(self, a...); }
template <class R, class... A> inline R xenonSystemManagerGetActiveUserSlot(const void* self, A... a) { return thiscall<R, int(::game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot)>(self, a...); }
template <class... A> inline const char* xenonSystemManagerGetSelectedUsername(const void* self, A... a) { return thiscall<const char*, int(::game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername)>(self, a...); }
template <class... A> inline bool xenonSystemManagerHasSelectedUser(const void* self, A... a) { return thiscall<bool, int(::game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser)>(self, a...); }
template <class... A> inline void xlenThrow(const void* self, A... a) { return thiscall<void, int(::game::exe::fn::other::STL_xlen_throw_00a9d480)>(self, a...); }
template <class... A> inline uint64_t rewardsScreenGetSelectedXuid(const void* self, A... a) { return thiscall<uint64_t, int(::game::exe::fn::menu::selectedXuid)>(self, a...); }
template <class... A> inline uint64_t xenonSystemManagerGetOnlineXuid(const void* self, A... a) { return thiscall<uint64_t, int(::game::exe::fn::network::XenonSystemManager_GetOnlineXuid)>(self, a...); }
}  // namespace gui::game
