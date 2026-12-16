/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a7c90.h"

/* derived name: the record of the class's type ("Ai2FloorHeightGridExt"),
 * left for the root's constructor (`mov rax, [0x57cb0d0]; mov [0x59458a8],
 * rax` before the constructor's call) */
extern Type059458a8 *D_57cb0d0;

/* derived name: the creator of Object016a7c90 (the creator shape: the first
 * argument is not used): its 0xb0 bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_002a63d0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a7c90));
    D_59458a4.lock();
    D_59458a8 = D_57cb0d0;
    return new (memory) Object016a7c90(name);
}
