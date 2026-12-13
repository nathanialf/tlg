/* src/include/tlg_game_object016b3bc8.h: the class whose vtable is at 0x016b3bc8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3BC8_H
#define TLG_GAME_OBJECT016B3BC8_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x016b3bc8
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x28, which its destructor's body empties by
 * compare-and-swap before the member's own destructor and the base's run.
 * FUN_00ad9ba0, slot 1, is the deleting destructor. The other fields are not
 * traced. */
class Object016b3bc8 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ad9890: the base built from the name, the
     * vptr, the reference empty and 0.2 at +0x30 (0xad99ae, 0xad99b6), then
     * the body's kind 0x4c */
    Object016b3bc8(const Name &name) : Object016b9108Kind(name), unknown30(0.2f)
    {
        kind = 0x4c;
    }

    virtual ~Object016b3bc8();

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
    float unknown30;                          /* +0x30: 0.2 from the constructor; not traced */
};

/* derived name: the type of Object016b3bc8 */
extern Type00503fb0 *D_582d978;

#endif
