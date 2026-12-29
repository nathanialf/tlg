/* src/include/tlg_game_object016b6b30.h: the spells' class, whose vtable is
 * at 0x16b6b30 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6B30_H
#define TLG_GAME_OBJECT016B6B30_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_node0139c910.h"
#include "tlg_game_node.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016ce340.h"
#include "tlg_game_sprite00b659c0.h"
#include "tlg_lua_bindings.h"

/* derived names: the class whose vtable is at 0x16b6ba0, over the sprite: the
 * sprite a piece shows beside its node (0xa5dda8 to 0xa5de41) */
struct PieceSprite00b65af0 : Sprite00b659c0 { /* derived name */
    /* derived name; slot 0, FUN_00b65af0 */
    virtual void release();
};

struct Piece00b66bf0; /* derived name */

/* derived names: the nearest piece of another group FUN_00b668e0 finds for a
 * piece, with the way to it (0xb66a62 to 0xb66a79) */
struct Nearest00b668e0 {   /* derived name */
    Piece00b66bf0 *piece;  /* +0x0 */
    Point0139c660 way;     /* +0x8 */
    float distanceSquared; /* +0x10: FLT_MAX with no piece (0xb636e6) */

    /* derived name: a piece kept when it is nearer than the one held (0xb66a58 to 0xb66a79, and the other way
     * round 0xb66a83 to 0xb66abb) */
    void keepNearer(Piece00b66bf0 *other, const Point0139c660 &toward, float squared)
    {
        if (squared < distanceSquared) {
            piece = other;
            distanceSquared = squared;
            way = toward;
        }
    }
};

/* derived names: a piece, the owner of a node at +0x128 (FUN_00a5ede0
 * restarts it with FUN_00b66bf0): 0x5b8 bytes, the stride of the 200 the
 * spells keep from +0x5d8 (FUN_00b619d0) */
struct Piece00b66bf0 { /* derived name */

    Piece00b66bf0()
        : state(0), unknown4(-1), unknown8(0), unknownc(0.0f), position(Point0139c660::zero()),
          node(this)
    {
    }

    int state;              /* +0x0 */
    int unknown4;           /* +0x4 */
    int unknown8;           /* +0x8 */
    float unknownc;         /* +0xc */
    Point0139c660 position; /* +0x10 */
    u8 unknown18[0x8];
    Point0139c660 unknown20; /* +0x20: what the other pieces push it by is added (FUN_00b668e0) */
    u8 unknown28[0x10];
    PieceSprite00b65af0 sprite38; /* +0x38 */
    u8 unknown118[0x10];
    Node0139c910 node;       /* +0x128 */
    Nearest00b668e0 nearest; /* +0x5a0 */
};

/* two pieces against each other: their nodes joined when they are near, each
 * the other's nearest when their groups differ, both pushed apart when they
 * overlap (leaf_00b668e0.cpp) */
void FUN_00b668e0(Piece00b66bf0 *piece, Piece00b66bf0 *other); /* derived name */

/* derived names: two floats copied whole (one 8-byte store at 0xb66dda) */
struct Pair05827ee0 { /* derived name */
    float first;      /* +0x0 */
    float second;     /* +0x4 */
};

/* derived names: a record of the spells, a position and three floats */
struct Record05827ee0 {     /* derived name */
    Point0139c660 position; /* +0x0 */
    float unknown8;         /* +0x8 */
    Pair05827ee0 unknownc;  /* +0xc */
};

/* derived names: a cell of the spells' grid of four by four, its centre and
 * size, its edges and a point (0xa5e9c8 to 0xa5eb19) */
struct Cell00a5e3a0 {       /* derived name */
    Point0139c660 centre;   /* +0x0 */
    Point0139c660 size;     /* +0x8 */
    float left;             /* +0x10 */
    float top;              /* +0x14 */
    float right;            /* +0x18 */
    float bottom;           /* +0x1c */
    Point0139c660 offset20; /* +0x20: the origin at first */
};

/* derived names: what draws the pieces to a point: FUN_00b62340 compares a
 * squared distance with +0xc (0xb643d7), then takes the distance from +0x8 */
struct Centre00a5e3a0 {   /* derived name */
    Point0139c660 centre; /* +0x0 */
    float radius;         /* +0x8: the parameters' CenterForce */
    float radiusSquared;  /* +0xc */
    float strength;       /* +0x10: the parameters' +0x60 */

