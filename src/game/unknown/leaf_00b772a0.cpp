/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6c20.h"
#include "tlg_game_object016b85e0.h"

struct Object05938c40_b0; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    Object05938c40_b0 *unknownb0; /* +0xb0 */
};

extern Object05938c40 *D_5938c40;

/* derived names: the call slot 12 makes with what FUN_009f5540 found */
void FUN_00ce2a80(Object05938c40_b0 *target, Held00b772a0 *held, const Float4A *first,
                  const Float4A *second, const Float4A *position, const Float4A *direction,
                  int on); /* derived name */

/* derived names: slot 12 of the vtables at 0x16b6c20 and 0x16b6c98; the
 * last argument is clear bit 1 of the int at +0x68 */
void Object016b6c20::slot12()
{
    FUN_009f5540(&held60, static_cast<Object016b85e0 *>(unknown28));
    Held00b772a0 *held = static_cast<Held00b772a0 *>(held60.get());
    if (held && held->unknown58 && held->unknownb0) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
        FUN_00ce2a80(D_5938c40->unknownb0, held, &unknown40, &unknown50, &node->unknown120,
                     &node->unknown140, !((unknown68 >> 1) & 1));
    }
}
