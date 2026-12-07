/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the soldier component's type */

/* derived names: the two actions the request names (func_00470450.cpp
 * defines them) */
extern Name D_57d57f0;
extern Name D_57d57f4;

/* derived names: the part at +0x348 of the soldier component
 * (leaf_00ad11a0.cpp's Part057d4a68_348), as this function reads it: the
 * point it is at (+0xa0), the point an action is requested toward (+0xb0),
 * its state (+0xd0) and the action requested (+0xd4: 1 or 2) */
struct Request0046b140 { /* derived name */
    u8 unknown0[0xa0];
    Float4A at;     /* +0xa0 */
    Float4A target; /* +0xb0 */
    u8 unknownc0[0x10];
    int state;  /* +0xd0 */
    int action; /* +0xd4 */
};

/* derived names: the soldier component (of the type D_57d4a68 points to), as
 * far as this function reads it: its position at +0x50 (inside the span
 * Component00503fb0 leaves to its derived classes, so read through a view of
 * its own, as leaf_002a5610.cpp's) and the part at +0x348 */
struct Soldier0046b140 { /* derived name */
    u8 unknown0[0x50];
    Float4A position; /* +0x50 */
    u8 unknown60[0x2e8];
    Request0046b140 *request; /* +0x348 */
};

/* the script C function "Soldier_RequestAction" (FUN_002212a0 registers it):
 * for a node of the type D_5939080 points to (or one derived from it) with a
 * component of the type D_57d4a68 points to, the action the third argument
 * names is requested of the component: D_57d57f0 asks for action 1 toward the
 * soldier's own position (kept when the request's state is 1 and the point
 * it is at lies within 0.5 of it, on the ground plane), D_57d57f4 for action
 * 2 toward the vector the third argument gives. Pushes whether an action was
 * requested and returns 1. */
// NONMATCHING: 138/162 at the base's 675 bytes in a mini with func_00503fb0.cpp (round 1269E, 4
// compiles): one class left: the base forms the position's address once, `add r13, 0x50` at 0x46b28c
// before the state test, and reads [r13], [r13+8] in the distance and the store; this build folds
// +0x50/+0x58 into the distance's loads and forms the address in the store's block. Next lead: what
// keeps that address a value of its own in the first block (CodeGenPrepare does not sink it there)
// (round 1273E: a pointer to the position in place of the reference is the same IR: 138/162, one compile)
int FUN_0046b140(lua_State *state) /* derived name */
{
    int requested = 0;
    if (Object016b9108 *object = nodeArgument(state)) {
        Component00503fb0 *component =
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68);
        if (component) {
            Soldier0046b140 *soldier = reinterpret_cast<Soldier0046b140 *>(component);
            Name action = nameArgument(state, 2);
            if (action == D_57d57f0) {
                Request0046b140 *request = soldier->request;
                const Float4A &position = soldier->position;
                request->action = 1;
                const float dx = request->at.x - position.x;
                const float dz = request->at.z - position.z;
                if (request->state != 1 || sqrtf(dx * dx + dz * dz) > 0.5f)
                    request->target = position;
                requested = 1;
            } else if (action == D_57d57f4) {
                Float4A target;
                ArgumentReader00c8c290 third(state, 2);
                FUN_00c8edb0(&third, &target);
                Request0046b140 *request = soldier->request;
                request->action = 2;
                request->target = target;
                requested = 1;
            }
        }
    }
    pushBoolean(state, requested);
    return 1;
}
