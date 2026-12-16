/* src/include/tlg_game_object00b32f80.h: the class whose vtable is at
 * 0x16b55a0 (config/vtables.derived.base.txt; constructor FUN_00b32dd0,
 * destructors FUN_00b32f80 and FUN_00b32fc0) over Object016b5608, and the
 * three helpers its constructor makes: the bounds, a linear allocator, a
 * compressor, a mesh process and a cache of packed tiles made through the
 * allocation hook (the public path-finding library's tile cache). All names
 * derived. */
#ifndef TLG_GAME_OBJECT00B32F80_H
#define TLG_GAME_OBJECT00B32F80_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b5608.h"
#include "tlg_game_object00b344a0.h"

/* derived names: the class whose vtable is at 0x16cee20 (config/vtables.derived.base.txt):
 * a linear allocator over one block. Slot 0 (0x1393600) starts it over, the
 * mark kept as the largest used; slot 1 (0x1393620) hands out the next
 * bytes while they fit; slot 2 (the shared empty body 0x1af750) frees
 * nothing; slots 3 and 4 its destructors (0x1393650, 0x1393670). */
class Object01393650 /* derived name */
{
  public:
    /* the block taken through the hook (no free: the block is known null) */
    Object01393650(int capacity) : block8(0), capacity10(0), used14(0), peak18(0)
    {
        resize(capacity);
    }

    void resize(int capacity)
    {
        if (block8)
            D_17ac730(block8);
        block8 = static_cast<char *>(D_17ac728(capacity, 0));
        capacity10 = capacity;
    }

    virtual void reset();
    virtual void *allocate(int numBytes);

    virtual void release(void *) {}

    virtual ~Object01393650();

  private:
    char *block8;   /* +0x8 */
    int capacity10; /* +0x10 */
    int used14;     /* +0x14 */
    int peak18;     /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16cede8
 * (config/vtables.derived.base.txt), 8 bytes, a vptr only: slot 0
 * (FUN_00dde740, a body shared with another class) and slots 1 and 2 (one
 * body, 0x13935e0), the empty destructor (0x1af750) and the deleting one
 * (0x21a00): the tile cache's compressor. Slot 0 is the key
 * function; none of its slots is written here. */
class Object016cede8 /* derived name */
{
  public:
    virtual int unknown0(int size) const;
    virtual int unknown1(const u8 *source, int sourceSize, u8 *destination, int capacity,
                         int *size);
    virtual int unknown2(const u8 *source, int sourceSize, u8 *destination, int capacity,
                         int *size);

    virtual ~Object016cede8() {}
};

/* derived names: the complete destructor of a class whose vtable is at
 * 0x16cee58 (config/vtables.derived.base.txt), slot 1: slot 0 is a method
 * declared before it (FUN_013936a0, which reads the record the pointer at +0x8
 * holds), slot 2 the deleting destructor, 0x21a00, the shared `jmp operator
 * delete` body (its stores dead before the delete). It stores the vtable (its
 * body is not empty) and nulls the pointer at +0x8. The vtable is also stored
 * by FUN_00b32dd0. */
/* The record the pointer at +0x8 holds: slot 0 hands out the addresses of
 * its areas at +0x28, +0x1828, +0x1c28, +0x1d28, +0x1e28 and +0x2028 and the
 * int at +0x2428 (their contents not traced; each extent runs to the next). */
struct Record01393730 { /* derived name */
    u8 unknown0[0x28];
    u8 unknown28[0x1828 - 0x28];
    u8 unknown1828[0x1c28 - 0x1828];
    u8 unknown1c28[0x1d28 - 0x1c28];
    u8 unknown1d28[0x1e28 - 0x1d28];
    u8 unknown1e28[0x2028 - 0x1e28];
    u8 unknown2028[0x2428 - 0x2028];
    int unknown2428;
};

/* slot 0's second argument: a count at +0x28 (of the 16-bit entries its
 * fourth argument points to, each set to 1) and the addresses it receives. */
struct Target01393730 { /* derived name */
    u8 unknown0[0x28];
    int count; /* +0x28 */
    u8 unknown2c[0x58 - 0x2c];
    void *unknown58; /* +0x58: the record's +0x28 */
    void *unknown60; /* +0x60: +0x1828 */
    void *unknown68; /* +0x68: +0x1e28 */
    void *unknown70; /* +0x70: +0x1d28 */
    void *unknown78; /* +0x78: +0x1c28 */
    void *unknown80; /* +0x80: +0x2028 */
    int unknown88;   /* +0x88: +0x2428 */
};

class Object01393730 /* derived name */
{
  public:
    /* FUN_013936a0; its third parameter is unused */
    virtual void slot0(Target01393730 *target, void *, unsigned short *entries); /* derived name */
    virtual ~Object01393730();

