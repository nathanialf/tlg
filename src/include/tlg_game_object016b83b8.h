/* src/include/tlg_game_object016b83b8.h: the class whose vtable is at 0x016b83b8 (game region;
 * docs/TARGETS.md). category and category_sub are the registration's; every other name is derived. */
#ifndef TLG_GAME_OBJECT016B83B8_H
#define TLG_GAME_OBJECT016B83B8_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b83b8
 * (config/vtables.derived.base.txt, stored by FUN_00c250f0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields (from
 * +0x24) are not traced. */
class Object016b83b8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c250f0: the vptr, then category 1 and
     * category_sub 0 in one quadword store (DebugMeshDisp, regs FUN_00e10cd0
     * 0xe4ddc5: 0x30 bytes) */
    Object016b83b8(const Name &name) : Object016b9108(name), category(1), category_sub(0) {}

    virtual ~Object016b83b8();

  private:
    u32 category;     /* +0x24: registered */
    u32 category_sub; /* +0x28: registered */
};

/* derived name: the type of Object016b83b8 (DebugMeshDisp) */
extern Type00503fb0 *D_59385b0;

#endif
