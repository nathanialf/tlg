/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object002c0420.h"
#include "tlg_game_object003319f0.h"

/* derived names: an entry of a list below, 0x50 bytes: a position at +0x0
 * and a kind at +0x44 */
struct Entry002d9720 { /* derived name */
    Float4A position;  /* +0x0, derived name */
    u8 unknown10[0x34];
    int kind; /* +0x44, derived name */
    u8 unknown48[0x8];
};

/* derived names: an element of the record's locked array
 * (leaf_002c0420.cpp), as far as this function reads it: a state at +0x280,
 * an id at +0x320 and an array of lists of entries at +0x328 */
struct Element002c0550 { /* derived name */
    u8 unknown0[0x280];
    int state; /* +0x280, derived name */
    u8 unknown284[0x9c];
    int id;                                            /* +0x320, derived name */
    Array05943280<Array05943280<Entry002d9720>> lists; /* +0x328 */
};

extern const Type00503fb0 *D_57cb848; /* derived name: the type looked up (leaf_002c4210.cpp) */

/* derived names: the position of the first entry of kind 1 in the first
 * list of the element whose state is 2 and whose id is `id`, among the
 * elements of the record the object's owner holds for the key; whether one
 * was found. */
int FUN_002d9720(const int *id, Object003319f0 *object, Float4A *position) /* derived name */
{
    if (!object || !object->unknown28)
        return 0;
    Object002c0420 *record =
        static_cast<Object002c0420 *>(FUN_00c57870(object->unknown28, D_57cb848, 0));
    if (!record || *id == 0)
        return 0;
    unsigned count = FUN_002c0420(record);
    for (unsigned i = 0; i < count; ++i) {
        Element002c0550 *element = FUN_002c0550(record, i);
        if (element && element->state == 2 && element->id == *id) {
            if (element->lists.size() == 0)
                return 0;
            const Array05943280<Entry002d9720> &list = element->lists[0];
            for (unsigned j = 0; j < list.size(); ++j) {
                if (list.at(j).kind == 1) {
                    *position = list.at(j).position;
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
