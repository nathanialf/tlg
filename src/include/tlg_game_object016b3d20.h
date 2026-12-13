/* src/include/tlg_game_object016b3d20.h: the class whose vtable is at 0x16b3d20
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3D20_H
#define TLG_GAME_OBJECT016B3D20_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b3c90.h"

/* derived names: the class whose vtable is at 0x16b3d20
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ae7390 and
 * its destructor FUN_00ae7530), 0x48 bytes (`mov edi, 0x48` before operator
 * new in the creator). Its destructor is its key function (defined out of
 * line, leaf_00ae7530.cpp): the deleting one FUN_00ae7700 calls it. Slots 5 to 7
 * are the empty body at 0x1af750, slot 8 FUN_00c1b350. AnimationModifierList
 * (regs FUN_005ccd60 0x5d3435: 0x48 bytes, parent AnimationModifier). */
class Object016b3d20 : public Object016b3c90 /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae7390: AnimationModifier's constructor
     * (kind 0x4f and modifierFlags zero, kept before the vptr: 0xae74a8,
     * 0xae74b0), the array cleared with its owner index and lock, then the
     * body's kind 0x50 (0xae74f4) */
    Object016b3d20(const Name &name) : Object016b3c90(name)
    {
        kind = 0x50;
    }

    virtual ~Object016b3d20();
    virtual void slot5(); /* derived name; 0x1af750 */
    virtual void slot6(); /* derived name; 0x1af750 */
    virtual void slot7(); /* derived name; 0x1af750 */
    virtual void slot8(); /* derived name; FUN_00c1b350, not traced */

  private:
    /* +0x30: an array of references with its lock (the word at +0x44),
     * emptied to no capacity by the destructor, then torn down (`lea rdi,
     * [rbx+0x30]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array30;
};

/* derived name: the type of Object016b3d20 (AnimationModifierList) */
extern Type00503fb0 *D_582e830;

#endif
