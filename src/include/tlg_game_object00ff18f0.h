/* src/include/tlg_game_object00ff18f0.h: the class that places the two hands
 * of a lift on the edges found near them, one copy in each of two units
 * (vtables at 0x16c05d8 and 0x16c2780, config/vtables.derived.base.txt; game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00FF18F0_H
#define TLG_GAME_OBJECT00FF18F0_H

#include "tlg_types.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_edge013e9b40.h"
#include "tlg_game_object016d5140.h"

/* derived names: stored by the constructor FUN_00ffe8c0 and by the
 * destructors FUN_00ff18f0 and FUN_00ff1910. The destructor is the class's
 * key function. */
class Object00ff18f0 /* derived name */
{
  public:
    virtual ~Object00ff18f0();
    virtual void slot2(); /* derived name: not traced */
    virtual void slot3(); /* derived name: FUN_00ff1940 fills the edges, not traced */
    virtual void slot4(); /* derived name: not traced */
    virtual void slot5(Object016d5140 *fade); /* derived name: FUN_00ff2bf0 */
    virtual void slot6(Object016d5140 *fade, void *answer,
                       int joint); /* derived name: FUN_00ff0450 */
    virtual void slot7();          /* derived name: not traced */

  private:
    Joints01260be0 *joints;       /* +0x8 */
    Joint013eb0a0 *root;          /* +0x10 */
    Reference01260be0 *reference; /* +0x18 */
    u8 unknown20[0x70];
    int unknown90;        /* +0x90: the held node's state's (State00ff5660) */
    Object013e9b40 edges; /* +0x98: the edges in reach */
    void *unknownb0;      /* +0xb0: none, no edges are looked at (0xff2c85) */
    int kept[2];          /* +0xb8: the edge each hand took last, -1 without one */
};

/* derived names: the same class in the other unit: stored by the constructor
 * FUN_0126a510 and by the destructors FUN_0125dfc0 and FUN_0125dfe0. The
 * destructor is the class's key function. */
class Object0125dfc0 /* derived name */
{
  public:
    virtual ~Object0125dfc0();
    virtual void slot2();                     /* derived name: not traced */
    virtual void slot3();                     /* derived name: FUN_0125e010, not traced */
    virtual void slot4();                     /* derived name: not traced */
    virtual void slot5(Object016d5140 *fade); /* derived name: FUN_0125f2c0 */
    virtual void slot6(Object016d5140 *fade, void *answer,
                       int joint); /* derived name: FUN_0125cb20 */
    virtual void slot7();          /* derived name: not traced */

  private:
    Joints01260be0 *joints;       /* +0x8 */
    Joint013eb0a0 *root;          /* +0x10 */
    Reference01260be0 *reference; /* +0x18 */
    u8 unknown20[0x70];
    int unknown90;        /* +0x90 */
    Object013e9b40 edges; /* +0x98 */
    void *unknownb0;      /* +0xb0 */
    int kept[2];          /* +0xb8 */
};

/* derived names: the target entries' weights: the two hands', the third 0
 * (the two are read before it is stored, 0xff2e21 to 0xff2e3d) */
struct EntryWeights00ff2bf0 { /* derived name */

    EntryWeights00ff2bf0(float first, float second)
    {
        weights[2] = 0.0f;
        weights[0] = first;
        weights[1] = second;
    }

    float weights[3];
};

/* derived names: a box by its lowest and highest corners */
struct Box00ff2bf0 { /* derived name */

    Box00ff2bf0() : low(1e9f, 1e9f, 1e9f, 1.0f), high(-1e9f, -1e9f, -1e9f, 1.0f) {}

    void add(float x, float y, float z) /* derived name */
    {
        low = Float4(least(x, low.x), least(y, low.y), least(z, low.z), low.w);
        high = Float4(greatest(x, high.x), greatest(y, high.y), greatest(z, high.z), high.w);
    }

    static float least(float a, float b) /* derived name */
    {
        return b < a ? b : a;
    }

    static float greatest(float a, float b) /* derived name */
    {
        return b > a ? b : a;
    }

    /* its corners moved out */
    void grow(float x, float y, float z) /* derived name */
    {
        add(high.x + x, high.y + y, high.z + z);
        add(low.x - x, low.y - y, low.z - z);
    }

    /* the box a node's state gives, moved to the node, lies outside this one:
     * the node's lanes are read at the node's own address (0xff31f6), not
     * through the reference to its position its caller names before (0xff3295);
     * both corners are made before the first test (the base's tests, 0xff31f6 to
     * 0xff328f, are x low and then the other five backwards) */
    bool misses(const Object016b85e0 &node, const State00ff5660 &state) const /* derived name */
    {
        const Float4 lowest(node.unknown120.x + state.low.x, node.unknown120.y + state.low.y,
                            node.unknown120.z + state.low.z, 1.0f);
        const Float4 highest(node.unknown120.x + state.high.x, node.unknown120.y + state.high.y,
                             node.unknown120.z + state.high.z, 1.0f);
        return lowest.x > high.x || lowest.y > high.y || highest.x < low.x || highest.y < low.y ||
               lowest.z > high.z || highest.z < low.z;
    }

    Float4 low;
    Float4 high;
};

#endif
