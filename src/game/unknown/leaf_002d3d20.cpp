/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ai2volumeentity.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_object016c70f8.h"
#include "tlg_game_physicsshape.h"

int FUN_002d8930(const Ref00503fb0<Object016b9108> &shape, void *target,
                 int value); /* derived name */

/* FUN_002d3d20: the space checks of an entity's volumes put on the world's queue. A volume with the
 * bit 0x40 casts its shapes once every one has its body (0x2d3db6), the bit then exchanged for 0x80
 * where a cast was taken; one of mode 3 has its two sets of queries queued, the first with the owner's
 * filter (0x2d3ed9), the second with its own (0x2d400e) */
// NONMATCHING: 24 of 216 instructions, 1034 of 1050 bytes. The base keeps the
// volume in r13 from 0x2d3d7a on
void FUN_002d3d20(Object016b2930 *owner, Ai2VolumeEntity *entity) /* derived name */
{
    if (!owner || !entity)
        return;
    const unsigned count = entity->FUN_002c0420();
    for (unsigned i = 0; i < count; ++i) {
        Object016a7ea8 *volume = static_cast<Object016a7ea8 *>(entity->FUN_002c0550(i));
        if (!volume)
            continue;
        if (volume->flags288 & 0x40) {
            const unsigned shapes = volume->objects350.size();
            bool isReady = shapes != 0;
            for (unsigned j = 0; j < shapes; ++j) {
                if (!volume->objects350.at(j)->body) {
                    isReady = false;
                    break;
                }
            }
            if (isReady) {
                const int filter = volume->shapeCastFilter;
                int isCast = 0;
                for (unsigned j = 0; j < shapes; ++j)
                    if (FUN_002d8930(volume->objects350.slot(j), volume->values368.at(j), filter) ==
                        1)
                        isCast = 1;
                if (isCast == 1) {
                    volume->flags288 = (volume->flags288 & ~0x40u) | 0x80;
                    if (volume->mode280 == 2)
                        volume->state324 = 2;
                }
            }
        }
        if (volume->mode280 == 3) {
            Object016a7f18 *path = static_cast<Object016a7f18 *>(volume);
            const unsigned first = path->block538.size();
            if (first) {
                for (unsigned j = 0; j < first; ++j) {
                    if (Member013455b0 *query = path->block538.at(j)) {
                        Object016c70f8 command;
                        command.entries = query;
                        command.count = 1;
                        command.unknown24 = owner->spaceCheckFilter;
                        D_5938c40->queue->push(&command, 1);
                    }
                }
                path->unknown4c0[12] = 1;
            }
            const unsigned second = path->block550.size();
            if (second) {
                for (unsigned j = 0; j < second; ++j) {
                    if (Member013455b0 *query = path->block550.at(j)) {
                        Object016c70f8 command;
                        command.entries = query;
                        command.count = 1;
                        command.unknown24 = path->unknown568;
                        D_5938c40->queue->push(&command, 1);
                    }
                }
                path->unknown4c0[14] = 1;
            }
        }
    }
}
