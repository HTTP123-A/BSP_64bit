// hull_decal_vs.h - the ship vertex shaders hand the marks their place (hull damage decals). Text only: the renderer (thin_aa.inl vsFor, whose variant of the
// game's shader this is added to) and the offline test (clean/tests/hull_decals/parts_gpu_test.cpp) use the same code.
// OUT.t8 (COLOR0, written by no ship colour shader) = the vertex relative to the camera, in the world's axes; w = the bone of the palette.
// Why not rebuilt from the pixel's depth, as until 25.12: the game's shader forms the world position first, a float of 1 mm steps 10 km from the map's centre,
// and the depth of a 24-bit buffer on top; the marks slid 0.3 .. 0.4 px a picture there. Here the big numbers never meet the small ones: matrix column 4 minus
// the camera is a difference of two near floats and exact. And the bone comes with the vertex: the wire geometry shader (thin_aa.inl kGs) passes t8 on,
// but not SV_PrimitiveID.
#pragma once
#include <algorithm>
#include <cstdint>
#include <regex>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace hulldecal {
constexpr int kWorldReg = 85, kPaletteReg = 77;    // cWorldMat of the ship / tree shaders; the first bone of the "indexed" ones
// what a vertex shader is to the marks, by its name: 0 not a ship colour draw, 1 one world matrix (tree / ship / shipalphatest 0-5), 2 rigid palette (indexed 0-5)
inline int drawClass(const std::string& nm) {
    const size_t k = nm.size(); if (k < 8 || (nm.compare(k - 6, 6, "T3.vso") && nm.compare(k - 6, 6, "F3.vso"))) return 0;
    const char v = nm[k - 7];
    if (v < '0' || v > '5') return 0;                                       // 6 = shadow collect, sha = shadow atlas: not colour
    const auto is = [&](const char* p) { return nm.rfind(p, 0) == 0; };
    if (is("shipnumber")) return 0;
    if (nm.find("indexed") != std::string::npos) return is("ship") || is("gun") || is("noshadowindexed") ? 2 : 0;
    return is("tree") || (is("ship") && !is("shipwindow")) ? 1 : 0;
}
// adds OUT.t8 to the text of such a shader. False: a line it needs is not there, the text is left as it was
inline bool addPlace(std::string& s, int cls) {
    static const std::regex row(R"(\n    r\d+\.([xyz]) = dot\((r\d+)\.xyzw, (C\[(\d+)\]|crel\((\d+) \+ (a0\.[xyzw])\))\.xyzw\);)");
    const std::string top = "DX9VO OUT = (DX9VO)0;", ret = "    return OUT;";
    const size_t t = s.find(top), r = s.rfind(ret);
    if (!cls || t == std::string::npos || r == std::string::npos || r < t || s.find("OUT.t8") != std::string::npos) return false;
    std::vector<std::pair<size_t, std::string>> put; bool have[3] = {};
    for (std::sregex_iterator i(s.begin(), s.end(), row), end; i != end; ++i) {
        const std::smatch& m = *i; const int axis = m[1].str()[0] - 'x', reg = std::stoi((cls == 1 ? m[4] : m[5]).str().empty() ? "-1" : (cls == 1 ? m[4] : m[5]).str());
        if (reg != (cls == 1 ? kWorldReg : kPaletteReg) + axis || have[axis]) continue;
        const std::string a = m[1], p = m[2], w = m[3];
        std::string line = "    hdPlace_." + a + " = dot(" + p + ".xyz, " + w + ".xyz) + (" + w + ".w - C[6]." + a + ");   // hull marks\n";
        if (cls == 2 && !axis) line += "    hdPlace_.w = (float)(" + m[6].str() + " / 3);\n";
        have[axis] = true; put.emplace_back((size_t)m.position(0) + 1, std::move(line));
    }
    if (!have[0] || !have[1] || !have[2]) return false;
    put.emplace_back(t + top.size(), " precise float4 hdPlace_ = 0;");
    put.emplace_back(r, "    OUT.t8 = hdPlace_;   // hull marks: the vertex from the camera, its bone\n");
    std::sort(put.begin(), put.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    for (const auto& q : put) s.insert(q.first, q.second);
    return true;
}
}  // namespace hulldecal
