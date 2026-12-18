// mmodlib implementation. See mmod.h and FORMAT.md.
#include "mmod.h"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <map>

namespace mmod {

// ------------------------------------------------------------------ math
void Box::add(const Vec3& p) {
    lo.x = std::min(lo.x, p.x); lo.y = std::min(lo.y, p.y); lo.z = std::min(lo.z, p.z);
    hi.x = std::max(hi.x, p.x); hi.y = std::max(hi.y, p.y); hi.z = std::max(hi.z, p.z);
}
Vec3 Mat4::apply(const Vec3& p) const {
    return { p.x * m[0] + p.y * m[4] + p.z * m[8] + m[12],
             p.x * m[1] + p.y * m[5] + p.z * m[9] + m[13],
             p.x * m[2] + p.y * m[6] + p.z * m[10] + m[14] };
}
Mat4 Mat4::operator*(const Mat4& b) const {
    Mat4 r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            float s = 0; for (int k = 0; k < 4; k++) s += m[i * 4 + k] * b.m[k * 4 + j];
            r.m[i * 4 + j] = s;
        }
    return r;
}
Box transform(const Box& b, const Mat4& m) {
    Box r; if (b.empty()) return r;
    for (int i = 0; i < 8; i++) r.add(m.apply({ i & 1 ? b.hi.x : b.lo.x, i & 2 ? b.hi.y : b.lo.y, i & 4 ? b.hi.z : b.lo.z }));
    return r;
}

// ------------------------------------------------------------------ chunk tree
bool isStructName(const std::string& a, const char* b) {
    size_t n = strlen(b); if (a.size() != n) return false;
    for (size_t i = 0; i < n; i++) { char x = a[i], y = b[i]; if (x >= 'A' && x <= 'Z') x += 32; if (y >= 'A' && y <= 'Z') y += 32; if (x != y) return false; }
    return true;
}
Chunk* Chunk::kid(const char* n) { for (auto& c : kids) if (isStructName(c.name, n)) return &c; return nullptr; }
const Chunk* Chunk::kid(const char* n) const { for (auto& c : kids) if (isStructName(c.name, n)) return &c; return nullptr; }
std::vector<Chunk*> Chunk::all(const char* n) { std::vector<Chunk*> r; for (auto& c : kids) if (isStructName(c.name, n)) r.push_back(&c); return r; }
std::vector<const Chunk*> Chunk::all(const char* n) const { std::vector<const Chunk*> r; for (auto& c : kids) if (isStructName(c.name, n)) r.push_back(&c); return r; }
uint64_t Chunk::payloadSize() const {
    if (!container) return data.size();
    uint64_t t = head.size(); for (auto& k : kids) t += 8 + k.name.size() + k.payloadSize(); return t;
}

uint32_t File::version() const { uint32_t v = 0; if (root.head.size() >= 4) memcpy(&v, root.head.data(), 4); return v; }
Chunk* File::resources() { return chunked ? root.kid("Resource") : nullptr; }
Chunk* File::hierarchy() { return chunked ? root.kid("Hierarchy") : nullptr; }
const Chunk* File::resources() const { return chunked ? root.kid("Resource") : nullptr; }
const Chunk* File::hierarchy() const { return chunked ? root.kid("Hierarchy") : nullptr; }

static uint32_t rd32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }

static bool chunkHeader(const uint8_t* b, size_t end, size_t o, std::string& name, size_t& dat, uint32_t& sz) {
    if (end < o || end - o < 8) return false;
    uint32_t l = rd32(b + o);
    if (l == 0 || l > 255 || end - o - 8 < l) return false;
    for (uint32_t i = 0; i < l; i++) { uint8_t c = b[o + 4 + i]; if (c < 32 || c > 126) return false; }
    name.assign((const char*)b + o + 4, l);
    sz = rd32(b + o + 4 + l); dat = o + 8 + l;
    return end - dat >= sz;
}

static bool isMeshName(const std::string& n) { return isStructName(n, "Mesh") || isStructName(n, "MatrixIndexedMesh") || isStructName(n, "SkinedMesh"); }

// Schema: returns head length if (name, parent, grandparent) is a container, -1 if it is a leaf.
static long containerHead(const std::string& n, const std::string& parent, const std::string& grand, const uint8_t* d, uint32_t sz) {
    if (parent.empty()) return isStructName(n, "MMOD") ? 4 : -1;
    if (isStructName(parent, "MMOD")) return (isStructName(n, "Resource") || isStructName(n, "Hierarchy")) ? 0 : -1;
    if (isStructName(parent, "Hierarchy")) return isStructName(n, "Item") ? 0 : -1;
    if (isStructName(parent, "Resource") && isStructName(grand, "MMOD")) {
        if (isMeshName(n)) return 4;
        if (isStructName(n, "Aux") || isStructName(n, "AnimationChannels") || isStructName(n, "Geom")) return 0;
        return -1;
    }
    if (isMeshName(parent) && isStructName(n, "Subset")) {
        if (sz < 24) return -1; uint32_t l = rd32(d + 20); return (uint64_t)24 + l <= sz ? (long)(24 + l) : -1;
    }
    if (isStructName(parent, "AnimationChannels") && isStructName(n, "ChannelAnimation")) {
        if (sz < 4) return -1; uint32_t l = rd32(d); return (uint64_t)12 + l <= sz ? (long)(12 + l) : -1;
    }
    return -1;
}

static bool tile(const uint8_t* b, size_t o, size_t end, const std::string& parent, const std::string& grand,
                 std::vector<Chunk>& out, std::vector<std::string>& notes, const std::string& path);

static Chunk parseChunk(const uint8_t* b, const std::string& name, size_t dat, uint32_t sz, const std::string& parent,
                        const std::string& grand, std::vector<std::string>& notes, const std::string& path) {
    Chunk c; c.name = name;
    long h = containerHead(name, parent, grand, b + dat, sz);
    if (h >= 0) {
        std::vector<Chunk> kids;
        if (tile(b, dat + h, dat + sz, name, parent, kids, notes, path + "/" + name)) {
            c.container = true; c.head.assign(b + dat, b + dat + h); c.kids = std::move(kids); return c;
        }
        notes.push_back(path + "/" + name + ": children do not tile the payload, kept as leaf");
    }
    c.data.assign(b + dat, b + dat + sz);
    return c;
}

static bool tile(const uint8_t* b, size_t o, size_t end, const std::string& parent, const std::string& grand,
                 std::vector<Chunk>& out, std::vector<std::string>& notes, const std::string& path) {
    // validate the whole child sequence first, so a failed tiling does not leave nested notes behind
    { size_t q = o; while (q < end) { std::string n; size_t d; uint32_t s; if (!chunkHeader(b, end, q, n, d, s)) return false; q = d + s; } if (q != end) return false; }
    while (o < end) {
        std::string n; size_t d; uint32_t s; chunkHeader(b, end, o, n, d, s);
        out.push_back(parseChunk(b, n, d, s, parent, grand, notes, path));
        o = d + s;
    }
    return true;
}

