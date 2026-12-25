// mission_dates.h - the day of the battle of every mission: scene -> YYYYMMDD. Made by tests/radar_date/dates.py --make from the dates of the mission tree
// (scripts/datatables/missiontree.lua), what-if battles by the date they are given there; its REVIEWED and not_dated say where the tree is not followed.
// kNotDated = looked at, no day of its own. A scene that is not here has no mission in the tree (tests/radar_date/run.py asks for every one that has).
#pragma once
#include <string_view>

namespace radar_date {
constexpr int kNotDated = 0;
struct MissionDate { std::string_view scene; int date; };                    // the scene as day_clock::keyOf writes it
inline constexpr MissionDate kMissionDates[] = {
    {"missions/newmis/ww2_river_plate", 19391213},  // WW2RPLT
    {"missions/newmis/ww2_denmark_strait", 19410524},  // WW2DMST
    {"missions/bsm/bsm_01_stationed_at_pearl", 19411207},  // BSM01: Stationed at Pearl
    {"missions/usn/usnrm/usn_1_pearl", 19411207},  // USNRM01: ''Sunday the Seventh''
    {"missions/ijn/ijn_1_pearl", 19411208},  // IJN01: Attack on Pearl Harbor
    {"missions/chg/chg_6_forcez", 19411210},  // CHG06: Attack on Force Z
    {"missions/cotp-ijn/prcpijn/prcpijn_02_force_z", 19411210},  // JM02: Attack on Force Z
    {"missions/ijn/ijn_2_force", 19411210},  // IJN02: Attack on Force Z
    {"missions/usn/lomp/01_saving_force_z", 19411210},  // LOMP01: Saving Force Z
    {"missions/bsm/bsm_02_defense_of_the_philippines", 19411213},  // BSM02: Defence of the Philippines
    {"missions/ijn/ijn_3_philippines", 19411215},  // IJN03: Invasion of the Philippines
    {"missions/bsm/bsm_03_running_the_palawan_passage", 19411220},  // BSM03: Running the Palawan Passage
    {"missions/chg/chg_7_cargo", 19420112},  // CHG07: Crucial Cargo
    {"missions/cotp-usn/def_sydney", 19420112},  // USNSY: Defense of Sydney
    {"missions/bsm/bsm_04_vengance_at_luzon", 19420120},  // BSM04: Vengance at Luzon
    {"missions/bsm/bsm_05_raid_on_balikpapan", 19420124},  // BSM05: Raid on Balikpapan
    {"missions/usn/usn_1_marshall", 19420201},  // USN01: Marshall Islands Raid
    {"missions/ijn/ijn_4_java", 19420210},  // IJN04: Battle of the Java Sea
    {"missions/ijn/ijn_5_adamans", 19420215},  // IJN05: Invasion of the Andaman Islands
    {"missions/chg/chg_8_persicope", 19420217},  // CHG08: Periscopes Threatening
    {"missions/ijn/ijn_6_indian", 19420217},  // IJN06: Battle of the Indian Ocean
    {"missions/bsm/bsm_06_holding_lombok", 19420220},  // BSM06: Holding the Lombok Strait
    {"missions/cotp-ijn/prcpijn/ijn_03_battle_of_the_java_sea", 19420227},  // JM03: Battle of the Java Sea
    {"missions/newmis/ww2_java_sea", 19420227},  // WW2JAVA
    {"missions/usn/usn_2_java", 19420227},  // USN02: Battle of the Java Sea
    {"missions/chg/chg_1_monster", 19420228},  // CHG01: Strike on the Monster
    {"missions/chg/chg_2_java", 19420301},  // CHG02 930: Battle of the Java Sea
    {"missions/ijn/ijn_7_germans", 19420307},  // IJN07: Meet the Germans
    {"missions/chg/ac_escape", 19420312},  // CRIJNE: Surabaya Escape
    {"missions/ijn/ijn_8_north_sol", 19420315},  // IJN08: Invasion of the North Solomons
    {"missions/ijn/alt_coral", 19420317},  // ALT01: Non-Canon Coral Sea
    {"missions/ijn/ijn_9_coral", 19420317},  // IJN09: Battle of the Coral Sea
    {"missions/ijn/ijn_10_port", 19420321},  // IJN10: Invasion of Port Moresby
    {"missions/bsm/bsm_07_rand_java_sea", 19420324},  // BSM07: Rendezvous at the Java Sea
    {"missions/cotp-ijn/empires_fall", 19420401},  // EMPFL: Empires Fall
    {"missions/usn/lomp/02_holding_ceylon", 19420405},  // USN03: Holding out at Ceylon
    {"missions/ijn/ijn_11_operation_to", 19420407},  // IJN11: Operation TO
    {"missions/ijn/ijn_12_panama", 19420419},  // IJN12: Attack on the Panama Canal
    {"missions/bsm/bsm_08_strike_on_tulagi", 19420503},  // BSM08: Strike on Tulagi
    {"missions/chg/chg_5_tulagi", 19420504},  // CHG05: Saving Tulagi
    {"missions/usn/usn_19_coralus", 19420504},  // USN04: Battle of the Coral Sea
    {"missions/ijn/esmp/01_coral_sea", 19420507},  // ESMP01: Battle of the Coral Sea
    {"missions/bsm/bsm_09_battle_of_the_coral_sea", 19420508},  // BSM09: Battle of the Coral Sea
    {"missions/cotp-ijn/prcpijn/ijn_05_invasion_of_port_moresby", 19420508},  // JM05: Invasion of Port Moresby
    {"missions/cotp-ijn/prcpijn/prcpijn_04_coral_sea", 19420508},  // JM04: Saving the Shoho
    {"missions/ijn/ijn_13_yorktown", 19420508},  // IJN13: Hunt for the Yorktown
    {"missions/ijn/real_prelude", 19420511},  // IJN14: Prelude to Midway
    {"missions/ijn/ijn_15_midway", 19420515},  // IJN15: Battle of Midway
    {"missions/ijn/ijn_16_aleutians", 19420515},  // IJN16: Taking the Aleutians
    {"missions/chg/chg_9_coup", 19420527},  // CHG09: Coup de Grace
    {"missions/cotp-ijn/prcpijn/ijn_06_prelude_to_midway", 19420528},  // JM06: Hunt for the Hornet
    {"missions/bsm/bsm_10_turning_point_at_midway", 19420531},  // BSM10: Turning Point at Midway
    {"missions/bsm/bsm_11_endgame_at_midway", 19420604},  // BSM11: Endgame at Midway
    {"missions/cotp-ijn/prcpijn/prcpijn_midway", 19420604},  // JM07: Invasion of Midway
    {"missions/cotp-usn/midway", 19420604},  // USNMD: Midway Anniversary Mission
    {"missions/ijn/esmp/02_mi", 19420604},  // ESMP02: Operation MI
    {"missions/usn/lomp/03_defending_midway", 19420604},  // LOMP03: Defending Midway
    {"missions/usn/usn_5_midway", 19420604},  // USN05: Battle of Midway
    {"missions/ijn/ijn_17_gaud", 19420606},  // IJN17: Invasion of Guadalcanal
    {"missions/cotp-usn/def_aleutians", 19420608},  // USDA: Defense of the Aleutians
    {"missions/usn/lomp/04_hunt_for_cruiser", 19420611},  // LOMP04: Hunt for the Cruiser
    {"missions/ijn/ijn_18_solomons", 19420622},  // IJN18: Attack on the Solomons
    {"missions/ijn/ijn_19_coral_two", 19420627},  // IJN19: Second Battle of Coral Sea
    {"missions/chg/chg_4_might", 19420719},  // CHG04: Might of Yamato
    {"missions/usn/usn_6_guad", 19420807},  // USN06: Attack on Guadalcanal
    {"missions/newmis/ww2_savo_island", 19420809},  // WW2SAVO
    {"missions/ijn/ijn_20_fiji", 19420812},  // IJN20: Seizing the Fijis
    {"missions/cotp-usn/prcpus/prcp_01_eastern", 19420823},  // USN07: Battle of the Eastern Solomons
    {"missions/newmis/ww2_cape_esperance", 19421011},  // WW2CESP
    {"missions/usn/usn_8_cape", 19421011},  // USN08: Battle of Cape Esperance
    {"missions/cotp-usn/prcpus/usn_03_battle_of_santa_cruz", 19421026},  // PRCP01: Battle of Santa Cruz
    {"missions/ijn/esmp/03_south_pacific", 19421026},  // ESMP03: Battle of the South Pacific
    {"missions/usn/lomp/05_santa_cruz", 19421026},  // LOMP05: Battle of Santa Cruz
    {"missions/usn/usn_9_santa", 19421026},  // USN09: Battle of Santa Cruz
    {"missions/cotp-ijn/prcpijn/prcpijn_08_defend_guadalcanal", 19421112},  // JM08: Defense of Gaudalcanal
    {"missions/cotp-usn/prcpus/prcp_04_defend", 19421112},  // PRCP02: Defense of Henderson Field; the tree says 12.2.1942; the battles for the field were fought in October and November 1942
    {"missions/cotp-ijn/prcpijn/prcpijn_solomons", 19421113},  // JM09: Solomons Skirmish
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", 19421113},  // USN10: 1st Naval battle of Guadalcanal
    {"missions/cotp-usn/prcpus/usn_06_guadalcanal_2nd_battle", 19421114},  // USN11: 2nd Battle of Guadalcanal
    {"missions/ijn/esmp/04_solomon_sea", 19421114},  // ESMP04: Battle of the Solomon Sea
    {"missions/newmis/ww2_tassafaronga", 19421130},  // WW2TASS
    {"missions/usn/lomp/06_crucial_cargo", 19430109},  // LOMP06: Crucial Cargo
    {"missions/ijn/ijn_21_tarawa", 19430116},  // IJN21: Battle of Tarawa
    {"missions/cotp-usn/convoychase_two", 19430228},  // USNC2: Convoy Chase
    {"missions/cotp-ijn/prcpijn/ijn_15_strike_on_the_monster", 19430306},  // JM11: Strike on the Monster
    {"missions/cotp-ijn/prcpijn/ijn_11_invasion_of_fiji", 19430307},  // JM12: Seizing the Fijis
    {"missions/cotp-usn/us_asw", 19430317},  // USNAS: Silent Strike
    {"missions/cotp-ijn/ijn_16_ambushed_at_wake_island", 19430321},  // JM13: Ambushed at Wake Island
    {"missions/newmis/ww2_komandorski", 19430326},  // WW2KMDR
    {"missions/usn/lomp/07_komandorski", 19430327},  // LOMP07: Battle of the Komandorski Islands
    {"missions/usn/lomp/08_lightning_strike", 19430418},  // LOMP08: Lightning Strike
    {"missions/cotp-ijn/prcpijn/prcpijn_12_havaii_2", 19430426},  // JM14: Meet ze Germans
    {"missions/ijn/ijn_22_zuiryu", 19430705},  // IJN22: Saving the Zuiryu
    {"missions/ijn/ijn_23_def_fiji", 19430911},  // IJN23: Defense of the Fijis
    {"missions/cotp-usn/convoy_chase", 19430912},  // USNCH: Cruiser Hunters
    {"missions/ijn/ijn_24_def_gaud", 19431012},  // IJN24: Defense of Guadalcanal
    {"missions/cotp-ijn/prcpijn/prcpijn_13", 19431102},  // JM15: Road to Hawaii
    {"missions/usn/usn_12_augusta", 19431102},  // USN12: Battle of Empress Augusta Bay
    {"missions/cotp-usn/prcpus/prcp_07_tarawa", 19431120},  // PRCP03: Invasion of Tarawa
    {"missions/cotp-ijn/hawaii", 19431220},  // IJN31: Breeze YT Invasion of Hawaii
    {"missions/ijn/ijn_26_phil_sea", 19431229},  // IJN25: Battle of the Bismarck Sea
    {"missions/cotp-ijn/prcpijn/ijn_14_invasion_of_havaii", 19440101},  // JM16: Invasion of Hawaii
    {"missions/cotp-usn/us_fiji", 19440103},  // USNFJ: Retaking the Fijis
    {"missions/newmis/ww2_truk", 19440217},  // WW2TRUK
    {"missions/usn/usn_13_truk", 19440217},  // USN13: Raid on Truk
    {"missions/cotp-usn/sol_strike", 19440327},  // USNSS: Solomons Strike
    {"missions/cotp-usn/us_southpac", 19440420},  // USNCV: Battle of the South Pacific
    {"missions/ijn/ijn_27_kantai", 19440420},  // IJN26: Kantai Kessen
    {"missions/cotp-ijn/prelude", 19440601},  // IJN27: Prelude to Hawaii
    {"missions/cotp-usn/prcpus/prcp_08_philsea", 19440619},  // PRCP04: Battle of the Philippine Sea
    {"missions/ijn/esmp/05_philippine_sea", 19440619},  // ESMP05: Operation A-Go
    {"missions/usn/usn_14_phil_sea", 19440619},  // USN14: Battle of the Philippine Sea
    {"missions/ijn/ijn_28_prelude", 19440702},  // IJN28: The End Part I - Battle of Mamala Bay
    {"missions/ijn/ijn_29_hawaii", 19440703},  // IJN29: The End Part II - Invasion of Hawaii
    {"missions/ijn/ijn_30_finale", 19440704},  // IJN30: The End Part III - Resolution at Pearl Harbor
    {"missions/cotp-ijn/shogo_one", 19441024},  // IJN36: Sibuyan Sea Storm
    {"missions/cotp-ijn/shogo_two", 19441024},  // IJN37: Surigao Strait Charge
    {"missions/ijn/esmp/06_sibuyan_dash", 19441024},  // ESMP06: Sibuyan Sea Dash
    {"missions/ijn/esmp/07_surigao", 19441024},  // ESMP07: Battleships in Surigao Strait
    {"missions/usn/usn_sibuyan", 19441024},  // USN21: Battle of the Sibuyan Sea
    {"missions/cotp-ijn/shogo_three", 19441025},  // IJN38: Carrier Counterstrike
    {"missions/cotp-usn/bulls_run", 19441025},  // USNBR: Bull's Run
    {"missions/cotp-usn/prcpus/prcpus_engano", 19441025},  // PRCP06: Battle of Cape Engano
    {"missions/cotp-usn/prcpus/usn_09_leyte", 19441025},  // PRCP05: Divine Winds of Leyte
    {"missions/cotp-usn/prcpus/usn_15_battle_of_surigao_strait", 19441025},  // USN15: Battle of Surigao Strait
    {"missions/ijn/esmp/08_engano", 19441025},  // ESMP08: Battle off Cape Engano
    {"missions/ijn/esmp/09_samar", 19441025},  // ESMP09: Battle off Samar
    {"missions/usn/lomp/09_samar", 19441025},  // USN16: Taffy 3's Stand
    {"missions/usn/usn_17_engano", 19441025},  // USN17: Battle off Cape Engano
    {"missions/usn/usn_ormoc", 19441111},  // USN22: Battle of Ormoc Bay
    {"missions/cotp-usn/prcpus/prcp_11_patrol", 19441129},  // PRCP07: Black Cats
    {"missions/cotp-usn/usn_final_battle", 19441207},  // FINAL: The Final Battle
    {"missions/ijn/esmp/10_san_jose", 19441226},  // ESMP10: Operation REI
    {"missions/usn/lomp/10_san_jose", 19441226},  // LOMP10: San Jose Skirmish
    {"missions/cotp-usn/usn_12_indochina", 19450111},  // PRCP08: Air raid on Indochina
    {"missions/cotp-usn/iwojima", 19450203},  // USNIJ: Battle of Iwo Jima
    {"missions/cotp-usn/prcpus/prcp_13_iwojima", 19450219},  // USN18: Invading Iwo Jima
    {"missions/cotp-usn/prcpus/prcp_14_okinawa", 19450401},  // USN19: Battle of Okinawa
    {"missions/chg/hrv_mission", 19450407},  // HRV: Midway's Cut - HRVSoldier's Mission
    {"missions/chg/yamato", 19450407},  // YAMA: Yamato Anniversary Mission
    {"missions/ijn/esmp/11_tengo", 19450407},  // ESMP11: Operation Ten-Go
    {"missions/usn/lomp/11_onslaught", 19450416},  // LOMP11: Onslaught
    {"missions/cotp-usn/us_osumi", 19450501},  // USNOS: Battle of the Osumi Islands
    {"missions/cotp-usn/prcpus/usn_16_endgame_at_kure", 19450724},  // USN20: Endgame at Kure
    {"missions/newmis/pw_p02_chumonchin_chan", 19500702},  // PW02
    {"missions/chg/chg_3_hunt", kNotDated},  // 931: Steel Monsters; multiplayer only
    {"missions/multi/scene1", kNotDated},  // 29: multiplayer map
    {"missions/multi/scene10", kNotDated},  // 39: Choke Point; multiplayer map
    {"missions/multi/scene11", kNotDated},  // 43: Operation MI; multiplayer map
    {"missions/multi/scene12", kNotDated},  // 44: Philippine Sea; multiplayer map
    {"missions/multi/scene13", kNotDated},  // 45: Leyte; multiplayer map
    {"missions/multi/scene14", kNotDated},  // 46: Aleutian Islands; multiplayer map
    {"missions/multi/scene160", kNotDated},  // 160: Steel Monsters 2016; multiplayer map
    {"missions/multi/scene175", kNotDated},  // 175: Port Moresby 2016; multiplayer map
    {"missions/multi/scene2", kNotDated},  // 30: multiplayer map
    {"missions/multi/scene3", kNotDated},  // 31: multiplayer map
    {"missions/multi/scene4", kNotDated},  // 32: multiplayer map
    {"missions/multi/scene5", kNotDated},  // 33: multiplayer map
    {"missions/multi/scene501", kNotDated},  // 501: Clash of Carriers; multiplayer map
    {"missions/multi/scene6", kNotDated},  // 34: multiplayer map
    {"missions/multi/scene7", kNotDated},  // 35: multiplayer map
    {"missions/multi/scene8", kNotDated},  // 36: multiplayer map
    {"missions/multi/scene9", kNotDated},  // 38: Volcano; multiplayer map
    {"missions/multi/scene901", kNotDated},  // 901: Operation Ten-Go 2016; multiplayer map
    {"missions/multi/scene902", kNotDated},  // 902: Battle of the Sibuyan Sea 2016; multiplayer map
    {"missions/multi/scene903", kNotDated},  // 903: Air battle over Japan 2016; multiplayer map
    {"missions/multi/scene904", kNotDated},  // 904: Battle of the Java Sea 2016; multiplayer map
    {"missions/multi/scene905", kNotDated},  // 905: Iwo Jima 2016; multiplayer map
    {"missions/multi/scene906", kNotDated},  // 906: Endgame; multiplayer map
    {"missions/multi/scene907", kNotDated},  // 907: Operation Midway 2016; multiplayer map
    {"missions/multi/scene908", kNotDated},  // 908: Z 2017; multiplayer map
    {"missions/multi/scene921", kNotDated},  // 921: Steel Monsters; multiplayer map
    {"missions/multi/scene922", kNotDated},  // 922: Tokyo Express; multiplayer map
    {"missions/multi/scene923", kNotDated},  // 923: Battle of The Philippines; multiplayer map
    {"missions/multi/scene925", kNotDated},  // 925: Battle off Samar; multiplayer map
    {"missions/multi/scene926", kNotDated},  // 926: Battle of the Surigao Strait; multiplayer map
    {"missions/multi/scene927", kNotDated},  // 927: Battle of the Coral Sea; multiplayer map
    {"missions/multi/scene929", kNotDated},  // 929: Wolfpack; multiplayer map
    {"traininggrounds/community_allied", kNotDated},  // TRN9: Community Ships - Allied (Carol & Random); training
    {"traininggrounds/community_japan", kNotDated},  // TRN10: Community Ships - Japan (Carol & Random); training
    {"traininggrounds/ijn_airtraining", kNotDated},  // TRN1: training
    {"traininggrounds/ijn_seatraining", kNotDated},  // TRN2: IJN Sea Training - Real Ships; training
    {"traininggrounds/ijn_seatraining3", kNotDated},  // TRN5: IJN Sea Training - Paper/Late War Ships (1/2); training
    {"traininggrounds/ijn_seatraining3_2", kNotDated},  // TRN5_2: IJN Sea Training - Paper/Late War Ships (2/2); training
    {"traininggrounds/ijn_seatraining3_all", kNotDated},  // TRN5F: IJN Sea Training - Paper/Late War Ships (all); training
    {"traininggrounds/shipmods_allied", kNotDated},  // TRN8: Ship Mods - Allied (France); training
    {"traininggrounds/shipmods_axis", kNotDated},  // TRN7: Ship Mods - Axis (Italy/Germany); training
    {"traininggrounds/usn_airtraining", kNotDated},  // TRN3: training
    {"traininggrounds/usn_seatraining", kNotDated},  // TRN4: USN Sea Training - Real Ships (1/2); training
    {"traininggrounds/usn_seatraining2", kNotDated},  // TRN6: USN Sea Training - Paper/Late War Ships; training
    {"traininggrounds/usn_seatraining_2", kNotDated},  // TRN4_2: USN Sea Training - Real Ships (2/2); training
    {"traininggrounds/usn_seatraining_all", kNotDated},  // TRN4F: USN Sea Training - Real Ships (all); training
};
constexpr const MissionDate* dateOf(std::string_view scene) {
    for (const MissionDate& row : kMissionDates) if (row.scene == scene) return &row;
    return nullptr;
}
}  // namespace radar_date
