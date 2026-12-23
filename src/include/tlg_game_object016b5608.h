/* The class whose vtable is at 0x16b5608 (config/vtables.derived.base.txt
 * names it; stored by FUN_00b33e00, FUN_00b34150 and FUN_00b34200), the base
 * of 0x16b55a0's class (tlg's leaf_00b32f80.cpp: its destructor ends in
 * `jmp 0xb34150`). All names derived. */
#ifndef TLG_GAME_OBJECT016B5608_H
#define TLG_GAME_OBJECT016B5608_H

#include "tlg_game_navvector.h"
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_sce_kernel.h"
#include "tlg_libc.h"
#include <new>

/* derived names: a read-write lock, its name and the byte that says it was
 * made: the owner's constructor clears the byte and makes the lock last
 * (0xb33e00: strlcpy of the name, the attributes made on the stack, the lock
 * made with them and the name, the attributes destroyed, the byte set); the
 * destructor clears the byte when the lock is destroyed (`call
 * scePthreadRwlockDestroy; test eax, eax; jne; mov byte [rbx+0x30], 0`). */
class RwLock016b5608 /* derived name */
{
  public:
    RwLock016b5608() : created(false) {}

    ~RwLock016b5608()
    {
        if (scePthreadRwlockDestroy(&lock) == 0)
            created = false;
    }

    void create(const char *lockName)
    {
        strlcpy(name, lockName, sizeof(name));
        pthread_rwlockattr_t attributes;
        scePthreadRwlockattrInit(&attributes);
        scePthreadRwlockInit(&lock, &attributes, name);
        scePthreadRwlockattrDestroy(&attributes);
        created = true;
    }

  private:
    pthread_rwlock_t
        lock;        /* +0x0: taken by FUN_01393750 and FUN_01393770, released by FUN_01393760 */
    char name[0x20]; /* +0x8 */
    bool created;    /* +0x28 */
};

/* derived names: the allocation hook through which this code takes its
 * blocks (an int size and a hint, 0 here; FUN_0090cfa0 stores FUN_00b25420
 * in it) and the one through which it frees them */
extern void *(*D_17ac728)(int size, int hint);
extern void (*D_17ac730)(void *block);

/* derived names: the record slot 2 frees at +0x38: its entries (0x68
 * bytes each, the count at +0x30) each with a block at +0x50 freed when bit 0
 * of the flags at +0x5c is set, a block at +0x40, the entries' block and the
 * record itself, all through the function pointer at 0x17ac730. The record is
 * the navigation mesh of a public path-finding library linked into the game;
 * its layout below is read from the bytes. */
struct Connection016b5608 { /* derived name: one link between two faces, 12 bytes */
    u32 target;             /* +0x0: the reference of the face it leads to */
    u32 next;               /* +0x4: the next of the face's chain, ~0 ending it */
    u8 edge;                /* +0x8 */
    u8 side;                /* +0x9: 0xff for a link inside the tile */
    u8 rangeLow;            /* +0xa */
    u8 rangeHigh;           /* +0xb */
};

struct Face016b5608 {   /* derived name: one polygon of a tile, 0x20 bytes */
    u32 connectionHead; /* +0x0: the first of its chain of connections */
    u16 vertices[6];    /* +0x4 */
    u16 neighbours[6];  /* +0x10 */
    u16 flags;          /* +0x1c */
    u8 cornerCount;     /* +0x1e */
    u8 kindBits;        /* +0x1f */
};

struct
    TileInfo016b5608 { /* derived name: a tile's data begins with it; not traced past the count */
    u32 magic;         /* +0x0 */
    int version;       /* +0x4 */
    int x;             /* +0x8 */
    int y;             /* +0xc */
    u8 unknown10[0x8];
    int faceCount; /* +0x18 */
    u8 unknown1c[0x30 - 0x1c];
    int boxCount;      /* +0x30: the box tree's node count */
    int shortcutCount; /* +0x34: the shortcuts' count */
    u8 unknown38[0x44 - 0x38];
    float climb;    /* +0x44: the height a step may rise */
    float low[3];   /* +0x48: the tile's bounds */
    float high[3];  /* +0x54 */
    float boxScale; /* +0x60: world units to the box tree's units */
};

