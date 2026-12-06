/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function FUN_002212a0 registers through
 * FUN_00c89b70 (lea at 0x223236): reads its first argument as an object
 * through FUN_00c8c290 with a reader of the frame (as leaf_0046f650.cpp's);
 * when it is a node of the type D_5939080 points to (or one derived from it)
 * with a component of the type D_57d4a68 points to, pushes the first such
 * component's flag at +0x9dc as a boolean and returns 1; else returns 0 (no
 * results). The C function's own name is unknown. The component of the type D_57d4a68 points to, as far as
 * this function reads it: a flag at +0x9dc */
struct Component00470000 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x950];
    bool unknown9dc; /* +0x9dc */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

// NONMATCHING: in a mini with func_00503fb0.cpp 78/88 at the base's 308 bytes: the null object and
// the failed walk now share the base's block (nodeArgument); left: the component lookup's index and
// found swap registers (ecx and edx where the base has edx and ecx; leaf_00468c40.cpp's class)
int FUN_00470000(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    Component00470000 *component = static_cast<Component00470000 *>(
        static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
    if (!component)
        return 0;
    pushBoolean(state, component->unknown9dc);
    return 1;
}
