/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8ca8.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00379830, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8ca8::~Object016a8ca8() {}

/* NONMATCHING: _ZN14Object016a8ca8C1ERK4Name (0x3795e0): 68/69 single; the member list's zero of gazePos is an unaligned 16-byte store in the base (`vmovups [r14+0x30]`), aligned in the build (the Float4A member list's x store is align 16, MemCpyOpt's memset keeps it); the body's own store is aligned in both. */
/* derived names: the constructor (FUN_003795e0, called by its creator
 * FUN_00379480): the state cleared and the member at +0x50 built, the
 * parameters set from one 32-byte constant (`vmovaps ymm0, [0x14e36c0];
 * vmovups [r14+0x100], ymm0`), then the body clears the state again and
 * resets the member (`mov dword [r14+0x80], 0xbf800000`, its reference
 * exchanged for none). */
Object016a8ca8::Object016a8ca8(const Name &name)
    : Object016b9108(name), active(0), gazePos(0.0f, 0.0f, 0.0f, 0.0f),
      landingGazeElapsedTime(0.0f), param_startLandingGazeDistance(8.0f),
      param_jumpToStandEndDistance(3.5f), param_jumpToColumnEndDistance(1.0f),
      param_finishLandingGazeToStandTime(0.0f), param_finishLandingGazeToColumnTime(0.9f),
      param_finishLandingGazePlayerParentTime(3.0f), param_landingGazePointDistance(10.0f),
      param_landingGazePointMinDistance(5.0f)
{
    active = 0;
    gazePos = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown50.reset();
}
