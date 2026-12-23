/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived names: the node FUN_0094a290 copies (FUN_0092c9d0); the fields
 * are those the copy has set. The rest is not traced. */
class Node0092c9d0 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10(); /* derived name; not traced */

    u8 unknown238[0x20];
    AtomicRef0045c470<Object016b9108> held258; /* +0x258 */
    u8 unknown260[0x17];
    u8 flags277; /* +0x277 */
    u8 unknown278[0x8];
    u8 flags280; /* +0x280 */
    u8 unknown281[0x203];
    float unknown484; /* +0x484 */
    float unknown488; /* +0x488 */
    u8 unknown48c[0x8];
    int unknown494; /* +0x494 */
};

/* derived names: the copy placed at a position and a rotation (the
 * source's +0x140 and +0x120), and the call made on it under the world's
 * reader lock; neither is traced */
void FUN_00c58450(Object016b85e0 *node, const Float4A &unknown140, const Float4A &unknown120);
int FUN_00c569b0(Object016b85e0 *node, int value); /* derived name */

/* derived name: a node with a parent copied (with the next value of the
 * counter, none when its type may not be copied) under the same parent at
 * the node's place, the copy's reference at +0x258 emptied, its flags and
 * values set, then its slot 10 */
void FUN_0092c9d0(Node0092c9d0 *self) /* derived name */
{
    Object016b85e0 *parent = self->parent;
    if (!parent)
        return;
    Object016b9108 *made = 0;
    if (!(self->type->flags & 2))
        made = FUN_00cb8ac0(self->type, 1, self, __sync_add_and_fetch(&D_5945a14, 1));
    Node0092c9d0 *copy = static_cast<Node0092c9d0 *>(made);
    copy->held258.clear();
    FUN_00c55dd0(copy, parent, 0);
    copy->flags16 |= 1;
    FUN_00c58450(copy, self->unknown140.xyzw, self->unknown120);
    D_5938c40->world->lockRead();
    FUN_00c569b0(copy, 0);
    D_5938c40->world->unlockRead();
    copy->unknown24 |= 0x800;
    copy->flags277 |= 0x40;
    copy->flags280 |= 1;
    copy->unknown484 = -1.0f;
    copy->unknown488 = -1.0f;
    copy->unknown494 = 0;
    copy->slot10();
}
