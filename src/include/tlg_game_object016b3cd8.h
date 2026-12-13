/* src/include/tlg_game_object016b3cd8.h: the class whose vtable is at 0x016b3cd8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3CD8_H
#define TLG_GAME_OBJECT016B3CD8_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x016b3cd8
 * (config/vtables.derived.base.txt), derived from Object016b9108: counted
 * references at +0x30 and +0x38, which its destructor's body empties by
 * compare-and-swap, the first first, before the members' own destructors
 * and the base's run. FUN_00ae7370, slot 1, is the deleting destructor. The
 * other fields are not traced. */
class Object016b3cd8 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae6f30: the base built from the name, the
     * vptr, the two references empty (0xae7052), then the body's `mov qword
     * [r15+0x24], 0x4e` (the kind and the int after it) */
    Object016b3cd8(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x4e;
        unknown28 = 0;
    }

    virtual ~Object016b3cd8();

  private:
    int unknown28; /* +0x28: zero from the constructor; not traced */
    u8 unknown2c[0x4];
    AtomicRef0045c470<Object016b9108> held30; /* +0x30 */
    AtomicRef0045c470<Object016b9108> held38; /* +0x38 */
};

/* derived name: the type of Object016b3cd8 */
extern Type00503fb0 *D_582e6f0;

#endif