File parse(const Bytes& b) {
    File f; std::string n; size_t d; uint32_t s;
    if (!chunkHeader(b.data(), b.size(), 0, n, d, s) || d + s != b.size() || !isStructName(n, "MMOD") || s < 4) {
        f.chunked = false; f.opaque = b; return f;
    }
    f.chunked = true;
    f.root = parseChunk(b.data(), n, d, s, "", "", f.notes, "");
    if (!f.root.container) f.notes.push_back("MMOD payload does not tile");
    return f;
}

static void writeChunk(const Chunk& c, Bytes& out) {
    uint32_t l = (uint32_t)c.name.size(); uint64_t sz = c.payloadSize();
    if (sz > 0xFFFFFFFFull) throw std::runtime_error("chunk too large: " + c.name);
    uint32_t s32 = (uint32_t)sz;
    const uint8_t* lp = (const uint8_t*)&l; out.insert(out.end(), lp, lp + 4);
    out.insert(out.end(), c.name.begin(), c.name.end());
    const uint8_t* sp = (const uint8_t*)&s32; out.insert(out.end(), sp, sp + 4);
    if (!c.container) { out.insert(out.end(), c.data.begin(), c.data.end()); return; }
    out.insert(out.end(), c.head.begin(), c.head.end());
    for (auto& k : c.kids) writeChunk(k, out);
}

Bytes serialize(const File& f) {
    if (!f.chunked) return f.opaque;
    Bytes out; out.reserve((size_t)f.root.payloadSize() + 16); writeChunk(f.root, out); return out;
}

bool readFileBytes(const std::string& path, Bytes& out) {
    std::ifstream is(std::filesystem::u8path(path), std::ios::binary); if (!is) return false;
    is.seekg(0, std::ios::end); std::streamoff n = is.tellg(); is.seekg(0);
    out.resize((size_t)n); if (n > 0) is.read((char*)out.data(), n);
    return (bool)is || n == 0;
}
bool writeFileBytes(const std::string& path, const Bytes& b) {
    std::ofstream os(std::filesystem::u8path(path), std::ios::binary | std::ios::trunc); if (!os) return false;
    os.write((const char*)b.data(), (std::streamsize)b.size()); return (bool)os;
}
bool load(const std::string& path, File& f, std::string* err) {
    Bytes b; if (!readFileBytes(path, b)) { if (err) *err = "cannot read " + path; return false; }
    f = parse(b);
    if (!f.chunked && err) *err = "not an MMOD chunk file (kept opaque)";
    return true;
}
bool save(const std::string& path, const File& f, std::string* err) {
    try { if (writeFileBytes(path, serialize(f))) return true; if (err) *err = "cannot write " + path; }
    catch (std::exception& e) { if (err) *err = e.what(); }
    return false;
}

// ------------------------------------------------------------------ codecs
static Vec3 rv(Reader& r) { Vec3 v; v.x = r.f32(); v.y = r.f32(); v.z = r.f32(); return v; }
static void wv(Writer& w, const Vec3& v) { w.f32(v.x); w.f32(v.y); w.f32(v.z); }
static void rlist(Reader& r, std::vector<uint32_t>& l) { uint32_t n; if (!r.count(n, 4)) return; l.resize(n); for (auto& x : l) x = r.u32(); }
static void wlist(Writer& w, const std::vector<uint32_t>& l) { w.u32((uint32_t)l.size()); for (auto x : l) w.u32(x); }

void SphereC::read(Reader& r, uint32_t) { s.c = rv(r); s.r = r.f32(); }
void SphereC::write(Writer& w, uint32_t) const { wv(w, s.c); w.f32(s.r); }
void BoxC::read(Reader& r, uint32_t) { b.lo = rv(r); b.hi = rv(r); }
void BoxC::write(Writer& w, uint32_t) const { wv(w, b.lo); wv(w, b.hi); }
void MatrixC::read(Reader& r, uint32_t) { for (auto& x : m.m) x = r.f32(); }
void MatrixC::write(Writer& w, uint32_t) const { for (auto x : m.m) w.f32(x); }

void StringListCounted::read(Reader& r, uint32_t) { uint32_t n; if (!r.count(n, 4)) return; v.resize(n); for (auto& s : v) s = r.str(); }
void StringListCounted::write(Writer& w, uint32_t) const { w.u32((uint32_t)v.size()); for (auto& s : v) w.str(s); }
void StringListToEnd::read(Reader& r, uint32_t) { while (r.ok() && r.left() > 0) v.push_back(r.str()); }
void StringListToEnd::write(Writer& w, uint32_t) const { for (auto& s : v) w.str(s); }

