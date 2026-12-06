/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: the component of the type D_57d49c0 points to, as far as
 * FUN_00468890 reads it: the skeleton at +0xc0 (as Holder002d4140's) */
struct Component00468890 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x34];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

extern Type00503fb0 *D_57d49c0; /* derived name: the component's type */

/* derived names: a script C function (its name not traced): for an object
 * argument of the type D_59453d8 points to (or one derived from it) whose
 * first component of the type D_57d49c0 points to has a model, pushes the
 * joint its second argument names (jointIndex) and returns 1; 0 with
 * nothing pushed otherwise */
// NONMATCHING: mini (with func_00503fb0.cpp, joints.cpp) 550 bytes against 559, 65/154 (round
// 1107E), every block the base's but the returns: the base keeps the cleanup's flag (r13d) and
// branches on it after the name's release (`mov eax, 1; test r13d, r13d; jne`, else the shared
// `xor eax, eax` the object and model failures jump to), the component's null edge going to the
// return with its 0 made before the readers' drop; here the flag is the result (`mov eax, r15d`)
// and the failures share a copy of the epilogue. Registers follow: the guard r12 for r15, the
// model r13 for r12, the flag r15 for r13.
int FUN_00468890(lua_State *state) /* derived name */
{
    if (Object016b9108 *object = objectArgument(state, D_59453d8)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        if (Component00468890 *component =
                static_cast<Component00468890 *>(node->findComponent(D_57d49c0))) {
            Skeleton0148a5e0 skeleton = component->skeleton;
            if (skeleton.model) {
                Name name = nameArgument(state, 2);
                const s16 index = skeleton.jointIndex(name);
                if (index >= 0) {
                    FUN_00c89360(state, skeleton.model->joints.at(index));
                    return 1;
                }
            }
        }
    }
    return 0;
}
