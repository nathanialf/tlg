/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_electricitylocator.h"
#include "tlg_game_findnode.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mode00ac1020.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the component of the type D_5946a58 points to, as seen
 * from here: a mode at +0xac and a weight at +0xbc, each change marked in
 * the object's flags (0x10 and 2) */
struct Component00ac5030 : Object01343880 { /* derived name */
    u8 unknown34[0x78];
    int mode; /* +0xac */
    u8 unknownb0[0xc];
    float weight; /* +0xbc */
};

/* derived names: the object FUN_00ac34f0 lets go of a node through this:
 * the node held at +0x20 */
struct Owner00ac5030 { /* derived name */
    u8 unknown0[0x8];
    Handle00acd950 *unknown8; /* +0x8: the modes' handle, the soldier first (FUN_00ac5be0) */
    u8 unknown10[0x10];
    Ref00503fb0<Object016b85e0> node; /* +0x20 */
};

extern const Type00503fb0 *D_5946a58; /* derived name */
extern const Type00503fb0 *D_581b260; /* derived name: ElectricityLocator's type */
extern const Name D_57d5368;          /* derived name: the joint's name */
extern const Name D_582b830;          /* derived name: the name of the transit's locator nodes */
extern const Name D_582b838;          /* derived name: the locator name they are given */
extern const char D_15c9d96[11];

void FUN_00ac5be0(Owner00ac5030 *self);  /* derived name */
void FUN_0048f5e0(Object016b85e0 *node); /* derived name */

/* derived name: the node let go of: its component of D_5946a58's type put
 * back in mode 1 (unless the node hangs from a parent named "jt_AttachA")
 * and to a weight of 1, then FUN_0048f5e0 on the node and the reference
 * emptied */
void FUN_00ac5030(Owner00ac5030 *self)
{
    FUN_00ac5be0(self);
    if (!self->node.get())
        return;
    Component00ac5030 *component =
        static_cast<Component00ac5030 *>(self->node.get()->component(D_5946a58));
    if (component) {
        Object016b85e0 *node = self->node.get();
        if (!node || !node->parent || !(node->parent->name210 == Name(D_15c9d96, false))) {
            if (component->mode != 1) {
                component->mode = 1;
                component->flags |= 0x10;
            }
        }
        if (fabsf(component->weight - 1.0f) > 0.0001f) {
            component->weight = 1.0f;
            component->flags |= 2;
        }
    }
    FUN_0048f5e0(self->node.get());
    self->node.clear();
}

/* derived names: the soldier's helmet let go of: under the joint the name at
 * 0x57d5368 names, the child named "SoldierHelmet_ElectricityTransit"
 * (findChild, under the world's reader lock); each
 * child of that named by the name at 0x582b830 has its electricity locator
 * given the name at 0x582b838 as its locator's and marked (flag 1) */
void FUN_00ac5be0(Owner00ac5030 *self) /* derived name */
{
    const SimpleSoldierAi2Ext *soldier = self->unknown8->owner;
    if (!soldier->skeleton.model)
        return;
    Joint0148a5e0 *joint = soldier->skeleton.joint(D_57d5368);
    if (!joint)
        return;
    Object016b85e0 *transit = static_cast<Object016b85e0 *>(
        findChild(Name("SoldierHelmet_ElectricityTransit", false), joint));
    if (!transit)
        return;
    const unsigned count = transit->children.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016b85e0 *child = transit->childAt(i);
        if (child->name210 == D_582b830) {
            ElectricityLocator *locator =
                static_cast<ElectricityLocator *>(child->component(D_581b260));
            if (locator) {
                locator->locatorName = D_582b838;
                locator->flags |= 1;
            }
        }
    }
}
