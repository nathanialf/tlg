/* src/include/tlg_game_object016d2178.h: the class whose vtable is at 0x16d2178
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016D2178_H
#define TLG_GAME_OBJECT016D2178_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: an entry of the two tables at +0x4b8 and +0x6d8 of the
 * class below, 0x18 bytes (the tables' entry size, 0xd0e422 and 0xd0e44a):
 * the hash and the name NameTable reads, the next entry at +0x10 (the
 * destructor's walk, 0x13b4dc3); the eight bytes between are not traced. */
struct Entry016d2178 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name;         /* +0x4 */
    u8 unknown8[0x8];
    Entry016d2178 *next; /* +0x10 */
};

/* a node of the ragdoll (the RdNode array's elements): the executable
 * registers the type as "RdNode" (0x59473c0, 0x350 bytes, parent "Entity",
 * which is Object016b85e0; 0xe4abda in FUN_00e10cd0) with the fields
 * active (+0x238), boneName (+0x23c), stiffness (+0x244), damping (+0x248)
 * and rdNodeFlags (+0x24c); those names are facts, the rest of the node is
 * not traced */
class RdNode059473c0 : public Object016b85e0 /* derived name */
{
  public:
    int active;      /* +0x238 */
    Name boneName;   /* +0x23c: the skeleton's bone it follows (FUN_00d4a7a0) */
    float stiffness; /* +0x244 */
    float damping;   /* +0x248 */
    u32 rdNodeFlags; /* +0x24c */
};

/* derived names: the class whose vtable is at 0x16d2178
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d0df00
 * and its destructor FUN_013b4d70), 0x900 bytes (its factory FUN_00d0dda0),
 * derived from Object016b85e0 (the constructor first calls 0xc55320). The
 * type registered with that factory (0xe4ba65, FUN_00e10cd0) is "Ragdoll",
 * parent "Entity", and names seven fields: active (+0x238, an int), RdNode
 * (+0x240), parentIndices (+0x260), Constraint (+0x278),
 * constraintDataIndices (+0x290), enforceBones (+0x2a8) and
 * excludeEnforceBoneNames (+0x2c0); those names are facts, every other name
 * here is derived. The elements are typed by the destructor: references
 * released one by one at +0x240, the root's references at +0x278 (0x134f620),
 * names at +0x2c0, the other arrays' blocks given back with no element
 * destructor (their elements not traced where the registration does not
 * say). */
class Object016d2178 : public Object016b85e0 /* derived name */
{
  public:
    Object016d2178(const Name &name); /* FUN_00d0df00, leaf_00d0df00.cpp */
    virtual ~Object016d2178();        /* FUN_013b4d70, not written */

    /* the registered RdNode array (+0x240): each a counted reference to an
     * RdNode059473c0 */
    const Array01343a80<Ref00503fb0<Object016b9108>> &rdNodes() const /* derived name */
    {
        return RdNode;
    }

  private:
    int active;                                            /* +0x238 */
    Array01343a80<Ref00503fb0<Object016b9108>> RdNode;     /* +0x240 */
    Ref00503fb0<Object016b9108> held258;                   /* +0x258 */
    Array01343a80<int> parentIndices;                      /* +0x260 */
    Array01343a80<Ref00503fb0<Object016b9108>> Constraint; /* +0x278 */
    Array01343a80<int> constraintDataIndices;              /* +0x290 */
    Array01343a80<int> enforceBones;                       /* +0x2a8 */
    Array01343a80<Name> excludeEnforceBoneNames;           /* +0x2c0 */
    void *unknown2d8;                                      /* +0x2d8: null when made */
    int unknown2e0;                                        /* +0x2e0: 0 when made */
    Array01343a80<u32> values2e8;                          /* +0x2e8 */
    Array01343a80<u32> values300;                          /* +0x300 */
    Array01343a80<u32> values318;                          /* +0x318 */
    Array01343a80<u32> values330;                          /* +0x330 */
    Array01343a80<u32> values348;                          /* +0x348 */
    Array01343a80<u32> values360;                          /* +0x360 */
    int unknown378;                                        /* +0x378: 0 when made */
    Array01343a80<u32> values380;                          /* +0x380 */
    Array01343a80<u32> values398;                          /* +0x398 */
    Array01343a80<u32> values3b0;                          /* +0x3b0 */
    Array01343a80<u32> values3c8;                          /* +0x3c8 */
    Array01343a80<u32> values3e0;                          /* +0x3e0 */
    Array01343a80<u32> values3f8;                          /* +0x3f8 */
    Object016b7e70 unknown410;                             /* +0x410 */
    u8 unknown468[0x8];
    /* +0x470: three floats, four floats and one float the constructor's
     * body sets to (0, 0, 0), the x axis FLOAT4_X (1, 0, 0, 0: one 16-byte
     * store of integers, `mov eax, 0x3f800000; vmovd xmm0, eax` at
     * 0xd0e43b, cookbook 2320) and 1 after the tables are made */
    float unknown470[3];
    Float4 unknown47c;
    float unknown48c;
    u8 unknown490[0x20];
    Ref00503fb0<Object016b9108> held4b0; /* +0x4b0: released by the destructor (0x13b4f36) */
    /* +0x4b8, +0x6d8: two tables of 64 buckets (tlg_game_nametable.h: the
     * buckets and lists cleared, then 64, 24 and the count, 0xd0e405 to
     * 0xd0e454) */
    NameTable<Entry016d2178, 64> table4b8;
    NameTable<Entry016d2178, 64> table6d8;
    u8 unknown8f8[0x8];
};

#endif
