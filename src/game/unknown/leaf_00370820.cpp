/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_made002d8aa0.h"
#include "tlg_game_object016a8bc8.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_record002db4b0.h"
#include "tlg_game_record057cb848.h"
#include "tlg_game_slots00370c20.h"

/* derived name: a path made into points with an entry's four sizes; not traced */
void FUN_002d4c70(Object016ab1d8 *path, Array05943280<Record002db4b0> *points, float first,
                  float second, float third, float fourth);

/* derived names: takes a numbered slot from the owner's set (0 when none is
 * free); when its name has a string and the object a node holding a record of
 * D_57cb848's type, the record's entry for the kind gives the sizes each path
 * is made into points with, and FUN_002d8aa0 makes the thing from the name,
 * the kind, the object, both point lists and the mode. When it is made its
 * name is stored in `out`, `mark` gives it bit 2 of +0x289 and the result is
 * 1; when it is not the result is 0. */
// NONMATCHING: 208/245 instructions in place, 1016 of 1016 bytes; the first unequal instruction of the base is at 0x370848.
// The object is tested ahead of the string (the base: 0x3708a3, then 0x3708ac).
int FUN_00370820(Object016a8bc8 *self, Object016a8430 *object, Object016ab1d8 *forward,
                 Object016ab1d8 *backward, Name *out, int mode, const Name &kind,
                 int mark) /* derived name */
{
    Name *name = FUN_00370c20(&self->slots);
    if (!name)
        return 0;
    const char *string = name->string();
    const char *wanted = kind.string();
    Made002d8aa0 *made = 0;
    if (string && object && object->node) {
        Record057cb848 *record =
            static_cast<Record057cb848 *>(FUN_00c57870(object->node, D_57cb848, 0));
        if (record) {
            Entry057cb848 *entry = record->entry(Name(Name::intern(wanted)));
            if (entry) {
                float first = entry->unknown3c;
                if (first <= 0.0f)
                    first = entry->unknown2c;
                first -= entry->unknown80;
                float second = entry->unknown30 - entry->unknown80;
                Array01343a80<Record002db4b0> ahead;
                float third = entry->unknown40;
                if (third <= 0.0f)
                    third = entry->unknown34;
                FUN_002d4c70(forward, &ahead, first, second, third, entry->unknown38);
                first = entry->unknown2c - entry->unknown80;
                second = entry->unknown30 - entry->unknown80;
                Array01343a80<Record002db4b0> behind;
                FUN_002d4c70(backward, &behind, first, second, entry->unknown34, entry->unknown38);
                made = FUN_002d8aa0(string, wanted, object, &ahead, &behind, mode);
            }
        }
    }
    if (made) {
        *out = *name;
        if (mark)
            made->flags |= 4;
        return 1;
    }
    Slot00370c20 *slot = static_cast<Slot00370c20 *>(name);
    slot->state = 1;
    slot->result = 0;
    return 0;
}
