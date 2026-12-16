# own/ai - the computer's commanders, groups, ship captains and pilots

One module per file (`ai_*` in `../modules.json`, switches in `switches.tsv`). `ship_avoidance.cpp` (module `hot_ship_ai`) holds the ship AI's probes, obstacles, controls and the avoid zones (was own/hot_ship_ai.cpp). Health and damage (0x877B90, 0x879070) are only in ../ships/damage.cpp; the Linux host builds it too (linux_sim.sh). `ports/` holds the two adapters over the vendor AI ports of gen_src/modules/ai (planner, pilot tasks); they stay in a subfolder so the AI Linux test (tests/ai/linux.mk, own/ai/*.cpp) does not need gen_src.

| file | module | what |
|---|---|---|
| `ports/planner_ports.cpp` | `ai_planner` | // AI planner ports (modules/ai/planner/ports_ai*.h): the table names address, popped bytes, stack words, extra input registers, result kind. |
| `ports/task_ports.cpp` | `ai_tasks` | // pilot task ports (modules/ai/a3_tasks/ports_*.h) and the two coordinator passes (modules/ai/a4_s2) |
| `ship_avoidance.cpp` | `hot_ship_ai` | the ship AI's hot, small functions (Linux server profile 16.12: the ship AI's update cluster is the largest piece of the |
| `score_list.cpp` | `ai_score_list` | every group remembers how well each possible target scored; the debug screen and scripts read it. |
| `group.cpp` | `ai_group` | members of a group: the strongest one leads; groups of the same kind join, mixed ones split. |
| `group_orders.cpp` | `ai_group_orders` | giving a group its command, asking what it is busy with, and letting the command work from time to time. |
| `commands.cpp` | `ai_commands` | making and ending the commands of groups, and what each one says about itself. |
| `formation.cpp` | `ai_formation` | how the members of a group keep together: who follows, who is left behind, where the ships stand, and the way around danger. |
| `command_ticks.cpp` | `ai_command_ticks` | what each command does every two to four seconds. |
| `judgement.cpp` | `ai_judgement` | what a unit is worth to the commander, how dangerous a place is, what a powerup would bring. The numbers come from HighLvlAIGlobals.lua. |
| `party_brain.cpp` | `ai_party_brain` | a party that the computer leads: which planners it has in which game mode and when it thinks next. |
| `planners.cpp` | `ai_planners` | what all planners have in common: their groups, how they begin and end, the simple ones, and asking for new units. |
| `unit_values.cpp` | `ai_unit_values` | see unit_values.h |
| `powerup_choice.cpp` | `ai_powerup_choice` | when and on whom the computer uses the powerups of a party: near a fight of two groups that are about as strong. |
| `spawn_choice.cpp` | `ai_spawn_choice` | which units a party should buy against given targets, and how badly a headquarters needs help. |
| `path_nodes.cpp` | `ai_path_nodes` | the planned way of a ship: linking its points, choosing at forks, cutting what is not needed. |
| `ship_steering.cpp` | `ai_ship_steering` | goal, heading, rudder and throttle of a ship that the computer steers. |
| `ship_neighbours.cpp` | `ai_ship_neighbours` | who is near, on which side to pass him, and the points where a way touches a circle round him. |
| `ship_drive.cpp` | `ai_ship_drive` | the last step of the computer's captain in each tick (0x9F3F80): from the wanted heading, the neighbours and the |
| `submarine_attack.cpp` | `ai_submarine_attack` | how the computer attacks with a submarine: go near, then pass to and fro in front of the target and shoot from bow and stern. |
| `squadron_targets.cpp` | `ai_squadron_targets` | how a squadron of the computer looks for targets itself, and when it gives an order up. |
| `captain_moves.cpp` | `ai_captain_moves` | what the computer's captain does in the states that are not an attack: cruise, stop, follow, go to a place or along a path. |
| `captain_landing.cpp` | `ai_captain_landing` | a landing ship of the computer: to a free place on the beach of a headquarters, then straight on to the sand. |
| `captain_attacks.cpp` | `ai_captain_attacks` | attacks in which the ship itself goes to the target: ramming, depth charges, and the choice between the ways to attack. |
| `gun_ring.cpp` | `ai_gun_ring` | the points for each heading in a gun fight: the own guns, the wanted distance, other ships, and a quiet course. |
| `captain_gun_fight.cpp` | `ai_captain_gun_fight` | a gun fight of the computer's captain: from the points of the gun ring to heading and throttle. A landing on the enemy's beach begins here too. |

## One text per address (17/12, lane E2)

Where a readable row of this folder and a generated text (auto_*, lanec_*) take over the same function, config/game/replace.ini pins one of them off.
The readable one is used for these, by the fault-sim judge (equal on 40 cases or all the cases there are; section "two texts: the readable one is used" of the ini):

* 0x99F1C0 avoidTerrain (ship_avoidance)
* 0x9E9EB0 stepFire (submarine_attack)
* 0x9ED6B0 controlsStep (ship_avoidance) - waived, 2 of 322 made-up cases: the ship's heading slot is 0 there, so both texts call address 0; the judge answers that call without a value on the x87 stack, the C++ takes one off anyway (callX87) and the exe does not. Every call and value is the same; a real ship always has the slot (batch 4)

The readable rows that the judge still finds different stay off (section "two texts: the generated one is used"); the list is in MOD/agents/sub/laneC_status.txt (17.12 03:0x E2).