    /* derived name: the two numbers are read before the point is stored
     * (0xa5e98a, 0xa5e98f; the stores from 0xa5e992 to 0xa5e9c0), the
     * point number by number (0xa5e984 to 0xa5e9a0) */
    void set(const Float2 &at, float radius_, float strength_)
    {
        centre.x = at.x;
        centre.y = at.y;
        radius = radius_;
        radiusSquared = radius_ * radius_;
        strength = strength_;
    }
};

/* derived names: the effect the held object at +0x48de0 keeps at +0x2b0: a
 * time and the parameters' dizziness */
struct Dizziness00a5e3a0 { /* derived name */
    u8 unknown0[0x250];
    float unknown250; /* +0x250 */
    float bloom;      /* +0x254 */
    float exp;        /* +0x258 */
    float abbr;       /* +0x25c */
    float blurScale;  /* +0x260 */
    float blurBias;   /* +0x264 */
};

struct Object00a5e3a0_48de0 : Object016b9108 { /* derived name */
    u8 unknown24[0x28c];
    Dizziness00a5e3a0 *dizziness; /* +0x2b0 */
};

struct Object00a5e3a0_48df0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    float unknown28; /* +0x28 */
};

/* derived names: the spells' class, whose vtable is at 0x16b6b30
 * (config/vtables.derived.base.txt: the constructor 0xa5d530 builds the
 * member in place at +0x98 of Object016b2298 and its destructor 0xb60680
 * stores it), with no base. Its fields are typed from the destructor and
 * from that constructor's stores: the arrays (the allocator's index at +0x10
 * and the zero at +0x14 stored by the constructor) hold elements with no
 * destructor, their blocks only given back; their element types are not
 * traced. The fields from +0x8 to +0x80 and from +0x340 have no destructor
 * and are not traced. */
class Object016b6b30 /* derived name */
{
  public:
    /* the spells made empty: the pieces with no kind, the records at the origin
     * (0xa5df89 to 0xa5e0e8: the two loops after every member) */
    Object016b6b30()
        : unknown8(false), unknown9(false), unknowna(false), unknownb(false), unknownc(0),
          unknown10(0.0f), unknown18(-1), unknown20(0.0f), unknown24(0.0f), unknown28(0.0f),
          unknown2c(0.0f), unknown30(0.0f), unknown34(0.0f), unknown38(0.0f), unknown3c(0),
          unknown40(0.0f), unknown44(0), unknown48(200), unknown4c(0.0f), unknown50(0.0f),
          unknown54(0.0f), unknown58(0.0f), unknown5c(0.0f), unknown60(0.0f), unknown64(0.0f),
          unknown68(0.0f), unknown6c(0.0f), unknown70(0.0f), unknown74(0), unknown78(0),
          count48d38(0), count48ddc(0), unknown48e04(0), unknown48e0c(-1.0f)
    {
        const Pair05827ee0 pair = {1.0f, 0.0f};
        for (int i = 0; i < 200; ++i) {
            records47d98[i].position = Point0139c660::zero();
            records47d98[i].unknown8 = 1.0f;
            records47d98[i].unknownc = pair;
        }
        for (int i = 0; i < 8; ++i) {
            records48d3c[i].position = Point0139c660::zero();
            records48d3c[i].unknown8 = 1.0f;
            records48d3c[i].unknownc = pair;
        }
    }

    virtual ~Object016b6b30(); /* 0xb60680, its row named after it (D15) */

    /* called first by the destructor and by Object016b2298's: it stops the
     * spells (leaf_00b611a0.cpp) */
    void FUN_00b611a0(); /* derived name */

    /* the spells started with the named parameters of the table D_5827ee8
     * holds, false while they run already (func_00b654e0.cpp; the script's
     * "Spell_Start", FUN_00a5e3a0, holds it in line) */
    bool start(const Name &name); /* derived name */

    /* 0xb61cc0: the spells ended, nothing while none run (the script's
     * "Spell_End"; leaf_00b61cc0.cpp) */
    void end(); /* derived name */

    /* 0xb61f90: the guide's entry of the name at +0x48e00 counted down and
     * hidden, "SpellSystem" faded out, the name let go (leaf_00b61f90.cpp) */
    void finishGuide(); /* derived name */

    /* 0xb62150: the guide's entry the held object at +0x48e10 names (its
     * name at +0x94) shown when it has a count, the name kept at +0x48e00
     * and "SpellSystem" taken out of the guide's fade (leaf_00b62150.cpp) */
    void startGuide(); /* derived name */

    /* 0xb619d0: every piece of the lists parted (FUN_00b65b10) and the
     * lists emptied, the other lists emptied, the 200 pieces put back in
     * the free list and the fields from +0x8 given their first values
     * (leaf_00b65b10.cpp) */
    void reset(); /* derived name */

