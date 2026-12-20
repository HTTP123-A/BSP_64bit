# switch sets of fly.py. own = proven, used for real | cmp = compare only. BASE / INI: the staged folder and ini the next build starts from
BASE='staged_a128'; INI=r'staged_a116\a116_p2.ini'
W=lambda n:{('world_shots',k):n for k in ('weapon_turret','weapon_aim','weapon_shot','weapon_flight')}
A=lambda n:{('ai_clean',k):n for k in ('target','avoid','pilot')}
A2=lambda n:{('ai_clean',k):n for k in ('formation','clocks')}
SETS={'save':{}, 'savefiles':{('save_files',k):2 for k in ('read','write','slots')},
 'gui':{('gui_cpp','enabled'):1}, 'cam':{('camera64','mode'):2}, 'camcmp':{('camera64','mode'):1},
 'wcmp':W(1),'wown':W(2),'aicmp':A(1),'aiown':{**A(2),('ai_clean','target'):1}, 'ai2cmp':A2(1),'ai2own':A2(2),'ships':{('world_motion','ships'):1},
 'mathcmp':{('math_geom','geom2'):2,('physics','phyc'):2},'mathown':{('math_geom','geom2'):1,('physics','phyc'):1}}
SETS['own']={**SETS['savefiles'],**SETS['cam']}
IGNORE={'bad_events'}
KNOWN={'rr_pop_bad':6,'fp_shadow_bad':4}   # the same in every clean flight since A122
# USN01 changes the player from ship to plane during the steering test: do not use it as a steering test
SHOW=('camera64','weapon64','ai_clean','gun_choice','save_files','particles64_bad','gui_cpp','ships','geom2','phyc')
NO_STEER=('USN04','USN01')   # USN04: carrier lies still in all old flights; USN01: changes to a plane in the middle of the test
SETS.update(animcmp={('anim_cpp','enabled'):2},anim={('anim_cpp','enabled'):1},fxcmp={('effect_cpp','enabled'):2},fx={('effect_cpp','enabled'):1},lua={('lua_cpp','enabled'):1},gjkcmp={('dyn_physics','gjk'):1},fxhot={('effect_cpp','enabled'):1,('effect_cpp','skip'):'particle_update'})
SHOW+=('anim_cpp','effect_cpp','lua_cpp','gjk','weapon64')
SETS.update(inst128={**SETS['own'],**SETS['gui'],**SETS['ai2own'],('ai_clean','avoid'):2,('ai_clean','pilot'):2},shipsown={('world_motion','ships'):2},gjkown={('dyn_physics','gjk'):2})
SETS['b1']={**SETS['inst128'],**SETS['wown'],**SETS['shipsown'],**SETS['gjkown'],**SETS['mathown'],**SETS['anim'],**SETS['fx'],**SETS['lua']}
SETS['b12ai']={**SETS['b1'],**{('ai_clean',k):1 for k in('avoid','pilot','formation','clocks','target')}}
SETS['b12']={**SETS['b12ai'],('camera64','mode'):1}
