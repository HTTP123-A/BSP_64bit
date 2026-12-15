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
