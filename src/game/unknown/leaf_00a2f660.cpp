/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b1d98.h"

/* derived name: the type of Object016b1d98 ("SoundEntity", regs FUN_00a31aa0 0xa40086) */
extern Type00503fb0 *D_5827790;

/* inlined in the creator (0xa2f768 to 0xa2f7d3): the base's constructor a call (0xc55320), the
 * link at +0x238 cleared before the vptr store, the fields (exclude 2, debugDistance 9999:
 * 0x461c3c00 at 0xa2f7bc), then the object handed to the sound list when the game has one */
Object016b1d98::Object016b1d98(const Name &name)
    : Object016b85e0(name), valid_route(0), unknown254(0), type(0), seFlags(0), waterFlags(0),
      exclude(2.0f), auto_delete(0), need_delete(0), fire(0), valid(0), debugDistance(9999.0f)
{
    if (Member057c9390_78 *sounds = D_57c9390->sounds())
        FUN_00a51450(sounds, this);
}

/* derived name: the creator of Object016b1d98 (SoundEntity), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x290 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xa2f761) and the
 * object constructed in place, its constructor inlined */
Object016b9108 *FUN_00a2f660(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1d98));
    D_59458a4.lock();
    D_59458a8 = D_5827790;
    return new (memory) Object016b1d98(name);
}
