/* src/include/tlg_game_object016b6a28.h: the class whose vtable is at
 * 0x16b6a28 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6A28_H
#define TLG_GAME_OBJECT016B6A28_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b6a28
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b55320
 * and its complete destructor FUN_00b554d0), over the root class (slots 3
 * and 4 the root's empty bodies), and the link Base016d2068 at +0x28 (the
 * creator clears +0x28 to +0x38 after the root's constructor, 0xb55444, and
 * FUN_00a51240 puts the object in its list through it, `add rax, -0x28` at
 * 0xa513b5): six names from
 * +0x48 (+0x54 not one), a counted reference at +0x68 set by
 * compare-and-swap and an int at +0x38. The destructor, while the int is
 * set: the scene node the name at +0x50 names (when it has one) gives the
 * object at +0x68 up as its child under the world's write lock, the
 * reference is emptied by compare-and-swap and the int cleared; then the
 * members are released and the root's destructor inlined. FUN_00b558f0,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so leaf_00b554d0.cpp emits the vtable; the other slots are not traced. */
class Object016b6a28 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    virtual ~Object016b6a28();

  private:
    int unknown38; /* +0x38 */
    u8 unknown3c[0xc];
    Name unknown48; /* +0x48 */
    Name unknown4c; /* +0x4c */
    Name node50;    /* +0x50: the scene node's name */
    u8 unknown54[4];
    Name unknown58;                            /* +0x58 */
    Name unknown5c;                            /* +0x5c */
    Name unknown60;                            /* +0x60 */
    AtomicRef0045c470<Object016b9108> child68; /* +0x68 */
};

#endif
