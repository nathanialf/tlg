/* src/include/tlg_game_object016aa290.h: the class whose vtable is at
 * 0x16aa290 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA290_H
#define TLG_GAME_OBJECT016AA290_H

#include "tlg_game_node.h"
#include "tlg_game_object016aa0d0.h"

/* registered as "SoldierTargetItem" (0x497435): the class whose vtable is at 0x16aa290
 * (config/vtables.derived.base.txt, stored by FUN_004b60b0 FUN_004b6250
 * FUN_004b6380), derived from SoldierTarget. 0x80 bytes (`mov edi,
 * 0x80` before operator new in the creator). Its own fields are traced
 * where its creator FUN_004b60b0 sets them and its destructor FUN_004b6250
 * tears them down. The destructor is the class's key function
 * (leaf_004b6250.cpp), so that unit emits the vtable and the
 * destructors. */
class SoldierTargetItem : public SoldierTarget
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the 32 bytes from +0x60
     * cleared in one store (the vector and the two references, a run of zero
     * stores made one memset) */
    SoldierTargetItem(const Name &name) : SoldierTarget(name), unknown60(0.0f, 0.0f, 0.0f, 0.0f) {}

    virtual ~SoldierTargetItem();

    /* the node the check looks at, usable when its bit 0 at +0x24 is set
     * (FUN_004b63e0 and FUN_004b65c0: `test byte [rax+0x24], 1`) */
    Object016b85e0 *activeTarget() const /* derived name */
    {
        Object016b85e0 *node = entity.get();
        return node && (node->unknown24 & 1) ? node : 0;
    }

    /* +0x60: zero from the constructor; the last position, kept by slot 9
     * (FUN_004b63a0: `vmovaps [rdi+0x60]` from +0x40) */
    Float4A unknown60;
    /* +0x70: the node's rigid body (its component of RigidBodyExt's type),
     * kept while it is live and the node's (FUN_004b65c0) */
    Ref00503fb0<Object016b9108> held70;
    /* +0x78: the node's component of the key at 0x57d826c, kept while it is
     * live and the node's (FUN_004b67d0) */
    Ref00503fb0<Object01343880> record78;
};

#endif
