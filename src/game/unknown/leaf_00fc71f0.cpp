/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c0200.h"

/* derived name: the class's type (the table's first: "boyA_jiggle_Instance"), left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0xfc7307) */
extern Tables00c1ac70 D_5acf298;

/* derived name: the creator of Object016c0200 (boyA_jiggle_Instance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0xeb0 bytes are allocated, the creation lock taken,
 * the type's record left for Object016b9108's constructor, and the object constructed in place
 * by its constructor, called out of line (0xfcc550) */
Object016b9108 *FUN_00fc71f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016c0200));
    D_59458a4.lock();
    D_59458a8 = D_5acf298.first;
    return new (memory) Object016c0200(name);
}
