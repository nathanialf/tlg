/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8bc8.h"
#include "tlg_game_object016a8e30.h"
#include "tlg_game_object016ab1d8.h"

/* FUN_003bcdc0: the condor's path, or its detail path when no animations run beside each other, takes over the
 * goals and settings of the path at +0x568, and so does the one at +0x660; it goes no further ahead than the length
 * the way is cut to. Nothing while the condor's controller has bit 0 of +0x54 set */
void Object016a8e30::FUN_003bcdc0(Object016a8430 *condor) /* derived name */
{
    if (Ref00503fb0<Object016a8bc8>(condor->CondorAi2Controller).get()->keepsPaths())
        return;
    Object016ab1d8 *path = condor->debugAnimParallel
                               ? Ref00503fb0<Object016ab1d8>(condor->part560).get()
                               : condor->held120.get();
    const Object016ab1d8 *source = Ref00503fb0<Object016ab1d8>(condor->part568).get();
    path->copySettings(source);
    Ref00503fb0<Object016ab1d8>(condor->part660).get()->copySettings(source);
    path->FrontLen = path->FrontLen < cutFrontLen ? path->FrontLen : cutFrontLen;
}
