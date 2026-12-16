/* src/include/tlg_game_object016bd7b0.h: the class whose vtable is at 0x016bd7b0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BD7B0_H
#define TLG_GAME_OBJECT016BD7B0_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16bd7b0
 * (config/vtables.derived.base.txt; stored by FUN_00e0eca0), over Object00c1b7f0
 * with one int: BhvSelectorInstance (regs FUN_00e03660 0xe0bcd9: 0x40 bytes, parent
 * BhvNodeInstance). Its destructor FUN_00e0f480 is empty, the base's run as a
 * tail call; FUN_00e0f490, slot 1, is the deleting destructor. */
class Object016bd7b0 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0eca0: the base's constructor (inlined by the
     * link), the vptr, then -1 at +0x38 */
    Object016bd7b0(const Name &name) : Object00c1b7f0(name), lastRunningChildIndex(-1) {}

    virtual ~Object016bd7b0();

  private:
    int lastRunningChildIndex; /* +0x38: registered */
};

/* derived name: the type of Object016bd7b0 (BhvSelectorInstance) */
extern Type00503fb0 *D_598ca90;

#endif
