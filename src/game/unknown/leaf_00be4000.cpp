/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_rawanimationdatabind.h"

/* the record of RawAnimationDataBind's type (FUN_00be42d0), left for
 * Object016b9108's constructor (`mov rax, [0x58b6450]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_58b6450;

/* derived name: the creator of RawAnimationDataBind, of FUN_002188b0's shape
 * and signature (the first argument is not used): the object's 0x108 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place, its
 * constructor in line. */
Object016b9108 *FUN_00be4000(void *, const Name &name)
{
    void *memory = operator new(sizeof(RawAnimationDataBind));
    D_59458a4.lock();
    D_59458a8 = D_58b6450;
    return new (memory) RawAnimationDataBind(name);
}
