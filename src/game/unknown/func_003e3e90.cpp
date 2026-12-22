/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_drawfan003e4230.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_003e3e90 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d23e0(D_15cb5dd, false);
Name D_57d23e4(D_15cb5e6, false);
Name D_57d23e8(D_15ca420, false);

void FUN_00208b90(Float4A *rotation, float fromX, float fromY, float fromZ, float toX, float toY,
                  float toZ); /* derived name */

/* derived names: the script C function "Ai2DrawArc" (its registration
 * string), this file's (it reads the file's own copy of VECTOR_Z, 0x57d2290
 * at 0x3e2d20): as FUN_003e12d0, for a command of the class at 0x16a90d8: a
 * vector from the second argument, the rotation from the z axis to the
 * third argument's vector (FUN_00208b90), three numbers from the fourth to
 * the sixth (FUN_00c8d380) and the value from the seventh. Returns 0. */
int FUN_003e2b80(lua_State *state) /* derived name */
{
    if ((D_5938c40->unknowne8->flags6c & 8) && D_5938c40->unknown1f4 != 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Object016b2930 *holder = static_cast<Object016b2930 *>(object);
        if (holder && holder->isKindOf(D_5829020)) {
            Object016a90d8 *command = new Object016a90d8;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8edb0(&second, &command->unknown20);
            Float4A direction;
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8edb0(&third, &direction);
            Float4A rotation;
            FUN_00208b90(&rotation, lane(VECTOR_Z.v, 0), lane(VECTOR_Z.v, 1), lane(VECTOR_Z.v, 2),
                         direction.x, direction.y, direction.z);
            command->rotation40 = rotation;
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d380(&fourth, &command->unknown50);
            ArgumentReader00c8c290 fifth(state, 4);
            FUN_00c8d380(&fifth, &command->unknown54);
            ArgumentReader00c8c290 sixth(state, 5);
            FUN_00c8d380(&sixth, &command->unknown58);
            long value = 0;
            ArgumentReader00c8c290 seventh(state, 6);
            FUN_00c8d080(&seventh, &value);
            command->unknown10 = (int)value;
            holder->commands.add(Ref00503fb0<Command003e4440>(command));
        }
    }
    return 0;
}

/* derived names: slot 3 of the vtable at 0x16a90a8, the command
 * "Ai2DrawFan" makes (FUN_003e27d0), this file's (the fan's body it calls
 * reads the file's VECTOR_Y): the fan drawn into the target unless the int
 * at +0x48 is set, its colour the words at +0xc and +0x10 together */
void FUN_003e3e00(const Object016a90a8 *self, void *target) /* derived name */
{
    if (self->unknown48)
        return;
    const float radius = self->unknown40;
    const float angle = self->unknown44;
    FUN_003e4230(target, self->unknown20, self->unknown30, self->unknownc | self->unknown10, angle,
                 radius);
}
