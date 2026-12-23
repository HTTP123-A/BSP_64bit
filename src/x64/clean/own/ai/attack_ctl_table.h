// attack_ctl_table.h - written by tools/attack_ctl/table_check.py --write from attack_ctl.tsv; do not edit (the check compares).
// The plane classes (vehicleclasses.lua id) that fly our attack rules (attack_ctl=1, docs/proposals/attack_ctl.md); a class not
// listed keeps the exe logic. Heights and ranges are machine metres; speeds are the tuned ones x kSpeedScale (tools/attack_ctl/scale.tsv).
// Dive (push-over in the dive task, then own 9C5180): gamma = steepest dive (rad), hRel / hMin = release height window above the
// target (m), vDive = dive speed (m/s), tol = largest predicted miss at the release (m), turnRadius = the class's TurnCircleRadius
// (vehicleclasses.lua, m; x kSpeedScale as the plane rescale does; the room a plane too close for its dive turns in); pushRate,
// pushAcc, pitchAcc = the push-over as the game flies it (sim.Plane qdown, qacc_down, qacc: rad/s, rad/s^2; the predictor pushOver).
// Torpedo (own run in the torpedo task): hDrop = drop height (m), vDrop = drop speed (m/s), rLo / rHi = release range window to the
// torpedo intercept point (m), gammaD = descent slope (rad).
// Level (the bomb choice, own row 7EE8F0 and script PilotBomb; attack_ctl_level.h): with bombs a class listed bombs level (the exe's
// level-bomb order E08F28, as its LevelBomber planes) and never gets the dive order E08F20; with a torpedo it keeps the torpedo order
// (tools/attack_ctl/level.tsv: the history of each class).
#pragma once
namespace attack_ctl {
inline constexpr float kSpeedScale = 1.000f;
inline constexpr float kThrowShare = 0.750f;        // the bomb's throw / the drag-free throw (sim.THROW_K, fitted to ATK_REF2)
inline constexpr char kTableHash[] = "9d21fdd2";   // sha256 of attack_ctl.tsv (8 hex): logged once in the trace, checked by validate.py
struct Row { unsigned cls; float gamma, hRel, hMin, vDive, tol, turnRadius, pushRate, pushAcc, pitchAcc; };
struct TorpedoRow { unsigned cls; float hDrop, vDrop, rLo, rHi, gammaD; };
inline constexpr Row kRows[] = {
    {38, 0.914f, 424.8f, 180.0f, 94.7f, 31.62f, 1300.0f, 0.4276f, 0.4049f, 1.3963f},   // SB2C
    {108, 0.914f, 414.9f, 180.0f, 88.2f, 34.42f, 1300.0f, 0.3054f, 0.4049f, 1.3963f},   // SBD
    {113, 0.747f, 370.8f, 200.0f, 90.3f, 37.93f, 1200.0f, 0.3665f, 0.4049f, 1.3963f},   // TBF
    {118, 0.510f, 256.6f, 80.0f, 89.0f, 34.70f, 1800.0f, 0.1833f, 0.2025f, 0.6981f},   // B-25
    {125, 0.512f, 237.1f, 100.0f, 82.9f, 22.76f, 1600.0f, 0.1222f, 0.1518f, 0.5236f},   // PBY
    {158, 0.870f, 381.2f, 180.0f, 88.5f, 37.43f, 1300.0f, 0.3054f, 0.4049f, 1.3963f},   // D3A
    {159, 0.881f, 422.0f, 180.0f, 98.1f, 27.33f, 1300.0f, 0.4276f, 0.4049f, 1.3963f},   // D4Y
    {162, 0.570f, 293.1f, 220.0f, 89.1f, 40.00f, 1200.0f, 0.3054f, 0.4049f, 1.3963f},   // B5N
    {167, 0.400f, 250.0f, 150.0f, 85.0f, 30.00f, 1800.0f, 0.1222f, 0.1518f, 0.5236f},   // G4M
    {174, 0.450f, 203.6f, 150.0f, 83.7f, 15.90f, 1600.0f, 0.1222f, 0.1518f, 0.5236f},   // H6K
    {175, 0.440f, 228.7f, 150.0f, 82.9f, 28.84f, 1600.0f, 0.1222f, 0.1518f, 0.5236f},   // H8K
};
inline constexpr TorpedoRow kTorpedoRows[] = {
    {112, 29.1f, 51.9f, 330.4f, 450.0f, 0.233f},   // TBD
    {125, 18.5f, 58.2f, 429.7f, 494.0f, 0.070f},   // PBY
    {162, 18.0f, 69.0f, 405.6f, 458.9f, 0.134f},   // B5N
    {163, 16.1f, 69.0f, 260.2f, 455.7f, 0.058f},   // B6N
    {166, 31.9f, 64.2f, 435.6f, 510.5f, 0.169f},   // G3M
    {167, 20.9f, 63.9f, 416.4f, 520.1f, 0.071f},   // G4M
    {174, 34.1f, 68.8f, 311.6f, 458.3f, 0.138f},   // H6K
    {175, 40.0f, 68.8f, 423.7f, 450.0f, 0.200f},   // H8K
};
inline constexpr unsigned kLevelClasses[] = {
    112,   // TBD (TorpedoBomber)
    125,   // PBY (LargeReconPlane)
    162,   // B5N (TorpedoBomber)
    163,   // B6N (TorpedoBomber)
    174,   // H6K (LargeReconPlane)
    175,   // H8K (LargeReconPlane)
};
}  // namespace attack_ctl