void Texture::read(Reader& r, uint32_t) { file = r.str(); sampler = r.u32(); }
void Texture::write(Writer& w, uint32_t) const { w.str(file); w.u32(sampler); }
void LightingSettings::read(Reader& r, uint32_t) { for (auto& x : d) x = r.u32(); }
void LightingSettings::write(Writer& w, uint32_t) const { for (auto x : d) w.u32(x); }
void LODPhases::read(Reader& r, uint32_t) { uint32_t n; if (!r.count(n, 16)) return; v.resize(n); for (auto& p : v) { p.from = r.f32(); p.to = r.f32(); p.first = r.u32(); p.last = r.u32(); } }
void LODPhases::write(Writer& w, uint32_t) const { w.u32((uint32_t)v.size()); for (auto& p : v) { w.f32(p.from); w.f32(p.to); w.u32(p.first); w.u32(p.last); } }
void CompressedFormat::read(Reader& r, uint32_t) { if (r.left() % 32) { r.fail(); return; } e.resize(r.left() / 32); for (auto& a : e) for (auto& x : a) x = r.f32(); }
void CompressedFormat::write(Writer& w, uint32_t) const { for (auto& a : e) for (auto x : a) w.f32(x); }
void VertexStream::read(Reader& r, uint32_t) { count = r.u32(); format = r.str(); data = r.rest(); }
void VertexStream::write(Writer& w, uint32_t) const { w.u32(count); w.str(format); w.raw(data); }
uint32_t Indices::at(size_t i) const {
    if (type == 102) { uint32_t v; memcpy(&v, data.data() + 4 * i, 4); return v; }
    uint16_t v; memcpy(&v, data.data() + 2 * i, 2); return v;
}
void Indices::read(Reader& r, uint32_t) {
    count = r.u32(); type = r.u32();
    size_t w = type == 102 ? 4 : type == 101 ? 2 : 0;
    if (!w || r.left() != (size_t)count * w) { r.fail(); return; }
    data = r.rest();
}
void Indices::write(Writer& w, uint32_t) const { w.u32(count); w.u32(type); w.raw(data); }
void IndicesStripPS2::read(Reader& r, uint32_t) { uint32_t n; if (!r.count(n, 2)) return; v.resize(n); for (auto& x : v) x = r.u16(); }
void IndicesStripPS2::write(Writer& w, uint32_t) const { w.u32((uint32_t)v.size()); for (auto x : v) w.u16(x); }
void SubSetPS2::read(Reader& r, uint32_t) { start = r.u32(); count = r.u32(); }
void SubSetPS2::write(Writer& w, uint32_t) const { w.u32(start); w.u32(count); }
void SubsetHead::read(Reader& r, uint32_t) { prim = r.u32(); v0 = r.u32(); vc = r.u32(); i0 = r.u32(); tris = r.u32(); shader = r.str(); }
void SubsetHead::write(Writer& w, uint32_t) const { w.u32(prim); w.u32(v0); w.u32(vc); w.u32(i0); w.u32(tris); w.str(shader); }
void ChannelHead::read(Reader& r, uint32_t) { channel = r.str(); a = r.u32(); b = r.u32(); }
void ChannelHead::write(Writer& w, uint32_t) const { w.str(channel); w.u32(a); w.u32(b); }
void AnimationKey::read(Reader& r, uint32_t) { type = r.u32(); for (auto& x : f) x = r.f32(); }
void AnimationKey::write(Writer& w, uint32_t) const { w.u32(type); for (auto x : f) w.f32(x); }
void Identifier::read(Reader& r, uint32_t) { kind = r.str(); index = r.u32(); }
void Identifier::write(Writer& w, uint32_t) const { w.str(kind); w.u32(index); }
void Points::read(Reader& r, uint32_t) { if (r.left() % 12) { r.fail(); return; } p.resize(r.left() / 12); for (auto& x : p) x = rv(r); }
void Points::write(Writer& w, uint32_t) const { for (auto& x : p) wv(w, x); }
void Bone::read(Reader& r, uint32_t) { name = r.str(); for (auto& x : f) x = r.f32(); }
void Bone::write(Writer& w, uint32_t) const { w.str(name); for (auto x : f) w.f32(x); }
void CloudSystem::read(Reader& r, uint32_t) { uint32_t n; if (!r.count(n, 16)) return; v.resize(n); for (auto& a : v) for (auto& x : a) x = r.f32(); }
void CloudSystem::write(Writer& w, uint32_t) const { w.u32((uint32_t)v.size()); for (auto& a : v) for (auto x : a) w.f32(x); }
void SceneError::read(Reader& r, uint32_t) {
    uint32_t n; if (!r.count(n, 8)) return; v.resize(n);
    for (auto& e : v) { e.msg = r.str(); uint32_t k; if (!r.count(k, 12)) return; e.pts.resize(k); for (auto& p : e.pts) p = rv(r); }
}
void SceneError::write(Writer& w, uint32_t) const {
    w.u32((uint32_t)v.size());
    for (auto& e : v) { w.str(e.msg); w.u32((uint32_t)e.pts.size()); for (auto& p : e.pts) wv(w, p); }
}

void GeomMesh::read(Reader& r, uint32_t ver) {
    if (ver < 4) { r.fail(); return; }
    uint32_t n;
    if (!r.count(n, 8)) return; elements.resize(n); for (auto& e : elements) { e.kind = r.str(); e.index = r.u32(); }
    if (!r.count(n, 12)) return; verts.resize(n); for (auto& v : verts) v = rv(r);
    if (!r.count(n, 8)) return; edges.resize(n); for (auto& e : edges) { e[0] = r.u32(); e[1] = r.u32(); }
    if (!r.count(n, ver >= 7 ? 32 : 28)) return; tris.resize(n);
    for (auto& t : tris) {
        t.element = r.u32(); if (ver >= 7) t.extra = r.u32();
        for (auto& x : t.v) x = r.u32(); for (auto& x : t.e) x = r.u32();
    }
}
void GeomMesh::write(Writer& w, uint32_t ver) const {
    w.u32((uint32_t)elements.size()); for (auto& e : elements) { w.str(e.kind); w.u32(e.index); }
    w.u32((uint32_t)verts.size()); for (auto& v : verts) wv(w, v);
    w.u32((uint32_t)edges.size()); for (auto& e : edges) { w.u32(e[0]); w.u32(e[1]); }
    w.u32((uint32_t)tris.size());
    for (auto& t : tris) { w.u32(t.element); if (ver >= 7) w.u32(t.extra); for (auto x : t.v) w.u32(x); for (auto x : t.e) w.u32(x); }
}

void ConvexObject::read(Reader& r, uint32_t ver) {
    if (ver >= 12) flags = r.u32();
    uint32_t n;
    if (!r.count(n, 24)) return; verts.resize(n);
    for (auto& v : verts) { v.p = rv(r); rlist(r, v.nbr); rlist(r, v.faces); rlist(r, v.edges); if (!r.ok()) return; }
    if (!r.count(n, 20)) return; faces.resize(n);
    for (auto& f : faces) { f.n = rv(r); rlist(r, f.verts); rlist(r, f.edges); if (!r.ok()) return; }
    if (!r.count(n, 20)) return; edges.resize(n); for (auto& e : edges) for (auto& x : e) x = r.u32();
    if (!r.count(n, 12)) return; dirs.resize(n); for (auto& d : dirs) d = rv(r);
}
void ConvexObject::write(Writer& w, uint32_t ver) const {
    if (ver >= 12) w.u32(flags);
    w.u32((uint32_t)verts.size()); for (auto& v : verts) { wv(w, v.p); wlist(w, v.nbr); wlist(w, v.faces); wlist(w, v.edges); }
    w.u32((uint32_t)faces.size()); for (auto& f : faces) { wv(w, f.n); wlist(w, f.verts); wlist(w, f.edges); }
    w.u32((uint32_t)edges.size()); for (auto& e : edges) for (auto x : e) w.u32(x);
    w.u32((uint32_t)dirs.size()); for (auto& d : dirs) wv(w, d);
}
void GeomShape::read(Reader& r, uint32_t) {
    uint32_t n;
    if (!r.count(n, 12)) return; verts.resize(n); for (auto& v : verts) v = rv(r);
    if (!r.count(n, 8)) return; edges.resize(n); for (auto& e : edges) { e[0] = r.u32(); e[1] = r.u32(); }
    if (!r.count(n, 24)) return; tris.resize(n); for (auto& t : tris) { for (auto& x : t.v) x = r.u32(); for (auto& x : t.e) x = r.u32(); }
}
void GeomShape::write(Writer& w, uint32_t) const {
    w.u32((uint32_t)verts.size()); for (auto& v : verts) wv(w, v);
    w.u32((uint32_t)edges.size()); for (auto& e : edges) { w.u32(e[0]); w.u32(e[1]); }
    w.u32((uint32_t)tris.size()); for (auto& t : tris) { for (auto x : t.v) w.u32(x); for (auto x : t.e) w.u32(x); }
}
Box ConvexObject::bounds() const { Box b; for (auto& v : verts) b.add(v.p); return b; }

