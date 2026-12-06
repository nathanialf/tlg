/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the node of the type the pointer at 0x5820840 holds (as
 * leaf_00455310.cpp's): its slot 10 and its flags at +0x280 */
class Node00455180 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10(); /* derived name */

    u8 unknown238[0x48];
    u8 flags280; /* +0x280 */
};

extern const Name D_57d5370;    /* derived name: the node's name */
extern Type00503fb0 *D_5820840; /* derived name: the node's type */
extern const char D_156d7eb[9]; /* derived name: the parent's name */

Object016b85e0 *FUN_0048fe20(const Name &name, Object016b85e0 *node);

/* derived names: in the tree under `root`, the node named by the Name at
 * 0x57d5370 is looked up (FUN_0048fe20) under the world's reader lock;
 * when it is of the type the pointer at 0x5820840 holds (or one derived
 * from it), its slot 10 is called, it is made a child (flags 1) of the
 * object the string at 0x156d7eb names when this thread may use it and its
 * bit 0 at +0x24 is set, else of the world, and it is marked: bit 0 at
 * +0x280, 0x800 at +0x24 */
void FUN_00455180(Object016b85e0 *root) /* derived name */
{
    if (!root)
        return;
    D_5938c40->world->lockRead();
    Object016b85e0 *found = FUN_0048fe20(D_57d5370, root);
    D_5938c40->world->unlockRead();
    if (!found || !found->isKindOf(D_5820840))
        return;
    Node00455180 *node = static_cast<Node00455180 *>(found);
    node->slot10();
    Object016b85e0 *owner = static_cast<Object016b85e0 *>(usableNamed(Name(D_156d7eb, false)));
    Object016b85e0 *parent = reinterpret_cast<Object016b85e0 *>(D_5938c40->world);
    if (owner && (owner->unknown24 & 1))
        parent = owner;
    FUN_00c55dd0(node, parent, 1);
    node->flags280 |= 1;
    node->unknown24 |= 0x800;
}
