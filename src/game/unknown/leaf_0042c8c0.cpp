/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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