    /* 0x139c350: the pieces of a cell against each other and against those of
     * the cells their reach touches, then drawn to the nearest one
     * (leaf_0139c350.cpp) */
    void FUN_0139c350(int cell); /* derived name */

    /* derived name: the cell a point of the 1920 by 1080 screen lies in, the
     * nearest one for a point off the screen (0x139c438 to 0x139c4af; also
     * 0xa6015a to 0xa601a6 in FUN_00a5ede0) */
    static int cellAt(float x, float y)
    {
        int column = (int)x / 480;
        int row = (int)y / 270;
        if (column < 0)
            column = 0;
        else if (column > 3)
            column = 3;
        if (row < 0)
            row = 0;
        else if (row > 3)
            row = 3;
        return column + row * 4;
    }

  private:
    /* +0x8 to +0x74: the first values reset() gives them */
    bool unknown8;   /* +0x8 */
    bool unknown9;   /* +0x9: what "Spell_GetParam" tells first */
    bool unknowna;   /* +0xa: what "Spell_IsFinish" tells */
    bool unknownb;   /* +0xb */
    int unknownc;    /* +0xc */
    float unknown10; /* +0x10: the parameters' fade_start_time */
    int unknown14;   /* +0x14 */
    int unknown18;   /* +0x18: -1; the parameters' spell_type */
    int unknown1c;   /* +0x1c: tatoo_rate */
    float unknown20; /* +0x20 */
    float unknown24; /* +0x24 */
    float unknown28; /* +0x28 */
    float unknown2c; /* +0x2c */
    float unknown30; /* +0x30 */
    float unknown34; /* +0x34 */
    /* +0x38 to +0x70: FUN_00b62340 reads the floats with vmovss, and writes
     * at +0x4c the count at +0x44 over the one at +0x48 (0xb62420) */
    float unknown38; /* +0x38 */
    int unknown3c;   /* +0x3c: radius_range */
    float unknown40; /* +0x40 */
    int unknown44;   /* +0x44 */
    int unknown48;   /* +0x48: 200, the pieces' count */
    float unknown4c; /* +0x4c */
    float unknown50; /* +0x50 */
    float unknown54; /* +0x54 */
    float unknown58; /* +0x58 */
    float unknown5c; /* +0x5c */
    float unknown60; /* +0x60 */
    float unknown64; /* +0x64 */
    float unknown68; /* +0x68 */
    float unknown6c; /* +0x6c */
    float unknown70; /* +0x70 */
    int unknown74;   /* +0x74 */
    int unknown78;   /* +0x78 */
    u8 unknown7c[0x4];
    Array01343a80<Piece00b66bf0 *> freePieces80; /* +0x80: the pieces not in a list */
    /* +0x98: twelve lists of pieces (reset() walks them in one loop,
     * 0xb61a10 to 0xb61ae2) */
    Array01343a80<Piece00b66bf0 *> pieces98[12];
    /* +0x1b8: the receiver, drained where the spells end (0xb61f76) and its links taken out where
     * they stop (0xb6171c hands the reference itself on) */
    AtomicRef0045c470<Object016bdb18> held1b8;
    /* +0x1c0: the pieces of each cell of the grid (FUN_0139c350); reset()
     * empties the sixteen one after the other */
    Array01343a80<Piece00b66bf0 *> values1c0[16];
    Cell00a5e3a0 cells340[16]; /* +0x340 */
    Centre00a5e3a0 centre5c0;  /* +0x5c0 */
    u8 unknown5d4[0x4];
    Piece00b66bf0 pieces[200];             /* +0x5d8 */
    Record05827ee0 records47d98[200];      /* +0x47d98 */
    int count48d38;                        /* +0x48d38: the records of +0x47d98 in use */
    Record05827ee0 records48d3c[8];        /* +0x48d3c */
    int count48ddc;                        /* +0x48ddc: the records of +0x48d3c in use */
    Ref00503fb0<Object016b9108> held48de0; /* +0x48de0 */
    Ref00503fb0<Object016b9108> held48de8; /* +0x48de8 */
    Ref00503fb0<Object016b9108> held48df0; /* +0x48df0 */
    Color00c8abb0 colour48df8;             /* +0x48df8: white at first (0xa5dfa9) */
    Name name48e00;                        /* +0x48e00 */
    int unknown48e04;                      /* +0x48e04 */
    Name name48e08;                        /* +0x48e08 */
    float unknown48e0c;                    /* +0x48e0c: -1.0f */
    Ref00503fb0<Object016ce340> held48e10; /* +0x48e10: the parameters started with */
    Ref00503fb0<Object016b9108> held48e18; /* +0x48e18 */
};

#endif
