/* src/include/tlg_game_object016d2178.h: the class whose vtable is at 0x16d2178
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016D2178_H
#define TLG_GAME_OBJECT016D2178_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_indices00d10a20.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rdnode.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d2178
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d0df00
 * and its destructor FUN_013b4d70), 0x900 bytes (its factory FUN_00d0dda0),
 * derived from Object016b85e0 (the constructor first calls 0xc55320). The
 * type registered with that factory (0xe4ba65, FUN_00e10cd0) is "Ragdoll",
 * parent "Entity", and names seven fields: active (+0x238, an int), RdNode
 * (+0x240), parentIndices (+0x260), Constraint (+0x278),
 * constraintDataIndices (+0x290), enforceBones (+0x2a8) and
 * excludeEnforceBoneNames (+0x2c0); those names are facts, every other name
 * here is derived. The destructor is implicit: its three bodies (FUN_013b4d70,
 * the jump to it at 0x13b4d40 and the deleting one at 0x13b4d50, slots 0 and
 * 1) come from the constructor's unit, which emits the vtable. The elements
 * are typed by it: references to RdNodes at +0x240, a type no other array
 * has (their release in line, 0x13b5492, where every array of the root's
 * references calls 0x134f620), the root's references at +0x278, names at
 * +0x2c0, the other arrays' blocks given back with no element destructor
 * (their elements not traced where the registration does not say). */
class Object016d2178 : public Object016b85e0 /* derived name */
{
  public:
    Object016d2178(const Name &name); /* FUN_00d0df00, leaf_00d0df00.cpp */

    /* the registered RdNode array (+0x240) */
    const Array01343a80<Ref00503fb0<class RdNode>> &rdNodes() const /* derived name */
    {
        return RdNode;
    }

    /* derived name: the RdNode a name names, null for none: its index from the table at
     * +0x4b8, negative for none. The rowed FUN_00454f40 and FUN_00455050 hold this in line,
     * with the name at 0x57d5368 */
    class RdNode *node(const Name &name) const
    {
        if (const IndexEntry00d10a20 *entry = table4b8.find(name.index)) {
            const int index = entry->value;
            if (index >= 0)
                return RdNode.at(index).get();
        }
        return 0;
    }

    int active; /* +0x238: tested by RagdollConstraintController's slot 10 (0x7acfae) */

  private:
    Array01343a80<Ref00503fb0<class RdNode>> RdNode; /* +0x240 */

  public:
    /* +0x258: the model (derived: FUN_00719c40 reads the transforms at +0x250 of what it holds,
     * 0x71a9de, and their entries at +0x10; nothing else in the tree reads it); public: that
     * function, a member of another class, tests it (0x71a10f to 0x71a11c) */
    Ref00503fb0<Model0148a5e0> held258;

    /* +0x260 and +0x278 public too: FUN_00719c40 sizes the RagdollPenetrationSolver's arrays by
     * their counts (0x71ad8a, 0x71ae84) */
    Array01343a80<int> parentIndices;                      /* +0x260 */
    Array01343a80<Ref00503fb0<Object016b9108>> Constraint; /* +0x278 */

  private:
    Array01343a80<int> constraintDataIndices;    /* +0x290 */
    Array01343a80<int> enforceBones;             /* +0x2a8 */
    Array01343a80<Name> excludeEnforceBoneNames; /* +0x2c0 */
    void *unknown2d8;                            /* +0x2d8: null when made */
    int unknown2e0;                              /* +0x2e0: 0 when made */

  public:
    /* public: FUN_00719c40 hands them to the driver's two poses as their entries' parents
     * (0x71a9fb, 0x71aa1b) */
    Array01343a80<u32> values2e8; /* +0x2e8 */
    Array01343a80<u32> values300; /* +0x300 */

  private:
    Array01343a80<u32> values318; /* +0x318 */
    Array01343a80<u32> values330; /* +0x330 */
    Array01343a80<u32> values348; /* +0x348 */
    Array01343a80<u32> values360; /* +0x360 */
    int unknown378;               /* +0x378: 0 when made */
    Array01343a80<u32> values380; /* +0x380 */
    Array01343a80<u32> values398; /* +0x398 */
    Array01343a80<u32> values3b0; /* +0x3b0 */
    Array01343a80<u32> values3c8; /* +0x3c8 */
    Array01343a80<u32> values3e0; /* +0x3e0 */
    Array01343a80<u32> values3f8; /* +0x3f8 */

  public:
    /* +0x410; public: FUN_00719c40 brings its placements up to date and copies them into the
     * driver's second pose (0x71aa0d to 0x71aab3) */
    Object016b7e70 unknown410;

  private:
    u8 unknown468[0x8];

  public:
    /* derived names: the turn and the place a step leaves the character at, each stored whole
     * by FUN_00719c40 (0x71e7d4, 0x71e7e5). The constructor's body sets both to (0, 0, 0, 1)
     * after the tables are made: the turn's x, y and z floats of its own (0xd0e45e to
     * 0xd0e472), its w and the place copies of another unit's constants, which reach the link
     * as integers (one 16-byte store across the two at 0xd0e480, then 0xd0e488;
     * cookbook 2320) */
    Quaternion stepRotation; /* +0x470 */
    Float4A stepPosition;    /* +0x480 */

  private:
    u8 unknown490[0x20];

  public:
    /* +0x4b0: the node's snooper: released by the destructor (0x13b4f36); public: FUN_00719c40, a
     * member of another class, sets it (0x71a8b2 to 0x71a8cb), and the RagdollPenetrationSolver's
     * slots 10 and 11 test bit 0 of its requests (FUN_00d1f5a0, FUN_00d1f5d0) */
    Ref00503fb0<Object00cf14d0> held4b0;

  private:
    /* +0x4b8, +0x6d8: two tables of 64 buckets (tlg_game_nametable.h: the
     * buckets and lists cleared, then 64, 24 and the count, 0xd0e405 to
     * 0xd0e454), their entries 0x18 bytes (0xd0e422 and 0xd0e44a; the next
     * entry at +0x10, the destructor's walk, 0x13b4dc3): an RdNode's index by
     * its name (tlg_game_indices00d10a20.h's table, which node() searches) */
    IndexTable00d10a20 table4b8;
    IndexTable00d10a20 table6d8;
    u8 unknown8f8[0x8];
};

#endif