// ------------------------------------------------------------------ registry
const char* kindName(Kind k) {
    switch (k) {
    case Kind::Unknown: return "unknown"; case Kind::Container: return "container"; case Kind::Str: return "string";
    case Kind::U32: return "u32"; case Kind::I32: return "i32"; case Kind::F32: return "f32"; case Kind::Sphere: return "sphere";
    case Kind::Box: return "box"; case Kind::Matrix: return "matrix"; case Kind::StringListCounted: return "strings(counted)";
    case Kind::StringListToEnd: return "strings"; case Kind::Texture: return "texture"; case Kind::LightingSettings: return "lighting";
    case Kind::LODPhases: return "lod"; case Kind::CompressedFormat: return "vtxscale"; case Kind::VertexStream: return "vertexstream";
    case Kind::Indices: return "indices"; case Kind::IndicesStripPS2: return "ps2strip"; case Kind::SubSetPS2: return "ps2subset";
    case Kind::AnimationKey: return "animkey"; case Kind::Identifier: return "identifier"; case Kind::Points: return "points";
    case Kind::Bone: return "bone"; case Kind::CloudSystem: return "cloudsystem"; case Kind::SceneError: return "sceneerror";
    case Kind::GeomMesh: return "geommesh"; case Kind::ConvexObject: return "convex"; case Kind::GeomShape: return "geomshape"; case Kind::Blob: return "blob";
    }
    return "?";
}

Kind leafKind(const std::string& n, const std::string& p) {
    auto is = [&](const char* x) { return isStructName(n, x); };
    auto par = [&](const char* x) { return isStructName(p, x); };
    if (is("BoundingSphere")) return Kind::Sphere;
    if (is("BoundingBox")) return Kind::Box;
    if (par("MMOD")) { if (is("Errors") || is("Warnings")) return Kind::StringListCounted; return Kind::Unknown; }
    if (par("Item")) {
        if (is("Name")) return Kind::Str; if (is("Parent") || is("Resource")) return Kind::I32;
        if (is("Flags")) return Kind::U32; if (is("Matrix")) return Kind::Matrix; return Kind::Unknown;
    }
    if (par("Resource")) {
        if (is("Note")) return Kind::Str; if (is("GroupParams")) return Kind::F32; if (is("GeomMesh")) return Kind::GeomMesh;
        if (is("ConvexObject")) return Kind::ConvexObject; if (is("Bone")) return Kind::Bone; if (is("CloudSystem")) return Kind::CloudSystem;
        if (is("SceneError")) return Kind::SceneError; if (is("SkinedMeshAnimation")) return Kind::Blob;
        return Kind::Unknown;
    }
    if (isMeshName(p)) {
        if (is("VertexStream")) return Kind::VertexStream; if (is("CompressedVertexFormatData")) return Kind::CompressedFormat;
        if (is("Indices")) return Kind::Indices; if (is("LODPhases")) return Kind::LODPhases; if (is("WeightMapNames")) return Kind::StringListToEnd;
        if (is("IndicesStripPS2")) return Kind::IndicesStripPS2; if (is("SubSetPS2")) return Kind::SubSetPS2;
        return Kind::Unknown;
    }
    if (par("Subset")) {
        if (is("LightingSettings")) return Kind::LightingSettings; if (is("VertexStreamIndex")) return Kind::U32;
        if (is("Texture")) return Kind::Texture; return Kind::Unknown;
    }
    if (par("AnimationChannels")) return is("AnimationGroupName") ? Kind::Str : Kind::Unknown;
    if (par("ChannelAnimation")) return is("AnimationKey") ? Kind::AnimationKey : Kind::Unknown;
    if (par("Aux")) { if (is("Identifier")) return Kind::Identifier; if (is("Points")) return Kind::Points; if (is("Category")) return Kind::Str; return Kind::Unknown; }
    if (par("Geom")) { if (is("Category")) return Kind::Str; if (is("Armor")) return Kind::I32; if (is("Index")) return Kind::U32; if (is("Mesh")) return Kind::GeomShape; return Kind::Unknown; }
    return Kind::Unknown;
}

HeadKind headKind(const std::string& n) {
    if (isStructName(n, "MMOD") || isMeshName(n)) return HeadKind::U32;
    if (isStructName(n, "Subset")) return HeadKind::Subset;
    if (isStructName(n, "ChannelAnimation")) return HeadKind::Channel;
    return HeadKind::None;
}

template <class T> static bool rt(const Bytes& b, uint32_t ver, Bytes* re) {
    T t; if (!decode(b, t, ver)) return false;
    Bytes e = encode(t, ver); bool same = e == b; if (re) *re = std::move(e); return same;
}

bool verifyLeaf(Kind k, const Bytes& b, uint32_t ver, Bytes* re) {
    switch (k) {
    case Kind::Str: return rt<Str>(b, ver, re); case Kind::U32: return rt<U32>(b, ver, re); case Kind::I32: return rt<I32>(b, ver, re);
    case Kind::F32: return rt<F32>(b, ver, re); case Kind::Sphere: return rt<SphereC>(b, ver, re); case Kind::Box: return rt<BoxC>(b, ver, re);
    case Kind::Matrix: return rt<MatrixC>(b, ver, re); case Kind::StringListCounted: return rt<StringListCounted>(b, ver, re);
    case Kind::StringListToEnd: return rt<StringListToEnd>(b, ver, re); case Kind::Texture: return rt<Texture>(b, ver, re);
    case Kind::LightingSettings: return rt<LightingSettings>(b, ver, re); case Kind::LODPhases: return rt<LODPhases>(b, ver, re);
    case Kind::CompressedFormat: return rt<CompressedFormat>(b, ver, re); case Kind::VertexStream: return rt<VertexStream>(b, ver, re);
    case Kind::Indices: return rt<Indices>(b, ver, re); case Kind::IndicesStripPS2: return rt<IndicesStripPS2>(b, ver, re);
    case Kind::SubSetPS2: return rt<SubSetPS2>(b, ver, re); case Kind::AnimationKey: return rt<AnimationKey>(b, ver, re);
    case Kind::Identifier: return rt<Identifier>(b, ver, re); case Kind::Points: return rt<Points>(b, ver, re);
    case Kind::Bone: return rt<Bone>(b, ver, re); case Kind::CloudSystem: return rt<CloudSystem>(b, ver, re);
    case Kind::SceneError: return rt<SceneError>(b, ver, re); case Kind::GeomMesh: return rt<GeomMesh>(b, ver, re);
    case Kind::ConvexObject: return rt<ConvexObject>(b, ver, re);
    case Kind::GeomShape: return rt<GeomShape>(b, ver, re);
    default: if (re) *re = b; return true;   // blob / unknown: kept as bytes
    }
}
bool verifyHead(HeadKind k, const Bytes& b, uint32_t ver, Bytes* re) {
    switch (k) {
    case HeadKind::U32: return rt<U32>(b, ver, re);
    case HeadKind::Subset: return rt<SubsetHead>(b, ver, re);
    case HeadKind::Channel: return rt<ChannelHead>(b, ver, re);
    default: if (re) *re = b; return b.empty();
    }
}

