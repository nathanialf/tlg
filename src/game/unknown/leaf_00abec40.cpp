/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_types.h"

/* derived names: a callback, the first word of the 16-byte record at 0x16b3518
 * (its second word null): looks the object at 0x57d6d38 up through
 * FUN_002a45c0, with 1, in the object the pointer at +0x28 holds (when there
 * is one) and, for a record found, passes the objects at 0x57d6cf4 and
 * 0x57d6b88 and the record's member at +0x58 to FUN_004a6bf0, a tail call.
 * The callees' results are not traced; the callback's signature is taken
 * from its body. */
struct Object00abec40 /* derived name */
{
    u8 unknown0[0x28];
    Object016b85e0 *unknown28; /* +0x28 */
};

extern const Name D_57d6d38; /* derived name: the key looked up (leaf_00accd20.cpp) */
extern const Name D_57d6cf4; /* derived name */
extern const Name D_57d6b88; /* derived name (leaf_004af420.cpp) */

void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */

void FUN_00abec40(const Object00abec40 *self) /* derived name */
{
    if (!self->unknown28)
        return;
    Component00503fb0 *record = FUN_002a45c0(self->unknown28, &D_57d6d38, 1);
    if (record)
        FUN_004a6bf0(D_57d6cf4, D_57d6b88, record->name58);
}
