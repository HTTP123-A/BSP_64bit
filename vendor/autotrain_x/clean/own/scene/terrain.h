// terrain.h - the ground of a mission: a grid of square tiles, each with 33 x 33 heights, and a tree over it for lines of sight.
#pragma once
#include "nodes.h"

namespace game {
inline constexpr s32 kCellsPerTile = 32, kTileShift = 5;                  // neighbours share their edge: 33 heights on a side
inline constexpr float kNoGround = -1000.0f;                              // height where there is no tile or no value

struct HeightBlock {                                                      // the heights of one tile, packed into 8 or 16 bits: base + step * value
    u32 table;
    s32 users;
    u8 a[8];
    s32 width, depth;
    u8 b[0x14];
    float base, valuesPerMetre, step;
    s32 columns, rows;
    u32 values;
};
static_assert(offsetof(HeightBlock, base) == 0x2C && offsetof(HeightBlock, values) == 0x40);
struct ByteLayer {                                                        // the same layout for a block that also stands for a layer of bytes
    u8 a[0x20];
    s32 width, depth;
    Ref<u8> bytes;
    u8& at(s32 x, s32 z) const { return bytes.get()[width * z + x]; }
};
struct HeightField;
struct HeightTile {
    u32 table;
    s32 users;
    Ref<HeightField> field;
    s32 column, row;
    float low, high;
    Counted<CountedObject> heights, heightsBefore;
    Ref<SceneNode> model;
};
static_assert(offsetof(HeightTile, heights) == 0x1C && offsetof(HeightTile, model) == 0x24);

struct TreeSquare {                                                       // a square of tiles and how low and high its ground goes
    float low, high;
    s32 firstChild;                                                       // the four quarters follow each other: +1 = upper half in z, +2 = upper half in x
    s32 column, row;                                                      // of the tile, only where there are no children
};
static_assert(sizeof(TreeSquare) == 20);
struct HeightTree {
    u32 table;
    Box box;
    Vec3 size, tileSize;
    s32 depth, tilesOnSide;
    Array<TreeSquare> squares;
    Ref<HeightField> field;
};
static_assert(offsetof(HeightTree, squares) == 0x3C && sizeof(HeightTree) == 0x4C);

struct HeightField {
    u32 table;
    s32 users;
    u8 a[8];
    float low, high;
    float tileSize, spacing;                                              // metres
    String name;
    u8 b[4];
    Ref<SceneNode> node;
    u8 c[8];
    s32 columns, rows;
    Ref<Ref<HeightTile>> tiles;
    u8 d[0x3C];
    float startX, startZ;                                                 // corner of the first tile, relative to the node
    HeightTree tree;

    HeightTile* tile(s32 column, s32 row) const { return tiles.get()[columns * row + column].get(); }
    HeightTile* tileOrNone(s32 column, s32 row) const { return column >= 0 && row >= 0 && column < columns && row < rows ? tile(column, row) : nullptr; }
};
static_assert(offsetof(HeightField, node) == 0x2C && offsetof(HeightField, tiles) == 0x40 && offsetof(HeightField, startX) == 0x80 && offsetof(HeightField, tree) == 0x88);

// functions in the tables of these objects
enum HeightFieldFunction { kWide = 4, kDeep = 5, kHeightOfSample = 8, kNormalOfSample = 12, kNode = 16, kSplit = 17, kHeightBetween = 18, kRaisedBySample = 19, kRaisedBetween = 20 };
enum HeightBlockFunction { kSample = 2, kRange = 3, kSetSample = 7 };

const Matrix& worldOf(SceneNode* node);                                   // brought up to date
}  // namespace game
