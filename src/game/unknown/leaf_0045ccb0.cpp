/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

extern const Name D_57d5368;    /* derived name: the joint's name */
extern const Name D_57d54a0;    /* derived name: the child's name */
extern Type00503fb0 *D_5820840; /* derived name: the child's type */

/* derived names: a node of the type D_5820840 points to: slot 10 takes no
 * argument, slot 14 the value (neither traced) */
class Node0045ccb0 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10();          /* derived name */
    virtual void slot11();          /* derived name */
    virtual void slot12();          /* derived name */
    virtual void slot13();          /* derived name */
    virtual void slot14(int value); /* derived name */
};

/* derived names: an object with a node at +0x28 and the skeleton of a model
 * at +0xc0 (leaf_0045e2c0.cpp's layout) */
struct Holder0045ccb0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node28; /* +0x28 */
    u8 unknown30[0x90];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

/* the mode passed on to the node's tree (not traced) */
void FUN_0048fd50(Object016b85e0 *node, int mode); /* derived name */

/* derived names: the child named by the Name at 0x57d54a0 of the joint the
 * Name at 0x57d5368 names, searched under the world's reader lock; when it
 * is of the type at 0x5820840 its slot 10 is called for the mode 1, else
 * its slot 14 with the value; then the mode is passed to FUN_0048fd50 with
 * the node at +0x28. Nothing is done without the model or the joint. */
void FUN_0045ccb0(Holder0045ccb0 *holder, int mode, int value) /* derived name */
{
    if (!holder->skeleton.model)
        return;
    Joint0148a5e0 *joint = holder->skeleton.joint(D_57d5368);
    if (!joint)
        return;
    D_5938c40->world->lockRead();
    Object016b9108 *found = 0;
    for (Ref00503fb0<Object016b9108> *child = joint->children.begin(),
                                     *end = child + joint->children.size();
         child != end; ++child) {
        Object016b9108 *object = child->get();
        if (object && static_cast<Object016b85e0 *>(object)->name210 == D_57d54a0) {
            found = object;
            break;
        }
    }
    D_5938c40->world->unlockRead();
    if (found && found->isKindOf(D_5820840)) {
        if (mode == 1)
            static_cast<Node0045ccb0 *>(found)->slot10();
        else
            static_cast<Node0045ccb0 *>(found)->slot14(value);
    }
    if (holder->node28)
        FUN_0048fd50(holder->node28, mode);
}
