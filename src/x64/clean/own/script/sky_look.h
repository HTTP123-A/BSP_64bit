// sky_look.h - SetSky(name) of a script. The original makes a new sky box and leaves it at brightness 0, without its turn and with the name of pictures
// that do not exist (the scene reader puts HDR_ before it): the sky is black. No stock mission calls it. Here the new sky gets what the scene reader gives
// it, and fog and sea get the colours of a stock scene with the same sky: a dusk above a bright day sea is wrong, too. Waves, foam and the distances of the
// fog stay as the scene has them. Pure (no game in it): tests/sky_change runs changeSky with a false game.
#pragma once
#include <cmath>
#include <string>
#include <string_view>

namespace sky_look {
struct Colour { float r, g, b; };
struct Look {
    float brightness, turn;                                               // degrees
    Colour fog; float fogLight;
    Colour fogSides[4];                                                   // right, left, front, back
    Colour localReflection, reflection, refraction, refractionShine, spray;
    float skyReflection[4], reflectionMultiplier;
};
struct Row { const char* sky; Look look; };
inline constexpr Row kRows[] = {
#include "sky_table.inc"
};
inline constexpr float kDayBrightness = 1.0f;                             // a sky no stock scene has

inline char lower(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c; }
inline bool same(std::string_view a, std::string_view b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) if (lower(a[i]) != lower(b[i])) return false;
    return true;
}
inline std::string_view plain(std::string_view name) { return name.size() > 4 && same(name.substr(0, 4), "hdr_") ? name.substr(4) : name; }
inline const Look* lookOf(std::string_view name) {
    for (const Row& row : kRows) if (same(row.sky, plain(name))) return &row.look;
    return nullptr;
}
// the scene reader raises these colours to 2.2 when the renderer works in linear light; the sides of the fog are taken as they are written, the spray is always raised
inline Colour raised(Colour c, bool linear) { return linear ? Colour{std::pow(c.r, 2.2f), std::pow(c.g, 2.2f), std::pow(c.b, 2.2f)} : c; }

// Game: newSky(name), turn(degrees), brightness(b), fogAndSea(look with the colours as the renderer wants them), unknown(name)
template <class Game> void changeSky(const Game& game, std::string_view name, bool linear) {
    const Look* look = lookOf(name);
    std::string pictures(linear ? "HDR_" : "");
    pictures += plain(name);
    game.newSky(pictures);
    game.turn(look ? look->turn : 0.0f);
    game.brightness(look ? look->brightness : kDayBrightness);
    if (!look) { game.unknown(name); return; }                            // fog and sea stay
    Look ready = *look;
    ready.fog = raised(look->fog, linear);
    ready.localReflection = raised(look->localReflection, linear);
    ready.reflection = raised(look->reflection, linear);
    ready.refraction = raised(look->refraction, linear);
    ready.refractionShine = raised(look->refractionShine, linear);
    ready.spray = raised(look->spray, true);
    game.fogAndSea(ready);
}
}  // namespace sky_look