static std::string fmt(const char* f, ...) {
    char buf[512]; va_list a; va_start(a, f); vsnprintf(buf, sizeof buf, f, a); va_end(a); return buf;
}
static std::string clip(const std::string& s, size_t n = 60) {
    std::string r; for (char c : s) r += (c >= 32 && c < 127) ? c : '?'; if (r.size() > n) r = r.substr(0, n) + "...";
    return r;
}
static std::string v3(const Vec3& v) { return fmt("(%.3f, %.3f, %.3f)", v.x, v.y, v.z); }
static std::string bx(const Box& b) { return b.empty() ? "(empty)" : v3(b.lo) + ".." + v3(b.hi); }

std::string summarizeLeaf(Kind k, const Bytes& b, uint32_t ver) {
    switch (k) {
    case Kind::Str: { Str t; if (decode(b, t, ver)) return "\"" + clip(t.s) + "\""; break; }
    case Kind::U32: { U32 t; if (decode(b, t, ver)) return fmt("%u", t.v); break; }
    case Kind::I32: { I32 t; if (decode(b, t, ver)) return fmt("%d", t.v); break; }
    case Kind::F32: { F32 t; if (decode(b, t, ver)) return fmt("%g", t.v); break; }
    case Kind::Sphere: { SphereC t; if (decode(b, t, ver)) return "c=" + v3(t.s.c) + fmt(" r=%.3f", t.s.r); break; }
    case Kind::Box: { BoxC t; if (decode(b, t, ver)) return bx(t.b); break; }
    case Kind::Matrix: { MatrixC t; if (decode(b, t, ver)) return "t=" + v3({ t.m.m[12], t.m.m[13], t.m.m[14] }); break; }
    case Kind::StringListCounted: case Kind::StringListToEnd: {
        std::vector<std::string> v;
        if (k == Kind::StringListCounted) { StringListCounted t; if (!decode(b, t, ver)) break; v = t.v; } else { StringListToEnd t; if (!decode(b, t, ver)) break; v = t.v; }
        std::string s = fmt("%zu", v.size()); for (size_t i = 0; i < v.size() && i < 4; i++) s += " \"" + clip(v[i], 40) + "\"";
        return s + (v.size() > 4 ? " ..." : "");
    }
    case Kind::Texture: { Texture t; if (decode(b, t, ver)) return fmt("\"%s\" s%u", clip(t.file).c_str(), t.sampler); break; }
    case Kind::LightingSettings: { LightingSettings t; if (decode(b, t, ver)) return fmt("%u %g %g %g %g ...", t.d[0], t.f(1), t.f(2), t.f(3), t.f(4)); break; }
    case Kind::LODPhases: { LODPhases t; if (decode(b, t, ver)) { std::string s = fmt("%zu:", t.v.size()); for (auto& p : t.v) s += fmt(" [%g..%g s%u-%u]", p.from, p.to, p.first, p.last); return s; } break; }
    case Kind::CompressedFormat: { CompressedFormat t; if (decode(b, t, ver)) return fmt("%zu elements", t.e.size()); break; }
    case Kind::VertexStream: { VertexStream t; if (decode(b, t, ver)) { std::vector<VertexElement> el; int st = 0; bool okf = parseVertexFormat(t.format, el, st);
        return fmt("%u x \"%s\" stride %d%s", t.count, clip(t.format).c_str(), t.count ? (int)(t.data.size() / t.count) : 0, okf && (size_t)st * t.count == t.data.size() ? "" : " (format?)"); } break; }
    case Kind::Indices: { Indices t; if (decode(b, t, ver)) return fmt("%u x %s", t.count, t.type == 102 ? "u32" : "u16"); break; }
    case Kind::IndicesStripPS2: { IndicesStripPS2 t; if (decode(b, t, ver)) return fmt("%zu u16", t.v.size()); break; }
    case Kind::SubSetPS2: { SubSetPS2 t; if (decode(b, t, ver)) return fmt("start %u count %u", t.start, t.count); break; }
    case Kind::AnimationKey: { AnimationKey t; if (decode(b, t, ver)) return fmt("type %u t=%g v=%g", t.type, t.f[0], t.f[1]); break; }
    case Kind::Identifier: { Identifier t; if (decode(b, t, ver)) return fmt("%s #%u", clip(t.kind).c_str(), t.index); break; }
    case Kind::Points: { Points t; if (decode(b, t, ver)) { Box bb; for (auto& p : t.p) bb.add(p); return fmt("%zu pts ", t.p.size()) + bx(bb); } break; }
    case Kind::Bone: { Bone t; if (decode(b, t, ver)) return "\"" + clip(t.name) + "\""; break; }
    case Kind::CloudSystem: { CloudSystem t; if (decode(b, t, ver)) return fmt("%zu clouds", t.v.size()); break; }
    case Kind::SceneError: { SceneError t; if (decode(b, t, ver)) return fmt("%zu errors", t.v.size()) + (t.v.empty() ? "" : " \"" + clip(t.v[0].msg, 50) + "\""); break; }
    case Kind::GeomMesh: { GeomMesh t; if (decode(b, t, ver)) { std::string s = fmt("%zu verts %zu tris, elements:", t.verts.size(), t.tris.size());
        for (auto& e : t.elements) s += fmt(" %s#%u", clip(e.kind, 20).c_str(), e.index); return s; } break; }
    case Kind::ConvexObject: { ConvexObject t; if (decode(b, t, ver)) return fmt("%zu verts %zu faces %zu edges, ", t.verts.size(), t.faces.size(), t.edges.size()) + bx(t.bounds()); break; }
    case Kind::GeomShape: { GeomShape t; if (decode(b, t, ver)) { Box bb; for (auto& v : t.verts) bb.add(v); return fmt("%zu verts %zu tris ", t.verts.size(), t.tris.size()) + bx(bb); } break; }
    case Kind::Blob: return fmt("blob %zu bytes", b.size());
    default: return fmt("raw %zu bytes", b.size());
    }
    return fmt("UNDECODED %zu bytes", b.size());
}
std::string summarizeHead(HeadKind k, const Bytes& b, uint32_t ver) {
    switch (k) {
    case HeadKind::U32: { U32 t; if (decode(b, t, ver)) return fmt("head %u", t.v); break; }
    case HeadKind::Subset: { SubsetHead t; if (decode(b, t, ver)) return fmt("prim %u verts %u+%u idx %u tris %u \"%s\"", t.prim, t.v0, t.vc, t.i0, t.tris, clip(t.shader).c_str()); break; }
    case HeadKind::Channel: { ChannelHead t; if (decode(b, t, ver)) return fmt("\"%s\" %u %u", clip(t.channel).c_str(), t.a, t.b); break; }
    default: return b.empty() ? "" : fmt("head %zu bytes", b.size());
    }
    return fmt("UNDECODED head %zu bytes", b.size());
}

