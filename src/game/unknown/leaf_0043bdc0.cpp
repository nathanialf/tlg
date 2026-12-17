/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0092cba0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_target004ad600.h"

extern const Name D_57d522c;    /* derived name: the joint's name */
extern const Name D_57d5230;    /* derived name: the child's name */
extern Type00503fb0 *D_5820840; /* derived name: the child's type */

/* derived names: the marker component (leaf_00ad11a0.cpp's
 * Component057d4a68): the skeleton of its model at +0xc0 and the state
 * FUN_0043bdc0 keeps at +0x49d */
struct Component0043bdc0 : Object01343880 /* derived name */
{
    u8 unknown34[0x8c];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
    u8 unknownc8[0x3d5];
    bool unknown49d; /* +0x49d */
};

/* derived names: the component's state at +0x49d set to `t` when it
 * changes, with the record at +0x88 of the game's record at +0x900 holding
 * an object at +0x90 and the component's model holding the joint the Name
 * at 0x57d522c names. The joint's child named by the Name at 0x57d5230,
 * searched under the world's reader lock, of the type at 0x5820840: for
 * `t`, one is made when there is none (under the empty name, mode 1, then
 * named, given the record's object at +0x260 and made the joint's child)
 * and its slot 10 called; otherwise its slot 14 is called with 1. Called
 * by FUN_00ad1ad0 for a marker event. */
void FUN_0043bdc0(Object01343880 *component, bool t) /* derived name */
{
    Component0043bdc0 *self = static_cast<Component0043bdc0 *>(component);
    if (t == self->unknown49d)
        return;
    Counted00c14bc0 *held = D_57c9390->unknown38->unknown900->unknown88->held90.get();
    if (!held)
        return;
    if (!self->skeleton.model)
        return;
    Joint0148a5e0 *joint = self->skeleton.joint(D_57d522c);
    if (!joint)
        return;
    D_5938c40->world->lockRead();
    Object016b9108 *found = 0;
    for (Ref00503fb0<Object016b9108> *child = joint->children.begin(),
                                     *end = child + joint->children.size();
         child != end; ++child) {
        Object016b9108 *object = child->get();
        if (object && static_cast<Object016b85e0 *>(object)->name210 == D_57d5230) {
            found = object;
            break;
        }
    }
    D_5938c40->world->unlockRead();
    Object0092cba0 *node =
        found && found->isKindOf(D_5820840) ? static_cast<Object0092cba0 *>(found) : 0;
    if (t) {
        if (!node) {
            node = static_cast<Object0092cba0 *>(FUN_00cbc5a0(D_5945a38, D_5820840, Name(), 1));
            if (node) {
                node->name210 = D_57d5230;
                FUN_0092cba0(node, static_cast<Value0092cba0 *>(held));
                FUN_00c55dd0(
                    node, static_cast<Object016b85e0 *>(static_cast<Object016b9108 *>(joint)), 0);
            }
        }
        if (node)
            node->slot10();
    } else if (node) {
        node->slot14(1);
    }
    self->unknown49d = t;
}