  private:
    Record01393730 *unknown8; /* +0x8 */
};

/* derived names: the 0x390-byte record at +0x170, made through the hook
 * and constructed in place when the block is not null: the pointers and
 * counts of its first 0x88 bytes cleared (the settings' 0x34 bytes whole),
 * the two request counts at +0x288 and +0x38c cleared, the two request
 * arrays between left as they are */
/* derived names: the info a packed tile's data begins with (not traced past
 * the cell) and the packed tile itself, 0x40 bytes (the index is taken with
 * `shr 6`) */
struct CacheTileInfo00b32f80 { /* derived name */
    u32 magic;                 /* +0x0 */
    int version;               /* +0x4 */
    int tx;                    /* +0x8 */
    int ty;                    /* +0xc */
    int layer;                 /* +0x10 */
    float low[3];              /* +0x14: the tile's lower corner */
    float high[3];             /* +0x20: its upper corner (only the height read here) */
    u16 unknown2c;             /* +0x2c */
    u16 unknown2e;             /* +0x2e */
    u8 width;                  /* +0x30 */
    u8 depth;                  /* +0x31 */
    u8 usedLowX;               /* +0x32: the first and last cells used across, in cells */
    u8 usedHighX;              /* +0x33 */
    u8 usedLowZ;               /* +0x34: the same along z */
    u8 usedHighZ;              /* +0x35 */
};

struct PackedTile00b32f80 {        /* derived name */
    u32 generation;                /* +0x0 */
    CacheTileInfo00b32f80 *info;   /* +0x8 */
    u8 *packed;                    /* +0x10 */
    int packedSize;                /* +0x18 */
    u8 *data;                      /* +0x20 */
    int dataSize;                  /* +0x28 */
    u32 flags;                     /* +0x2c: bit 0, the cache owns the data */
    PackedTile00b32f80 *chainNext; /* +0x30 */
    u8 unknown38[0x8];
};

/* derived name: the cache's settings, 0x34 bytes: the origin, the cell
 * size across and up, a tile's size in cells across and along z, the tile
 * capacity */
struct CacheSettings00b32f80 { /* derived name */
    float origin[3];           /* +0x0 */
    float cellSize;            /* +0xc */
    float cellHeight;          /* +0x10 */
    int tileWidth;             /* +0x14: in cells */
    int tileDepth;             /* +0x18: in cells */
    u8 unknown1c[0x10];
    int tileCapacity; /* +0x2c */
    int unknown30;    /* +0x30 */
};

struct Record00b32f80 { /* derived name */

    Record00b32f80()
        : lookupSize(0), lookupMask(0), lookup(0), freeTiles(0), tiles(0), generationBits(0),
          indexBits(0), allocator(0), compressor(0), process(0), obstacles(0), freeObstacles(0),
          requestCount(0), updateCount(0)
    {
        memset(&settings, 0, sizeof(settings));
    }

    static Record00b32f80 *create()
    {
        void *block = D_17ac728(sizeof(Record00b32f80), 0);
        if (!block)
            return 0;
        return new (block) Record00b32f80;
    }

    /* derived names: a tile's reference (its generation over its index), the
     * references of the tiles in a cell, and a tile released by reference
     * (unchained, its data freed when owned, cleared, its generation
     * advanced, never zero, and put on the free list) */
    u32 referenceOf(const PackedTile00b32f80 *tile) const
    {
        if (!tile)
            return 0;
        const u32 index = static_cast<u32>(tile - tiles);
        return (tile->generation << indexBits) | index;
    }

    int collectTilesInCell(int tx, int ty, u32 *references, int capacity) const
    {
        int n = 0;
        PackedTile00b32f80 *tile = lookup[Table016b5608::cellHash(tx, ty, lookupMask)];
        while (tile) {
            if (tile->info && tile->info->tx == tx && tile->info->ty == ty) {
                if (n < capacity)
                    references[n++] = referenceOf(tile);
            }
            tile = tile->chainNext;
        }
        return n;
    }

    /* derived name: the references of the tiles whose used cells' bounds
     * meet a box, at most `capacity`, their count stored (FUN_00b27070) */
    void collectTilesInBox(const float *low, const float *high, u32 *references, int *count,
                           int capacity) const; /* derived name */

    void releaseTile(u32 ref)
    {
        if (!ref)
            return;
        const u32 indexMask = (1u << indexBits) - 1;
        const u32 tileIndex = ref & indexMask;
        const u32 generationMask = (1u << generationBits) - 1;
        const u32 tileGeneration = (ref >> indexBits) & generationMask;
        if (static_cast<int>(tileIndex) >= settings.tileCapacity)
            return;
        PackedTile00b32f80 *tile = &tiles[tileIndex];
        if (tile->generation != tileGeneration)
            return;

        const int h = Table016b5608::cellHash(tile->info->tx, tile->info->ty, lookupMask);
        PackedTile00b32f80 *previous = 0;
        PackedTile00b32f80 *current = lookup[h];
        while (current) {
            if (current == tile) {
                if (previous)
                    previous->chainNext = current->chainNext;
                else
                    lookup[h] = current->chainNext;
                break;
            }
            previous = current;
            current = current->chainNext;
        }

        if (tile->flags & 1) {
            releaseNavigationBlock(tile->data);
            tile->data = 0;
            tile->dataSize = 0;
        }
        tile->info = 0;
        tile->data = 0;
        tile->dataSize = 0;
        tile->packed = 0;
        tile->packedSize = 0;
        tile->flags = 0;

        tile->generation = (tile->generation + 1) & ((1u << generationBits) - 1);
        if (tile->generation == 0)
            tile->generation++;

        tile->chainNext = freeTiles;
        freeTiles = tile;
    }

