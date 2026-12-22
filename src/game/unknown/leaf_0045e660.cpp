/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: the record at +0x340 of the object: three arrays of
 * names at +0x28, +0x70 and +0x88, searched in the order +0x70, +0x88,
 * +0x28. Whether either of the two names at 0x57d54b0 and 0x57d54b4 is in
 * one of them. Its callers are FUN_004315b0 and FUN_0043c7b0; the classes
 * are not traced. */
struct Record0045e660 { /* derived name */

    /* whether the name is in one of the three arrays */
    bool has(const Name &name) const /* derived name */
    {
        if (unknown70.indexOf(name) >= 0)
            return true;
        if (unknown88.indexOf(name) >= 0)
            return true;
        return unknown28.indexOf(name) >= 0;
    }

    u8 unknown0[0x28];
    Array05943280<Name> unknown28; /* +0x28 */
    u8 unknown40[0x30];
    Array05943280<Name> unknown70; /* +0x70 */
    Array05943280<Name> unknown88; /* +0x88 */
};

struct Object0045e660 { /* derived name */
    u8 unknown0[0x340];
    Record0045e660 *unknown340; /* +0x340 */
};

extern const Name D_57d54b0; /* derived name */
extern const Name D_57d54b4; /* derived name */

bool FUN_0045e660(Object0045e660 *self) /* derived name */
{
    const Record0045e660 *record = self->unknown340;
    return record->has(D_57d54b0) || record->has(D_57d54b4);
}
