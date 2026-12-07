/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_01449ea0, called by FUN_01178600 and FUN_0117b3d0 (not
 * written): while the pointer at +0x88 of the object is null, the
 * components of the type D_57caf68 points to on the node reached through
 * +0x8, +0x218 and +0x28 are scanned, and the one whose word at +0x34 (its
 * "assetName", the index of a name) is "trunk" (the string at 0x15c83d7, a static of the function at 0x5ad5508,
 * interned once as a copy: the last argument of FUN_013baad0 0) gives its
 * pointer at +0x238 to +0x88. The scan does not stop at a match: the last
 * such component's is kept. The classes are not traced. */
struct Trunk01449ea0 : Component00503fb0 { /* derived name */
    /* +0x34: "assetName" (its type, the one D_57caf68 points to, registers
     * as "Ai2SurfaceAbstractExt" with that field record at +0x34: FUN_00297c40,
     * FUN_00cbb0e0 at 0x29b809), the index of a name */
    unsigned assetName;
    u8 unknown38[0x1fc];
    void *unknown238; /* +0x238 */
};

struct Place01449ea0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node28; /* +0x28 */
};

struct Holder01449ea0 { /* derived name */
    u8 unknown0[0x218];
    Place01449ea0 *place218; /* +0x218 */
};

struct Owner01449ea0 { /* derived name */
    u8 unknown0[0x8];
    Holder01449ea0 *holder8; /* +0x8 */
    u8 unknown10[0x78];
    void *trunk88; /* +0x88: the trunk's pointer at +0x238 (derived name) */
};

extern const char D_15c83d7[6];
extern Type00503fb0 *D_57caf68; /* derived name: the trunk's type */

void FUN_01449ea0(Owner01449ea0 *self) /* derived name */
{
    if (self->trunk88)
        return;
    static Name D_5ad5508(D_15c83d7, false);
    Object016b85e0 *node = self->holder8->place218->node28;
    unsigned next = 0;
    for (Component00503fb0 *component = node->nextComponent(D_57caf68, next); component;
         component = node->nextComponent(D_57caf68, next)) {
        Trunk01449ea0 *trunk = static_cast<Trunk01449ea0 *>(component);
        if (D_5ad5508.index == trunk->assetName)
            self->trunk88 = trunk->unknown238;
    }
}