/* derived name: a node of a tile's box tree, 16 bytes: its bounds in the
 * tree's units and either the face of a leaf (not negative) or, negated, how
 * many nodes to skip past its subtree */
struct BoxNode016b5608 { /* derived name */
    u16 low[3];          /* +0x0 */
    u16 high[3];         /* +0x6 */
    int face;            /* +0xc */
};

/* derived name: a shortcut between two points of the mesh, 0x24 bytes: its
 * two ends, the radius within which an end is taken onto a face, the face
 * that stands for it in its tile, the flags (bit 0: it may be taken both
 * ways) and the side of the tile its far end lies on (0xff inside) */
struct Shortcut016b5608 { /* derived name */
    float ends[6];        /* +0x0 */
    float radius;         /* +0x18 */
    u16 face;             /* +0x1c */
    u8 flags;             /* +0x1e */
    u8 side;              /* +0x1f */
    u32 unknown20;        /* +0x20 */
};

/* derived name: the finer surface over one face, 12 bytes: where its own
 * points and its triangles begin in the tile's arrays and how many of each
 * (a triangle's corner below the face's corner count is the face's corner,
 * above it one of these points) */
struct Detail016b5608 { /* derived name */
    u32 pointBase;      /* +0x0 */
    u32 triangleBase;   /* +0x4 */
    u8 pointCount;      /* +0x8 */
    u8 triangleCount;   /* +0x9 */
};

/* One tile: its generation (a reference names a tile with it, so a stale
 * reference fails), the head of its free connections, the views into its
 * data (the info, the faces, the points, the connections and five more
 * arrays only cleared here), the data block and its size, the flags and the
 * next tile of a lookup chain or the free list. */
struct Entry016b5608 {               /* derived name */
    u32 generation;                  /* +0x0 */
    u32 freeConnection;              /* +0x4 */
    TileInfo016b5608 *info;          /* +0x8 */
    Face016b5608 *faces;             /* +0x10 */
    float *points;                   /* +0x18 */
    Connection016b5608 *connections; /* +0x20 */
    Detail016b5608 *details;         /* +0x28 */
    float *detailPoints;             /* +0x30 */
    u8 *detailTriangles;             /* +0x38: four bytes each, three corners used */
    BoxNode016b5608 *boxes;          /* +0x40 */
    Shortcut016b5608 *shortcuts;     /* +0x48 */
    void *block;                     /* +0x50: the tile's data */
    int unknown58;                   /* +0x58: its size */
    u32 flags;                       /* +0x5c: bit 0, the mesh owns the data */
    Entry016b5608 *chainNext;        /* +0x60: the next in a lookup chain or the free list */
};

/* The mesh: a 0x1c-byte parameter block cleared whole, an origin, the cell
 * sizes, the tile capacity and the lookup's size and mask, the lookup, the
 * free tiles, the tiles and three bit counts; made through the hook and
 * constructed in place when the block is not null. */
struct Table016b5608 { /* derived name */

    Table016b5608()
        : cellWidth(0), cellDepth(0), capacity(0), lookupSize(0), lookupMask(0), unknown40(0),
          freeTiles(0), entries(0)
    {
        generationBits = 0;
        indexBits = 0;
        faceBits = 0;
        memset(parameters, 0, sizeof(parameters));
        origin[0] = 0;
        origin[1] = 0;
        origin[2] = 0;
    }

    /* derived names: a 32-bit reference packs the generation, the tile index
     * and the face index with the bit counts at +0x58 to +0x60; the
     * reference of a tile is that of its face 0, and of no tile 0 */
    u32 encodeReference(u32 generation, u32 tileIndex, u32 faceIndex) const
    {
        return (generation << (faceBits + indexBits)) | (tileIndex << faceBits) | faceIndex;
    }

