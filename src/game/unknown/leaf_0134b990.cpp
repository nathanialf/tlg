/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived name: the point (x, y, z) turned by a rotation, written to the
 * first argument (func_00315310.cpp; no `mov rax` of the out pointer at its
 * end, 0x315bd2 to 0x315be9: an out pointer, not a returned value) */
void FUN_00315a10(Float4A *out, const Float4A &rotation, float x, float y,
                  float z); /* derived name */

/* derived names: a point turned in place by the rotation at the first
 * argument, through FUN_00315a10 (the result's slot on the stack copied
 * back whole), and returned. Called and never inlined in the base: defined
 * over its own parameter types, leaf_00ff5e60.cpp's declaration is of
 * another name. */
/* OPEN (FINISHING rule 6): declared once in tlg_game_rotation.h since round 1683E (the rotation a
 * Float4A, as FUN_0135b050's). Four rowed units still declare it under another name
 * (leaf_00ff5e60.cpp, leaf_01262530.cpp and tlg_game_fadeslot00ff5c30.h's leaf_00ff5c30.cpp and
 * leaf_01262300.cpp): with the header's declaration the link inlines it into their six rows where
 * the base calls it (a module of the unit and this one: FUN_00315a10 called from the caller, 110
 * bytes for 83); FUN_010efa90 keeps the call under the same declaration. Cause not found (round
 * 513D: not its address range, its callers' count, its cost or its unit: a single block, cost 25
 * under the link's threshold of 262 with its bonuses). The base calls it at 1,111 sites and
 * inlines it at none. FUN_00ff5c30 reads the result as an unaligned vector (`vmovups xmm0, [rax]`
 * at 0xff5ce2), this body stores it aligned through `point`. */
Float4A *FUN_0134b990(const Float4A *rotation, Float4A *point) /* derived name */
{
    Float4A turned;
    FUN_00315a10(&turned, *rotation, point->x, point->y, point->z);
    *point = turned;
    return point;
}
