/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016c70f8.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object016cb7d0.h"

/* FUN_00afd820 (tlg_game_object016c7d08.h): each record's countdown at +0x8
 * run down, the member of a record whose count is out reset; slot 8; then,
 * with both arrays, either (bit 0 of +0x34) every member reset and every
 * count cleared, or every member reset and a command made for each run of
 * records with a count of 1 whose ints at +0x0 and +0x4 are equal (the
 * record read before the reset, 0xafda94), the commands queued under the
 * queue's lock (inline, 0xafdca0 to 0xafdd84) and deleted; slot 9 last,
 * tail-called. */
void Object016c7d08::FUN_00afd820(const Source0061aeb0 *source)
{
    for (int i = 0; i < unknown58; ++i) {
        if (unknown50[i].unknown8 > 0)
            --unknown50[i].unknown8;
        else
            entries48[i].reset();
    }
    slot8(source);
    if (entries48 && unknown50) {
        if (unknown34 & 1) {
            for (int i = 0; i < unknown58; ++i) {
                entries48[i].reset();
                unknown50[i].unknown8 = 0;
            }
        } else {
            Object016c70f8 *commands = new Object016c70f8[unknown58];
            u32 count = 0;
            int current = -1;
            const Settings006910d0 *previous = 0;
            for (int i = 0; i < unknown58; ++i) {
                Member013455b0 *entry = &entries48[i];
                const Settings006910d0 &settings = unknown50[i];
                entry->reset();
                if (settings.unknown8 != 1) {
                    previous = 0;
                } else if (previous && settings.unknown0 == previous->unknown0 &&
                           settings.unknown4 == previous->unknown4) {
                    ++commands[current].count;
                } else {
                    Object016c70f8 *command = new (&commands[++current]) Object016c70f8;
                    command->entries = entry;
                    command->count = 1;
                    command->unknown28 = settings.unknown0;
                    command->unknown24 = settings.unknown4;
                    ++count;
                    previous = &settings;
                }
            }
            D_5938c40->queue->push(commands, count);
            delete[] commands;
        }
    }
    slot9(source);
}
