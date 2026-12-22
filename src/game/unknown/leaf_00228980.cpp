/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_record00228980.h"

/* derived names: the work handed to a job: the record and the time */
struct Task00228980 { /* derived name */
    u8 unknown0[0x10];
    Record00228980 *record; /* +0x10 */
    float time;             /* +0x18 */
};

extern Type00503fb0 *D_5829020; /* derived name: the holder's type */

void FUN_004829d0(Record00228980_900 *record, float time); /* derived name; not traced */
void FUN_00231170(Record00228980_8c8 *record, float time); /* derived name; not traced */

/* derived names: a job's function (no direct caller): the time handed to
 * the record at +0x900, then each component of the record updated (slot
 * 11) when its int at +0x30 is set and its node is neither marked 0x80 nor
 * marked 0x40 without children, but for a holder with its +0x440 set; one
 * held off gets slot 14; then the time handed to the record at +0x8c8 */
void FUN_00228980(Task00228980 *task) /* derived name */
{
    FUN_004829d0(task->record->unknown900, task->time);
    for (unsigned i = 0; i < task->record->components.size(); ++i) {
        Object016a9990 *component = task->record->components.at(i);
        const Object016b85e0 *node = component->node;
        if (component->unknown30 && !(node->unknown24 & 0x80) &&
            (!(node->unknown24 & 0x40) || node->children.size())) {
            Object016b2930 *holder = component && component->isKindOf(D_5829020)
                                         ? static_cast<Object016b2930 *>(component)
                                         : 0;
            if (!holder || !holder->unknown440)
                component->slot11(task->time);
        } else {
            component->slot14(task->time);
        }
    }
    FUN_00231170(task->record->unknown8c8, task->time);
}
