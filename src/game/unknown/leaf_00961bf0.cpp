/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b1208.h"

/* derived name: the creator of Object016b1208 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 84/93 (the same under D113, stock 3.7.1 merging): the base
// stores +0x58 zero, +0x5c one and +0x60 zero as three dwords (0x961d41,
// 0x961d49); here +0x58 / +0x5c one quadword (movabs 0x100000000): stock
// merging joins the lowest pair of a chain run of three int stores, so in the
// base the three are not one run of one memory type (a store of another type
// or width between them in the chain, or other types). The rest as the base.
Object016b9108 *FUN_00961bf0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1208));
    D_59458a4.lock();
    D_59458a8 = D_58218b8;
    return new (memory) Object016b1208(name);
}
