/* src/include/tlg_game_object016b7f48.h: the class whose vtable is at 0x016b7f48 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7F48_H
#define TLG_GAME_OBJECT016B7F48_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16b7f48
 * (config/vtables.derived.base.txt; stored by FUN_00c18f10), derived from
 * Object00c1b7f0: Names at +0x38 and +0x3c, a counted reference at +0x40
 * that its destructor's body empties by compare-and-swap and a counted
 * reference at +0x48, the members then destroyed last to first before the
 * base's destructor (0xc1b7f0, a tail call). FUN_00c19a80, slot 1, is the
 * deleting destructor. */
class Object016b7f48 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c18f10 (BhvExternInstance, regs
     * FUN_00e03660 0xe0d463: 0x50 bytes): the base's constructor (out of
     * line in leaf_00c1b7f0.cpp, inlined by the link), the vptr, then the
     * names and references empty (0xc18ff7 to 0xc19007) */
    Object016b7f48(const Name &name) : Object00c1b7f0(name) {}

    virtual ~Object016b7f48();

  private:
    Name externName;                          /* +0x38: registered */
    Name unknown3c;                           /* +0x3c */
    AtomicRef0045c470<Object016b9108> held40; /* +0x40: registered BhvNode */
    Ref00503fb0<Object016b9108> unknown48;    /* +0x48 */
};

#endif
