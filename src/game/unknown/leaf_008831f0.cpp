/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: adds a Name to the set at +0x38 of the record that the
 * object at 0x57c9390 reaches through +0x108 and +0x30, unless it is there
 * already (the template's addUnique, compiled once in leaf_004cd930.cpp
 * and called here after the unit's own search); the first argument is not read. The
 * fields' meaning is not traced. */
extern template void Array05943280<Name>::addUnique(const Name &);

struct Record008831f0 /* derived name */
{
    u8 unknown0[0x38];
    Array05943280<Name> values; /* +0x38 */
};

struct Member057c9390_108 /* derived name */
{
    u8 unknown0[0x30];
    Record008831f0 *unknown30; /* +0x30 */
};

struct Object057c9390 /* derived name */
{
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108; /* +0x108 */
};

extern Object057c9390 *D_57c9390;

struct Object008831f0; /* derived name */

void FUN_008831f0(Object008831f0 *, const Name &value) /* derived name */
{
    Array05943280<Name> &values = D_57c9390->unknown108->unknown30->values;
    if (values.indexOf(value) < 0)
        values.addUnique(value);
}
