// splash_foam.h - V6 (22/12): a shell splash leaves a white disc of foam in the ocean wake foam history (renderer wake_foam_cs.hlsl), which then
// ages like the wake. Game side: push() from where the splash is shown (own/fx/flak_splash.cpp, game thread); the seeds of one game update go to
// the renderer in one ring packet (like ship_wake.cpp). Renderer side: a small structured buffer of seeds read once per frame by the foam CS.
// Coordinates: game world x / z (y up), machine metres (1 shown km = 500 m). Off (nothing sent) unless the renderer reports the capability.
#pragma once

namespace fx::splash_foam {
constexpr int kMostSeedsPerUpdate = 32;     // more in one update are dropped (counted)
// radiusM: disc radius in machine metres; strength 0..1 (foam amount at the centre)
void push(float x, float z, float radiusM, float strength);
// counters for the exit summary: seeds sent, seeds dropped (full packet / no capability)
struct Counts { unsigned sent, dropped; };
Counts counts();
}  // namespace fx::splash_foam