    u32 faceIndexOf(u32 ref) const
    {
        const u32 faceMask = (1u << faceBits) - 1;
        return ref & faceMask;
    }

    u32 tileIndexOf(u32 ref) const
    {
        const u32 indexMask = (1u << indexBits) - 1;
        return (ref >> faceBits) & indexMask;
    }

    /* derived name: the tile and the face a reference names, false for a
     * null reference, a tile index past the capacity, a stale generation, an
     * empty tile or a face index past the tile's count; defined with the
     * mesh's other methods (leaf_00b26d00.cpp), inlined by the link */
    bool findFace(u32 ref, const Entry016b5608 **tile, const Face016b5608 **face) const;

    u32 referenceOf(const Entry016b5608 *tile) const
    {
        if (!tile)
            return 0;
        const u32 index = static_cast<u32>(tile - entries);
        return encodeReference(tile->generation, index, 0);
    }

    void detachConnectionsInto(Entry016b5608 *tile, Entry016b5608 *target); /* derived name */

    /* derived names: a connection taken from a tile's free chain (~0 when
     * none is left); the far ends of a neighbouring tile's shortcuts that
     * face this tile joined to it (FUN_00b25eb0); the face of a tile nearest
     * a point within a box of half sizes, its nearest point stored
     * (FUN_00b26140) */
    static u32 takeConnection(Entry016b5608 *tile)
    {
        if (tile->freeConnection == ~0u)
            return ~0u;
        const u32 index = tile->freeConnection;
        tile->freeConnection = tile->connections[index].next;
        return index;
    }

    void joinShortcutEnds(Entry016b5608 *tile, Entry016b5608 *target, int side); /* derived name */

    u32 findNearestFace(const Entry016b5608 *tile, const float *centre, float halfX, float halfY,
                        float halfZ, float *nearest) const; /* derived name */

    /* derived names: the references of a tile's faces whose bounds meet a
     * box, at most `capacity` (shortcut faces left out), and the point of a
     * face nearest a point (FUN_00b26840) */
    int collectFacesInBox(const Entry016b5608 *tile, const float *low, const float *high,
                          u32 *references, int capacity) const; /* derived name */

    static void nearestPointOnFace(const Entry016b5608 *tile, u32 face, const float *point,
                                   float *nearest); /* derived name */

    /* derived names: the height at a point of the plane (x, z) on the
     * triangle of the points a, b and c: the point's barycentric coordinates
     * over the edges from a to c (u) and from a to b (v); when the point is
     * in the triangle within 0.0001, the height a's y plus u times the rise
     * to c and v times the rise to b, and the answer true. FUN_00b25440, a
     * call at its three sites (0x90711e, 0x91743b, 0xb26c9f), each
     * coordinate loaded by the caller into a register of its own: the
     * link's argument promotion of the four points, which it does for a
     * function local to the link only (ArgumentPromotion.cpp:209 of 3.7.1) */
    static bool triangleHeight(const float *point, const float *a, const float *b, const float *c,
                               float &height) /* derived name */
    {
        float toC[3];
        float toB[3];
        float toPoint[3];
        navDifference(toC, c, a);
        navDifference(toB, b, a);
        navDifference(toPoint, point, a);
        const float cc = navDotAcross(toC, toC);
        const float cb = navDotAcross(toC, toB);
        const float cp = navDotAcross(toC, toPoint);
        const float bb = navDotAcross(toB, toB);
        const float bp = navDotAcross(toB, toPoint);
        const float inverse = 1.0f / (cc * bb - cb * cb);
        const float u = (bb * cp - cb * bp) * inverse;
        const float v = (cc * bp - cb * cp) * inverse;
        const float tolerance = 0.0001f;
        if (u >= -tolerance && v >= -tolerance && u + v <= 1.0f + tolerance) {
            height = a[1] + toC[1] * u + toB[1] * v;
            return true;
        }
        return false;
    }

