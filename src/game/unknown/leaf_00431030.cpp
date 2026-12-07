/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object00431030.h"

/* derived names: drops what the record at +0x370 holds (when its flag at
 * +0x80 is set: slot 7 of the held object with 0, its int at +0x14 and the
 * pointer cleared, then the flag); when the flag at +0x498 is set and the
 * object at +0x28 is not null, clears the flag and passes the names at
 * 0x57d6c3c and 0x57d6b8c and the object's own name to FUN_004a6bf0 (as
 * leaf_00abec40.cpp passes 0x57d6cf4 and 0x57d6b88); calls FUN_00431100
 * with 0 and -1; then, with +0x28 set, hands itself to FUN_00481ec0 on the
 * object at +0x900 of the global's member at +0x38 (when there is one), a
 * tail call. The types are not traced further. */
struct Object00481ec0; /* derived name */

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Object00481ec0 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern const Name D_57d6c3c; /* derived name */
extern const Name D_57d6b8c; /* derived name */

void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */
void FUN_00481ec0(Object00481ec0 *target, Object00431030 *self);             /* derived name */

void FUN_00431030(Object00431030 *self) /* derived name */
{
    Record00431030 *record = self->unknown370;
    if (record->unknown80) {
        Held00431030 *held = record->unknown78;
        if (held) {
            held->slot7(0);
            held->unknown14 = 0;
            record->unknown78 = 0;
        }
        record->unknown80 = false;
    }
    if (self->unknown498 && self->node) {
        self->unknown498 = false;
        FUN_004a6bf0(D_57d6c3c, D_57d6b8c, self->node->name);
    }
    FUN_00431100(self, 0, -1); /* no weapon */
    if (self->node) {
        Object00481ec0 *target = D_57c9390->unknown38->unknown900;
        if (target)
            FUN_00481ec0(target, self);
    }
}
