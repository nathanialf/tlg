/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b6ac8.h"

/* the record of the type "SoundTag" (regs.txt: 0x58340b8), left for the
 * root's constructor (`mov rax, [0x58340b8]; mov [0x59458a8], rax` at
 * 0xb56370) */
extern Type059458a8 *D_58340b8;

Object016b6ac8::Object016b6ac8(const Name &name)
    : Object01343880(name), flags(7), tagType(0), maxDistance(0.0f), minInterval(3.0f), rate(0.0f),
      subType(0), debugDistance(99999.0f), interval(3.0f), posted(0), removed(0), active(0),
      debugValueA(0.0f), debugValueB(0.0f), use_limit(0), limit_put(0.0f), limit_del(0.0f),
      use_limit_ang(0), limit_ang_put(0.0f), limit_ang_del(0.0f), release(0), force_away(0),
      dirLevel0(1.0f), dirLevel1(0.0f), dirAngle0(0.0f), dirAngle1(180.0f), distanceBias(1.0f),
      impulse_time(0.0f), signal(0), unknown11c(0), oldWPos(0.0f, 0.0f, 0.0f, 0.0f), unknown140(0),
      diff(0.0f)
{
    if (Member057c9390_78 *sounds = D_57c9390->sounds())
        FUN_00a50a90(sounds, this);
}

/* derived name: the creator of SoundTag (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00b56280(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6ac8));
    D_59458a4.lock();
    D_59458a8 = D_58340b8;
    return new (memory) Object016b6ac8(name);
}
