// globals.h - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.
// The variables of the game that our C++ reads or writes: exe::helmDelay() = 4.
#pragma once
#include "call_conv.h"

namespace exe {
inline float& gameTime() { return variable<float>(0xF876A4); }   // seconds of the mission (mission, AI, weapons)
inline float& clockA8() { return variable<float>(0xF876A8); }   // ? the float after gameTime; turret noteAim (859830) stores it as the time of an aim
inline s32& stepNumber() { return variable<s32>(0xF876B0); }   // fixed steps since the start (ai/ai/game_calls.h reads it as volatile uint32_t)
inline s32& helmDelay() { return variable<s32>(0xE0B51C); }   // steps between an order and its effect
inline game::Vec3& nowhere() { return variable<game::Vec3>(0xF87574); }   // the place of a unit that has none
inline float& liftRoom() { return variable<float>(0xE08FC8); }   // metres ? around the lift where no plane may stand
inline u32& theGame() { return variable<u32>(0xE188A8); }   // the Game object (pointer)
inline u32& playerObject() { return variable<u32>(0xE188D8); }   // what the local player steers (pointer)
inline u32& modifiers() { return variable<u32>(0xF88C30); }   // the Modifiers object (pointer)
inline u8& modifiersOn() { return variable<u8>(0xE0C978); }
inline float& torpedoYawSearch() { return variable<float>(0xE0B588); }   // how far beside the course a tube may point
inline float& stepSeconds() { return variable<float>(0xF876AC); }   // length of a fixed step
inline u32& pictureParity() { return variable<u32>(0xF876B8); }
inline float& releaseSpeed() { return variable<float>(0xE08E54); }
inline u32& firingPlaneList() { return variable<u32>(0xF87278); }   // list head
inline u8& anyHoming() { return variable<u8>(0xF874FD); }
inline u32& view() { return variable<u32>(0xE198C4); }   // the view / HUD root (pointer)
inline u32& missionEvents() { return variable<u32>(0xF8A0C4); }   // (pointer)
inline u32& orders() { return variable<u32>(0xE08EF8); }   // the order objects, 8 bytes each, in the order of enum Order
inline float& reloadSpeed() { return variable<float>(0xE08178); }
inline s32& nextDummy() { return variable<s32>(0xE19ABC); }   // numbers 0 .. 250, then again from 0
inline u8& showsAll() { return variable<u8>(0xF87152); }
inline u32& targetOrders() { return variable<u32>(0xE092C8); }   // table
inline u32& targetRanks() { return variable<u32>(0xE19BF8); }   // table
inline u32& shotKindNames() { return variable<u32>(0xE08E58); }   // table
inline u32& moviePlayer() { return variable<u32>(0xE18D48); }   // (pointer)
inline u32& helpBar() { return variable<u32>(0xE1930C); }   // (pointer)
inline u32& networkSession() { return variable<u32>(0xF8A2FC); }   // (pointer)
inline u32& users() { return variable<u32>(0xF8ABE8); }   // (pointer)
inline u32& inputDevices() { return variable<u32>(0xF8BBF4); }   // (pointer)
inline u32& settingsObject() { return variable<u32>(0xF88980); }   // (pointer)
inline u32& returnToBaseOrder() { return variable<u32>(0xE08F98); }   // the order object for "return to base" (orders + 20 x 8)
inline u32& attackMoveOrder() { return variable<u32>(0xE08F78); }   // orders + 16 x 8; attackMoveColour reads a colour there
inline u32& timer() { return variable<u32>(0x1090AB0); }   // the high-resolution clock object (slot 8: ticks and ticks per second)
inline u32& application() { return variable<u32>(0x109CF04); }   // (pointer) the application object
namespace categories {
inline u32& artillery() { return variable<u32>(0xE0A4F8); }   // a list of categories, kNoCategory at the end; the C++ uses its address
inline u32& antiAir() { return variable<u32>(0xE0A510); }   // as artillery
inline u32& torpedoes() { return variable<u32>(0xE0A520); }   // as artillery
inline u32& depthCharges() { return variable<u32>(0xE0A528); }   // as artillery
}  // namespace categories
namespace skills {
inline u32& bullet() { return variable<u32>(0xE19998); }   // SkillTable<BulletSkill> (pointer)
inline u32& depthCharge() { return variable<u32>(0xE19988); }   // SkillTable<DepthChargeSkill> (pointer)
inline u32& torpedo() { return variable<u32>(0xE1998C); }   // SkillTable<TorpedoSkill> (pointer)
inline u32& spot() { return variable<u32>(0xE199A0); }   // SkillTable<SpotSkill> (pointer)
inline u32& aimErrors() { return variable<u32>(0xE19994); }   // (pointer)
}  // namespace skills
namespace strings {
inline u8& type() { return variable<u8>(0xCE4AD0); }   // "Type"
inline u8& empty() { return variable<u8>(0xCE3A0C); }   // ""
inline u8& dot() { return variable<u8>(0xCE3A70); }   // "."
inline u8& bar() { return variable<u8>(0xCF58FC); }   // " |"
inline u8& limboMessage() { return variable<u8>(0xE19476); }   // the text shown when the settings have none (? guessed from its one use in hud_screens.cpp)
inline u8& attackMove() { return variable<u8>(0xCECCA8); }   // "attackmove" (the order name slot 91 of a unit is asked with)
}  // namespace strings
namespace imports {
inline u32& interlockedIncrement() { return variable<u32>(0xCE221C); }   // import slot
inline u32& interlockedDecrement() { return variable<u32>(0xCE2220); }   // import slot
inline u32& enterCriticalSection() { return variable<u32>(0xCE2218); }   // import slot
inline u32& leaveCriticalSection() { return variable<u32>(0xCE2210); }   // import slot
inline u32& getSystemMetrics() { return variable<u32>(0xCE230C); }   // import slot
inline u32& getDoubleClickTime() { return variable<u32>(0xCE2308); }   // import slot
}  // namespace imports
namespace menus {
inline u32& main() { return variable<u32>(0xE198AC); }   // (pointer)
inline u32& network() { return variable<u32>(0xE198B4); }   // (pointer)
inline u32& options() { return variable<u32>(0xE198B8); }   // (pointer)
}  // namespace menus
namespace screens {
inline u32& table() { return variable<u32>(0xE18B60); }   // number of a screen -> screen
inline u32& tableEnd() { return variable<u32>(0xE18CDC); }
inline u32& savedList() { return variable<u32>(0xE19664); }   // the screens that were there before the pause
inline u32& savedInput() { return variable<u32>(0xE19674); }
inline u32& level3List() { return variable<u32>(0xE18D18); }   // 0xE18CE8 + 16 x 3
}  // namespace screens
namespace hud {
inline u32& markerColourNames() { return variable<u32>(0xE08C90); }   // 6 texts: Red_Icon, Blue_Icon, Yellow_Icon, White_Icon, Coffe_Icon, Unknown_Icon
}  // namespace hud
namespace sky {
inline u32& sunFlareState() { return variable<u32>(0xE081A0); }   // ? guessed from its one use in hud_screens.cpp
}  // namespace sky
namespace settings {
inline float& debugCameraValue() { return variable<float>(0xF889B4); }   // ? guessed from its one use in hud_screens.cpp
inline u8& padShaking() { return variable<u8>(0xF889C0); }
}  // namespace settings
namespace pause {
inline s32& networkRow() { return variable<s32>(0xE19550); }   // the row chosen in the network pause
}  // namespace pause
namespace input {
inline u32& manager() { return variable<u32>(0xF8BBF8); }   // (pointer) the InputManager: actions, contexts (own/input/input.h)
inline u32& afterUpdate() { return variable<u32>(0xF8BBFC); }   // a function called after every input::update, or 0
inline u8& shakesPads() { return variable<u8>(0xE12F2C); }   // 0: pads do not shake (own/input/shaking.cpp)
inline u8& mouseInverted() { return variable<u8>(0xF8BC04); }
inline float& mouseSpeed() { return variable<float>(0xE12FB0); }   // percent
inline float& tapSeconds() { return variable<float>(0xE12F20); }   // shorter than this: a tap; longer: a hold
inline float& repeatSeconds() { return variable<float>(0xE12F24); }   // held this long: repeats begin
inline float& repeatStepSeconds() { return variable<float>(0xE12F28); }   // then one repeat every this many seconds
inline char& keyboardName() { return variable<char>(0xD5B6FC); }   // "Keyboard"
}  // namespace input
namespace shipUnit {
inline u32& controlledUnit() { return variable<u32>(0xE188DC); }
}  // namespace shipUnit
namespace unitLife {
inline u8& deathsAreSent() { return variable<u8>(0xE0AF20); }
}  // namespace unitLife
namespace physics {
inline u32& kinds() { return variable<u32>(0xE19A98); }
inline u32& kindsEnd() { return variable<u32>(0xE19AA4); }
inline u32& parserInUse() { return variable<u32>(0xE19A90); }
inline u32& engine() { return variable<u32>(0x109E9FC); }
inline u32& convexTestInUse() { return variable<u32>(0x109E9F4); }
inline u32& convexTest() { return variable<u32>(0x109EA48); }
inline u32& ballRay() { return variable<u32>(0xE174EC); }
inline u32& brickRay() { return variable<u32>(0xE174E8); }
inline u32& convexRay() { return variable<u32>(0xE17448); }
}  // namespace physics
namespace weather {
inline float& waveHeight() { return variable<float>(0x109FF00); }   // sea state of the mission: wave height (ship_wake, ship hydro WAVEROLL)
inline float& choppiness() { return variable<float>(0x109FF04); }   // sea state: choppiness
inline u8& isRaining() { return variable<u8>(0x109FF08); }   // 1 while it rains
}  // namespace weather
namespace ship {
inline u32& zoneAround() { return variable<u32>(0xF874F0); }
inline u32& moveCommand() { return variable<u32>(0xE08FA0); }
inline float& lookNow() { return variable<float>(0xF874B8); }
inline u32& categoryNamed() { return variable<u32>(0xE0B590); }
inline u32& initModel() { return variable<u32>(0xE1AEA0); }
inline u32& tables() { return variable<u32>(0xF874BC); }
inline u32& updateSubmarine() { return variable<u32>(0xF8D39C); }
}  // namespace ship
namespace buoys {
inline s32& count() { return variable<s32>(0xF874F4); }   // ? buoys counted in buildings.cpp
}  // namespace buoys
namespace weaponGroups {
inline -& red() { return variable<->(0xE192F4); }   // lifted
}  // namespace weaponGroups
namespace mission {
inline -& partyNames() { return variable<->(0xE0B080); }   // lifted
inline -& awards() { return variable<->(0xE19900); }   // lifted; pointer to the list of medals; its map starts at +10
inline -& sounds() { return variable<->(0xF8BBD8); }   // lifted
inline -& dialogs() { return variable<->(0xF8BBCC); }   // lifted
inline -& loudness() { return variable<->(0xF889A0); }   // lifted
inline -& windowIsAway() { return variable<->(0xE188AE); }   // lifted
inline -& pausedForWindow() { return variable<->(0xE188BC); }   // lifted
inline -& languages() { return variable<->(0xF88974); }   // lifted
inline -& screenSizes() { return variable<->(0xF8895C); }   // lifted
inline -& antialiasList() { return variable<->(0xF88968); }   // lifted
inline -& fileSystem() { return variable<->(0x109CEEC); }   // lifted
inline -& unitTableCount() { return variable<->(0xF88BC0); }   // lifted
inline -& objectiveLists() { return variable<->(0xE196CC); }   // lifted
inline -& lastMissionName() { return variable<->(0xE19798); }   // lifted
inline -& lastMissionTitle() { return variable<->(0xE197A0); }   // lifted
inline -& unitStock() { return variable<->(0xE18680); }   // lifted
inline -& translator() { return variable<->(0xF8BC4C); }   // lifted
inline -& storage() { return variable<->(0x109CECC); }   // lifted; pointer
inline -& scrambled() { return variable<->(0x109CEE4); }   // lifted
inline -& numberOfReference() { return variable<->(0x109CEDC); }   // lifted
inline -& whenDone() { return variable<->(0xF87458); }   // lifted
inline -& rewritesCheckpoint() { return variable<->(0xF87455); }   // lifted
inline -& whenSettingsRead() { return variable<->(0xF88958); }   // lifted
inline -& renderer() { return variable<->(0xF8D394); }   // lifted; pointer
inline -& entityIds() { return variable<->(0xF89A08); }   // lifted
inline -& otherEntityIds() { return variable<->(0xF89A5C); }   // lifted
}  // namespace mission
}  // namespace exe
