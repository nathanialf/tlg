/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9d90.h"

/* derived name: the type of Object016b9d90 (PS4TaskManager) */
extern Type00503fb0 *D_5946db8;

/* derived name: the creator of Object016b9d90, whose type registers as "PS4TaskManager"
 * (FUN_00cffee0 at 0xd00175: 0x1c0 bytes, parent TaskManager), of FUN_002188b0's signature
 * (neither argument is used: the base's constructor names the root itself): the object's 0x1c0
 * bytes are allocated, the creation lock taken, the type left for Object016b9108's constructor
 * (`mov [0x59458a8], rax` at 0xcffe90) and the object constructed in place */
Object016b9108 *FUN_00cffd90(void *, const Name &)
{
    void *memory = operator new(sizeof(Object016b9d90));
    D_59458a4.lock();
    D_59458a8 = D_5946db8;
    return new (memory) Object016b9d90();
}
