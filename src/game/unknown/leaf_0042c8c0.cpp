/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016c7d08.h"

/* derived name: the constructor (FUN_0042c8c0, called by the constructors
 * of the classes over it; FUN_0042c640 inlines it): the fields from the
 * list (the three arrays each read the thread's heap for their owner's
 * index), the object put in the world's list, then slot 9 tail-called */
Object016a9990::Object016a9990(const Name &name)
    : Pair0042c8c0(name), charaType(0), pos(0.0f, 0.0f, 0.0f, 0.0f),
      lastPos(0.0f, 0.0f, 0.0f, 0.0f), dirXZ(FLOAT4_Z), lastDirXZ(FLOAT4_Z), suspend(0),
      unknown94(0), unknown98(0), blockc8(0), blockd0(0)
{
    FUN_00228490(D_57c9390->world38, this);
    reset();
}

/* derived name: the record of the class's type ("SimpleAi2Ext"), left for
 * the root's constructor (`mov rax, [0x57d49c0]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_57d49c0;

/* derived name: the creator of Object016a9990 (the creator shape: the first
 * argument is not used): its 0x110 bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: its
 * constructor (0x42c8c0, above) inlined, the root's (0xcb6310) and
 * FUN_00228490 calls, slot 9 called through the vtable last */
Object016b9108 *FUN_0042c640(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9990));
    D_59458a4.lock();
    D_59458a8 = D_57d49c0;
    return new (memory) Object016a9990(name);
}
