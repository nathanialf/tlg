/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ba2c8.h"

/* derived name: the creator of Object016ba2c8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 98/103 (the same under D113): store order / widths (class S): the base stores the
// two references (one xmm, 0xd42c5a) before the two overlapping ymm stores
// clearing +0x40 to +0x7c; here the ymm stores first, the xmm zero taken from
// ymm0. The fields assigned in the body instead gave the same.
Object016b9108 *FUN_00d42af0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ba2c8));
    D_59458a4.lock();
    D_59458a8 = D_59488e8;
    return new (memory) Object016ba2c8(name);
}
