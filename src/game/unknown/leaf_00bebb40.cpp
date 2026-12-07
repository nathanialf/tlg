/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_propertytable0139e980.h"

/* derived names: the names a property table holds released, before the
 * table itself is (FUN_013a2180, FUN_0058d410): from the cursor's first
 * property on, a property of a name's kind (10) has its name, or its 32
 * names when it is in its array form, released, and each property's key
 * is released */
// NONMATCHING: 442 bytes against 452 single-unit (round 1501C, two compiles): the cursor, the loop and both
// release forms are the base's. Left: the base loads the data (+0x40) before the flag byte's test and tests the
// array flag as a dword (`mov ecx, 0x10000; and eax, ecx`) where this build narrows it to `test byte [+6], 1`;
// the base keeps the table spilled at [rbp-0x48] and the count in eax across the latch
void FUN_00bebb40(PropertyTable0139e980 *table) /* derived name */
{
    PropertyCursor0139e980 cursor;
    FUN_0139e980(&cursor, table);
    PropertyTable0139e980 *properties = cursor.table;
    for (unsigned i = cursor.index; i < properties->count; ++i) {
        Name *key = &properties->keys[i];
        const PropertyType0139e980 *type = &properties->types[i];
        if (type && type->kind == 10) {
            const int offset = properties->offsetOf(i);
            if ((properties->flags[i] & 0x80) && (type->flags & 0x10000)) {
                Name *names = reinterpret_cast<Name *>(properties->data + offset);
                for (int k = 0; k < 32; ++k)
                    names[k].release();
            } else {
                reinterpret_cast<Name *>(properties->data + offset)->release();
            }
        }
        if (key)
            key->release();
    }
}
