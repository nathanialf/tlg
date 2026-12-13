/* src/include/tlg_game_object016b3c48.h: the class whose vtable is at 0x016b3c48 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3C48_H
#define TLG_GAME_OBJECT016B3C48_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b3c48
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x28, which its destructor's body empties by
 * compare-and-swap, and two names at +0x38 and +0x3c, released after it.
 * FUN_00ae6360, slot 1, is the deleting destructor. The other fields are
 * not traced. */
class Object016b3c48 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae5ff0: the base built from the name, the
     * vptr, the 32 bytes from +0x28 zero, then the body's kind 0x4d (0xae6112,
     * 0xae6118) */
    Object016b3c48(const Name &name) : Object016b9108Kind(name), unknown30(0), unknown40(0)
    {
        kind = 0x4d;
    }

    virtual ~Object016b3c48();

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
    void *unknown30;                          /* +0x30: zero from the constructor; not traced */
    Name name38;                              /* +0x38 */
    Name name3c;                              /* +0x3c */
    void *unknown40;                          /* +0x40: zero from the constructor; not traced */
};

/* derived name: the type of Object016b3c48 */
extern Type00503fb0 *D_582e2e0;

#endif
