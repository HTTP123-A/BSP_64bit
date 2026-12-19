// [world_shots] weapon_turret / weapon_aim / weapon_shot / weapon_flight: the clean weapon code over the older functions (0 = the older ones run)
#include "../replace/guestfn.h"
static const bool g_weapon64 = (x32::at_install(&ultra::weapon64::Install, 255), true);
