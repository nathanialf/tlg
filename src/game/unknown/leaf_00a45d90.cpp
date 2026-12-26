/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_string01331840.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */
extern Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: posts the impulse of the node a string names: the length of
 * its rigid body's velocity, formatted after "chainHangerGate_01", with the
 * event's name and the body's node's. The script function hands its argument
 * on, as FUN_00a462e0's setFlag and FUN_00a44f20's setDebugFlag: the string's
 * null is a value where the body begins (`mov ebx, 0` at 0xa45dae, the jae at
 * 0xa45dc2 to the test at 0xa45dce). */
static void putImpulse(const char *string)
{
    Name name(Name::intern(string));
    if (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080)) {
        if (RigidBodyExt *body = static_cast<RigidBodyExt *>(node->component(D_5946a58))) {
            /* the three read together (0xa45ee6, 0xa45eef, 0xa45ef8) */
            const float x = body->velocity.x;
            const float y = body->velocity.y;
            const float z = body->velocity.z;
            float impulse = sqrtf(x * x + y * y + z * z);
            Name event(String01331840("Impulse.Sound.enter"));
            Name value(String01331840("%s|%.3f", "chainHangerGate_01", impulse));
            /* both read ahead of the post's copies, the dispatcher first
             * (0xa45ffd, 0xa46007, the first raise at 0xa46036), as in
             * FUN_00333580 */
            Dispatcher00c644d0 *links = D_5938c40->links;
            const Object016b85e0 *sender = body->node;
            links->post(event, sender->name, value);
        }
    }
}

/* the script C function "Sound_PutImpulse" (its usage "Sound_PutImpulse()";
 * FUN_00a44ab0's registration through FUN_00c87e30, lea at 0xa44c3a). No
 * results. */
// NONMATCHING: 1145 bytes of 1145, 274 instructions for 276, 198 alike (mini of 127 units, round 2634C);
// every block and call is the base's. Left: the registers: the node in r13 and the body in r12, the base
// the other way round; the value's index, which the base has in eax over the text's test (0xa45fcc), is a
// frame slot here, its 0 stored ahead of the first format; and in the post the base keeps the sender's
// index in rbx and makes the name table's address anew behind operator new (0xa46078), the build the reverse.
int FUN_00a45d90(lua_State *state) /* derived name */
{
    putImpulse(state->base < state->top ? FUN_00db6b20(state, state->base, 0) : 0);
    return 0;
}
