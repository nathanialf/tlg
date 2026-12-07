/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"

extern Type00503fb0 *D_581b510; /* derived name: the "AreaFx" component's type */

/* derived name: the next component from `next` on of the type D_581b510
 * points to whose int at +0x30 is non-zero; 0 when none is */
static inline GameObjectExt *findLive(Object016b85e0 *node, unsigned &next) /* derived name */
{
    for (Component00503fb0 *component = node->findComponent(D_581b510, next); component;
         component = node->findComponent(D_581b510, next))
        if (component->unknown30 != 0)
            return static_cast<GameObjectExt *>(component);
    return 0;
}

/* derived name: the same with bit 0 of its flags (+0x5c) clear as well (as
 * leaf_01003640.cpp's findActive) */
static inline GameObjectExt *findActive(Object016b85e0 *node, unsigned &next) /* derived name */
{
    for (Component00503fb0 *found = node->findComponent(D_581b510, next); found;
         found = node->findComponent(D_581b510, next)) {
        GameObjectExt *component = static_cast<GameObjectExt *>(found);
        if (!(component->flags5c & 1) && component->unknown30 != 0)
            return component;
    }
    return 0;
}

// NONMATCHING: mini (with func_00503fb0.cpp) 622 bytes against 639, every block in the base's order;
// registers only: the base keeps the name in r13 and `next` in r14 (here r14 and r13), and around the
// unmarked loop's first search it moves the name to rbx for the type (`mov rbx, r13; mov r13, [rip]`
// ... `mov r13, rbx`, 0x2a4710, 0x2a4785). One loop with the mark test under `skipMarked` is not
// unswitched (545 bytes).
GameObjectExt *FUN_002a45c0(Object016b85e0 *node, const Name *name, int skipMarked)
{
    if (!node)
        return 0;
    unsigned next = 0;
    if (skipMarked) {
        while (GameObjectExt *component = findActive(node, next))
            if (component->name == *name)
                return component;
    } else {
        while (GameObjectExt *component = findLive(node, next))
            if (component->name == *name)
                return component;
    }
    return 0;
}
