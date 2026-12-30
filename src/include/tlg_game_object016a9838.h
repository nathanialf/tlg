/* src/include/tlg_game_object016a9838.h: the class whose vtable is at 0x16a9838
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9838_H
#define TLG_GAME_OBJECT016A9838_H

#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c70f8.h"
#include "tlg_game_record00422a30.h"
#include "tlg_game_vector.h"

/* derived names: the 0x1c-byte records of the array at +0x7c8 below: an area and what
 * FUN_0041c7c0 weighs it by (0x41de91 to 0x41e33d) */
struct Named00415d50 /* derived name */
{
    Named00415d50(const Name &name, float distance, float nearness, float angle, float facing,
                  float weight, float score)
        : name(name), distance(distance), nearness(nearness), angle(angle), facing(facing),
          weight(weight), score(score)
    {
    }

    Name name;      /* +0x0 */
    float distance; /* +0x4: from the point (0x41df69) */
    float nearness; /* +0x8 (0x41df7e) */
    float angle;    /* +0xc: in degrees, from the heading of the node at +0x28 (0x41e02a) */
    float facing;   /* +0x10 (0x41e08a) */
    float weight;   /* +0x14 (0x41e107 to 0x41e196) */
    float score;    /* +0x18: the weight times the sum of the two (0x41e1a2) */
};

/* derived names: an entry of the table at +0x410 below, 0x18 bytes: the
 * hash, the name (the only part with a destructor: the table's teardown
 * drops it alone, 0x4153f0), a value of 8 bytes not traced, the next entry */
struct Entry016a9838_410 /* derived name */
{
    u32 hash;                /* +0x0 */
    Name name;               /* +0x4 */
    u64 value;               /* +0x8 */
    Entry016a9838_410 *next; /* +0x10 */
};

struct Condor0041c7c0; /* func_0041c7c0.cpp */

/* derived names: what +0x3a0 below holds: a place on a node. Its class is not
 * traced to a registration: its node is read at +0x28 (0x417060, 0x41b976),
 * its position by FUN_00416810 (0x416922), its rotation there (0x41690c) and
 * by FUN_00416db0 (0x41a57d) */
class Place016a9838 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Place016a9838();

    u8 unknown24[0x4];
    Ref00503fb0<Object016b85e0> node28; /* +0x28 */
    Float4A position;                   /* +0x30 */
    Quaternion rotation;                /* +0x40 */
};

/* derived names: the class whose vtable is at 0x16a9838
 * (config/vtables.derived.base.txt, stored by FUN_00412a80 FUN_004143d0), 0x800 bytes
 * (`mov edi, 0x800` before operator new in its creator FUN_00407f70),
 * derived from Object016b9108 (its complete destructor FUN_004143d0 ends
 * with that class's destructor in line and stores no other vptr). Its
 * constructor FUN_00412a80 is not written; the fields are traced where the
 * complete destructor tears them down, the last first. FUN_00415d30, slot
 * 1, is the deleting destructor. */
class Object016a9838 : public Object016b9108 /* derived name */
{
  public:
    Object016a9838(const Name &name); /* FUN_00412a80 */
    virtual ~Object016a9838();

    /* 0x415bb0: each entry's records deleted, then the entries destroyed and
     * the count cleared (the block kept) */
    void clearEntries(); /* derived name */

    /* 0x415d50 (called by FUN_003fcc60, FUN_00412a80 and FUN_0041c7c0) */
    void clear(); /* derived name */

    /* the state at +0x638 worked on; the point's lanes are read (0x41e6cd to 0x41e6de).
     * Its callers in FUN_00416db0 hand over the address of +0x60 or of +0x640 */
    void FUN_0041c7c0(const Float4A &point);

    /* the world asked whether the nodes named can be seen from a point: up to 64 queries made
     * for the next names from +0x6c4 on, five for a node (one to its middle, four to the ends
     * of its width) and one for a narrow one, and put on the queue as one command that entries
     * keeps. Whether every name was asked about. The point is copied into each query
     * (0x420a92, 0x420cd5): neither address is kept */
    int FUN_00420420(const Float4A &from, const Float4A &look, Array05943280<Name> &names);

    /* the direction an instruction looks in (func_00421aa0.cpp). At its twelve sites
     * (0x417618 to 0x74f980) rdi holds the answer's place and rsi the instruction, rax is not
     * read behind the call, and the function does not hand rdi back (0x416c56): no function of
     * an object and none that returns its answer. A static member is INFERRED, from the
     * private fields it reads */
    static void FUN_00416810(Float4A &out, const Object016a9838 &instruction);
    /* called by FUN_00416db0 with its own object (0x417a0f and four more) */
    void FUN_004200e0();

