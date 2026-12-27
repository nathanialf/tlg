/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_target013d02c0.h"
#include "tlg_types.h"

/* derived names: slot 7 of the vtables at 0x16d3798, 0x16d3c08 and 0x16d6960:
 * passes the target at +0x8, the three floats its first argument points to,
 * the list and the count of the pair its second points to, and its third and
 * fourth arguments to FUN_007a4fa0, as a tail call. Class and method unknown. */
struct Record013d02e0 { /* derived name */
    const int *skipped;
    unsigned count; /* +0x8 */
};

struct Object013d02e0 { /* derived name */
    u8 unknown0[0x8];
    Target013d02c0 *unknown8;
};

int FUN_013d02e0(Object013d02e0 *self, const float *vector, const Record013d02e0 *record,
                 int *index, int *end) /* derived name */
{
    return FUN_007a4fa0(self->unknown8, vector[0], vector[1], vector[2], record->skipped,
                        record->count, index, end);
}
