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
struct Component00a45d90 : public Component00503fb0 { /* derived name */
    u8 unknown8c[0xa4];
    float velocity[3]; /* +0x130: its length is the impulse */
};

extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */
extern Type00503fb0 *D_5946a58; /* derived name: the component's type */

// NONMATCHING: (module probe) the base keeps the argument's string as a phi with its null (`mov ebx, 0` at the top, the jae to `test rbx, rbx`), the build threads the null path past the name's tests; the build keeps the guard's address in r14 and stores a 0 to the frame before the first format, the node and the component in r13/r12 for the base's r12/r13. The sqrt, the formats and the post are the base's.
int FUN_00a45d90(lua_State *state) /* derived name */
{
    const char *string = state->base < state->top ? FUN_00db6b20(state, state->base, 0) : 0;
    Name name(Name::intern(string));
    if (Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080)) {
        if (Component00a45d90 *component =
                static_cast<Component00a45d90 *>(node->findComponent(D_5946a58))) {
            const float *v = component->velocity;
            float impulse = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            String01331840 text;
            FUN_01331840(&text, "Impulse.Sound.enter");
            Name event(text);
            String01331840 valueText;
            FUN_01331840(&valueText, "%s|%.3f", "chainHangerGate_01", impulse);
            Name value(valueText);
            D_5938c40->links->post(event, component->node->name, value);
        }
    }
    return 0;
}
