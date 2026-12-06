/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134a810.h"

/* derived names: the object FUN_00912740 is given first (a navigation
 * mesh's, leaf_00906a30.cpp) and FUN_00441580's own object: a point at
 * +0x110 and that object at +0x228 */
struct Mesh00912740; /* derived name */

void FUN_00912740(Mesh00912740 *mesh, Object0134a810 *query); /* derived name */

struct Owner00441580 { /* derived name */
    u8 unknown0[0x110];
    Float4A point110; /* +0x110 */
    u8 unknown120[0x108];
    Mesh00912740 *mesh; /* +0x228 */
};

/* derived names: false without the mesh at +0x228; else an Object0134a810
 * made from the point given, (0.01, 2, 0.01, 1) and the point at +0x110 is
 * handed to FUN_00912740, and the answer is whether its int at +0x44 is
 * not zero. Its callers are not traced. */
// NONMATCHING: 23/62 single-unit, 153 bytes against 229 (round 1216E): the base has the query's
// destructor in line (vtable 0x16c7328's store, the block at +0x68 freed through the owner table)
// and returns `found & 1` after it (`and bl, al`); here ~Object0134a810 is a call. In a mini with
// leaf_0134a810.cpp 27/62, 168 bytes: the destructor's own call is kept (class K).
bool FUN_00441580(Owner00441580 *self, const Float4A &point) /* derived name */
{
    Mesh00912740 *mesh = self->mesh;
    if (!mesh)
        return false;
    const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
    Object0134a810 query(point, extent, &self->point110);
    FUN_00912740(mesh, &query);
    return query.unknown44Value() != 0;
}
