// vtables.h - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.
// Class tables of the game (the first word of an object) and the places of functions in them (vcall<void, exe::slot::unit::afterPlacing>).
#pragma once
#include "call_conv.h"

namespace exe::vtable {
constexpr u32 Mesh = 0xD62D60;   // scene/mesh.h Mesh = render Geometry
constexpr u32 CountedObject = 0xD5C104;   // what an ending counted object has last
constexpr u32 Mount = 0xD08BB0;   // weapons/guns mount
constexpr u32 GunModeMessage = 0xCFDE3C;   // the message that tells the others a gun changed its fire mode
constexpr u32 LineOfFirePredicate = 0xCFDC04;   // weapons/guns installLineOfFire
constexpr u32 Bomb = 0xCF9438;   // weapons/parts/births.cpp
constexpr u32 Bomb_at10 = 0xCF941C;   // weapons/parts/births.cpp
constexpr u32 Bomb_at24 = 0xCF9414;   // weapons/parts/births.cpp
constexpr u32 Bomb_at170 = 0xCF9410;   // weapons/parts/births.cpp
constexpr u32 Bomb_at1E4 = 0xCF9408;   // weapons/parts/births.cpp
constexpr u32 Bomb_at310 = 0xCF95E0;   // weapons/parts/births.cpp
constexpr u32 Bomb_step = 0xCF93F0;   // weapons/parts/births.cpp
constexpr u32 DepthCharge = 0xCFBA80;   // weapons/parts/births.cpp
constexpr u32 DepthCharge_at10 = 0xCFBA64;   // weapons/parts/births.cpp
constexpr u32 DepthCharge_at24 = 0xCFBA5C;   // weapons/parts/births.cpp
constexpr u32 DepthCharge_at170 = 0xCFBA58;   // weapons/parts/births.cpp
constexpr u32 DepthCharge_at1E4 = 0xCFBA50;   // weapons/parts/births.cpp
constexpr u32 DepthCharge_at310 = 0xCFBA10;   // weapons/parts/births.cpp
constexpr u32 DepthCharge_step = 0xCFB9F8;   // weapons/parts/births.cpp
constexpr u32 Torpedo = 0xD0C3E8;   // weapons/parts/births.cpp
constexpr u32 Torpedo_at10 = 0xD0C3CC;   // weapons/parts/births.cpp
constexpr u32 Torpedo_at24 = 0xD0C3C4;   // weapons/parts/births.cpp
constexpr u32 Torpedo_at170 = 0xD0C3C0;   // weapons/parts/births.cpp
constexpr u32 Torpedo_at1E4 = 0xD0C3B8;   // weapons/parts/births.cpp
constexpr u32 Torpedo_at310 = 0xD0C378;   // weapons/parts/births.cpp
constexpr u32 Torpedo_step = 0xD0C35C;   // weapons/parts/births.cpp
constexpr u32 Dummy = 0xCFC910;   // weapons/parts/births.cpp
constexpr u32 Dummy_at10 = 0xCFC8F4;   // weapons/parts/births.cpp
constexpr u32 Dummy_at24 = 0xCFC8EC;   // weapons/parts/births.cpp
constexpr u32 Dummy_at170 = 0xCFC8E8;   // weapons/parts/births.cpp
constexpr u32 Dummy_at1E4 = 0xCFC8E0;   // weapons/parts/births.cpp
constexpr u32 Dummy_at310 = 0xCFC8A0;   // weapons/parts/births.cpp
constexpr u32 Dummy_step = 0xCFC888;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze = 0xCFC698;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze_at10 = 0xCFC67C;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze_at24 = 0xCFC674;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze_at170 = 0xCFC670;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze_at1E4 = 0xCFC668;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze_at310 = 0xCFC628;   // weapons/parts/births.cpp
constexpr u32 DummyKamikaze_step = 0xCFC610;   // weapons/parts/births.cpp
constexpr u32 FlakShell = 0xCFD5D0;   // weapons/parts/births.cpp
constexpr u32 FlakShell_at10 = 0xCFD5B8;   // weapons/parts/births.cpp
constexpr u32 FlakShell_at24 = 0xCFD5B0;   // weapons/parts/births.cpp
constexpr u32 FlakShell_at170 = 0xCFD570;   // weapons/parts/births.cpp
constexpr u32 FlakShell_at244 = 0xCFD554;   // weapons/parts/births.cpp
constexpr u32 GunBase = 0xCFDC58;   // weapons/parts/births.cpp
constexpr u32 GunBase_at10 = 0xCFDC40;   // weapons/parts/births.cpp
constexpr u32 GunBase_at24 = 0xCFDC38;   // weapons/parts/births.cpp
constexpr u32 GunBase_at170 = 0xCFDC34;   // weapons/parts/births.cpp
constexpr u32 GunBase_at1E4 = 0xCFDC2C;   // weapons/parts/births.cpp
constexpr u32 GunBase_at310 = 0xCFDC14;   // weapons/parts/births.cpp
constexpr u32 Gun = 0xCFE0A8;   // weapons/parts/births.cpp
constexpr u32 Gun_at10 = 0xCFE08C;   // weapons/parts/births.cpp
constexpr u32 Gun_at24 = 0xCFE084;   // weapons/parts/births.cpp
constexpr u32 Gun_at170 = 0xCFE080;   // weapons/parts/births.cpp
constexpr u32 Gun_at1E4 = 0xCFE078;   // weapons/parts/births.cpp
constexpr u32 Gun_at310 = 0xCFE060;   // weapons/parts/births.cpp
constexpr u32 FixedGun = 0xCFE308;   // weapons/parts/births.cpp
constexpr u32 FixedGun_at10 = 0xCFE2F0;   // weapons/parts/births.cpp
constexpr u32 FixedGun_at24 = 0xCFE2E8;   // weapons/parts/births.cpp
constexpr u32 FixedGun_at170 = 0xCFE2E4;   // weapons/parts/births.cpp
constexpr u32 FixedGun_at1E4 = 0xCFE2DC;   // weapons/parts/births.cpp
constexpr u32 FixedGun_at310 = 0xCFE2C4;   // weapons/parts/births.cpp
constexpr u32 TurningGun = 0xCFBD20;   // weapons/parts/births.cpp
constexpr u32 TurningGun_at10 = 0xCFBD08;   // weapons/parts/births.cpp
constexpr u32 TurningGun_at24 = 0xCFBD00;   // weapons/parts/births.cpp
constexpr u32 TurningGun_at170 = 0xCFBCFC;   // weapons/parts/births.cpp
constexpr u32 TurningGun_at1E4 = 0xCFBCF4;   // weapons/parts/births.cpp
constexpr u32 TurningGun_at310 = 0xCFBCDC;   // weapons/parts/births.cpp
constexpr u32 RapidTurningGun = 0xCFE548;   // weapons/parts/births.cpp
constexpr u32 RapidTurningGun_at10 = 0xCFE530;   // weapons/parts/births.cpp
constexpr u32 RapidTurningGun_at24 = 0xCFE528;   // weapons/parts/births.cpp
constexpr u32 RapidTurningGun_at170 = 0xCFE524;   // weapons/parts/births.cpp
constexpr u32 RapidTurningGun_at1E4 = 0xCFE51C;   // weapons/parts/births.cpp
constexpr u32 RapidTurningGun_at310 = 0xCFE504;   // weapons/parts/births.cpp
constexpr u32 SingleTurningGun = 0xCFBF58;   // weapons/parts/births.cpp
constexpr u32 SingleTurningGun_at10 = 0xCFBF3C;   // weapons/parts/births.cpp
constexpr u32 SingleTurningGun_at24 = 0xCFBF34;   // weapons/parts/births.cpp
constexpr u32 SingleTurningGun_at170 = 0xCFBF30;   // weapons/parts/births.cpp
constexpr u32 SingleTurningGun_at1E4 = 0xCFBF28;   // weapons/parts/births.cpp
constexpr u32 SingleTurningGun_at310 = 0xCFBF10;   // weapons/parts/births.cpp
constexpr u32 DepthChargeRack = 0xCFC190;   // weapons/parts/births.cpp
constexpr u32 DepthChargeRack_at10 = 0xCFC178;   // weapons/parts/births.cpp
constexpr u32 DepthChargeRack_at24 = 0xCFC170;   // weapons/parts/births.cpp
constexpr u32 DepthChargeRack_at170 = 0xCFC16C;   // weapons/parts/births.cpp
constexpr u32 DepthChargeRack_at1E4 = 0xCFC164;   // weapons/parts/births.cpp
constexpr u32 DepthChargeRack_at310 = 0xCFC14C;   // weapons/parts/births.cpp
constexpr u32 BombRack = 0xCF96A8;   // weapons/parts/births.cpp
constexpr u32 BombRack_at10 = 0xCF9690;   // weapons/parts/births.cpp
constexpr u32 BombRack_at24 = 0xCF9688;   // weapons/parts/births.cpp
constexpr u32 BombRack_at170 = 0xCF9684;   // weapons/parts/births.cpp
constexpr u32 BombRack_at1E4 = 0xCF967C;   // weapons/parts/births.cpp
constexpr u32 BombRack_at310 = 0xCF9664;   // weapons/parts/births.cpp
constexpr u32 MultipleBombRack = 0xCF9918;   // weapons/parts/births.cpp
constexpr u32 MultipleBombRack_at10 = 0xCF9900;   // weapons/parts/births.cpp
constexpr u32 MultipleBombRack_at24 = 0xCF98F8;   // weapons/parts/births.cpp
constexpr u32 MultipleBombRack_at170 = 0xCF98F4;   // weapons/parts/births.cpp
constexpr u32 MultipleBombRack_at1E4 = 0xCF98EC;   // weapons/parts/births.cpp
constexpr u32 MultipleBombRack_at310 = 0xCF98D4;   // weapons/parts/births.cpp
constexpr u32 Catapult = 0xCFAAB8;   // weapons/parts/births.cpp
constexpr u32 Catapult_at10 = 0xCFAA9C;   // weapons/parts/births.cpp
constexpr u32 Catapult_at24 = 0xCFAA94;   // weapons/parts/births.cpp
constexpr u32 Catapult_at170 = 0xCFAA90;   // weapons/parts/births.cpp
constexpr u32 Catapult_at1E4 = 0xCFAA88;   // weapons/parts/births.cpp
constexpr u32 Catapult_at310 = 0xCFAA70;   // weapons/parts/births.cpp
constexpr u32 LevelBomber = 0xD06638;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at10 = 0xD06620;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at24 = 0xD06618;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at170 = 0xD06614;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at1E4 = 0xD0660C;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at310 = 0xD065F4;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at38C = 0xD065F0;   // weapons/parts/births.cpp
constexpr u32 LevelBomber_at72C = 0xD065B0;   // weapons/parts/births.cpp
constexpr u32 DiveBomber = 0xD19D28;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at10 = 0xD19D10;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at24 = 0xD19D08;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at170 = 0xD19D04;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at1E4 = 0xD19CFC;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at310 = 0xD19CE4;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at38C = 0xD19CE0;   // weapons/parts/births.cpp
constexpr u32 DiveBomber_at72C = 0xD19CA0;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber = 0xD1A000;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at10 = 0xD19FE8;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at24 = 0xD19FE0;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at170 = 0xD19FDC;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at1E4 = 0xD19FD4;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at310 = 0xD19FBC;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at38C = 0xD19FB8;   // weapons/parts/births.cpp
constexpr u32 TorpedoBomber_at72C = 0xD19F78;   // weapons/parts/births.cpp
constexpr u32 Kamikaze = 0xD1A2D8;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at10 = 0xD1A2C0;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at24 = 0xD1A2B8;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at170 = 0xD1A2B4;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at1E4 = 0xD1A2AC;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at310 = 0xD1A294;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at38C = 0xD1A290;   // weapons/parts/births.cpp
constexpr u32 Kamikaze_at72C = 0xD1A250;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat = 0xD0C648;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at10 = 0xD0C630;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at24 = 0xD0C628;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at170 = 0xD0C624;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at1E4 = 0xD0C61C;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at310 = 0xD0C604;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at38C = 0xD0C600;   // weapons/parts/births.cpp
constexpr u32 TorpedoBoat_at72C = 0xD0C5FC;   // weapons/parts/births.cpp
constexpr u32 RunwayBreaksNote = 0xCF8B40;
constexpr u32 RunwayIsMendedNote = 0xCF8B54;
constexpr u32 HangarBreaksNote = 0xCF8B68;
constexpr u32 HangarIsMendedNote = 0xCF8B7C;
constexpr u32 Lift = 0xCFB9F4;
constexpr u32 LiftOwner = 0xCFB9C8;
constexpr u32 NoOwner = 0xCF88F8;
constexpr u32 Watcher = 0xCF89B4;
constexpr u32 FlakOrder = 0xCFE4F8;   // a ShotOrder for flak
constexpr u32 FireOnceMessage = 0xCF9628;   // 
constexpr u32 TriggerMessage = 0xCFDE50;   // 
constexpr u32 Message = 0xCE4974;   // the base of every message
constexpr u32 DirectorSettingMessage = 0xCFD9C4;   // 
constexpr u32 ClearOrdersMessage = 0xCFD9D8;   // 
constexpr u32 FireTargetMessage = 0xD02E98;   // 
constexpr u32 DirectorBase = 0xD09EC0;   // 
constexpr u32 DirectorBaseWatcher = 0xD09EA8;   // 
constexpr u32 Director = 0xD09F58;   // 
constexpr u32 DirectorWatcher = 0xD09F40;   // 
constexpr u32 TargetWatcher = 0xCF938C;   // 
constexpr u32 ReloadRoundMessage = 0xCF963C;   // 
constexpr u32 MakeRoundMessage = 0xCF9650;   // 
constexpr u32 LuaReader = 0xCE44FC;   // the reader of a saved Lua table
constexpr u32 ArtilleryClass = 0xCFA440;   // a Bullet class made as Artillery
constexpr u32 EntityWatcherB = 0xCE75CC;   // a watcher of an entity (torpedo target, messages)
constexpr u32 EntityWatcherC = 0xCE3CF0;   // a watcher of a target (births)
constexpr u32 SquadronWatcher = 0xCF6514;   // 
constexpr u32 ShotPart = 0xCF93B0;   // 
constexpr u32 ShotDecision = 0xCFDEA0;   // 
constexpr u32 GunClass = 0xCE4534;   // 
constexpr u32 FlakClass = 0xCFA53C;   // 
constexpr u32 OwnerWatcher = 0xCF9348;   // 
constexpr u32 EntityWatcher = 0xCE74FC;   // 
constexpr u32 PlaneBombMessage = 0xCF4378;   // 
constexpr u32 TorpedoStockMessage = 0xD033B0;   // 
constexpr u32 KamikazeMessage = 0xD0348C;   // 
constexpr u32 TorpedoOrder = 0xCFE740;   // 
constexpr u32 CatapultAction = 0xCE53AC;   // a cut-scene action
constexpr u32 DirectorStateMessage = 0xCFDBA8;   // 
constexpr u32 AimErrorTable = 0xD0D2FC;   // 
constexpr u32 Screen = 0xCEAE54;   // 
constexpr u32 Observer = 0xCE3CD4;   // 
constexpr u32 ListListener = 0xCEB0FC;   // 
constexpr u32 WidgetListener = 0xCEB110;   // 
constexpr u32 NoTable = 0xCE3818;   // an empty class table
constexpr u32 Marker = 0xCF5758;   // a HUD marker of a unit
constexpr u32 FogMarker = 0xCF577C;   // a HUD marker in the fog
constexpr u32 AirBasePart = 0xD015C4;   // 
constexpr u32 Submarine = 0xD0BF80;   // 
constexpr u32 Submarine_at010 = 0xD0BF68;   // base-class table of a Submarine
constexpr u32 Submarine_at024 = 0xD0BF60;   // base-class table of a Submarine
constexpr u32 Submarine_at170 = 0xD0BF5C;   // base-class table of a Submarine
constexpr u32 Submarine_at1E4 = 0xD0BF54;   // base-class table of a Submarine
constexpr u32 Submarine_at310 = 0xD0BF3C;   // base-class table of a Submarine
constexpr u32 Submarine_at38C = 0xD0BF38;   // base-class table of a Submarine
constexpr u32 Submarine_at72C = 0xD0BF34;   // base-class table of a Submarine
constexpr u32 Battleship = 0xCF90B0;   // 
constexpr u32 Battleship_at010 = 0xCF9094;   // base-class table of a Battleship
constexpr u32 Battleship_at024 = 0xCF908C;   // base-class table of a Battleship
constexpr u32 Battleship_at170 = 0xCF9088;   // base-class table of a Battleship
constexpr u32 Battleship_at1E4 = 0xCF9080;   // base-class table of a Battleship
constexpr u32 Battleship_at310 = 0xCF9068;   // base-class table of a Battleship
constexpr u32 Battleship_at38C = 0xCF9064;   // base-class table of a Battleship
constexpr u32 Battleship_at72C = 0xCF9060;   // base-class table of a Battleship
constexpr u32 Cargo = 0xCFA778;   // 
constexpr u32 Cargo_at010 = 0xCFA75C;   // base-class table of a Cargo
constexpr u32 Cargo_at024 = 0xCFA754;   // base-class table of a Cargo
constexpr u32 Cargo_at170 = 0xCFA750;   // base-class table of a Cargo
constexpr u32 Cargo_at1E4 = 0xCFA748;   // base-class table of a Cargo
constexpr u32 Cargo_at310 = 0xCFA730;   // base-class table of a Cargo
constexpr u32 Cargo_at38C = 0xCFA72C;   // base-class table of a Cargo
constexpr u32 Cargo_at72C = 0xCFA728;   // base-class table of a Cargo
constexpr u32 Cruiser = 0xCFB738;   // 
constexpr u32 Cruiser_at010 = 0xCFB71C;   // base-class table of a Cruiser
constexpr u32 Cruiser_at024 = 0xCFB714;   // base-class table of a Cruiser
constexpr u32 Cruiser_at170 = 0xCFB710;   // base-class table of a Cruiser
constexpr u32 Cruiser_at1E4 = 0xCFB708;   // base-class table of a Cruiser
constexpr u32 Cruiser_at310 = 0xCFB6F0;   // base-class table of a Cruiser
constexpr u32 Cruiser_at38C = 0xCFB6EC;   // base-class table of a Cruiser
constexpr u32 Cruiser_at72C = 0xCFB6E8;   // base-class table of a Cruiser
constexpr u32 Destroyer = 0xCFC3D0;   // 
constexpr u32 Destroyer_at010 = 0xCFC3B8;   // base-class table of a Destroyer
constexpr u32 Destroyer_at024 = 0xCFC3B0;   // base-class table of a Destroyer
constexpr u32 Destroyer_at170 = 0xCFC3AC;   // base-class table of a Destroyer
constexpr u32 Destroyer_at1E4 = 0xCFC3A4;   // base-class table of a Destroyer
constexpr u32 Destroyer_at310 = 0xCFC38C;   // base-class table of a Destroyer
constexpr u32 Destroyer_at38C = 0xCFC388;   // base-class table of a Destroyer
constexpr u32 Destroyer_at72C = 0xCFC384;   // base-class table of a Destroyer
constexpr u32 LandingShip = 0xCFFA30;   // 
constexpr u32 LandingShip_at010 = 0xCFFA18;   // base-class table of a LandingShip
constexpr u32 LandingShip_at024 = 0xCFFA10;   // base-class table of a LandingShip
constexpr u32 LandingShip_at170 = 0xCFFA0C;   // base-class table of a LandingShip
constexpr u32 LandingShip_at1E4 = 0xCFFA04;   // base-class table of a LandingShip
constexpr u32 LandingShip_at310 = 0xCFF9EC;   // base-class table of a LandingShip
constexpr u32 LandingShip_at38C = 0xCFF9E8;   // base-class table of a LandingShip
constexpr u32 LandingShip_at72C = 0xCFF9E4;   // base-class table of a LandingShip
constexpr u32 MotherShip = 0xD01630;   // 
constexpr u32 MotherShip_at010 = 0xD01614;   // base-class table of a MotherShip
constexpr u32 MotherShip_at024 = 0xD0160C;   // base-class table of a MotherShip
constexpr u32 MotherShip_at170 = 0xD01608;   // base-class table of a MotherShip
constexpr u32 MotherShip_at1E4 = 0xD01600;   // base-class table of a MotherShip
constexpr u32 MotherShip_at310 = 0xD015E8;   // base-class table of a MotherShip
constexpr u32 MotherShip_at38C = 0xD015E4;   // base-class table of a MotherShip
constexpr u32 MotherShip_at72C = 0xD015E0;   // base-class table of a MotherShip
constexpr u32 Shipyard = 0xD0B770;   // 
constexpr u32 Shipyard_at010 = 0xD0B754;   // base-class table of a Shipyard
constexpr u32 Shipyard_at024 = 0xD0B74C;   // base-class table of a Shipyard
constexpr u32 Shipyard_at170 = 0xD0B748;   // base-class table of a Shipyard
constexpr u32 Shipyard_at1E4 = 0xD0B740;   // base-class table of a Shipyard
constexpr u32 Shipyard_at310 = 0xD0B728;   // base-class table of a Shipyard
constexpr u32 Shipyard_at38C = 0xD0B724;   // base-class table of a Shipyard
constexpr u32 Shipyard_at72C = 0xD0B718;   // base-class table of a Shipyard
constexpr u32 Corner = 0xCFB69C;   // 
constexpr u32 Side = 0xCFB6A0;   // 
constexpr u32 Solid = 0xCFB6A4;   // 
constexpr u32 Parser = 0xCFD7D0;   // 
constexpr u32 Ball = 0xD7A058;   // 
constexpr u32 Brick = 0xD7A0C8;   // 
constexpr u32 Cylinder = 0xD7A098;   // 
constexpr u32 Hull = 0xD7A0AC;   // 
constexpr u32 Terrain = 0xD7A194;   // 
constexpr u32 BroadPhase = 0xD7A160;   // 
constexpr u32 Node = 0xCE89E8;   // 
constexpr u32 Fort = 0xCFF3F8;   // 
constexpr u32 Fort_at010 = 0xCFF3E0;   // base-class table of a Fort
constexpr u32 Fort_at024 = 0xCFF3D8;   // base-class table of a Fort
constexpr u32 Fort_at170 = 0xCFF3D4;   // base-class table of a Fort
constexpr u32 Fort_at1E4 = 0xCFF3CC;   // base-class table of a Fort
constexpr u32 Fort_at310 = 0xCFF3B4;   // base-class table of a Fort
constexpr u32 Fort_at38C = 0xCFF3B0;   // base-class table of a Fort
constexpr u32 Fort_at72C = 0xCFF3AC;   // base-class table of a Fort
constexpr u32 Slot = 0xD09004;   // 
constexpr u32 Buoy = 0xCE5CF0;   // 
constexpr u32 Buoy_at010 = 0xCE5CD8;   // base-class table of a Buoy
constexpr u32 Buoy_at024 = 0xCE5CD0;   // base-class table of a Buoy
constexpr u32 HealthMessage = 0xD032A0;   // 
constexpr u32 EngineJamNote = 0xD0343C;   // 
constexpr u32 ExplosionNote = 0xD03414;   // 
constexpr u32 SteeringJamNote = 0xD03428;   // failure message
constexpr u32 SteeringFreeNote = 0xD03450;   // 
constexpr u32 EngineFreeNote = 0xD03464;   // failure message
constexpr u32 HelmMessage = 0xD02DA8;   // 
constexpr u32 RepairOverMessage = 0xD03400;   // 
constexpr u32 RepairPointsMessage = 0xD03478;   // 
constexpr u32 Sighting = 0xD08E74;   // 
constexpr u32 UnitReportA = 0xD08E78;   // ? reports.cpp
constexpr u32 UnitReportB = 0xD08E94;   // ? reports.cpp
constexpr u32 UnitReportB_observer = 0xD08E88;   // ? reports.cpp
constexpr u32 LeaveMapMessage = 0xD02CE0;   // 
constexpr u32 HealthChangedMessage = 0xD033D8;   // 
constexpr u32 DeathMessage = 0xD02F38;   // 
constexpr u32 LeaveShipyardMessage = 0xD03310;   // 
constexpr u32 UnknownText = 0xCE4180;   // 
constexpr u32 DepthLevelMessage = 0xD02E70;   // 
constexpr u32 RoleMessage = 0xD02C90;   // 
constexpr u32 WeaponGroupWatcher = 0xCEDD88;   // lifted
constexpr u32 WeaponGroupUnitWatcher = 0xCEDDA0;   // lifted
constexpr u32 WeaponGroupCameraWatcher = 0xCEDD70;   // lifted
constexpr u32 WeaponGroupBomber = 0xCEC590;   // lifted
constexpr u32 WeaponGroupBomberWatcher = 0xCEC578;   // lifted
constexpr u32 ObjectiveSet = 0xD1610C;   // lifted
constexpr u32 Warning = 0xD1B104;   // lifted
constexpr u32 PowerupWarning = 0xD1B4B0;   // lifted
constexpr u32 NewUnitWarning = 0xD1B460;   // lifted
constexpr u32 ExitWarning = 0xD1B344;   // lifted
constexpr u32 ExitLink = 0xD1B32C;   // lifted
constexpr u32 TextWarning = 0xD1B4F8;   // lifted
constexpr u32 EventText = 0xD1AFE4;   // lifted
constexpr u32 Event = 0xD1AF18;   // lifted
constexpr u32 Clip = 0xCF0DD0;   // lifted
constexpr u32 Unit = 0xF88A50;   // lifted
constexpr u32 Powerups = 0xD1629C;   // lifted
constexpr u32 MessagePowerup = 0xD0366C;   // lifted
constexpr u32 Profile = 0xD08D1C;   // lifted; table of functions of a profile
constexpr u32 Storage = 0xD68C10;   // lifted
constexpr u32 FileWriter = 0xCE4104;   // lifted
constexpr u32 ReadPart = 0xCE3768;   // lifted
constexpr u32 WritePart = 0xCE3794;   // lifted
constexpr u32 New = 0xB67930;   // lifted
}  // namespace exe::vtable
namespace exe::slot {
namespace object {
constexpr u32 destruct = 0x0;   // argument 1 = free the memory too
}  // namespace object
namespace node {
constexpr u32 setPose = 0x38;   // a scene node, the matrix
constexpr u32 setPlace = 0x2C;   // byte offset in the class table
constexpr u32 setPlace2 = 0x30;   // ? next to node::setPlace 0x2C
constexpr u32 setTurn = 0x34;   // ?
}  // namespace node
namespace deck {
constexpr u32 planeArrived = 0x50;   // DeckTraffic: (slot, plane, late seconds)
}  // namespace deck
namespace unit {
constexpr u32 afterPlacing = 0xD8;
constexpr u32 hasAmmunition = 0x1F4;   // byte offset in the class table
constexpr u32 useAmmunition = 0x1F8;   // byte offset in the class table
constexpr u32 tellFireEffect = 0x200;   // byte offset in the class table
constexpr u32 acceptsCommand = 0x168;   // ?
constexpr u32 failureStarts = 0x194;   // (name, ?)
constexpr u32 launchPlace = 0xC4;   // (out place)
constexpr u32 familyStep = 0x1EC;   // what its family does besides
constexpr u32 heading = 0x50;   // byte offset in the class table
constexpr u32 lookFor = 0x190;   // (detail)
constexpr u32 scriptClass = 0x10;   // byte offset in the class table
constexpr u32 wakeSize = 0x38;   // ?
constexpr u32 base = 0x174;   // ?
constexpr u32 damage = 0x1AC;   // byte offset in the class table
constexpr u32 failureIsOver = 0x19C;   // byte offset in the class table
constexpr u32 viewedUnit = 0x18;   // ?
constexpr u32 healthChanged = 0x1B0;   // byte offset in the class table
constexpr u32 destroy = 0x70;   // byte offset in the class table
constexpr u32 stepOneself = 0x1F0;   // byte offset in the class table
constexpr u32 stepOutsideMap = 0x1D8;   // byte offset in the class table
constexpr u32 deviceIsReady = 0x210;   // ? (order 45 launch, 0)
constexpr u32 showDamageLook = 0x1B4;   // byte offset in the class table
constexpr u32 burn = 0x208;   // (effect, seconds) a fort that is alive
constexpr u32 burnAsRuin = 0x20C;   // (effect, ?)
constexpr u32 name = 0x14;   // "globals.unknown"
}  // namespace unit
namespace ship {
constexpr u32 startFromMessage = 0x220;   // the failure functions
constexpr u32 endFromMessage = 0x224;
constexpr u32 mayBeCaptured = 0x240;   // ?
}  // namespace ship
namespace entity {
constexpr u32 isKind = 0x5C;   // byte offset in the class table
constexpr u32 velocityOf = 0x34;   // byte offset in the class table
constexpr u32 bulkOf = 0x54;   // byte offset in the class table
constexpr u32 notHitBy = 0xB0;   // byte offset in the class table
constexpr u32 movesBetweenSteps = 0x8C;   // byte offset in the class table
constexpr u32 movementSince = 0x94;   // byte offset in the class table
constexpr u32 guardOf = 0x114;   // byte offset in the class table
constexpr u32 pointOnHull = 0x100;   // byte offset in the class table
constexpr u32 crewAccuracy = 0x58;   // ?
constexpr u32 origin = 0x108;   // the gun or unit that fired
}  // namespace entity
namespace director {
constexpr u32 target = 0x2C;   // byte offset in the class table
constexpr u32 orderedTarget = 0x2C;   // the unit it was ordered to
}  // namespace director
namespace gun {
constexpr u32 canFireNow = 0x1D0;   // byte offset in the class table
constexpr u32 trigger = 0x1E8;   // byte offset in the class table
constexpr u32 fire = 0x1D8;   // byte offset in the class table
constexpr u32 launch = 0x1F0;   // byte offset in the class table
constexpr u32 receivesShot = 0x1E4;   // byte offset in the class table
constexpr u32 shotDirection = 0x1E0;   // byte offset in the class table
constexpr u32 tellDestroyed = 0x1B4;   // byte offset in the class table
constexpr u32 letGo = 0x154;   // ? called with (0, 8) when the player leaves the gun
}  // namespace gun
namespace message {
constexpr u32 isKind = 0xC;   // byte offset in the class table
}  // namespace message
namespace crew {
constexpr u32 targetOf = 0x44;   // byte offset in the class table
constexpr u32 forgetTarget = 0x38;   // byte offset in the class table
constexpr u32 acceptsTarget = 0x1C;   // byte offset in the class table
constexpr u32 scatterFactorOf = 0x24;   // byte offset in the class table
}  // namespace crew
namespace reader {
constexpr u32 readField = 0x10;   // byte offset in the class table
}  // namespace reader
namespace snapshot {
constexpr u32 read = 0x14;   // byte offset in the class table
}  // namespace snapshot
namespace shot {
constexpr u32 countAs = 0x20;   // byte offset in the class table
constexpr u32 setLook = 0x34;   // byte offset in the class table
constexpr u32 isInWater = 0x2C;   // byte offset in the class table
constexpr u32 mayEnterWater = 0x30;   // byte offset in the class table
constexpr u32 entersWater = 0x28;   // byte offset in the class table
constexpr u32 leavesWater = 0x24;   // byte offset in the class table
}  // namespace shot
namespace shell {
constexpr u32 fallStep = 0x11C;   // byte offset in the class table
constexpr u32 waterStep = 0x120;   // byte offset in the class table
}  // namespace shell
namespace bomb {
constexpr u32 fallStep = 0x19C;   // byte offset in the class table
constexpr u32 waterStep = 0x1A0;   // byte offset in the class table
}  // namespace bomb
namespace planeWheels {
constexpr u32 touch = 0x38;   // byte offset in the class table
}  // namespace planeWheels
namespace shotClass {
constexpr u32 makeShot = 0x20;   // byte offset in the class table
}  // namespace shotClass
namespace unitClass {
constexpr u32 kindNumber = 0x1C;   // ?
constexpr u32 is = 0x18;   // (class kind)
}  // namespace unitClass
namespace command {
constexpr u32 needsTarget = 0x8;   // ?
}  // namespace command
namespace propertyValue {
constexpr u32 object = 0x18;   // ?
}  // namespace propertyValue
namespace ammunition {
constexpr u32 valueB = 0x10;   // ?
constexpr u32 failureChance = 0x18;   // ?
constexpr u32 valueA = 0x14;   // ?
}  // namespace ammunition
namespace shipClass {
constexpr u32 underwaterArmour = 0x24;   // byte offset in the class table
constexpr u32 canLand = 0x2C;
}  // namespace shipClass
namespace body {
constexpr u32 step = 0x0;   // ?
}  // namespace body
namespace sightListener {
constexpr u32 levelChanged = 0x0;   // byte offset in the class table
}  // namespace sightListener
namespace sensedPart {
constexpr u32 category = 0x4;   // byte offset in the class table
}  // namespace sensedPart
namespace eventCondition {
constexpr u32 holds = 0x0;   // byte offset in the class table
}  // namespace eventCondition
namespace model {
constexpr u32 partsFor = 0x8;   // ?
}  // namespace model
namespace base {
constexpr u32 isPlayers = 0x8;   // ?
}  // namespace base
namespace vehiclePart {
constexpr u32 moved = 0xC;   // byte offset in the class table
}  // namespace vehiclePart
namespace sound {
constexpr u32 setVolume = 0xC;   // ?
}  // namespace sound
namespace archive {
constexpr u32 begin = 0x4;   // byte offset in the class table
constexpr u32 end = 0x8;   // byte offset in the class table
constexpr u32 read = 0x10;   // byte offset in the class table
constexpr u32 write = 0xC;   // byte offset in the class table
}  // namespace archive
}  // namespace exe::slot
