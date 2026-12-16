/* src/include/tlg_game_object016b81d0.h: the class whose vtable is at 0x016b81d0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B81D0_H
#define TLG_GAME_OBJECT016B81D0_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16b81d0
 * (config/vtables.derived.base.txt; stored by FUN_00c1ce60), over Object00c1b7f0
 * with two ints: BhvSwitchInstance (regs FUN_00e03660 0xe0c387: 0x40 bytes, parent
 * BhvNodeInstance). Its destructor FUN_00c1d560 is empty, the base's run as a
 * tail call; FUN_00c1d570, slot 1, is the deleting destructor. */
class Object016b81d0 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c1ce60: the base's constructor (inlined by the
     * link), the vptr, then -1 at +0x38, then -1 at +0x3c */
    Object016b81d0(const Name &name) : Object00c1b7f0(name), index(-1), executingIndex(-1) {}

    virtual ~Object016b81d0();

  private:
    int index;          /* +0x38: registered */
    int executingIndex; /* +0x3c: registered */
};

/* derived name: the type of Object016b81d0 (BhvSwitchInstance) */
extern Type00503fb0 *D_59381b8;

#endif