    /* derived names: a cell's place in the lookup (two odd multipliers, the
     * sum masked), the tiles chained there that sit at the cell, and the
     * tiles of one of the eight cells around it (counterclockwise from +x) */
    static int cellHash(int x, int y, int mask)
    {
        const u32 h1 = 0x8da6b343;
        const u32 h2 = 0xd8163841;
        u32 n = h1 * x + h2 * y;
        return static_cast<int>(n & mask);
    }

    int collectTilesInCell(int x, int y, Entry016b5608 **tiles, int capacity) const
    {
        int n = 0;
        Entry016b5608 *tile = unknown40[cellHash(x, y, lookupMask)];
        while (tile) {
            if (tile->info && tile->info->x == x && tile->info->y == y) {
                if (n < capacity)
                    tiles[n++] = tile;
            }
            tile = tile->chainNext;
        }
        return n;
    }

    int collectTilesBeside(int x, int y, int side, Entry016b5608 **tiles, int capacity) const
    {
        int nx = x, ny = y;
        switch (side) {
        case 0:
            nx++;
            break;
        case 1:
            nx++;
            ny++;
            break;
        case 2:
            ny++;
            break;
        case 3:
            nx--;
            ny++;
            break;
        case 4:
            nx--;
            break;
        case 5:
            nx--;
            ny--;
            break;
        case 6:
            ny--;
            break;
        case 7:
            nx++;
            ny--;
            break;
        }
        return collectTilesInCell(nx, ny, tiles, capacity);
    }

    void releaseTile(u32 ref); /* derived name */

    static Table016b5608 *create()
    {
        void *block = D_17ac728(sizeof(Table016b5608), 0);
        if (!block)
            return 0;
        return new (block) Table016b5608;
    }

    u8 parameters[0x1c];       /* +0x0 */
    float origin[3];           /* +0x1c */
    float cellWidth;           /* +0x28 */
    float cellDepth;           /* +0x2c */
    int capacity;              /* +0x30 */
    int lookupSize;            /* +0x34 */
    int lookupMask;            /* +0x38 */
    Entry016b5608 **unknown40; /* +0x40: the position lookup's chains */
    Entry016b5608 *freeTiles;  /* +0x48 */
    Entry016b5608 *entries;    /* +0x50 */
    u32 generationBits;        /* +0x58 */
    u32 indexBits;             /* +0x5c */
    u32 faceBits;              /* +0x60 */
};

/* derived name: the hook at 0x17ac730 called for a block that is not null;
 * defined out of line with the hooks (leaf_00b25420.cpp), so a unit's own
 * optimisation sees a call and the link inlines it */
void releaseNavigationBlock(void *block); /* derived name */

/* derived name: the least power of two not below v */
inline u32 roundUpPowerOfTwo(u32 v) /* derived name */
{
    v--;
    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    v++;
    return v;
}

/* derived names: a search's table of 0x1c-byte nodes (the nodes, the hash
 * heads and the chain links, 0xffff ending a chain, the capacity, the head
 * count and the count used; FUN_009087d0 finds or takes a node) and its open
 * list (a heap of node pointers, its capacity and size; FUN_009088a0 moves
 * a node down from the root), each made through the hook and constructed in
 * place */
struct SearchTable009066d0 { /* derived name */

    SearchTable009066d0(int capacity, int headCount)
        : nodes(0), heads(0), next(0), capacity(capacity), headCount(headCount), used(0)
    {
        nodes = D_17ac728(0x1c * this->capacity, 0);
        next = static_cast<u16 *>(D_17ac728(sizeof(u16) * this->capacity, 0));
        heads = static_cast<u16 *>(D_17ac728(sizeof(u16) * headCount, 0));
        memset(heads, 0xff, sizeof(u16) * this->headCount);
        memset(next, 0xff, sizeof(u16) * this->capacity);
    }

