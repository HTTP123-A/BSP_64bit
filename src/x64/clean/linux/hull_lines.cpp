// hull_lines.cpp - see hull_lines.h. The last group of each name counts (GameResource_FindLastNamedPointGroup); points as the model gives them,
// moved by the world matrix of the item that uses the group when there is one.
#include "hull_lines.h"
#include "mmod.h"
#include <algorithm>
#include <cctype>
#include <filesystem>

namespace linuxhost {
namespace {
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
std::string findCaseBlind(const std::string& root, const std::string& relative) {   // the game's file system ignores case
    namespace fs = std::filesystem;
    fs::path at = root;
    std::string rest = relative;
    std::replace(rest.begin(), rest.end(), '\\', '/');
    size_t from = 0;
    while (from <= rest.size()) {
        const size_t to = rest.find('/', from);
        const std::string part = rest.substr(from, to == std::string::npos ? std::string::npos : to - from);
        from = to == std::string::npos ? rest.size() + 1 : to + 1;
        if (part.empty()) continue;
        bool found = false;
        std::error_code ec;
        for (const auto& e : fs::directory_iterator(at, ec))
            if (lower(e.path().filename().string()) == lower(part)) { at = e.path(); found = true; break; }
        if (!found) return {};
    }
    return at.string();
}
}  // namespace

bool readHullLines(const std::string& root, const std::string& mesh, HullLines& out, std::string& error) {
    const std::string path = findCaseBlind(root, mesh);
    if (path.empty()) { error = "no model " + mesh + " under " + root; return false; }
    mmod::File f;
    if (!mmod::load(path, f, &error)) return false;
    const mmod::Chunk* resources = f.resources();
    if (!resources) { error = "no Resource list in " + path; return false; }
    const std::vector<mmod::ItemData> items = mmod::readItems(f);
    const std::vector<mmod::Mat4> world = mmod::worldMatrices(items);
    for (size_t r = 0; r < resources->kids.size(); ++r) {
        const mmod::Chunk& res = resources->kids[r];
        const mmod::Chunk* id = res.kid("Identifier");
        const mmod::Chunk* pts = res.kid("Points");
        if (!id || !pts) continue;
        mmod::Identifier ident;
        mmod::Points points;
        if (!mmod::decode(id->data, ident, f.version()) || !mmod::decode(pts->data, points, f.version())) continue;
        const std::string kind = lower(ident.kind);
        if (kind != "deckline" && kind != "bottomline") continue;
        const std::vector<int> users = mmod::itemsUsingResource(items, static_cast<int>(r));
        std::vector<Point3> line;
        for (const mmod::Vec3& p : points.p) {
            const mmod::Vec3 q = users.empty() ? p : world[users[0]].apply(p);
            if (!users.empty() && (q.x != p.x || q.y != p.y || q.z != p.z)) out.moved = true;
            line.push_back({q.x, q.y, q.z});
        }
        if (kind == "deckline") { out.deck = line; ++out.deckGroups; } else { out.bottom = line; ++out.bottomGroups; }
    }
    if (out.deck.empty() || out.bottom.empty()) { error = "no deckline / bottomline in " + path; return false; }
    return true;
}
}  // namespace linuxhost
