/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016c70f8.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_rigidbodyext.h"

/* derived name: the ray cast from the place, turned by the rotation: each part's query is emptied
 * (0x775005, 0x77518b), given its two ends (0x7750dd to 0x7750f0, 0x77525e to 0x775271), and the ends
 * are turned and moved one after the other, the w the turned point's own; the two queries go on the
 * world's queue as one command (0x775377 to 0x7753ce) with two ints of the owner */
void FUN_00774fd0(Record00774db0 *ray, const Quaternion &rotation, const Float4A &place,
                  Object016ac7c8 *owner)
{
    Object016c70f8 command;
    command.entries = ray->queries;
    command.entries[0].reset();
    command.entries[0].rotation0 = ray->StartOs;
    command.entries[0].rotation10 = ray->ViaOs;
    Float4A start; /* derived name */
    FUN_01343bb0(&start, command.entries[0].rotation0, rotation.xyzw);
    command.entries[0].rotation0 =
        Float4A(place.x + start.x, place.y + start.y, place.z + start.z, start.w);
    Float4A via; /* derived name */
    FUN_01343bb0(&via, command.entries[0].rotation10, rotation.xyzw);
    command.entries[0].rotation10 =
        Float4A(place.x + via.x, place.y + via.y, place.z + via.z, via.w);
    command.entries[1].reset();
    command.entries[1].rotation0 = ray->ViaOs;
    command.entries[1].rotation10 = ray->EndOs;
    Float4A from; /* derived name */
    FUN_01343bb0(&from, command.entries[1].rotation0, rotation.xyzw);
    command.entries[1].rotation0 =
        Float4A(place.x + from.x, place.y + from.y, place.z + from.z, from.w);
    Float4A end; /* derived name */
    FUN_01343bb0(&end, command.entries[1].rotation10, rotation.xyzw);
    command.entries[1].rotation10 =
        Float4A(place.x + end.x, place.y + end.y, place.z + end.z, end.w);
    command.count = 2;
    command.unknown20 = owner->unknownb2c;
    command.unknown24 = owner->unknownb30;
    D_5938c40->queue->push(&command, 1);
}
