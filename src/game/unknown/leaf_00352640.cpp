/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_entry00c8b0d0.h"

/* derived names: the owner of two arrays of records made with new[] (the
 * count in the 16-byte cookie before them, `mov rax, [r12-8]`); its class
 * is not traced */
struct Owner00352640 { /* derived name */
    u8 unknown0[0x68];
    Entry00c8b0d0 *entries68; /* +0x68 */
    Entry00c8b0d0 *entries70; /* +0x70 */
};

/* derived name: each array there destroyed (its records' references
 * released, the last record first) and freed, and its pointer cleared */
void FUN_00352640(Owner00352640 *owner) /* derived name */
{
    if (owner->entries68) {
        delete[] owner->entries68;
        owner->entries68 = 0;
    }
    if (owner->entries70) {
        delete[] owner->entries70;
        owner->entries70 = 0;
    }
}
