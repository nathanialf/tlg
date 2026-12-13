/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1578.h"

/* derived name: the creator of Object016d1578 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (InstanceBuffer, regs FUN_00e10cd0
 * 0xe21595: 0x40 bytes) */
Object016b9108 *FUN_00c68720(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1578));
    D_59458a4.lock();
    D_59458a8 = D_593a180;
    return new (memory) Object016d1578(name);
}
