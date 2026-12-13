/* src/include/tlg_game_object016bd6d8.h: the class whose vtable is at 0x016bd6d8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD6D8_H
#define TLG_GAME_OBJECT016BD6D8_H

#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x016bd6d8
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x30, which its destructor's body empties by
 * compare-and-swap before the member's own destructor and the base's run.
 * FUN_00e0e300, slot 1, is the deleting destructor. 0x38 bytes (`mov edi,
 * 0x38` in its creator FUN_00e0df10); the type registration names +0x30
 * "BhvNode" and +0x28 "loopMode". */
class Object016bd6d8 : public Object016b9108 /* derived name */
{
  public:
    Object016bd6d8(const Name &name);
    virtual ~Object016bd6d8();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0e320 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown24; /* +0x24: 2 from the constructor; not traced */
    int loopMode;  /* +0x28: zero from the constructor */
    u8 unknown2c[0x4];
    AtomicRef0045c470<Object016b9108> held30; /* +0x30: registered "BhvNode" */
};

#endif
