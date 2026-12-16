/* src/include/tlg_game_object016bd8b0.h: the class whose vtable is at 0x016bd8b0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD8B0_H
#define TLG_GAME_OBJECT016BD8B0_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16bd8b0
 * (config/vtables.derived.base.txt; stored by FUN_00e0ff10), over Object00c1b7f0
 * with one int: BhvSetDataInstance (regs FUN_00e03660 0xe0ce05: 0x40 bytes, parent
 * BhvNodeInstance). Its destructor FUN_00e10ca0 is empty, the base's run as a
 * tail call; FUN_00e10cb0, slot 1, is the deleting destructor. */
class Object016bd8b0 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0ff10: the base's constructor (inlined by the
     * link), the vptr, then 0 at +0x38 */
    Object016bd8b0(const Name &name) : Object00c1b7f0(name), unknown38(0) {}

    virtual ~Object016bd8b0();

  private:
    int unknown38; /* +0x38: zero from the constructor; not registered, not traced */
};

/* derived name: the type of Object016bd8b0 (BhvSetDataInstance) */
extern Type00503fb0 *D_598caf0;

#endif
