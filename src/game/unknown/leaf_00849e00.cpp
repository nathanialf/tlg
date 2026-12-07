/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeff0.h"
#include "tlg_game_object016b4c08.h"

/* derived name: the type of Object016b4c08 (its creator FUN_00b0e3c0 leaves
 * it for the root's constructor) */
extern Type00503fb0 *D_5831938;

/* derived name: the component of Object016b4c08's type a node holds */
static Object016b4c08 *priorityComponent(Object016b85e0 *node)
{
    return static_cast<Object016b4c08 *>(static_cast<Object016b9108 *>(node->component(D_5831938)));
}

/* derived name: a node offered for the reference at +0xd8. With a node held
 * and one offered, the offer wins only while the array at +0x98 is not
 * empty and its component of Object016b4c08's type holds a greater
 * priority than the held node's (each found under the node's reader lock,
 * 0x849e41 and 0x849e9e); with either missing, anything but the same
 * pointer is taken. The reference is set by compare-and-swap; the answer
 * is whether it was. */
// NONMATCHING: 648 bytes for 662 in a probe with func_00503fb0.cpp and leaf_0139e0d0.cpp (both sets and both searches the base's); left: the answer, which the base keeps in r14 from before the array's test (`xor r14d, r14d` once, `mov r14d, 1` after each exchange) where this build materialises each constant at its return, and with it `this` spilled (the base) against the first found component (here)
int Object016aeff0::offer(Object016b85e0 *node)
{
    if (node && heldd8.get()) {
        Object016b4c08 *offered = priorityComponent(node);
        Object016b4c08 *held = priorityComponent(heldd8.get());
        if (refs98.size() == 0 || held->priority() >= offered->priority())
            return 0;
        heldd8.set(node);
        return 1;
    }
    if (node == heldd8.get())
        return 0;
    heldd8.set(node);
    return 1;
}
