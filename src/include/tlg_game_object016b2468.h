/* src/include/tlg_game_object016b2468.h: the class whose vtable is at
 * 0x16b2468 (game region; docs/TARGETS.md). The field names without a hex
 * suffix are the type registration's (FUN_002370b0 at 0x24b9b9); the rest are
 * derived. */
#ifndef TLG_GAME_OBJECT016B2468_H
#define TLG_GAME_OBJECT016B2468_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016b2430.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7348.h"
#include "tlg_game_part0134af20.h"
#include "tlg_simd.h"

/* derived names: the object FUN_00a7eaa0 is handed (its second argument)
 * as FUN_00a82c70 reads it: a point at +0x50. The class is not traced (the
 * name's index at +0xc, pointers at +0x118 and +0x138 in FUN_00a7eaa0). */
struct Holder00a82c70 { /* derived name */
    u8 unknown0[0x50];  /* +0x0: not traced */
    Float4A unknown50;  /* +0x50 */
};

/* derived names: the class whose vtable is at 0x16b2468
 * (config/vtables.derived.base.txt, stored by FUN_00a7d7e0 FUN_00a7e620),
 * the type FUN_002370b0 registers as "Ai2AreaInformation" (0x5828c88,
 * 0x3b0 bytes; regs.txt), held by the condor at +0x6f8 (`mov edi, 0x3b0` before operator new in its creator
 * FUN_00a7d680), derived from Object016b9108 (`call 0xcb6310` first in the
 * constructor; the root's destructor in line last in the destructor). Its
 * complete destructor FUN_00a7e620 frees the two blocks and empties the
 * three reference arrays, then the members' destructors run last first (the
 * two shape objects' in line); FUN_00a7ea80, slot 1, is the deleting one.
 * The destructor is the class's key function, so its file
 * (leaf_00a7e620.cpp) emits the vtable. */
class Object016b2468 : public Object016b9108 /* derived name */
{
  public:
    explicit Object016b2468(const Name &name); /* FUN_00a7d7e0 */
    virtual ~Object016b2468();

    /* FUN_00a82c70 (leaf_00a7e620.cpp), called twice by FUN_00a7eaa0 */
    void FUN_00a82c70(Holder00a82c70 *holder, Float4A point, int reset); /* derived name */

    /* FUN_00a82880 (leaf_00a7e620.cpp), tail-called by FUN_00a7eaa0 and
     * called by FUN_003073c0 */
    void FUN_00a82880(Holder00a82c70 *holder); /* derived name */

    /* the radial rays at +0x90: a script function (FUN_00336820) tests
     * the count, then searches the second and the first */
    const RefArray0134f620<Object016b2430> &areas() const /* derived name */
    {
        return references90;
    }

    /* the registered margin at +0x40, read by a script function
     * (FUN_002e9a20, 0x2e9d09) */
    float getUpperHeightMargin() const /* derived name */
    {
        return upperHeightMargin;
    }

  private:
    Name name24;     /* +0x24: zero from the constructor */
    int unknown28;   /* +0x28: 1 from FUN_00a82c70 */
    int divideLevel; /* +0x2c: four times it, 4 at least, is +0x30 */
    /* +0x30: the count of the entries and of the records (`mov ebx,
     * [r13+0x30]` zero-extended before the new[], the loops `jb`) */
    unsigned divide;
    float range;                                   /* +0x34: handed to the four objects at +0x78 */
    float heightUnder;                             /* +0x38: the point's y (FUN_00a82c70) */
    float heightUpper;                             /* +0x3c: the same */
    float upperHeightMargin;                       /* +0x40 */
    float underHeightMargin;                       /* +0x44 */
    int unknown48;                                 /* +0x48: 0 from the constructor */
    u8 unknown4c[0x4];                             /* +0x4c: not traced */
    Float4A unknown50;                             /* +0x50: the point FUN_00a82c70 is handed */
    Float4A unknown60;                             /* +0x60: the holder's point */
    float restartDistance;                         /* +0x70 */
    u8 unknown74[0x4];                             /* +0x74: not traced */
    RefArray0134f620<Object016b2430> references78; /* +0x78 */
    RefArray0134f620<Object016b2430> references90; /* +0x90 */
    /* +0xa8: new[] of divide (FUN_013455b0 for each, the 16-byte cookie) */
    Member013455b0 *entriesa8;
    u32 *blockb0;             /* +0xb0: new[] of divide 4-byte elements, not traced */
    Array01343a80<Vec4> path; /* +0xb8 */
    int unknownd0;            /* +0xd0: 0 from FUN_00a82c70 */
    int floorHightCount;      /* +0xd4: 8 from the constructor (one 8-byte store with +0xd0) */
    float floorHightRadius;   /* +0xd8 */
    u8 unknowndc[0x4];        /* +0xdc: not traced */
    /* +0xe0: emptied with no room by the constructor (the reallocation's
     * alignment 0x10) */
    Array01343a80<Vec4> floorHeights;
    /* +0xf8, +0x100: "Ai2AreaInfoResult" (the registration's kind 12) */
    AtomicRef0045c470<Object016b9108> referencef8;
    AtomicRef0045c470<Object016b9108> reference100;
    /* +0x108, +0x138: "Ai2DistanceInformation" (the registration's kind 12, a list) */
    RefArray0134f620<Object016b23f8> references108;
    Array01343a80<Ref00503fb0<Object016b9108>> references120; /* +0x120 */
    RefArray0134f620<Object016b23f8> references138;
    int canUseInfosSortedByAngle; /* +0x150: 0 from FUN_00a82c70 when asked */
    u8 unknown154[0xc];           /* +0x154: not traced */
    Float4A unknown160;           /* +0x160: zero from FUN_00a82c70 when asked */
    float scoreAverage;           /* +0x170 */
    float safeAverage;            /* +0x174 */
    float safetyMargin;           /* +0x178 */
    int restartRequest;           /* +0x17c: 0 from FUN_00a82c70; FUN_00a7eaa0 compares it with 1 */
    int isNarrow;                 /* +0x180 */
    int isClose;                  /* +0x184 */
    int isFailure;                /* +0x188 */
    int excludeRight;             /* +0x18c */
    int excludeLeft;              /* +0x190 */
    float closeBodyRadius;        /* +0x194 */
    float apvLimitAngle;          /* +0x198 */
    float apvLimitRadiusMin;      /* +0x19c */
    float apvLimitRadiusMax;      /* +0x1a0 */
    int unknown1a4;               /* +0x1a4: 0 from the constructor */
    u8 unknown1a8[0x8];           /* +0x1a8: not traced */
    Object0134a810 shape1b0;      /* +0x1b0 (vptr 0x16c7338) */
    Object016c7348 member240;     /* +0x240 (vptr 0x16c7358) */
    Object0134b370 shape280;      /* +0x280 (vptr 0x16c7448) */
    int unknown3a0;               /* +0x3a0: 0 from the constructor */
    int unknown3a4;               /* +0x3a4: 0 from FUN_00a82c70 */
    u8 unknown3a8[0x8];           /* +0x3a8: not traced */
};

#endif
