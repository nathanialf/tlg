/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the record of BirdHeadBaseParam's type, left for the root's
 * constructor (`mov rax, [0x5822440]; mov [0x59458a8], rax` at 0x9bbba0) */
extern Type059458a8 *D_5822440;

/* derived name: the creator of Object016cdd88 (BirdHeadBaseParam; the creator
 * shape: the first argument is not used): its 0x1b0 bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed in
 * place: the root's constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_009bbab0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cdd88));
    D_59458a4.lock();
    D_59458a8 = D_5822440;
    return new (memory) Object016cdd88(name);
}
