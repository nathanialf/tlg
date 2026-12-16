/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b23f8.h"

/* derived name: the creator of Object016b23f8 ("Ai2DistanceInformation";
 * the creator shape: the first argument is not used): its bytes allocated,
 * the creation lock taken, the type's record left (`mov rax, [0x5828c78];
 * mov [0x59458a8], rax`), and the object constructed in place, its
 * constructor in line (the root's 0xcb6310 called) */
Object016b9108 *FUN_00a7b250(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b23f8));
    D_59458a4.lock();
    D_59458a8 = D_5828c78;
    return new (memory) Object016b23f8(name);
}
