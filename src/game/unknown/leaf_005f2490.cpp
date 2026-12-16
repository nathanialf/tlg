/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a script C function: the name its first argument holds,
 * looked up (FUN_00be0220) in the registry's unnamed object of the type
 * D_57fbe40 points to, held by a counted reference meanwhile; pushes one
 * less than the found object's frames, or -1 when there is none. Returns 1. */
int FUN_005f2490(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    Ref00503fb0<CustomAnimationClip> holder(
        static_cast<CustomAnimationClip *>(D_5945a38->object(Name(), D_57fbe40)));
    Object016b7a40 *found = FUN_00be0220(holder.get(), name, 0);
    pushNumber(state, found ? float(found->frames - 1) : -1.0f);
    return 1;
}
