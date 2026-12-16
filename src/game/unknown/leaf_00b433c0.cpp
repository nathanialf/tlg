/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b5f18.h"

/* derived name: the record of TricoCharacterAutoEmitter's type, left for the
 * root's constructor (`mov rax, [0x5833448]; mov [0x59458a8], rax` at
 * 0xb434b0) */
extern Type059458a8 *D_5833448;

/* derived name: the creator of Object016b5f18 (TricoCharacterAutoEmitter;
 * the creator shape: the first argument is not used): its 0xa8 bytes
 * allocated, the creation lock taken, the type's record left, and the
 * object constructed in place: the root's constructor (0xcb6310) out of
 * line, the rest inlined */
Object016b9108 *FUN_00b433c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b5f18));
    D_59458a4.lock();
    D_59458a8 = D_5833448;
    return new (memory) Object016b5f18(name);
}