    ~SearchTable009066d0()
    {
        releaseNavigationBlock(nodes);
        releaseNavigationBlock(next);
        releaseNavigationBlock(heads);
    }

    void clear()
    {
        memset(heads, 0xff, sizeof(u16) * headCount);
        used = 0;
    }

    void *nodes;   /* +0x0 */
    u16 *heads;    /* +0x8 */
    u16 *next;     /* +0x10 */
    int capacity;  /* +0x18 */
    int headCount; /* +0x1c */
    int used;      /* +0x20 */
};

struct OpenHeap009066d0 { /* derived name */

    explicit OpenHeap009066d0(int capacity) : heap(0), capacity(capacity), size(0)
    {
        heap = static_cast<void **>(D_17ac728(sizeof(void *) * (this->capacity + 1), 0));
    }

    ~OpenHeap009066d0()
    {
        releaseNavigationBlock(heap);
    }

    void clear()
    {
        size = 0;
    }

    void **heap;  /* +0x0 */
    int capacity; /* +0x8 */
    int size;     /* +0xc */
};

/* derived names: the 0x60-byte objects at +0x40, the mesh's searchers: four
 * pointers cleared and the 0x40 bytes between them cleared whole; freed by
 * FUN_009066d0 (leaf_009066d0.cpp, which reads the three pointers at +0x48
 * as its own view) */
struct Object009066d0 { /* derived name */

    Object009066d0() : unknown0(0), unknown48(0), unknown50(0), unknown58(0)
    {
        memset(unknown8, 0, sizeof(unknown8));
    }

    static Object009066d0 *create()
    {
        void *block = D_17ac728(sizeof(Object009066d0), 0);
        if (!block)
            return 0;
        return new (block) Object009066d0;
    }

    int prepare(const Table016b5608 *mesh); /* derived name */

    const void *unknown0;           /* +0x0: the mesh */
    u8 unknown8[0x40];              /* +0x8 */
    SearchTable009066d0 *unknown48; /* +0x48: the small node table */
    SearchTable009066d0 *unknown50; /* +0x50: the node table */
    OpenHeap009066d0 *unknown58;    /* +0x58: the open list */
};

/* derived names: the member at +0xf0, a logging context: a base (the two flags at +0x8 and +0x9 set by its
 * constructor, every slot inline: the empty destructor, the deleting one,
 * an empty slot 2, the log write, empty slots 4 to 6, slot 7 returning -1)
 * and the game's context over it (vtable 0x16b5670), which writes the log
 * through FUN_00c831d0 (slot 3, FUN_00b34430, its key function). The base's
 * own vptr store is dead under the derived one, so the flags are stored
 * before the derived vptr (`mov byte [+0xf8], 1; mov byte [+0xf9], 1; mov
 * [+0xf0], rcx`). */
class LogContext016b5670 /* derived name */
{
  public:
    LogContext016b5670(bool enabled = true) : logging(enabled), timing(enabled) {}

    virtual ~LogContext016b5670() {}

    virtual void unknown2() {}

    virtual void writeLog(int category, const char *text, int length) {} /* derived name */

    virtual void unknown4() {}

    virtual void unknown5(int) {}

    virtual void unknown6(int) {}

    virtual int unknown7(int) const
    {
        return -1;
    }

    /* derived names: slots 5 and 6 called only while the timing flag at +0x9
     * is set, with a label (7 around FUN_00b37810's pass) */
    void beginTiming(int label)
    {
        if (timing)
            unknown5(label);
    }

    void endTiming(int label)
    {
        if (timing)
            unknown6(label);
    }

  protected:
    bool logging; /* +0x8 */
    bool timing;  /* +0x9 */
};

class Object016b5670 : public LogContext016b5670 /* derived name */
{
  public:
    virtual void writeLog(int category, const char *text, int length);
};

