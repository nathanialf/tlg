/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cbdb30.h"

/* derived names: the component the reference at +0x238 holds, seen from
 * here: flags at +0x38 after the component's own fields; its class is not
 * traced */
struct Held00cbd9b0 : Component00503fb0 { /* derived name */
    int unknown34;                        /* +0x34 */
    unsigned flags38;                     /* +0x38: bit 0 set by FUN_00cbd9b0 */
};

/* derived name: tlg_game_object00cbdb30.h says what it does */
void FUN_00cbd9b0(Object00cbdb30 *object)
{
    if (!object->held238.get())
        return;
    static_cast<Held00cbd9b0 *>(object->held238.get())->flags38 |= 1;
    const Object016b85e0 *node = static_cast<Held00cbd9b0 *>(object->held238.get())->node;
    object->setPosition(node->position);
    object->setRotation(node->rotation);
    object->setScale(node->scale);
    object->localMin = node->localMin;
    object->localMax = node->localMax;
    object->flags |= 4;
    object->unknown240 = 0;
}
