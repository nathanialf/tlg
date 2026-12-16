/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a79b0.h"

/* the record of Ai2StaticParamManager's type (0x3260 bytes), left for
 * Object016b9108's constructor (`mov rax, [0x57cab98]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_57cab98;

/* derived name: the creator of Object016a79b0, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x3260 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place, its
 * constructor in line. */
Object016b9108 *FUN_00293900(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a79b0));
    D_59458a4.lock();
    D_59458a8 = D_57cab98;
    return new (memory) Object016a79b0(name);
}
