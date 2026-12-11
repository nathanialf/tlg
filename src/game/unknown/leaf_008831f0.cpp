/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"

/* derived names: adds a Name to the perpetual data's "treasures" (+0x38 of
 * the record at +0x30 of the save record, +0x108 of the object at
 * 0x57c9390), unless it is there already (the template's addUnique, compiled once in leaf_004cd930.cpp
 * and called here after the unit's own search); the first argument is not read. The
 * fields' meaning is not traced. */
extern template void Array05943280<Name>::addUnique(const Name &);

struct Object057c9390 /* derived name */
{
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

struct Object008831f0; /* derived name */

void FUN_008831f0(Object008831f0 *, const Name &value) /* derived name */
{
    Array01343a80<Name> &values = D_57c9390->unknown108->PerpetualData.get()->treasures;
    if (values.indexOf(value) < 0)
        values.addUnique(value);
}
