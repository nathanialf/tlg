/* src/include/tlg_game_node0086b4d0.h: a node of a runner, stepped with a
 * context (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NODE0086B4D0_H
#define TLG_GAME_NODE0086B4D0_H

#include "tlg_game_array.h"
#include "tlg_game_object01347c00.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object the pointer at 0x5938c40 holds, as read here:
 * the int at +0x1a8 handed to every child */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x1a8];
    int unknown1a8; /* +0x1a8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: a child: slot 5 runs it on the context's object, the int
 * at +0x48 not zero when it is still running */
class Child0086b4d0 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void run(int value, Object016b9108 *object); /* derived name */

    u8 unknown8[0x40];
    int running; /* +0x48 */
};

/* derived names: a node, a named object (looked up by name as one of the
 * type at 0x581d9e0 by FUN_00857b20): flags at +0x24 (bit 0 done, bit 1
 * stops when a child has finished), its children at +0x28, slot 5 runs the
 * node itself */
class Node0086b4d0 : public Object016b9108 /* derived name */
{
  public:
    virtual int run(Object01347c00 *context); /* derived name */

    /* derived name: the children run, then (unless none is still running,
     * or one has finished and bit 1 is set) the node: 1 when bit 0 is set,
     * else what its own run returns. In line in FUN_0086b4d0 and in
     * FUN_00857b20 (0x857d25 to 0x857db9) */
    int step(Object01347c00 *context)
    {
        const unsigned count = children.size();
        int running = 0;
        int finished = 0;
        for (unsigned i = 0; i < count; ++i) {
            children.at(i)->run(D_5938c40->unknown1a8, context->unknown0.get());
            if (children.at(i)->running != 0)
                running = 1;
            else
                finished = 1;
        }
        if (count != 0 && !running)
            return 0;
        const unsigned state = nodeFlags;
        if (finished && (state & 2))
            return 0;
        if (state & 1)
            return 1;
        return run(context);
    }

    unsigned nodeFlags;                      /* +0x24 */
    Array05943280<Child0086b4d0 *> children; /* +0x28 */
};

#endif
