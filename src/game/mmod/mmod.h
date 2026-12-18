// mmodlib: reader/writer for Battlestations Pacific .mmod model files (C++17, offline, no game code).
//
// Layout (see FORMAT.md): a file is one chunk "MMOD"; a chunk is
//   u32 nameLen, name (no NUL), u32 payloadSize, payload.
// Some chunks are containers: a fixed "head" followed by child chunks that tile the payload exactly.
// Which chunks are containers is decided by a schema (name + parent), never by guessing.
//
// Three layers, use the lowest one that does the job:
//   1. Chunk tree  (File / Chunk)      - always byte-exact, edits = replace payloads / move chunks.
//   2. Typed codecs (Name, Matrix, Texture, GeomMesh, ConvexObject ...) - decode(payload) -> struct,
//      encode(struct) -> payload; every codec is verified to re-encode the original bytes on all
//      game files (mmodtool roundtrip).
//   3. Views (ItemData, MeshInfo, model helpers) - read/patch whole items, world matrices, bounds.
//
// Typical edit:
//   mmod::File f; std::string err; if (!mmod::load(path, f, &err)) ...;
//   mmod::Chunk* it = mmod::findItem(f, "F15:Hull");
//   mmod::ItemData d = mmod::readItem(*it); d.matrix.m[14] += 7; mmod::writeItem(*it, d);
//   mmod::save(outPath, f);
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace mmod {

using Bytes = std::vector<uint8_t>;

// ------------------------------------------------------------------ binary helpers
class Reader {
public:
    Reader(const uint8_t* p, size_t n) : p_(p), n_(n) {}
    explicit Reader(const Bytes& b) : p_(b.data()), n_(b.size()) {}
    uint32_t u32() { uint32_t v = 0; if (need(4)) { memcpy(&v, p_ + o_, 4); o_ += 4; } return v; }
    int32_t i32() { return (int32_t)u32(); }
    uint16_t u16() { uint16_t v = 0; if (need(2)) { memcpy(&v, p_ + o_, 2); o_ += 2; } return v; }
    float f32() { float v = 0; if (need(4)) { memcpy(&v, p_ + o_, 4); o_ += 4; } return v; }
    std::string str() { uint32_t l = u32(); std::string s; if (need(l)) { s.assign((const char*)p_ + o_, l); o_ += l; } return s; }
    Bytes bytes(size_t k) { Bytes b; if (need(k)) { b.assign(p_ + o_, p_ + o_ + k); o_ += k; } return b; }
    Bytes rest() { return bytes(left()); }
    // count read from the stream, checked against what is left (minimum bytes per element)
    bool count(uint32_t& n, size_t minEach) { n = u32(); if (ok_ && minEach && n > left() / minEach) ok_ = false; return ok_; }
    bool ok() const { return ok_; }
    bool done() const { return ok_ && o_ == n_; }
    size_t left() const { return ok_ ? n_ - o_ : 0; }
    size_t pos() const { return o_; }
    void fail() { ok_ = false; }
private:
    bool need(size_t k) { if (!ok_ || n_ - o_ < k) { ok_ = false; return false; } return true; }
    const uint8_t* p_; size_t n_, o_ = 0; bool ok_ = true;
};

class Writer {
public:
    Bytes b;
    void u32(uint32_t v) { raw(&v, 4); }
    void i32(int32_t v) { raw(&v, 4); }
    void u16(uint16_t v) { raw(&v, 2); }
    void f32(float v) { raw(&v, 4); }
    void str(const std::string& s) { u32((uint32_t)s.size()); raw(s.data(), s.size()); }
    void raw(const void* p, size_t n) { const uint8_t* q = (const uint8_t*)p; b.insert(b.end(), q, q + n); }
    void raw(const Bytes& x) { b.insert(b.end(), x.begin(), x.end()); }
};

// ------------------------------------------------------------------ math
struct Vec3 { float x = 0, y = 0, z = 0; };
struct Sphere { Vec3 c; float r = 0; };
struct Box {
    Vec3 lo{ 3.4e38f, 3.4e38f, 3.4e38f }, hi{ -3.4e38f, -3.4e38f, -3.4e38f };
    bool empty() const { return lo.x > hi.x; }
    void add(const Vec3& p);
    void add(const Box& b) { if (!b.empty()) { add(b.lo); add(b.hi); } }
    Vec3 size() const { return { hi.x - lo.x, hi.y - lo.y, hi.z - lo.z }; }
};
// Row-major 4x4, row-vector convention (DirectX): translation in m[12..14]; world = local * parentWorld.
struct Mat4 {
    std::array<float, 16> m{ 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
    Vec3 apply(const Vec3& p) const;
    Mat4 operator*(const Mat4& b) const;
};
Box transform(const Box& b, const Mat4& m);   // box of the 8 transformed corners

// ------------------------------------------------------------------ chunk tree
struct Chunk {
    std::string name;
    bool container = false;
    Bytes head;                 // container: bytes before the first child (empty for most)
    Bytes data;                 // leaf: the payload
    std::vector<Chunk> kids;    // container: children in file order

    Chunk* kid(const char* n);                  // first child with that name (case-insensitive)
    const Chunk* kid(const char* n) const;
    std::vector<Chunk*> all(const char* n);     // all direct children with that name
    std::vector<const Chunk*> all(const char* n) const;
    uint64_t payloadSize() const;               // size field this chunk will be written with
    static Chunk leaf(const std::string& name, Bytes data) { Chunk c; c.name = name; c.data = std::move(data); return c; }
};

struct File {
    bool chunked = false;   // false: not an MMOD chunk file (kept as opaque bytes, written back unchanged)
    Bytes opaque;
    Chunk root;             // the "MMOD" chunk; head = u32 version
    std::vector<std::string> notes;   // parse remarks (e.g. a container that did not tile, kept as leaf)

    uint32_t version() const;
    Chunk* resources();     // MMOD/Resource (the resource list; Item Resource values index into it)
    Chunk* hierarchy();     // MMOD/Hierarchy (Item list; Item Parent values index into it)
    const Chunk* resources() const;
    const Chunk* hierarchy() const;
};

bool isStructName(const std::string& a, const char* b);   // case-insensitive equality (game uses _stricmp)
File parse(const Bytes& b);
Bytes serialize(const File& f);
bool readFileBytes(const std::string& path, Bytes& out);
bool writeFileBytes(const std::string& path, const Bytes& b);
bool load(const std::string& path, File& f, std::string* err = nullptr);
bool save(const std::string& path, const File& f, std::string* err = nullptr);

// ------------------------------------------------------------------ typed codecs
// Each struct has read(Reader&, version) and write(Writer&, version). decode() requires the whole
// payload to be consumed; encode() is the inverse. "version" is the MMOD head word (14 in all game files).
template <class T> bool decode(const Bytes& b, T& out, uint32_t ver = 14) { Reader r(b); out.read(r, ver); return r.done(); }
template <class T> Bytes encode(const T& t, uint32_t ver = 14) { Writer w; t.write(w, ver); return std::move(w.b); }

struct Str { std::string s; void read(Reader& r, uint32_t) { s = r.str(); } void write(Writer& w, uint32_t) const { w.str(s); } };
struct U32 { uint32_t v = 0; void read(Reader& r, uint32_t) { v = r.u32(); } void write(Writer& w, uint32_t) const { w.u32(v); } };
struct I32 { int32_t v = 0; void read(Reader& r, uint32_t) { v = r.i32(); } void write(Writer& w, uint32_t) const { w.i32(v); } };
struct F32 { float v = 0; void read(Reader& r, uint32_t) { v = r.f32(); } void write(Writer& w, uint32_t) const { w.f32(v); } };
struct SphereC { Sphere s; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
struct BoxC { Box b; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
struct MatrixC { Mat4 m; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };

// Errors / Warnings (exporter log): u32 count, count strings
struct StringListCounted { std::vector<std::string> v; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// WeightMapNames: strings until the end of the payload ("file:item" bone names)
struct StringListToEnd { std::vector<std::string> v; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };

// Subset/Texture: string file name (.tga/.dds), u32 sampler index (Index in the .shfx)
struct Texture { std::string file; uint32_t sampler = 0; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Subset/LightingSettings: 19 dwords, first is an int, the rest floats (meaning not decoded)
struct LightingSettings { std::array<uint32_t, 19> d{}; float f(int i) const { float x; memcpy(&x, &d[i], 4); return x; }
    void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Mesh/LODPhases: u32 n, n x {f32 from, f32 to, u32 firstSubset, u32 lastSubset}
struct LODPhases { struct Phase { float from = 0, to = 0; uint32_t first = 0, last = 0; }; std::vector<Phase> v;
    void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Mesh/CompressedVertexFormatData: per vertex element float4 scale, float4 offset (decoded = raw*scale+offset)
struct CompressedFormat { std::vector<std::array<float, 8>> e; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Mesh/VertexStream: u32 vertexCount, string format ("pssn4nubn4ussn2.mvfm"), vertex data (count*stride bytes)
struct VertexStream { uint32_t count = 0; std::string format; Bytes data; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Mesh/Indices: u32 count, u32 type (101 = 16-bit, 102 = 32-bit), count indices (no padding)
struct Indices { uint32_t count = 0, type = 101; Bytes data; uint32_t at(size_t i) const;
    void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Mesh/IndicesStripPS2: u32 n, n x u16 (PS2 strips, bit 15 = restart); Mesh/SubSetPS2: u32 start, u32 count
struct IndicesStripPS2 { std::vector<uint16_t> v; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
struct SubSetPS2 { uint32_t start = 0, count = 0; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Subset head (container head): u32 primType(5=tri list), u32 firstVertex, u32 vertexCount, u32 firstIndex,
// u32 triangleCount, string shader ("ship.mshd")
struct SubsetHead { uint32_t prim = 5, v0 = 0, vc = 0, i0 = 0, tris = 0; std::string shader;
    void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// AnimationChannels/ChannelAnimation head: string channel ("Position.X", "Rotation.Z" ...), u32 a, u32 b
struct ChannelHead { std::string channel; uint32_t a = 0, b = 0; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// ChannelAnimation/AnimationKey: u32 type (0 / 3 / 5 in game files; interpolation kind?), 9 floats. Observed: f[0] = value (e.g. Position.X in
// metres), f[1] = time, f[2..8] tangents/interpolation (not decoded). Moving an animated item means
// editing f[0] of its Position.* keys too.
struct AnimationKey { uint32_t type = 0; std::array<float, 9> f{}; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Aux/Identifier: string kind ("explosion", "sight", "wave" ...), u32 index
struct Identifier { std::string kind; uint32_t index = 0; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Aux/Points: Vec3 until the end of the payload
struct Points { std::vector<Vec3> p; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Resource/Bone: string name, 7 floats (meaning not decoded)
struct Bone { std::string name; std::array<float, 7> f{}; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Resource/CloudSystem: u32 n, n x float4
struct CloudSystem { std::vector<std::array<float, 4>> v; void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };
// Resource/SceneError: u32 n, n x {string message, u32 k, k x Vec3}
struct SceneError { struct E { std::string msg; std::vector<Vec3> pts; }; std::vector<E> v;
    void read(Reader& r, uint32_t); void write(Writer& w, uint32_t) const; };

// Resource/GeomMesh: hit/damage mesh. Elements = named zones (body, magazine, engineroom, fueltank,
// underwater, steering, fizika N, bullet ...). Every triangle belongs to one element.
//   u32 nElem, nElem x {string kind, u32 index}
//   u32 nVert, nVert x Vec3
//   u32 nEdge, nEdge x {u32 v0, u32 v1}
//   u32 nTri,  nTri x {u32 element, [u32 extra if version >= 7], u32 v[3], u32 edge[3]}
// (version < 4: the game skips the payload; kept as a blob here.)
struct GeomMesh {
    struct Element { std::string kind; uint32_t index = 0; };
    struct Tri { uint32_t element = 0, extra = 0; std::array<uint32_t, 3> v{}, e{}; };
    std::vector<Element> elements; std::vector<Vec3> verts; std::vector<std::array<uint32_t, 2>> edges; std::vector<Tri> tris;
    void read(Reader& r, uint32_t ver); void write(Writer& w, uint32_t ver) const;
};
// Resource/ConvexObject: one convex collision hull (physics), points in the referencing item's space.
//   [u32 flags if version >= 12]
//   u32 nVert, nVert x {Vec3 p, list vertNeighbours, list faces, list edges}   (list = u32 n, n x u32)
//   u32 nFace, nFace x {Vec3 normal, list verts, list edges}
//   u32 nEdge, nEdge x 5 u32 (v0, v1, face0, face1, ?)
//   u32 nDir,  nDir x Vec3 (unit directions; meaning not decoded)
// Geom/Mesh (old DeRuyter director files): GeomMesh body without elements:
//   u32 nVert, Vec3[]; u32 nEdge, {u32,u32}[]; u32 nTri, {u32 v[3], u32 edge[3]}[]
struct GeomShape {
    struct Tri { std::array<uint32_t, 3> v{}, e{}; };
    std::vector<Vec3> verts; std::vector<std::array<uint32_t, 2>> edges; std::vector<Tri> tris;
    void read(Reader& r, uint32_t ver); void write(Writer& w, uint32_t ver) const;
};
struct ConvexObject {
    using List = std::vector<uint32_t>;
    struct Vert { Vec3 p; List nbr, faces, edges; };
    struct Face { Vec3 n; List verts, edges; };
    uint32_t flags = 0; std::vector<Vert> verts; std::vector<Face> faces; std::vector<std::array<uint32_t, 5>> edges; std::vector<Vec3> dirs;
    Box bounds() const;
    void read(Reader& r, uint32_t ver); void write(Writer& w, uint32_t ver) const;
};

// ------------------------------------------------------------------ codec registry (by chunk name + parent)
enum class Kind {
    Unknown, Container,
    Str, U32, I32, F32, Sphere, Box, Matrix, StringListCounted, StringListToEnd,
    Texture, LightingSettings, LODPhases, CompressedFormat, VertexStream, Indices, IndicesStripPS2, SubSetPS2,
    AnimationKey, Identifier, Points, Bone, CloudSystem, SceneError, GeomMesh, ConvexObject, GeomShape,
    Blob   // known chunk kept as raw bytes (layout not decoded)
};
const char* kindName(Kind k);
Kind leafKind(const std::string& name, const std::string& parent);
// container head codecs: "MMOD" (u32 version), Mesh/MatrixIndexedMesh/SkinedMesh (u32, always 0), Subset, ChannelAnimation
enum class HeadKind { None, U32, Subset, Channel };
HeadKind headKind(const std::string& name);

// Decode with the codec of `kind` and re-encode; true when it decodes completely and re-encodes to `payload`.
bool verifyLeaf(Kind kind, const Bytes& payload, uint32_t ver, Bytes* reencoded = nullptr);
bool verifyHead(HeadKind kind, const Bytes& head, uint32_t ver, Bytes* reencoded = nullptr);
// One-line human summary of a leaf / head (used by dump).
std::string summarizeLeaf(Kind kind, const Bytes& payload, uint32_t ver);
std::string summarizeHead(HeadKind kind, const Bytes& head, uint32_t ver);

// ------------------------------------------------------------------ views
// Item (Hierarchy/Item): Name, Parent (absent on the root), Matrix (local), Flags, Resource* (indices
// into MMOD/Resource), BoundingSphere, BoundingBox. writeItem() patches the existing child chunks in
// place (order kept), appends missing ones, removes fields set to nullopt.
struct ItemData {
    std::string name;
    std::optional<int32_t> parent;
    std::optional<Mat4> matrix;
    std::optional<uint32_t> flags;
    std::vector<int32_t> resources;
    std::optional<Sphere> sphere;
    std::optional<Box> box;
};
ItemData readItem(const Chunk& item);
void writeItem(Chunk& item, const ItemData& d);
std::vector<ItemData> readItems(const File& f);
Chunk* findItem(File& f, const std::string& name);              // by exact item name
int itemIndex(const File& f, const std::string& name);          // -1 if absent
std::vector<Mat4> worldMatrices(const std::vector<ItemData>& items);   // parents must come first (game rule)
// item indices that reference resource r
std::vector<int> itemsUsingResource(const std::vector<ItemData>& items, int r);

// Editing helpers. Indices: items are numbered in Hierarchy order, resources in MMOD/Resource order.
Chunk makeItem(const ItemData& d);                              // a new Item chunk in canonical child order
int addItem(File& f, const ItemData& d, std::string* err = nullptr);   // appends; parent must be an earlier item
int addResource(File& f, Chunk res);                            // appends; returns its index
void removeResource(File& f, int idx);                          // erases and renumbers every Item Resource value
// Consistency check (parent order, resource indices, subset ranges, vertex formats, LOD, bone names,
// GeomMesh / ConvexObject indices). Returns problems; empty = clean.
std::vector<std::string> validate(const File& f);

// Vertex format string ("pssn4nubn4ussn2.mvfm" or legacy "ship.mvfm"): elements and stride.
struct VertexElement { char usage = 0; int type = 0; /*0 ssn,1 ubn,2 f4,3 f2,4 color*/ int comps = 0, offset = 0, size = 0; };
bool parseVertexFormat(const std::string& fmt, std::vector<VertexElement>& el, int& stride);
// Decoded positions of a stream (scale/offset applied when the mesh has CompressedVertexFormatData).
bool decodePositions(const VertexStream& vs, const CompressedFormat* cf, std::vector<Vec3>& out);
// Decoded values (x,y,z,w; scale/offset applied) of the k-th element with this usage letter (p n u c i t b w).
bool decodeElement(const VertexStream& vs, const CompressedFormat* cf, char usage, int k, std::vector<std::array<float, 4>>& out);
// Bounds of all streams of a Mesh/MatrixIndexedMesh/SkinedMesh resource (by decoding positions).
Box meshBounds(const Chunk& mesh);
// World bounds of a mesh drawn by an item: plain meshes use itemWorld; MatrixIndexedMesh vertices follow
// their bone (BLENDINDICES -> WeightMapNames[floor(i)] -> world matrix of the item with that name), as the
// game shader does (cBoneMatrices). boneWorld(name, out) returns false for unknown names (itemWorld is used).
Box meshWorldBounds(const Chunk& mesh, const Mat4& itemWorld, const std::function<bool(const std::string&, Mat4&)>& boneWorld);

// Small JSON writer used by mmodtool json (no dependency).
class Json {
public:
    std::string s;
    Json& beginObj() { comma(); s += '{'; first_ = true; return *this; }
    Json& endObj() { s += '}'; first_ = false; return *this; }
    Json& beginArr() { comma(); s += '['; first_ = true; return *this; }
    Json& endArr() { s += ']'; first_ = false; return *this; }
    Json& key(const std::string& k) { comma(); quote(k); s += ':'; first_ = true; return *this; }
    Json& str(const std::string& v) { comma(); quote(v); return *this; }
    Json& num(double v);
    Json& num(int64_t v) { comma(); s += std::to_string(v); return *this; }
    Json& num(uint32_t v) { return num((int64_t)v); }
    Json& num(int32_t v) { return num((int64_t)v); }
    Json& boolean(bool v) { comma(); s += v ? "true" : "false"; return *this; }
    Json& vec(const Vec3& v) { beginArr(); num((double)v.x); num((double)v.y); num((double)v.z); return endArr(); }
private:
    void comma() { if (!first_) s += ','; first_ = false; }
    void quote(const std::string& v);
    bool first_ = true;
};

} // namespace mmod
