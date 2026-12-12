/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived name: the point (x, y, z) turned by a rotation, written to the
 * first argument (func_00315310.cpp; no `mov rax` of the out pointer at its
 * end, 0x315bd2 to 0x315be9: an out pointer, not a returned value) */
void FUN_00315a10(Float4A *out, const Float4A &rotation, float x, float y,
                  float z); /* derived name */

/* derived names: a point turned in place by the rotation at the first
 * argument, through FUN_00315a10 (the result's slot on the stack copied
 * back whole), and returned. */
/* Called at 1,111 sites in the base and inlined at none, though a single block far under the link's
 * threshold: marked never-inline (tlg_types.h). Declared once in tlg_game_rotation.h; with the
 * mark leaf_00ff5e60.cpp and leaf_01262530.cpp call it through that declaration, their rows equal
 * in a mini with this unit (round 1824F). OPEN (FINISHING rule 6): tlg_game_fadeslot00ff5c30.h and
 * func_0113d440.cpp still declare it returning `const Float4 *`: the base reads the result as an
 * unaligned vector (`vmovups xmm0, [rax]` at 0xff5ce2), and through the header's Float4A the read
 * becomes two qword loads (FUN_00ff5c30 266 bytes for 248, FUN_0113f6f0 310 for 292). */
NOINLINE Float4A *FUN_0134b990(const Float4A *rotation, Float4A *point) /* derived name */
{
    Float4A turned;
    FUN_00315a10(&turned, *rotation, point->x, point->y, point->z);
    *point = turned;
    return point;
}
