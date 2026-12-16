/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_bhvnode.h"
#include "tlg_game_creation.h"

/* derived name: the creator of CustomAnimationClip (the creator shape: the
 * first argument is not used): its 0x138 bytes allocated, the creation lock
 * taken, the type's record left (`mov rax, [0x57fbe40]; mov [0x59458a8],
 * rax`), and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_0057cf50(void *, const Name &name)
{
    void *memory = operator new(sizeof(CustomAnimationClip));
    D_59458a4.lock();
    D_59458a8 = D_57fbe40;
    return new (memory) CustomAnimationClip(name);
}