// ------------------------------------------------------------------ views
ItemData readItem(const Chunk& it) {
    ItemData d;
    for (auto& c : it.kids) {
        if (isStructName(c.name, "Name")) { Str s; if (decode(c.data, s)) d.name = s.s; }
        else if (isStructName(c.name, "Parent")) { I32 v; if (decode(c.data, v)) d.parent = v.v; }
        else if (isStructName(c.name, "Matrix")) { MatrixC m; if (decode(c.data, m)) d.matrix = m.m; }
        else if (isStructName(c.name, "Flags")) { U32 v; if (decode(c.data, v)) d.flags = v.v; }
        else if (isStructName(c.name, "Resource")) { I32 v; if (decode(c.data, v)) d.resources.push_back(v.v); }
        else if (isStructName(c.name, "BoundingSphere")) { SphereC s; if (decode(c.data, s)) d.sphere = s.s; }
        else if (isStructName(c.name, "BoundingBox")) { BoxC b; if (decode(c.data, b)) d.box = b.b; }
    }
    return d;
}

// Canonical child order of an Item in game files: Parent, Name, Matrix, Resource*, Flags, BoundingSphere, BoundingBox.
static int itemRank(const std::string& n) {
    static const char* order[] = { "Parent", "Name", "Matrix", "Resource", "Flags", "BoundingSphere", "BoundingBox" };
    for (int i = 0; i < 7; i++) if (isStructName(n, order[i])) return i;
    return 7;   // unknown children stay where they are; new known ones go before them
}
static void setField(Chunk& it, const char* name, const std::optional<Bytes>& payload) {
    for (size_t i = 0; i < it.kids.size(); i++)
        if (isStructName(it.kids[i].name, name)) {
            if (payload) it.kids[i].data = *payload; else it.kids.erase(it.kids.begin() + i);
            return;
        }
    if (!payload) return;
    int r = itemRank(name); size_t at = it.kids.size();
    for (size_t i = 0; i < it.kids.size(); i++) if (itemRank(it.kids[i].name) > r) { at = i; break; }
    it.kids.insert(it.kids.begin() + at, Chunk::leaf(name, *payload));
}

void writeItem(Chunk& it, const ItemData& d) {
    it.name = "Item"; it.container = true;
    setField(it, "Parent", d.parent ? std::optional<Bytes>(encode(I32{ *d.parent })) : std::nullopt);
    setField(it, "Name", encode(Str{ d.name }));
    setField(it, "Matrix", d.matrix ? std::optional<Bytes>(encode(MatrixC{ *d.matrix })) : std::nullopt);
    // resources: overwrite existing Resource chunks in order, insert/remove the difference
    std::vector<size_t> pos; for (size_t i = 0; i < it.kids.size(); i++) if (isStructName(it.kids[i].name, "Resource")) pos.push_back(i);
    for (size_t k = 0; k < std::min(pos.size(), d.resources.size()); k++) it.kids[pos[k]].data = encode(I32{ d.resources[k] });
    if (pos.size() > d.resources.size()) for (size_t k = pos.size(); k-- > d.resources.size();) it.kids.erase(it.kids.begin() + pos[k]);
    else if (pos.size() < d.resources.size()) {
        size_t at = it.kids.size();
        if (!pos.empty()) at = pos.back() + 1;
        else for (size_t i = 0; i < it.kids.size(); i++) if (itemRank(it.kids[i].name) > itemRank("Resource")) { at = i; break; }
        for (size_t k = pos.size(); k < d.resources.size(); k++) it.kids.insert(it.kids.begin() + at++, Chunk::leaf("Resource", encode(I32{ d.resources[k] })));
    }
    setField(it, "Flags", d.flags ? std::optional<Bytes>(encode(U32{ *d.flags })) : std::nullopt);
    setField(it, "BoundingSphere", d.sphere ? std::optional<Bytes>(encode(SphereC{ *d.sphere })) : std::nullopt);
    setField(it, "BoundingBox", d.box ? std::optional<Bytes>(encode(BoxC{ *d.box })) : std::nullopt);
}

Chunk makeItem(const ItemData& d) { Chunk c; c.name = "Item"; c.container = true; writeItem(c, d); return c; }

int addItem(File& f, const ItemData& d, std::string* err) {
    Chunk* h = f.hierarchy(); if (!h) { if (err) *err = "no Hierarchy"; return -1; }
    int n = 0; for (auto& c : h->kids) if (isStructName(c.name, "Item")) n++;
    if (d.parent && (*d.parent < 0 || *d.parent >= n)) { if (err) *err = "parent must be an existing (earlier) item"; return -1; }
    h->kids.push_back(makeItem(d)); return n;
}

int addResource(File& f, Chunk res) {
    Chunk* r = f.resources(); if (!r) return -1;
    r->kids.push_back(std::move(res)); return (int)r->kids.size() - 1;
}

void removeResource(File& f, int idx) {
    Chunk* r = f.resources(); Chunk* h = f.hierarchy(); if (!r || idx < 0 || (size_t)idx >= r->kids.size()) return;
    r->kids.erase(r->kids.begin() + idx);
    if (!h) return;
    for (auto& c : h->kids) {
        if (!isStructName(c.name, "Item")) continue;
        ItemData d = readItem(c); std::vector<int32_t> nr;
        for (int x : d.resources) { if (x == idx) continue; nr.push_back(x > idx ? x - 1 : x); }
        if (nr != d.resources) { d.resources = nr; writeItem(c, d); }
    }
}

std::vector<ItemData> readItems(const File& f) {
    std::vector<ItemData> r; const Chunk* h = f.hierarchy(); if (!h) return r;
    for (auto& c : h->kids) if (isStructName(c.name, "Item")) r.push_back(readItem(c));
    return r;
}
Chunk* findItem(File& f, const std::string& name) {
    Chunk* h = f.hierarchy(); if (!h) return nullptr;
    for (auto& c : h->kids) if (isStructName(c.name, "Item") && readItem(c).name == name) return &c;
    return nullptr;
}
int itemIndex(const File& f, const std::string& name) {
    auto v = readItems(f); for (size_t i = 0; i < v.size(); i++) if (v[i].name == name) return (int)i; return -1;
}
std::vector<Mat4> worldMatrices(const std::vector<ItemData>& items) {
    std::vector<Mat4> w(items.size());
    for (size_t i = 0; i < items.size(); i++) {
        Mat4 l = items[i].matrix ? *items[i].matrix : Mat4();
        int p = items[i].parent ? *items[i].parent : -1;
        w[i] = (p >= 0 && (size_t)p < i) ? l * w[p] : l;
    }
    return w;
}
std::vector<int> itemsUsingResource(const std::vector<ItemData>& items, int r) {
    std::vector<int> v; for (size_t i = 0; i < items.size(); i++) for (int x : items[i].resources) if (x == r) { v.push_back((int)i); break; }
    return v;
}

