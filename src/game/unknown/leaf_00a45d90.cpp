/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_string01331840.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script C function "Sound_PutImpulse" (its usage
 * "Sound_PutImpulse()"; FUN_00a44ab0's registration through FUN_00c87e30,
 * lea at 0xa44c3a): the scene node the first argument's string names (of
 * the type at 0x5939080 or one derived from it) and its component of the
 * type the pointer at 0x5946a58 holds; the length of the component's vector
 * at +0x130 is formatted after "chainHangerGate_01" and posted with the
 * name "Impulse.Sound.enter" and the component's node's name to the
 * dispatcher at +0xd0 of the object the pointer at 0x5938c40 holds. No
 * results. The types are not traced beyond these fields. */
struct Component00a45d90 : public Object01343880 { /* derived name */
    u8 unknown34[0xfc];
    float velocity[3]; /* +0x130: its length is the impulse */
};

extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */
extern Type00503fb0 *D_5946a58; /* derived name: the component's type */

/* derived name: posts the impulse of the node a string names. The script
 * function hands its argument on, as FUN_00a462e0's setFlag and FUN_00a44f20's
 * setDebugFlag: the string's null is a value where the body begins (`mov ebx,
 * 0` at 0xa45dae, the jae at 0xa45dc2 to the test at 0xa45dce). */
static void putImpulse(const char *string)
{
    Name name(Name::intern(string));
    if (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080)) {
        if (Component00a45d90 *component =
                static_cast<Component00a45d90 *>(node->findComponent(D_5946a58))) {
            /* the three read together (0xa45ee6, 0xa45eef, 0xa45ef8) */
            const float x = component->velocity[0];
            const float y = component->velocity[1];
            const float z = component->velocity[2];
            float impulse = sqrtf(x * x + y * y + z * z);
            Name event(String01331840("Impulse.Sound.enter"));
            Name value(String01331840("%s|%.3f", "chainHangerGate_01", impulse));
            /* read ahead of the post's copies (0xa46007, the first raise at 0xa46036) */
            const Object016b85e0 *sender = component->node;
            D_5938c40->links->post(event, sender->name, value);
        }
    }
}

// NONMATCHING: 1145 bytes of 1145, 274 instructions for 276, 199 alike (mini of 126 units, round 2622C);
// every block and call is the base's. Left: the registers: the node in r13 and the component in r12, the
// base the other way round; the value's index, which the base has in eax over the text's test (0xa45fcc),
// is a frame slot here, its 0 stored ahead of the first format; and in the post the base keeps the sender's
// index in rbx and makes the name table's address anew behind operator new (0xa46078), the build the reverse.
int FUN_00a45d90(lua_State *state) /* derived name */
{
    putImpulse(state->base < state->top ? FUN_00db6b20(state, state->base, 0) : 0);
    return 0;
}
