/* src/include/tlg_game_object016bd620.h: the class whose vtable is at 0x016bd620 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD620_H
#define TLG_GAME_OBJECT016BD620_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bd620
 * (config/vtables.derived.base.txt; stored by its creator FUN_00e0d610 and
 * its destructor FUN_00e0d770), derived from Object016b9108: 0x30 bytes
 * (`mov edi, 0x30` before operator new in the creator), an int at +0x24
 * and a counted reference at +0x28, both zero from the constructor. Slot 5
 * is the empty body FUN_00e0d930 (leaf_00e0d930.cpp), slot 6 0xc1b350, not
 * traced. */
class Object016bd620 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0d610: the kind zero before the vptr,
     * the reference null after it (a BhvCondition: regs, parent BhvNode) */
    Object016bd620(const Name &name) : Object016b9108Kind(name) {}

    virtual ~Object016bd620();
    virtual void slot5(); /* derived name; 0xe0d930 */
    virtual void slot6(); /* derived name; 0xc1b350, not traced */

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
};

/* derived name: the type of Object016bd620 (BhvCondition) */
extern Type00503fb0 *D_598c9a0;

#endif
