/* src/include/tlg_game_object016bddf0.h: the class whose vtable is at
 * 0x16bddf0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BDDF0_H
#define TLG_GAME_OBJECT016BDDF0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bddf0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e63050 and
 * its destructor FUN_00e63200), derived from Object016b9108. 0x58 bytes
 * (`mov edi, 0x58` before operator new in the creator, which zeroes +0x30 to
 * +0x48 and +0x50, stores the thread heap's index at +0x40 and 0x13 at
 * +0x24). Slots 2 to 4 are the base's, slots 5 and 6 FUN_00c1b340 and
 * FUN_00c1b350. The destructor is the class's key function
 * (leaf_00e63200.cpp), so that unit emits the vtable and the destructors. */
class Object016bddf0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e63050: the kind zero, the array empty
     * with its owner index and its lock, the reference empty, then the
     * body's kind 0x13 with +0x28 zero (one quadword store, 0xe631b4) and
     * +0x50 zero (0xe631bc) */
    Object016bddf0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x13;
        unknown28 = 0;
        unknown50 = 0;
    }

    virtual ~Object016bddf0();
    virtual void slot5(); /* derived name; FUN_00c1b340 */
    virtual void slot6(); /* derived name; FUN_00c1b350 */

  private:
    int unknown28; /* +0x28: zero from the creator; not traced */
    /* +0x30: emptied by the destructor's body (an empty array assigned),
     * then destroyed (FUN_0134f620) */
    Array01343a80<Ref00503fb0<Object016b9108>> references30;
    /* +0x48: emptied by compare-and-swap in the destructor's body, then
     * released again as a member */
    AtomicRef0045c470<Object016b9108> reference48;
    int unknown50; /* +0x50: zero from the creator; not traced */
};

extern Type00503fb0 *D_5a8caf8;

#endif