bool parseVertexFormat(const std::string& in, std::vector<VertexElement>& el, int& stride) {
    std::string f; for (char c : in) f += (char)((c >= 'A' && c <= 'Z') ? c + 32 : c);
    if (f.size() > 5 && f.compare(f.size() - 5, 5, ".mvfm") == 0) f.resize(f.size() - 5);
    static const std::map<std::string, std::string> named = {
        { "simple", "pf43nf43uf42" }, { "simpleindexed", "pf43nf43uf42if41" }, { "gunvc", "pf43nf43uf42cc" },
        { "ship", "pf43nf43uf42uf42tf43bf43" }, { "airplane", "pf43nf43uf42tf43bf43" } };
    auto nt = named.find(f); if (nt != named.end()) f = nt->second;
    el.clear(); size_t i = 0; int off = 0;
    auto num = [&](size_t at) { return at < f.size() && f[at] >= '1' && f[at] <= '4' ? f[at] - '0' : 0; };
    while (i < f.size()) {
        VertexElement e; e.usage = f[i++]; e.offset = off;
        if (!strchr("pnucitbw", e.usage)) return false;   // w = blend weights (SkinedMesh)
        int n;
        if (f.compare(i, 3, "ssn") == 0 && (n = num(i + 3))) { i += 4; e.type = 0; e.comps = n; e.size = 2 * n; }
        else if (f.compare(i, 3, "ubn") == 0 && (n = num(i + 3))) { i += 4; e.type = 1; e.comps = n; e.size = n; }
        else if (f.compare(i, 2, "f4") == 0 && (n = num(i + 2))) { i += 3; e.type = 2; e.comps = n; e.size = 4 * n; }
        else if (f.compare(i, 2, "f2") == 0 && (n = num(i + 2))) { i += 3; e.type = 3; e.comps = n; e.size = 2 * n; }
        else if (i < f.size() && f[i] == 'c') { i += 1; e.type = 4; e.comps = 4; e.size = 4; }
        else return false;
        off += e.size; el.push_back(e);
    }
    stride = off; return !el.empty();
}

static float halfToFloat(uint16_t h) {
    uint32_t s = (h >> 15) & 1, e = (h >> 10) & 31, m = h & 1023;
    float v = e == 0 ? std::ldexp((float)m, -24) : e == 31 ? (m ? NAN : INFINITY) : std::ldexp((float)(m | 1024), (int)e - 25);
    return s ? -v : v;
}
static float comp(const uint8_t* p, int type, int c) {
    switch (type) {
    case 0: { int16_t s; memcpy(&s, p + 2 * c, 2); return std::max(-1.f, s / 32767.f); }
    case 2: { float v; memcpy(&v, p + 4 * c, 4); return v; }
    case 3: { uint16_t h; memcpy(&h, p + 2 * c, 2); return halfToFloat(h); }
    default: return p[c] / 255.f;
    }
}
bool decodePositions(const VertexStream& vs, const CompressedFormat* cf, std::vector<Vec3>& out) {
    std::vector<VertexElement> el; int stride = 0;
    if (!parseVertexFormat(vs.format, el, stride) || (size_t)stride * vs.count != vs.data.size()) return false;
    int e = -1; for (size_t k = 0; k < el.size(); k++) if (el[k].usage == 'p') { e = (int)k; break; }
    if (e < 0) return false;
    float sc[4] = { 1, 1, 1, 1 }, of[4] = { 0, 0, 0, 0 };
    if (cf && (size_t)e < cf->e.size()) for (int q = 0; q < 4; q++) { sc[q] = cf->e[e][q]; of[q] = cf->e[e][4 + q]; }
    out.resize(vs.count);
    for (uint32_t v = 0; v < vs.count; v++) {
        const uint8_t* p = vs.data.data() + (size_t)v * stride + el[e].offset; float r[3] = { 0, 0, 0 };
        for (int c = 0; c < std::min(3, el[e].comps); c++) r[c] = comp(p, el[e].type, c) * sc[c] + of[c];
        out[v] = { r[0], r[1], r[2] };
    }
    return true;
}
Box meshBounds(const Chunk& mesh) {
    Box b;
    for (size_t k = 0; k < mesh.kids.size(); k++) {
        if (!isStructName(mesh.kids[k].name, "VertexStream")) continue;
        VertexStream vs; if (!decode(mesh.kids[k].data, vs)) continue;
        CompressedFormat cf; bool hasCf = k + 1 < mesh.kids.size() && isStructName(mesh.kids[k + 1].name, "CompressedVertexFormatData") && decode(mesh.kids[k + 1].data, cf);
        std::vector<Vec3> p; if (decodePositions(vs, hasCf ? &cf : nullptr, p)) for (auto& x : p) b.add(x);
    }
    return b;
}

