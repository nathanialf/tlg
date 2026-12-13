/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6dc8.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5835c40]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5835c40;

/* derived name: the creator of Object016b6dc8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 73/101: store-merge pairs: the base merges flag with +0x38
// and gravityFactor with damping into quadwords (0xb7dfe3, 0xb7e037); here
// +0x34 and +0x38 stay dwords and mass merges with gravityFactor
Object016b9108 *FUN_00b7dea0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6dc8));
    D_59458a4.lock();
    D_59458a8 = D_5835c40;
    return new (memory) Object016b6dc8(name);
}
