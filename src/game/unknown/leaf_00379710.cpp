/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8ca8.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00379830, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8ca8::~Object016a8ca8() {}

/* derived names: the constructor (FUN_003795e0, called by its creator
 * FUN_00379480): the state cleared and the member at +0x50 built, the
 * parameters set from one 32-byte constant (`vmovaps ymm0, [0x14e36c0];
 * vmovups [r14+0x100], ymm0`), then the body clears the state again and
 * resets the member (`mov dword [r14+0x80], 0xbf800000`, its reference
 * exchanged for none). */
/* derived name: a vector's four lanes cleared one by one: the member
 * list's zero of gazePos is an unaligned 16-byte store in the base
 * (`vmovups [r14+0x30], xmm0`), which a store through the lanes' index
 * gives (each lane align 4, the loop made one memset); Float4A's
 * four-float constructor stores x with the class's alignment (`vmovaps`,
 * the body's own assignment below, aligned in the base too) */
static inline Float4A zeroLanes()
{
    Float4A v;
    for (int i = 0; i < 4; ++i)
        (&v.x)[i] = 0.0f;
    return v;
}

Object016a8ca8::Object016a8ca8(const Name &name)
    : Object016b9108(name), active(0), gazePos(zeroLanes()), landingGazeElapsedTime(0.0f),
      param_startLandingGazeDistance(8.0f), param_jumpToStandEndDistance(3.5f),
      param_jumpToColumnEndDistance(1.0f), param_finishLandingGazeToStandTime(0.0f),
      param_finishLandingGazeToColumnTime(0.9f), param_finishLandingGazePlayerParentTime(3.0f),
      param_landingGazePointDistance(10.0f), param_landingGazePointMinDistance(5.0f)
{
    active = 0;
    gazePos = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown50.reset();
}
