/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016a79b0.h"

extern const char D_15a730f[15]; /* derived name: the key of the lost time */
extern const char D_15a731e[8];  /* derived name: the key of the 0x1000 flag */

/* derived names: an interest object's recognition updated (called by
 * FUN_00aa55a0 beside FUN_00a9f830 and FUN_00a9efd0 with the table of the
 * object's parameters): bit 0 (recognized) set with bit 2 by the first
 * sense (0x100, and one of 0xc0, and one of 0x90) and with bit 3 by the
 * second (all of 0x160), each bit cleared when its sense is gone; a newly
 * recognized object records the senses' causes (0x10, 0x20, 0x40, 0x100 as
 * bits 0 to 3 of its cause flags). With a limit the time unsensed counts
 * up, past the limit the object is lost (0x200) and the time lost counts
 * up; the table's lost-time limit takes the recognition back, as do a
 * request to remove and bit 1; bit 12 follows the table's second value
 * being 1. */
void FUN_00a9ed00(Object00aabe40 *object, const NameTable<InnerEntry013481a0, 24> *table,
                  float elapsed, const float *unsenseLimit) /* derived name */
{
    int sensed = 0;
    int newly = 0;
    unsigned flags = object->recognitionFlags;
    if ((flags & 0xc0) && (flags & 0x90) && (flags & 0x100)) {
        newly = !(flags & 1);
        flags |= 5;
        sensed = 1;
    } else {
        flags &= ~4u;
    }
    object->recognitionFlags = flags;
    if ((flags & 0x160) == 0x160) {
        if (!(flags & 1))
            newly = 1;
        flags |= 9;
        sensed = 1;
    } else {
        flags &= ~8u;
    }
    object->recognitionFlags = flags;
    if (newly) {
        if (flags & 0x10)
            object->recognitionCauseFlags |= 1;
        if (flags & 0x20)
            object->recognitionCauseFlags |= 2;
        if (flags & 0x40)
            object->recognitionCauseFlags |= 4;
        if (flags & 0x100)
            object->recognitionCauseFlags |= 8;
    }
    if (unsenseLimit) {
        object->unsenseElapsedTime = sensed ? 0.0f : elapsed + object->unsenseElapsedTime;
        if (flags & 0x200) {
            if (sensed) {
                object->recognitionFlags = flags & ~0x200u;
                object->lostStateElapsedTime = 0.0f;
            } else {
                object->lostStateElapsedTime = elapsed + object->lostStateElapsedTime;
            }
        } else if (object->unsenseElapsedTime >= *unsenseLimit) {
            object->recognitionFlags = flags | 0x200;
            object->lostStateElapsedTime = elapsed + object->lostStateElapsedTime;
        } else {
            object->lostStateElapsedTime = 0.0f;
        }
    }
    static Name D_582a5c0(D_15a730f, false);
    if (const InnerEntry013481a0 *entry = table->find(D_582a5c0.index))
        if (entry->value <= object->lostStateElapsedTime)
            object->recognitionFlags &= ~1u;
    flags = object->recognitionFlags;
    if (object->requestRemove) {
        flags &= ~1u;
        object->recognitionFlags = flags;
        object->requestRemove = 0;
    }
    if (flags & 2)
        object->recognitionFlags = flags & ~1u;
    static Name D_582a5d0(D_15a731e, false);
    const InnerEntry013481a0 *entry = table->find(D_582a5d0.index);
    if (entry && entry->value == 1.0f)
        object->recognitionFlags |= 0x1000;
    else
        object->recognitionFlags &= ~0x1000u;
}
