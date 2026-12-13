/* src/include/tlg_game_object016d1578.h: the class whose vtable is at 0x16d1578 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D1578_H
#define TLG_GAME_OBJECT016D1578_H

#include "tlg_game_object00d30550.h"

/* derived names: the class whose vtable is at 0x16d1578
 * (config/vtables.derived.base.txt, stored by FUN_00c68720), over
 * Object016ba268 (RenderResource) with no fields of its own. Registered
 * "InstanceBuffer" (0x40 bytes, parent RenderResource, regs FUN_00e10cd0
 * 0xe21595). Its destructor (leaf_013a9fb0.cpp) is empty. */
class Object016d1578 : public Object016ba268 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c68720: the base's list insertion, then
     * this vptr (0xc68883) */
    Object016d1578(const Name &name) : Object016ba268(name) {}

    virtual ~Object016d1578();
};

extern Type00503fb0 *D_593a180;

#endif
