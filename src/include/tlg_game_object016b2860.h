/* src/include/tlg_game_object016b2860.h: the class whose vtable is at 0x016b2860 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2860_H
#define TLG_GAME_OBJECT016B2860_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16b2860
 * (config/vtables.derived.base.txt; stored by FUN_00a84ed0), over Object00c1b7f0
 * with no fields of its own: Ai2BhvRootInstance (regs FUN_002370b0 0x239985: 0x38 bytes, parent
 * BhvNodeInstance). Its destructor FUN_00a85530 is empty, the base's run as a
 * tail call; FUN_00a85540, slot 1, is the deleting destructor. */
class Object016b2860 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a84ed0: the base's constructor (inlined by the
     * link) and the vptr */
    Object016b2860(const Name &name) : Object00c1b7f0(name) {}

    virtual ~Object016b2860();
};

/* derived name: the type of Object016b2860 (Ai2BhvRootInstance) */
extern Type00503fb0 *D_5828fe0;

#endif