    int lookupSize;                 /* +0x0 */
    int lookupMask;                 /* +0x4 */
    PackedTile00b32f80 **lookup;    /* +0x8 */
    PackedTile00b32f80 *freeTiles;  /* +0x10 */
    PackedTile00b32f80 *tiles;      /* +0x18 */
    u32 generationBits;             /* +0x20 */
    u32 indexBits;                  /* +0x24 */
    CacheSettings00b32f80 settings; /* +0x28 */
    Object01393650 *allocator;      /* +0x60 */
    Object016cede8 *compressor;     /* +0x68 */
    Object01393730 *process;        /* +0x70 */
    void *obstacles;                /* +0x78 */
    void *freeObstacles;            /* +0x80 */
    u8 requests[0x288 - 0x88];      /* +0x88 */
    int requestCount;               /* +0x288 */
    u8 updates[0x38c - 0x28c];      /* +0x28c */
    int updateCount;                /* +0x38c */
};

/* The complete destructor (FUN_00b32f80, slot 0) calls FUN_00b337e0 on the
 * object, then the member at +0x1f0's destructor (0x134f620), then the
 * base's (FUN_00b34150) as a tail call; FUN_00b32fc0, slot 1, is the
 * deleting one. The destructor is the key function. */
/* derived names: the second release hook (FUN_0091b760 its initial value),
 * through which the mesh build data is freed, and its guard for a block that
 * is not null, out of line (leaf_0091b750.cpp) */
extern void (*D_17ac6a8)(void *block);

void releaseBuildBlock(void *block); /* derived name: defined in leaf_0091b750.cpp */

/* derived names: three records of the mesh build, traced only as far as
 * their frees reach: a voxel grid (its column array and its chunks of
 * spans, chained through their first field), a packed grid (four arrays)
 * and a set of 0x58-byte grid layers (three arrays each) */
struct SpanChunk00b337e0 {   /* derived name */
    SpanChunk00b337e0 *next; /* +0x0 */
};

/* derived name: one solid span of a column, 16 bytes: its bottom and top
 * (13 bits each) and its area (6 bits, 0 for none), the next span above */
struct VoxelSpan00b337e0 { /* derived name */
    u32 bottom : 13;
    u32 top : 13;
    u32 area : 6;
    VoxelSpan00b337e0 *next; /* +0x8 */
};

struct VoxelGrid00b337e0 { /* derived name */
    int width;             /* +0x0 */
    int depth;             /* +0x4 */
    u8 unknown8[0x28 - 0x8];
    VoxelSpan00b337e0 **columns; /* +0x28: width * depth, the lowest span of each */
    SpanChunk00b337e0 *chunks;   /* +0x30 */
};

struct PackedGrid00b337e0 { /* derived name */
    u8 unknown0[0x40];
    void *cells;    /* +0x40 */
    void *spans;    /* +0x48 */
    u16 *distances; /* +0x50 */
    u8 *areas;      /* +0x58 */
};

struct GridLayer00b337e0 { /* derived name */
    u8 unknown0[0x40];
    u8 *heights;     /* +0x40 */
    u8 *areas;       /* +0x48 */
    u8 *connections; /* +0x50 */
};

struct GridLayers00b337e0 {    /* derived name */
    GridLayer00b337e0 *layers; /* +0x0 */
    int layerCount;            /* +0x8 */
};

class Object00b32f80 : public Object016b5608 /* derived name */
{
  public:
    Object00b32f80();
    virtual ~Object00b32f80();
    void FUN_00b337e0(); /* derived name */
    void FUN_00b33000(); /* derived name: not traced (the creator FUN_00908970 calls it) */
    void releaseTilesInCell(int tx, int ty); /* derived name */

  private:
    u8 unknown108[0x110 - 0x108];
    Float4 boundsMin; /* +0x110 */
    Float4 boundsMax; /* +0x120 */
    int unknown130;   /* +0x130 */
    u8 unknown134[0x150 - 0x134];
    Object01393650 *allocator;  /* +0x150 */
    Object016cede8 *compressor; /* +0x158 */
    Object01393730 *process;    /* +0x160 */
    Object00b344a0 *unknown168; /* +0x168 */
    Record00b32f80 *tileCache;  /* +0x170 */
    void *unknown178;           /* +0x178 */
    void *unknown180;           /* +0x180 */
    void *unknown188;           /* +0x188 */
    u8 unknown190[0x194 - 0x190];
    u8 unknown194[0x1f0 - 0x194];
    /* the array of counted references with its lock (cleared at +0x204);
     * its destructor is the plain array's, 0x134f620 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown1f0; /* +0x1f0 */
    s64 unknown208;                                        /* +0x208 */
    VoxelGrid00b337e0 *unknown210;                         /* +0x210 */
    PackedGrid00b337e0 *unknown218;                        /* +0x218 */
    GridLayers00b337e0 *unknown220;                        /* +0x220 */
};

#endif
