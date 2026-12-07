/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e75d30.cpp) */
extern Type00503fb0
    *D_5947380; /* derived name: a type of node moved along its own axes when asked */

/* derived names: sixteen floats returned by value, four rows (as
 * func_010ef520.cpp's) */
struct Rows0134b9f0 { /* derived name */
    Float4Data rows[4];
};

/* derived name: the rotation of a quaternion as four rows (not written) */
void FUN_0134b9f0(Rows0134b9f0 *rows, const Float4Data &q); /* derived name: func_00315310.cpp */

/* derived name: a node's position moved by three distances, the node marked
 * changed (bit 0 of its flags) when it moves */
static inline void moveBy(Object016b85e0 *node, float dx, float dy, float dz)
{
    const float x = node->position.x + dx;
    const float y = node->position.y + dy;
    const float z = node->position.z + dz;
    if (node->position.x != x || node->position.y != y || node->position.z != z) {
        node->position.x = x;
        node->position.y = y;
        node->position.z = z;
        node->flags |= 1;
    }
}

/* derived name: a script C function: with four arguments or more, the name
 * of a node (D_5939080's type) and three numbers: the node, when this thread
 * may use it, is moved by the three; with a fifth argument that is not 0
 * and a node of D_5947380's type, along the axes of its rotation
 * (FUN_0134b9f0). A position that changes marks the node changed (bit 0 of
 * the flags). Returns 0 (no results). */
// NONMATCHING: 60/192 in a mini with func_00cbb000.cpp and func_00503fb0.cpp, 801 bytes for 842
// (round 1280B, 2 compiles): every block and all the float arithmetic are the base's. Left:
// registers. The base keeps the name's index in r14 to the end (`mov eax, r14d; shl rax, 5`
// again for the release at 0xe6bc14, `mov edi, r14d`), the node in r12, the type in rbx, and
// takes the guard's pointer again into r15 inside the flag's test (0xe6ba87); here the index's
// scaled form from the record's lookup is kept in rbx for the release and the index spilled.
// Round 1286B (stage-1 IR of the mini read, no compile): the Name is promoted at stage 1 (all
// inline), so the index is already one value from FUN_013baad0 to the release (not cookbook
// 31100's reread local); the difference is its zero extension, which GVN's PRE hoists above the
// type's null test (`%.pre12 = zext` shared by the lookup and the release), where the base
// extends it again in each block (`mov eax, r14d` at 0xe6ba49 and at 0xe6bc14). Lead: what keeps
// the release's extension from being partially redundant with the lookup's in the base.
int FUN_00e6b910(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count < 4)
        return 0;
    const Name name = nameArgument(state, 1);
    const float x = toNumber(state, 2);
    const float y = toNumber(state, 3);
    const float z = toNumber(state, 4);
    const int local = count >= 5 ? (int)toNumber(state, 5) : 0;
    if (name.index == 0)
        return 0;
    if (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080)) {
        if (local && node->isKindOf(D_5947380)) {
            Rows0134b9f0 axes;
            FUN_0134b9f0(&axes, reinterpret_cast<const Float4Data &>(node->rotation));
            moveBy(node, axes.rows[0].x * x + axes.rows[1].x * y + axes.rows[2].x * z,
                   axes.rows[0].y * x + axes.rows[1].y * y + axes.rows[2].y * z,
                   axes.rows[0].z * x + axes.rows[1].z * y + axes.rows[2].z * z);
        } else {
            moveBy(node, x, y, z);
        }
    }
    return 0;
}