    /* the counters cleared, the value at +0x6e0 copied to +0x6e4, then
     * clear() (inlined in Object016a96d0's slot 9, FUN_003fcc60, in this
     * order: `mov dword [rdi+0x28c], 0` to `call 0x415d50`) */
    void restart() /* derived name */
    {
        unknown28c = 0;
        unknown728 = 0;
        unknown638 = 0;
        unknown734 = 0;
        unknown6e4 = unknown6e0;
        unknown72c = 0;
        unknown374 = 0;
        unknown35c = 0;
        clear();
    }

  private:
    /* the parts of FUN_0041c7c0 that are functions of their own there, in line at their one
     * site (func_0041c7c0.cpp): the states 2 and 3's, and the state 7's */
    void selectNext();                            /* derived name */
    int searchFrom(const Condor0041c7c0 &condor); /* derived name */

  public:
    u8 unknown24[0x4];
    Object016b85e0 *
        node28; /* +0x28: the node whose row at +0x70 FUN_0041c7c0 measures headings from (0x41ea31) */
    Ref00503fb0<Object016b85e0> reference30; /* +0x30: its rotation at +0x140 is read (0x416ba5) */
    u8 unknown38[0x10];
    Array05943280<Name> names48; /* +0x48 */
    Float4A position60;          /* +0x60: a point (0x41eb7b to 0x41eba9) */
    u8 unknown70[0x30];
    Float4A anglesa0; /* +0xa0: three angles a rotation is made of (0x41683d to 0x416855) */
    /* derived names: what FUN_004200e0 makes of the fields from +0x100 on: where node2a0 is
     * put, a point ahead of +0x100, a copy of +0x110 and a direction */
    Float4A positionb0;  /* +0xb0 (0x4201c1, 0x420170) */
    Float4A positionc0;  /* +0xc0 (0x4203b7) */
    Float4A positiond0;  /* +0xd0 (0x4203d6) */
    Float4A directione0; /* +0xe0 (0x4201a2, 0x420354) */
    float unknownf0;     /* +0xf0: the longest distance to an area (0x41e730) */
    u8 unknownf4[0xc];
    Float4A position100;  /* +0x100: a point (0x4201f5) */
    Float4A position110;  /* +0x110: a point looked at from +0x100 (0x4201af) */
    Float4A direction120; /* +0x120 (0x42019a) */
    Float4A position130;  /* +0x130: a point +0xb0 is set back from (0x420139) */
    Float4A direction140; /* +0x140: the way it is set back by +0x150 (0x420121 to 0x420131) */
    float distance150;    /* +0x150: a hundredth at most (0x42014b) */
    int unknown154;       /* +0x154: whether +0x130 to +0x150 are used (0x420103) */
    Name name158;         /* +0x158 */
    u8 unknown15c[0xac];
    Ref00503fb0<Object016b9108> reference208; /* +0x208 */
    u8 unknown210[0x7c];
    int unknown28c; /* +0x28c */
    u8 unknown290[0x4];
    unsigned flags294; /* +0x294: bit 0x40 is tested (0x41d41d, 0x41d9cb); the width is not read */
    u8 unknown298[0x8];
    Ref00503fb0<Object016b85e0> node2a0; /* +0x2a0 */
    Ref00503fb0<Object016b85e0> node2a8; /* +0x2a8 */
    u8 unknown2b0[0x8];
    Ref00503fb0<Object016b85e0> node2b8; /* +0x2b8 */
    u8 unknown2c0[0x80];
    Ref00503fb0<Object016b85e0> node340; /* +0x340 */
    u8 unknown348[0x14];
    int unknown35c;                      /* +0x35c */
    Ref00503fb0<Object016b85e0> node360; /* +0x360 */
    Ref00503fb0<Object016b85e0> node368; /* +0x368 */
    u8 unknown370[0x4];
    int unknown374;                      /* +0x374 */
    Ref00503fb0<Object016b85e0> node378; /* +0x378 */
    u8 unknown380[0x18];
    Ref00503fb0<Object016b9108> reference398; /* +0x398 */
    Ref00503fb0<Place016a9838> reference3a0;  /* +0x3a0 */
    Name name3a8;                             /* +0x3a8 */
    u8 unknown3ac[0x4];
    Float4A offset3b0;   /* +0x3b0: a point on the place of +0x3a0 (0x416901) */
    Float4A position3c0; /* +0x3c0: the point looked at from there (0x41696c to 0x416999) */
    u8 unknown3d0[0x28];
    int unknown3f8; /* +0x3f8: +0x3c0 is looked at (0x416915) */
    u8 unknown3fc[0x4];
    int unknown400; /* +0x400: the place of +0x3a0 is looked from (0x4168ed) */
    u8 unknown404[0xc];
    NameTable<Entry016a9838_410, 64> table410; /* +0x410 */
    Ref00503fb0<Object016b9108> reference630;  /* +0x630 */
    int unknown638;                            /* +0x638 */
    u8 unknown63c[0x4];
    Float4A position640;          /* +0x640: a point (0x41d379) */
    Float4A position650;          /* +0x650: a point (0x41d380) */
    Float4A position660;          /* +0x660: where the area of +0x670 is (0x41e39a) */
    Name name670;                 /* +0x670: the area with the best score (0x41e405) */
    Array05943280<Name> names678; /* +0x678 */
    Array05943280<Name> names690; /* +0x690 */
    Array05943280<Name> names6a8; /* +0x6a8 */
    unsigned unknown6c0;          /* +0x6c0: the next name of +0x678 to look at (0x41ca48) */
    unsigned unknown6c4; /* +0x6c4: the next name to ask the world about (0x42045e, 0x4207dd) */
    /* +0x6c8: the commands put on the queue of the world, each with its run of queries at +0x10 (0x42154d
     * to 0x421560 store the vptr 0x16c7108, the header of kind 13 and size 0x30) */
    Array05943280<Object016c70f8> entries;
    float unknown6e0; /* +0x6e0 */
    float unknown6e4; /* +0x6e4: +0x6e0's value, set by restart() */
    float unknown6e8; /* +0x6e8 (0x41e14b) */
    float unknown6ec; /* +0x6ec: an angle, read for +0x6e4's in the state 2 of +0x734 (0x41e4e7) */
    float unknown6f0; /* +0x6f0: an angle (0x41e537) */
    float unknown6f4; /* +0x6f4: a distance (0x41eb0d) */
    float unknown6f8; /* +0x6f8: how near a search has to end (0x41cea1, 0x41d206) */
    float unknown6fc; /* +0x6fc: an angle within which nothing is taken off (0x41deb0) */
    float unknown700; /* +0x700: a power (0x41e06c) */
    float unknown704; /* +0x704: the factor of the nearness (0x41df7e) */
    float unknown708; /* +0x708: the factor of the facing (0x41e08a) */
    float unknown70c; /* +0x70c to +0x718: weights (0x41e12f to 0x41e196) */
    float unknown710;
    float unknown714;
    float unknown718;
    float unknown71c;    /* +0x71c (0x41e13a) */
    unsigned unknown720; /* +0x720: the parts the names of +0x678 are taken in (0x41ca51) */
    unsigned unknown724; /* +0x724: the parts the names are asked about in (0x42079f) */
    int unknown728;      /* +0x728 */
    int unknown72c;      /* +0x72c */
    u8 unknown730[0x4];
    int unknown734;                           /* +0x734 */
    Ref00503fb0<Object016b9108> reference738; /* +0x738 */
    Ref00503fb0<Object016b9108> reference740; /* +0x740 */
    Ref00503fb0<Object016b9108> reference748; /* +0x748 */
    Name name750;                             /* +0x750 */
    Ref00503fb0<Object016b85e0> node758;      /* +0x758 */
    Ref00503fb0<Object016b85e0> node760;      /* +0x760 */
    u8 unknown768[0x8];
    Ref00503fb0<Object016b9108> reference770; /* +0x770 */
    u8 unknown778[0x18];
    Array05943280<Name> names790; /* +0x790 */
    /* +0x7a8: the points of each search (FUN_003e4090 appends them) */
    Array05943280<Array01343a80<Vector4>> lists7a8;
    float unknown7c0;                        /* +0x7c0: the smaller of the two angles (0x41e540) */
    float unknown7c4;                        /* +0x7c4: the angle itself (0x41e549) */
    Array05943280<Named00415d50> records7c8; /* +0x7c8 */
    /* +0x7e0: plain values: the destructor frees the block alone, clear()
     * clears its count at +0x7e8; FUN_00422a30 appends to it (0x41d885) */
    Array05943280<Record00422a30> lines7e0;
    u8 unknown7f8[0x8];
};

#endif
