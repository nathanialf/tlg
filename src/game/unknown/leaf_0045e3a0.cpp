/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: in the tree under `root`, the node named by the Name at
 * 0x57d54a8 is looked up (FUN_0048fe20) under the world's reader lock; its
 * component of the type D_57db090 points to gets bit 0 of its flags at
 * +0x4c cleared and its name at +0x88 set to the Name at 0x57d54ac. */
extern const Name D_57d54a8;    /* derived name: the node's name */
extern const Name D_57d54ac;    /* derived name: the name given */
extern Type00503fb0 *D_57db090; /* derived name: the component's type */

/* derived names: the component of the type D_57db090 points to, as far as
 * this function writes it */
struct Component0045e3a0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x28];
    u8 flags4c; /* +0x4c */
    u8 unknown4d[0x3b];
    Name name88; /* +0x88 */
};

Object016b85e0 *FUN_0048fe20(const Name &name, Object016b85e0 *node);

void FUN_0045e3a0(Object016b85e0 *root) /* derived name */
{
    if (!root)
        return;
    D_5938c40->world->lockRead();
    Object016b85e0 *found = FUN_0048fe20(D_57d54a8, root);
    D_5938c40->world->unlockRead();
    if (!found)
        return;
    Component0045e3a0 *component = static_cast<Component0045e3a0 *>(
        static_cast<Object016b9108 *>(found->component(D_57db090)));
    if (component) {
        component->flags4c &= ~1;
        component->name88 = D_57d54ac;
    }
}
