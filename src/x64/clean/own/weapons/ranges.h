#pragma once
#include "../shared/limits.h"

namespace weapon_ranges {
// Queue capacity also fixes the layout used by the order handlers.
inline constexpr int orderCount = game::limits::kOrdersInQueue;
inline constexpr int readingCount = 4 * 5;

// Distances in metres and times in seconds.
inline constexpr float attackApproach = 2000.0f;
inline constexpr float maxLeadTime = 12.0f;
inline constexpr float minLeadDistance = 1.0f;
inline constexpr float minShotSpeedForLead = 2.0f;
inline constexpr float metresPerKm = 1000.0f;
inline constexpr float maxAimError = 25.0f;
inline constexpr float depthChargeClearance = 15.0f;
inline constexpr float minDepthChargeRadiusSquared = 10000.0f;
inline constexpr float stopFireMargin = 20.0f;
inline constexpr float startFireMargin = 40.0f;
inline constexpr float torpedoRangeMargin = 100.0f;
inline constexpr float torpedoMissMargin = 200.0f;
inline constexpr float belowPeriscope = 3.0f;
inline constexpr float sightProjection = 10000.0f;
}
