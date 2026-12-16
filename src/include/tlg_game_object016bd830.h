/* src/include/tlg_game_object016bd830.h: the class whose vtable is at 0x016bd830 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BD830_H
#define TLG_GAME_OBJECT016BD830_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16bd830
 * (config/vtables.derived.base.txt; stored by FUN_00e0f650), over Object00c1b7f0
 * with one int: BhvSequenceInstance (regs FUN_00e03660 0xe0b799: 0x40 bytes, parent
 * BhvNodeInstance). Its destructor FUN_00e0fd70 is empty, the base's run as a
 * tail call; FUN_00e0fd80, slot 1, is the deleting destructor. */
class Object016bd830 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0f650: the base's constructor (inlined by the
     * link), the vptr, then -1 at +0x38 */
    Object016bd830(const Name &name) : Object00c1b7f0(name), runningChildIndex(-1) {}

    virtual ~Object016bd830();

  private:
    int runningChildIndex; /* +0x38: registered */
};

/* derived name: the type of Object016bd830 (BhvSequenceInstance) */
extern Type00503fb0 *D_598cac0;

#endif
