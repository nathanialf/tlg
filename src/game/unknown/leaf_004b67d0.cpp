/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004b63a0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the record FUN_002a45c0 finds for a node under a key, as
 * far as the check reads it: the node it belongs to at +0x28, an int at
 * +0x30 that is nonzero while it is live, its name at +0x58 and flags at
 * +0x5c (the same fields leaf_008192d0.cpp's script functions read of the
 * game objects by type) */
struct Record002a45c0 : public Object016b9108 { /* derived name */
    Object016b85e0 *owner28;                    /* +0x28 */
    int unknown30;                              /* +0x30 */
    u8 unknown34[0x24];
    Name name58; /* +0x58 */
    u32 flags5c; /* +0x5c */
};

extern Name D_57d826c; /* derived name: the key (func_004b6900.cpp) */

Record002a45c0 *FUN_002a45c0(Object016b85e0 *owner, const Name *key,
                             int unknown2); /* derived name */

/* derived name: the second half of the check (FUN_004b63e0): the record
 * kept at +0x78 when it is live and the target's (the target read once,
 * before the record's tests: `mov rdi, [r15+0x28]` ahead of `test r14,
 * r14`), else the usable target's
 * record of the key at 0x57d826c found and kept (false for none); true when
 * that record's flag 0x1 at +0x5c is clear and it is live */
bool FUN_004b67d0(Object004b63a0 *self)
{
    Record002a45c0 *record = self->record78.get();
    Object016b85e0 *target = self->target;
    if (!record || !record->unknown30 || record->owner28 != target) {
        if (!target || !(target->unknown24 & 1))
            return false;
        record = FUN_002a45c0(target, &D_57d826c, 0);
        if (!record)
            return false;
        self->record78.set(record);
    }
    return !(record->flags5c & 1) && record->unknown30;
}