// ------------------------------------------------------------------ validate
std::vector<std::string> validate(const File& f) {
    std::vector<std::string> P;
    if (!f.chunked) { P.push_back("not an MMOD chunk file"); return P; }
    for (auto& n : f.notes) P.push_back(n);
    uint32_t ver = f.version();
    const Chunk* rs = f.resources(); const Chunk* h = f.hierarchy();
    if (!rs) P.push_back("no MMOD/Resource");
    if (!h) P.push_back("no MMOD/Hierarchy");
    size_t nres = rs ? rs->kids.size() : 0;
    auto items = readItems(f);
    std::map<std::string, int> names;
    for (size_t i = 0; i < items.size(); i++) {
        auto& it = items[i];
        if (it.parent && (*it.parent < 0 || (size_t)*it.parent >= i)) P.push_back(fmt("item %zu \"%s\": parent %d is not an earlier item", i, clip(it.name).c_str(), *it.parent));
        for (int r : it.resources) if (r < 0 || (size_t)r >= nres) P.push_back(fmt("item %zu \"%s\": resource %d out of range (%zu)", i, clip(it.name).c_str(), r, nres));
        names[it.name]++;
    }
    if (!rs) return P;
    for (size_t r = 0; r < rs->kids.size(); r++) {
        const Chunk& c = rs->kids[r];
        std::string at = fmt("resource %zu %s", r, c.name.c_str());
        if (isMeshName(c.name)) {
            if (!c.container) { P.push_back(at + ": not a container"); continue; }
            std::vector<uint32_t> counts; uint32_t nidx = 0; bool hasIdx = false;
            for (size_t k = 0; k < c.kids.size(); k++) {
                const Chunk& x = c.kids[k];
                if (isStructName(x.name, "VertexStream")) {
                    VertexStream vs; if (!decode(x.data, vs)) { P.push_back(at + ": VertexStream undecodable"); counts.push_back(0); continue; }
                    counts.push_back(vs.count);
                    std::vector<VertexElement> el; int stride = 0;
                    if (!parseVertexFormat(vs.format, el, stride)) P.push_back(at + ": unknown vertex format \"" + clip(vs.format) + "\"");
                    else {
                        if ((size_t)stride * vs.count != vs.data.size()) P.push_back(fmt("%s: stream %zu stride %d x %u != %zu bytes", at.c_str(), counts.size() - 1, stride, vs.count, vs.data.size()));
                        if (k + 1 < c.kids.size() && isStructName(c.kids[k + 1].name, "CompressedVertexFormatData")) {
                            CompressedFormat cf; if (decode(c.kids[k + 1].data, cf) && cf.e.size() != el.size()) P.push_back(fmt("%s: stream %zu has %zu elements, CompressedVertexFormatData %zu", at.c_str(), counts.size() - 1, el.size(), cf.e.size()));
                        }
                    }
                } else if (isStructName(x.name, "Indices")) { Indices ix; if (decode(x.data, ix)) { nidx = ix.count; hasIdx = true; } }
            }
            int si = 0; size_t nsub = c.all("Subset").size();
            for (auto* s : c.all("Subset")) {
                SubsetHead sh; if (!s->container || !decode(s->head, sh)) { si++; continue; }
                uint32_t st = 0; if (auto* v = s->kid("VertexStreamIndex")) { U32 u; if (decode(v->data, u)) st = u.v; }
                if (st >= counts.size()) P.push_back(fmt("%s: subset %d stream %u of %zu", at.c_str(), si, st, counts.size()));
                else if ((uint64_t)sh.v0 + sh.vc > counts[st]) P.push_back(fmt("%s: subset %d vertices %u+%u > %u", at.c_str(), si, sh.v0, sh.vc, counts[st]));
                if (hasIdx && sh.prim == 5 && (uint64_t)sh.i0 + 3ull * sh.tris > nidx) P.push_back(fmt("%s: subset %d indices %u+3*%u > %u", at.c_str(), si, sh.i0, sh.tris, nidx));
                si++;
            }
            if (auto* l = c.kid("LODPhases")) { LODPhases lp; if (decode(l->data, lp)) for (auto& p : lp.v) if (p.first > p.last || p.last >= nsub) P.push_back(fmt("%s: LOD subsets %u-%u of %zu", at.c_str(), p.first, p.last, nsub)); }
            if (auto* w = c.kid("WeightMapNames"); w && isStructName(c.name, "MatrixIndexedMesh")) { StringListToEnd s; if (decode(w->data, s)) for (auto& b : s.v) if (!names.count(b)) P.push_back(at + ": bone \"" + clip(b) + "\" is not an item name"); }
        } else if (!c.container && isStructName(c.name, "GeomMesh")) {
            GeomMesh g; if (!decode(c.data, g, ver)) { if (ver >= 4) P.push_back(at + ": undecodable"); continue; }
            size_t bad = 0;
            for (auto& e : g.edges) if (e[0] >= g.verts.size() || e[1] >= g.verts.size()) bad++;
            for (auto& t : g.tris) { if (t.element >= g.elements.size()) bad++; for (auto v : t.v) if (v >= g.verts.size()) bad++; for (auto e : t.e) if (e >= g.edges.size()) bad++; }
            if (bad) P.push_back(fmt("%s: %zu out-of-range indices", at.c_str(), bad));
        } else if (!c.container && isStructName(c.name, "ConvexObject")) {
            ConvexObject cv; if (!decode(c.data, cv, ver)) { P.push_back(at + ": undecodable"); continue; }
            size_t bad = 0, nv = cv.verts.size(), nf = cv.faces.size(), ne = cv.edges.size();
            for (auto& v : cv.verts) { for (auto x : v.nbr) bad += x >= nv; for (auto x : v.faces) bad += x >= nf; for (auto x : v.edges) bad += x >= ne; }
            for (auto& fc : cv.faces) { for (auto x : fc.verts) bad += x >= nv; for (auto x : fc.edges) bad += x >= ne; }
            for (auto& e : cv.edges) { bad += e[0] >= nv; bad += e[1] >= nv; bad += e[2] >= nf; bad += e[3] >= nf; }
            if (bad) P.push_back(fmt("%s: %zu out-of-range indices", at.c_str(), bad));
            if (nv && !nf) P.push_back("info: " + at + ": point cloud only (no faces/edges; the game builds the hull from the points)");
        }
    }
    return P;
}

// ------------------------------------------------------------------ json
Json& Json::num(double v) {
    comma();
    if (!std::isfinite(v)) { s += "null"; return *this; }
    char b[32]; snprintf(b, sizeof b, "%.7g", v); s += b; return *this;
}
void Json::quote(const std::string& v) {
    s += '"';
    for (unsigned char c : v) {
        if (c == '"' || c == '\\') { s += '\\'; s += (char)c; }
        else if (c < 32 || c >= 127) { char b[8]; snprintf(b, sizeof b, "\\u%04x", c); s += b; }
        else s += (char)c;
    }
    s += '"';
}

} // namespace mmod

namespace mmod {
bool decodeElement(const VertexStream& vs, const CompressedFormat* cf, char usage, int k, std::vector<std::array<float, 4>>& out) {
    std::vector<VertexElement> el; int stride = 0;
    if (!parseVertexFormat(vs.format, el, stride) || (size_t)stride * vs.count != vs.data.size()) return false;
    int e = -1; for (size_t q = 0, seen = 0; q < el.size(); q++) if (el[q].usage == usage && (int)seen++ == k) { e = (int)q; break; }
    if (e < 0) return false;
    float sc[4] = { 1, 1, 1, 1 }, of[4] = { 0, 0, 0, 0 };
    if (cf && (size_t)e < cf->e.size()) for (int q = 0; q < 4; q++) { sc[q] = cf->e[e][q]; of[q] = cf->e[e][4 + q]; }
    out.resize(vs.count);
    for (uint32_t v = 0; v < vs.count; v++) {
        const uint8_t* p = vs.data.data() + (size_t)v * stride + el[e].offset; std::array<float, 4> r{ 0, 0, 0, 1 };
        for (int c = 0; c < el[e].comps; c++) r[c] = comp(p, el[e].type, c);
        for (int c = 0; c < 4; c++) r[c] = r[c] * sc[c] + of[c];
        out[v] = r;
    }
    return true;
}

Box meshWorldBounds(const Chunk& mesh, const Mat4& itemWorld, const std::function<bool(const std::string&, Mat4&)>& boneWorld) {
    Box b;
    std::vector<Mat4> bones;
    if (isStructName(mesh.name, "MatrixIndexedMesh"))
        if (auto* w = mesh.kid("WeightMapNames")) { StringListToEnd s; if (decode(w->data, s)) for (auto& n : s.v) { Mat4 m; bones.push_back(boneWorld(n, m) ? m : itemWorld); } }
    for (size_t k = 0; k < mesh.kids.size(); k++) {
        if (!isStructName(mesh.kids[k].name, "VertexStream")) continue;
        VertexStream vs; if (!decode(mesh.kids[k].data, vs)) continue;
        CompressedFormat cf; bool hasCf = k + 1 < mesh.kids.size() && isStructName(mesh.kids[k + 1].name, "CompressedVertexFormatData") && decode(mesh.kids[k + 1].data, cf);
        std::vector<std::array<float, 4>> pos, idx;
        if (!decodeElement(vs, hasCf ? &cf : nullptr, 'p', 0, pos)) continue;
        bool skin = !bones.empty() && decodeElement(vs, hasCf ? &cf : nullptr, 'i', 0, idx);
        for (size_t v = 0; v < pos.size(); v++) {
            const Mat4* m = &itemWorld;
            if (skin) { int bi = (int)std::floor(idx[v][0] + 1e-3f); if (bi >= 0 && (size_t)bi < bones.size()) m = &bones[bi]; }
            b.add(m->apply({ pos[v][0], pos[v][1], pos[v][2] }));
        }
    }
    return b;
}
} // namespace mmod
