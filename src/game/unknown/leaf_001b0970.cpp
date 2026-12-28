/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script C function registered at 0x1db195 with its usage
 * "SetSerializable( object, boolean )": with at least two arguments, reads
 * the first as an object through FUN_00c8c290 with a reader of the frame (as
 * leaf_003e7260.cpp's) and sets bit 0 of the object's flags at +0x16 to the
 * opposite of the second argument's truth (toBoolean()); returns 0. The
 * opposite is worked out ahead of the flags' load (`movzx ecx, dl` at
 * 0x1b0a0b, the load at 0x1b0a0e). */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

int FUN_001b0970(lua_State *state) /* derived name */
{
    int count = (unsigned long)((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count < 2)
        return 0;
    ArgumentReader00c8c290 reader(state);
    Object016b9108 *object = 0;
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    /* bit 0 of the root's flags: set for an object not saved */
    const int unsaved = !toBoolean(state, 2);
    object->flags16 = (object->flags16 & ~1) | unsaved;
    return 0;
}
