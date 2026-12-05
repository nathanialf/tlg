/* src/include/tlg_game_object016b6260.h: the class whose vtable is at
 * 0x16b6260 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6260_H
#define TLG_GAME_OBJECT016B6260_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b6260
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b48d30
 * and its destructor FUN_00b48ef0): a counted object that is not of the
 * root class (the count at +0x8 cleared before the vptr store at 0xb48d5e;
 * slot 2 of the vtable the counted base's release, 0x69a0), 0x48 bytes by
 * the constructor's stores. The constructor sets the reference at +0x28 to
 * a new object (FUN_00c63220) and links it under two names (FUN_00c633b0);
 * the destructor unlinks it under the same two (FUN_00c63970), empties it,
 * then the members go. The destructor is the class's key function
 * (leaf_00b48ef0.cpp), so that unit emits the vtable and the destructors. */
class Object016b6260 : public Counted00c14bc0 /* derived name */
{
  public:
    /* FUN_00b48d30 (leaf_00b48ef0.cpp); its creator FUN_001bd010 calls it */
    Object016b6260();
    virtual ~Object016b6260();

  private:
    /* an element of the array at +0x30: 16 bytes (`shl rax, 4`), its
     * reference second (`[rcx + rax + 8]`) */
    struct Entry {                               /* derived name */
        u8 unknown0[0x8];                        /* not traced */
        AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    };

    Array01343a80<AtomicRef0045c470<Object016b9108>> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held28;                /* +0x28 */
    Array01343a80<Entry> entries30;                          /* +0x30 */
};

#endif