/* derived names: the settings at +0x90, set to their defaults by reset()
 * (0.125, 0.125, 1.5, 0.2, 1, 50, 8, 20, false, 12, 1.3, 6, 6, 1), which the
 * owner's constructor calls first in its body */
struct Settings016b5608 { /* derived name */

    void reset()
    {
        unknown0 = 0.125f;
        unknown4 = 0.125f;
        unknown8 = 1.5f;
        unknownc = 0.2f;
        unknown10 = 1.0f;
        unknown14 = 50.0f;
        unknown18 = 8.0f;
        unknown1c = 20.0f;
        unknown20 = false;
        unknown24 = 12.0f;
        unknown28 = 1.3f;
        unknown2c = 6.0f;
        unknown30 = 6.0f;
        unknown34 = 1.0f;
    }

    float unknown0;  /* +0x0 */
    float unknown4;  /* +0x4 */
    float unknown8;  /* +0x8 */
    float unknownc;  /* +0xc */
    float unknown10; /* +0x10 */
    float unknown14; /* +0x14 */
    float unknown18; /* +0x18 */
    float unknown1c; /* +0x1c */
    bool unknown20;  /* +0x20 */
    float unknown24; /* +0x24 */
    float unknown28; /* +0x28 */
    float unknown2c; /* +0x2c */
    float unknown30; /* +0x30 */
    float unknown34; /* +0x34 */
};

/* The complete destructor, the key function, runs slot 2 (FUN_00b342b0) and
 * then the members' destructors, the names at +0x8c and +0x88 and the lock
 * at +0x8. Slot 2 frees the nine objects at +0x40 and the record at +0x38,
 * clearing each. Slots 3 to 10 are not traced.
 * The half extents of the world's box at +0xd4 are one point, an array as the
 * mesh's origin: FUN_00b33000 reads the three together (0xb33025 to
 * 0xb33037), negates them for the origin and the box's low corner and keeps
 * them for its high one (0xb33405 to 0xb33441), and the constructor's three
 * stores stay apart (0xb33ee0 to 0xb33ef4), where adjacent floats of the
 * class itself would be joined. A struct of three floats would give the same
 * bytes. */
class Object016b5608 /* derived name */
{
  public:
    Object016b5608();
    virtual ~Object016b5608();
    virtual void FUN_00b342b0(); /* derived name: slot 2 */

    /* the settings and the int at +0xe0, for a holder's copy (the creator
     * FUN_00908970 reads +0x98 to +0xab and +0xe0 after its pathfinder's
     * FUN_00b33000) */
    const Settings016b5608 &getSettings() const /* derived name */
    {
        return settings;
    }

    int getUnknowne0() const /* derived name */
    {
        return unknowne0;
    }

  protected:
    /* derived name: every mesh tile in a cell released, at most 64 */
    void releaseMeshTilesInCell(int tx, int ty)
    {
        Entry016b5608 *tiles[64];
        const int count = table->collectTilesInCell(tx, ty, tiles, 64);
        for (int i = 0; i < count; ++i)
            table->releaseTile(table->referenceOf(tiles[i]));
    }

    RwLock016b5608 lock;         /* +0x8 */
    Table016b5608 *table;        /* +0x38 */
    Object009066d0 *objects[9];  /* +0x40 */
    Name name88;                 /* +0x88 */
    Name name8c;                 /* +0x8c */
    Settings016b5608 settings;   /* +0x90 */
    int unknownc8;               /* +0xc8 */
    int unknowncc;               /* +0xcc */
    int unknownd0;               /* +0xd0 */
    float halfExtents[3];        /* +0xd4: derived name */
    int unknowne0;               /* +0xe0 */
    int unknowne4;               /* +0xe4 */
    int unknowne8;               /* +0xe8 */
    bool unknownec;              /* +0xec */
    Object016b5670 context;      /* +0xf0 */
    Object016b5670 *contextUsed; /* +0x100: the member's address */
};

#endif
