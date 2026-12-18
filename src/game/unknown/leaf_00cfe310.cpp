/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d20a0.h"

/* derived name: the record of the type "PhysicsShapeSphere", left for the
 * root's constructor before the constructor's call; made by its
 * registration (leaf_00cfe520.cpp) */
extern Type059458a8 *D_5946d70;

/* derived name: the default creator of Object016d20a0
 * ("PhysicsShapeSphere", the creator shape: the first argument is not
 * used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 68/107 in the mini {this, object016d20a0.cpp, float4_points.cpp} (round
// 2046C), 453 bytes for 507: the base's part as the base (its two origins one 32-byte store with
// the constructor out of line in the class's unit, as FUN_00cf9470). Left: the bounds. The base
// keeps the base body's 16-byte store at +0x9c (0xcfe48b) and then overwrites +0x90..+0xaf with
// scalar stores (-1 three times, 1, 1, 1, then (1, 1) one quadword, 0xcfe4a7..0xcfe4e3); here
// DSE removes the 16-byte store and the bounds come as one vector at +0x90 and two quadwords. So
// in the base the bounds' stores meet the base body only after that body's unit-stage DSE and
// vectoriser (a 16-byte store is not removed by four smaller ones): lead, the bounds set by a
// member function out of line at the unit stage (inlined at the link), e.g. from the radius.
Object016b9108 *FUN_00cfe310(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d20a0));
    D_59458a4.lock();
    D_59458a8 = D_5946d70;
    return new (memory) Object016d20a0(name);
}
