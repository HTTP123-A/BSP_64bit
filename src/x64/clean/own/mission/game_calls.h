// game_calls.h - the functions, tables and variables of the translated game that the mission and save subject uses. Addresses stand here and in the
// tables of replaced functions, nowhere else. When a function here gets its own C++, its line goes away.
#pragma once
#include "../shared/containers.h"

namespace mission::calls {
using game::u32;
// ---- the game's objects
constexpr u32 kGame = 0xE188A8, kHud = 0xE198C4;                           // pointers
constexpr u32 kGlobalConfig = 0x432650;                                    // () -> the settings of globals.lua
constexpr u32 kPlaySoundThrottled = 0x8DD460;
constexpr u32 kAppendNarrative = 0x734870;
constexpr u32 kSendToPeer = 0x770B50;
constexpr u32 kObserverIsPair = 0x694AF0, kObserverAddPair = 0x694A60, kObserverRemovePair = 0x6952A0, kObserverOwnerDestruct = 0x695870;

// ---- markers in the world
constexpr u32 kMarkerBindUnit = 0x6DE3D0, kMarkerBindPlace = 0x6DE3E0, kMarkerDropUnit = 0x6DE3F0, kMarkerDropPlace = 0x6DE4C0;

// ---- objectives
constexpr u32 kObjectiveConstruct = 0x8DD5C0, kObjectiveSetTable = 0xD1610C;
constexpr u32 kAddUnitOrGroup = 0x8DF9B0, kRemoveUnitOrGroup = 0x8DFC00;
constexpr u32 kApplyAddUnit = 0x8E0060, kApplyRemoveUnit = 0x8E00B0;
constexpr u32 kMessageAdd = 0x8DD6A0, kMessageAddEnd = 0x8DC7A0, kMessageAddPlace = 0x8DD8C0, kMessageAddPlaceEnd = 0x8DCCC0;
constexpr u32 kMessageRemovePlace = 0x8DD970, kMessageRemovePlaceEnd = 0x8DCE40, kMessageCompleted = 0x8DDA20, kMessageCompletedEnd = 0x8DCFA0;
constexpr u32 kMessageFailed = 0x8DDB00, kMessageFailedEnd = 0x8DD120;

// ---- scores
constexpr u32 kPartyNames = 0xE0B080, kCategoryNames = 0xE0B590;          // tables of texts: 4 parties, 19 categories of units
constexpr u32 kAwards = 0xE19900;                                          // pointer to the list of medals; its map starts at +10
constexpr u32 kFindAward = 0x50FC30;
constexpr u32 kGrantAward = 0x90EDE0;
constexpr u32 kDamagePoints = 0x911CE0, kKillPoints = 0x911C00, kSuicidePoints = 0x910570;
constexpr u32 kNotifyUnit = 0x927F60;                                       // counts the time of the unit until now
constexpr u32 kSyncProfileCounters = 0x90FA40, kOnlineStatistics = 0xF8A2FC, kResetOnlineStatistics = 0x994310;
constexpr u32 kRelation = 0x803510;                                        // (side, other side): 0 = own, 1 = enemy, 2 = neutral
constexpr u32 kLossSlot = 0x9FFD20;                                        // place in the records of the player who loses this unit
constexpr u32 kFreshPlace = 0x414DB0, kUnitHealth = 0x923BE0;              // the second: 0 .. 1
constexpr u32 kHasDepthCharges = 0x779AA0, kWeaponSlot = 0x779A00;         // ? of the first
constexpr u32 kTime = 0xF876A4;                                            // seconds of the mission

// ---- states of the game, pause
constexpr u32 kAddState = 0x4D3ED0;                                        // (pointer to the state), this = queue
constexpr u32 kPromptScreen = 0x425D10, kInput = 0x4BEC00;                 // () -> object
constexpr u32 kUpdateInput = 0xA92C40, kRefreshInput = 0xA93020;           // (seconds); ()
constexpr u32 kSounds = 0xF8BBD8, kDialogs = 0xF8BBCC, kFilms = 0xE18D48, kRenderResources = 0xF8D39C;                           // pointers
constexpr u32 kFindSoundClass = 0xA7ACF0, kPauseSoundClass = 0xA7F890, kSetLoudness = 0xA7A440;                                 // (name) -> class; (class, paused); (factor)
constexpr u32 kPauseDialogs = 0xA77760, kAllowVibration = 0xA94C50;        // (paused); cl = allowed
constexpr u32 kNoVibration = 0xF889C0, kLoudness = 0xF889A0, kViewFactor = 0xF889B4;                                             // settings
constexpr u32 kWindowIsAway = 0xE188AE, kPausedForWindow = 0xE188BC;       // bytes
constexpr u32 kOpenPauseMenu = 0x5FF0D0, kClosePauseMenu = 0x5FD440, kNextTutorialStep = 0x54E440;
constexpr u32 kHidePanels = 0x4D6480, kShowMissionHud = 0x4C9CA0;          // (Vector<s32>*, hidden); (0)
constexpr u32 kReleaseDynamics = 0x447060, kCheckPlayers = 0x4D87B0;
constexpr u32 kApplyActivations = 0x903670, kListLocalUnits = 0x4C3CB0;
constexpr u32 kPlayFilm = 0x4F8A20, kWhenFilmEnds = 0x4F8970, kFilmEnded = 0x4F89D0;                                             // (film, 0, volume, 0); (function); that function
constexpr u32 kChangeSounds = 0x4CD610, kReleaseResult = 0x4CC510;         // (1); this = the pointer to it
constexpr u32 kReloadMission = 0x772610, kCloseMenus = 0x4DB190, kLeaveSession = 0x4CCCC0, kShowTitle = 0x4C9A70;
constexpr u32 kClearUnitLinks = 0x4BF8E0, kListener = 0xE188DC, kSetListener = 0xB0D7B0;
constexpr u32 kCreateUnit = 0x46DC10, kShareUnits = 0x4C3840;              // this = kUnitStock
constexpr u32 kSetCameraAngle = 0xB6FBB0;

// ---- warnings: spoken reports
constexpr u32 kWarnings = 0xF8A0C4;                                        // pointer
constexpr u32 kWarningTable = 0xD1B104, kPowerupWarningTable = 0xD1B4B0, kNewUnitWarningTable = 0xD1B460, kExitWarningTable = 0xD1B344, kExitLinkTable = 0xD1B32C, kTextWarningTable = 0xD1B4F8;
constexpr u32 kEventTextTable = 0xD1AFE4, kEventTable = 0xD1AF18, kClipTable = 0xCF0DD0, kFreeLinkTable = 0xCE75CC;
constexpr u32 kMakeUnitWarning = 0x973BA0, kMakeTextWarning = 0x975AC0, kMakeConfirmWarning = 0x975540;                       // constructors: (unit, 0); (text); (unit, kind)
constexpr u32 kReportWarning = 0x9763E0, kTakeFromList = 0x96C280;         // (warning), takes it; this = list, (pointer to the warning)
constexpr u32 kVariantsOf = 0x8EC460, kPickVariant = 0x979B50, kNameOfUnitVoice = 0x97D650, kAddClip = 0x976B00;                 // (type) -> list; (list) -> String*; (String*, unit); (String*)
constexpr u32 kPlayVoice = 0x5BBC10, kPlayVoiceAt = 0x5BBDC0, kFindVoice = 0x705E00;                                            // (clips, speaker, reporter); (clip by value, unit); (String*, 0) -> number
constexpr u32 kQuietUntil = 0x975C40, kRaidSoundOf = 0x975D00, kStartRaidSound = 0x96C070, kStopEffect = 0x867B10;             // map[unit] -> float*; map[unit] -> entry; (entry, unit); ()
constexpr u32 kMutedUnit = 0x77EDF0;                                       // map[unit] -> u8*
constexpr u32 kKnownRelation = 0x803CE0;                                   // ecx = side, edx = unit: as above, 3 = the side does not know it
constexpr u32 kIsSmallBoat = 0x827F70;                                     // this = class of the unit
constexpr u32 kListenersOf = 0x980150;                                     // map[channel] -> Tree*
constexpr u32 kLinkUnit = 0x694A60, kUnlinkUnit = 0x6952A0, kEndLink = 0x4B7EF0;     // ecx = unit, edx = link; this = link

// ---- options.txt, languages
constexpr u32 kOpenFile = 0xBF838E, kSeekFile = 0xBFB72B, kPlaceInFile = 0xBFB636, kReadFromFile = 0xBFB483, kCloseFile = 0xBF8081;        // fopen, fseek, ftell, fread, fclose
constexpr u32 kOptionsPath = 0x8D5150;                                     // (String* out)
constexpr u32 kLanguages = 0xF88974, kScreenSizes = 0xF8895C, kAntialiasList = 0xF88968;                                         // arrays
constexpr u32 kHighestShaderModel = 0xB200B0, kListAntialias = 0xB295C0;   // (); (pixel format)
constexpr u32 kListFiles = 0x886280, kFileSystem = 0x109CEEC;              // (List<String>* out, folder, end, 0); pointer
constexpr u32 kOpenScanner = 0xBEF2E0, kEndScanner = 0xBEF220, kPeekWord = 0xBEE8E0, kTakeWord = 0xBEE800, kScanText = 0xBEF020;     // (String by value, 0); (); () -> word; (); (u8* isFine) -> text
constexpr u32 kHintsOwner = 0x4C1E90;                                      // () -> object
constexpr u32 kUnitTable = 0xF88A50, kUnitTableCount = 0xF88BC0;

// ---- lists of the debriefing
constexpr u32 kObjectiveLists = 0xE196CC, kLastMissionName = 0xE19798, kLastMissionTitle = 0xE197A0;                           // ? the last two
constexpr u32 kClearBits = 0x5F6190, kAppendBit = 0x49F2D0, kSendGameSetup = 0x773860;

// ---- powerups
constexpr u32 kPowerups = 0xF88C30, kPowerupsTable = 0xD1629C;             // the first: pointer
constexpr u32 kPowerupsOn = 0xE0C978;                                      // setting of the lobby
constexpr u32 kNeedUnitClass = 0x95BA60, kUnitStock = 0xE18680, kAddToStock = 0x46BE90;                                         // loads a class for a party; pointer; (class)
constexpr u32 kIsFixed = 0x9FE0B0, kControlledUnit = 0xE188D8;             // the second: pointer
constexpr u32 kSlotOfClass = 0x617030, kExpireModifier = 0x8E8C30;
constexpr u32 kMessagePowerup = 0x8E6E00, kMessageBase = 0x75B430, kMessagePowerupTable = 0xD0366C, kMessageTable = 0xCE4974;
constexpr u32 kMessageModifier = 0x8E6FB0, kMessageModifierEnd = 0x7658C0, kSendToAll = 0x76A9F0;
constexpr u32 kRefreshPowerupMenu = 0x61B0F0;

// ---- profile and storage
constexpr u32 kProfileTable = 0xD08D1C;                                    // table of functions of a profile
constexpr u32 kSeenHints = 0x4C1E90;                                       // () -> the hints that were shown in this mission
constexpr u32 kSettings = 0xF88980, kResetControls = 0x8D4820, kResetGameSettings = 0x8D41C0, kWriteSettings = 0x8D64A0;
constexpr u32 kCheckpoints = 0x425C20, kRefreshCheckpoint = 0x4374F0, kClearCheckpoint = 0x437C70, kSaveNow = 0x4389F0, kWriteOthers = 0x437C60;
constexpr u32 kCanSave = 0xF8ABE8;                                         // pointer to an object with an answer at +120
constexpr u32 kNoContinuation = 0xBD53C0, kCloseScripts = 0xB65E80, kOpenScripts = 0xB6A020, kRunText = 0xB65EF0, kConstructScripts = 0xB66BD0, kEndScripts = 0xB669A0, kRunFile = 0xB69D40;
constexpr u32 kStorageTable = 0xD68C10, kStorageBase = 0xBD47B0, kStorageBaseEnd = 0xBD4270;
constexpr u32 kPack = 0xBC9610, kUnpack = 0xBC94D0;                         // zlib: (to, its size, from, length) -> 0 = done
constexpr u32 kUnitClasses = 0x437F50, kUnitClass = 0x964790;              // the list, and one of its classes: (index, is created when missing)
constexpr u32 kTranslator = 0xF8BC4C, kTranslate = 0xA9FAD0;               // pointer; (result in wide characters, key)
constexpr u32 kFileWriterTable = 0xCE4104;
constexpr u32 kStorage = 0x109CECC;                                        // pointer
constexpr u32 kAppendText = 0xBD49B0, kWriteToFile = 0xBFB08B;              // the second: fwrite
constexpr u32 kScrambled = 0x109CEE4, kNumberOfReference = 0x109CEDC;       // the second: pointer to a function
constexpr u32 kReadPartTable = 0xCE3768, kWritePartTable = 0xCE3794;
constexpr u32 kAfterStorage = 0x6ADB50;                                    // (function) calls it when the storage is ready
constexpr u32 kStorageWriteTwo = 0xBD3DC0, kStorageWriteOne = 0xBD3E10, kStorageRead = 0xBD3D70;
constexpr u32 kWhenDone = 0xF87458, kRewritesCheckpoint = 0xF87455;        // what the caller of a read or write wants to be called
constexpr u32 kWhenSettingsRead = 0xF88958, kSettingsRead = 0x8D79A0, kStorageCheckAgain = 0xBD3450;
constexpr u32 kInputSettings = 0x5547D0, kReadKeyboard = 0x6ABA50, kWriteKeyboard = 0x6A51C0;
constexpr u32 kWriteOptionsText = 0x8D6170;                                // options.txt, read by the game before there is a profile
constexpr u32 kSetXboxCompatible = 0x8D44C0;
constexpr u32 kRenderer = 0xF8D394;                                        // pointer
constexpr u32 kSettingsWritten = 0x7FA220, kProfileWritten = 0x7F8920, kProfileRead = 0x7FEFE0;

// ---- values of the scripts (Lua): the game's wrapper of a place on the stack of a state
constexpr u32 kGlobalsOf = 0xB67980, kValueEnd = 0xB67700, kValueType = 0xB65F80;
constexpr u32 kValueAtName = 0xB67800, kValueAtIndex = 0xB67720, kValueAssign = 0xB67690;
constexpr u32 kNumber = 0xB66270, kYesNo = 0xB66250, kNewTable = 0xB67930, kPushNil = 0xB66430;
constexpr u32 kSetTableAtName = 0xB67580, kSetTableAtIndex = 0xB66670, kSetNumberAtName = 0xB67400, kSetNumberAtIndex = 0xB66580, kSetYesNoAtIndex = 0xB66530;
constexpr u32 kFirstPair = 0xB67080, kNextPair = 0xB67190, kPairsOver = 0xB66420;
constexpr u32 kIsWhole = 0xB66A60, kAsWhole = 0xB66290, kAsText = 0xB662B0, kAsUserdata = 0xB662D0, kAsPointer = 0xB662E0;
constexpr u32 kSetTextAtName = 0xB66790, kSetTextAtIndex = 0xB66740, kSetNilAtName = 0xB67350, kSetYesNoAtName = 0xB673A0;
constexpr u32 kSetValueAtName = 0xB675D0, kSetValueAtIndex = 0xB666C0, kSetUserdataAtName = 0xB67530, kSetUserdataAtIndex = 0xB66620;
constexpr u32 kEntityIds = 0xF89A08, kOtherEntityIds = 0xF89A5C;           // number -> entity
}  // namespace mission::calls
