/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_node0086b4d0.h"

/* derived names: the event FUN_00857b20 is handed: its kind at +0xc, flags
 * at +0x34 (the low six bits the group of nodes to step), a position at
 * +0x3c and a direction at +0xc0. Not traced otherwise. */
struct Position00857b20 { /* derived name */
    float x, y, z;
};

struct Event00857b20 { /* derived name */
    u8 unknown0[0xc];
    Name kind; /* +0xc */
    u8 unknown10[0x24];
    unsigned flags34; /* +0x34 */
    u8 unknown38[0x4];
    Position00857b20 position; /* +0x3c */
    u8 unknown48[0x78];
    Vector01347c00 direction; /* +0xc0 */
};

extern Name D_5826494;                /* derived name: the kind handled */
extern const Type00503fb0 *D_581d9e0; /* derived name: the node's type */

/* derived name: a handler of the table FUN_008506c0 builds (the `lea` at
 * 0x850917, stored at 0x581d208). For an event of the kind D_5826494 names,
 * the node `name` names (of the type D_581d9e0 points to, usable by this
 * thread) is stepped once with a context made on the stack: the event's
 * group, its position as a point (w 1), its direction and the direction's
 * length. Returns 1. The first argument is not read. */
// NONMATCHING: in a module probe with kindOf and currentHeapIndex defined, equal through the length
// (one load of z placed later in the base); in the children's loop the build hoists the context's
// first reference (`mov r13, [rsp+0x20]` before the loop, `mov rdx, r13`) where the base reads it at
// each child (`mov rdx, [rsp]`), so the node is spilled and the frame is 0x20 larger
int FUN_00857b20(void *, const Event00857b20 *event, const Name *name) /* derived name */
{
    if (event->kind == D_5826494) {
        Node0086b4d0 *node = findNamed<Node0086b4d0>(*name, D_581d9e0);
        if (node) {
            const int group = event->flags34 & 0x3f;
            Object01347c00 context;
            context.group = group;
            context.point =
                Point01347c00(event->position.x, event->position.y, event->position.z, 1.0f);
            context.direction = event->direction;
            const float x = lane(event->direction.v, 0);
            const float y = lane(event->direction.v, 1);
            const float z = lane(event->direction.v, 2);
            context.length = sqrtf(x * x + y * y + z * z);
            node->step(&context);
        }
    }
    return 1;
}
