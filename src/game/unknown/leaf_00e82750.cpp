/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016be018.h"
#include "tlg_game_type.h"
#include "tlg_libc.h"

/* derived name: the creator of Object016be018 (its two siblings
 * FUN_00e828c0 and FUN_00e82a30 the same for their classes): the object takes the size
 * its type gives (`mov ebx, [rdi+0x28]`, zero-extended: an unsigned count),
 * is cleared (memset), and is constructed in place under the creation lock
 * with the type itself left for the root's constructor */
Object016b9108 *FUN_00e82750(Type00503fb0 *type, const Name &name)
{
    unsigned size = type->size;
    void *memory = operator new(size);
    memset(memory, 0, size);
    D_59458a4.lock();
    D_59458a8 = type;
    return new (memory) Object016be018(name);
}
