/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b2388.h"

/* derived names: the script C function "Ai2CopyApproachData"
 * (FUN_002212a0's registration, lea at 0x222132): reads its first two
 * arguments as objects through FUN_00c8c290 (as leaf_002b6130.cpp's) and,
 * when both are of the type D_5828c68 points to (Object016b2388's,
 * leaf_00a73ff0.cpp), copies the first one's approach data to the second
 * and returns 1; else returns 0. The C function's own name is unknown. */
extern Type00503fb0 *D_5828c68; /* derived name: Object016b2388's type */

/* the object when it is of the class (its type D_5828c68 or one derived from it), else null
 * (tlg_game_object016a8430.h's cast() for this class): the answer is a choice of the pointer
 * handed in, made before the function is held in line, which the unit and the link keep
 * (`test dil, dil; cmovne rdx, rcx`) */
static inline Object016b2388 *castApproach(Object016b9108 *object) /* derived name */
{
    return object->isKindOf(D_5828c68) ? static_cast<Object016b2388 *>(object) : 0;
}

int FUN_00a7a570(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *other = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &other);
    Object016b2388 *from = object ? castApproach(object) : 0;
    Object016b2388 *to = other ? castApproach(other) : 0;
    if (!from || !to)
        return 0;
    to->copyApproach(*from);
    return 1;
}
