// assets.h - the Linux test host reads the game's own data files: the class tables and the rules of the ships, with a real Lua 5.1 (the game's version).
// No exe, no capture: scripts\datatables\autoload\vehicleclasses.lua and scripts\datatables\shipglobals.lua as the game ships them.
// Where a value lands in the game's memory comes from the game's own readers (see settings_keys.py and kClassKeys in assets.cpp).
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace linuxhost {
struct ClassField { uint32_t offset; float value; bool isInteger; std::string key; };
struct ShipClassData {
    std::string comment, name, type, mesh;                                // "Fletcher 1943", "Fletcher class 1943", "Destroyer", "models/ships/us/fletcher.mmod"
    std::vector<ClassField> fields;                                       // what ShipClass_ReadLuaFields 0x831840 / VehicleClass 0x960230 put into the class
    float number(const char* key, float otherwise = 0.0f) const;
};
struct SettingValue { uint32_t offset; float value; std::string path; };

// gameScripts = the game's scripts folder (fundamentals.lua, datatables\...). Types: e.g. {"Destroyer", "Cruiser"}; names: Comment of the classes wanted
bool loadShipClasses(const std::string& gameScripts, const std::vector<std::string>& comments, std::vector<ShipClassData>& out, std::string& error);
// the guns of a ship class: Platforms[i].Gun[j] -> deviceclasses (realistic) -> Bullet[1].Bullet -> bulletclasses (realistic). One per bullet class.
struct GunData {
    std::string device, function, bulletType, bulletName;
    int deviceId = 0, bulletId = 0;
    float horzRotSpeed = 0, vertRotSpeed = 0, reloadTime = 0;
    std::vector<ClassField> bullet;                                       // as the bullet reader 0x6E8770 puts them (V0 +50, FlyTime +54, Range +68, ...)
    float number(const char* key, float otherwise = 0.0f) const;
};
bool loadGuns(const std::string& gameScripts, const std::string& shipComment, std::vector<GunData>& out, std::string& error);
// shipglobals.lua through the key map of the settings reader 0x83B5E0 (tsv: key, index, register, offset, type, line)
bool loadShipSettings(const std::string& gameScripts, const std::string& keyMap, std::vector<SettingValue>& out, std::string& error);
}  // namespace linuxhost
