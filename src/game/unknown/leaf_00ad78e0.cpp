/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00351760.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

/* derived names: the object at +0x238 of the part at +0xd68 of the marker
 * component (leaf_00ad11a0.cpp's Holder057d4a68_d68_238): its node at
 * +0x38 */
struct Holder00ad78e0 { /* derived name */
    u8 unknown0[0x38];
    Object016b85e0 *node; /* +0x38 */
};

struct Part00ad78e0 { /* derived name */
    u8 unknown0[0x238];
    Holder00ad78e0 *unknown238; /* +0x238 */
};

extern Type00503fb0 *D_5945fa0; /* derived name */

/* derived names: the int at +0x58 of the node's component of the type
 * D_5945fa0 points to set to 0, then the node handed to FUN_00c55dd0 with
 * the part. Called directly. */
// NONMATCHING: 172 bytes for 172, 45 of 56 instructions in a mini with leaf_00ad11a0.cpp (round 2734E); the
// base finds into rcx with the counter in edx, FUN_00acfd10's open register class
void FUN_00ad78e0(Part00ad78e0 *part) /* derived name */
{
    if (OverlapSensorExt *sensor =
            static_cast<OverlapSensorExt *>(part->unknown238->node->component(D_5945fa0)))
        sensor->setActive(0);
    if (Object016b85e0 *node = part->unknown238->node)
        FUN_00c55dd0(node, reinterpret_cast<Object016b85e0 *>(part), 0);
}
