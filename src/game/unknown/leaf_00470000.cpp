/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function FUN_002212a0 registers through
 * FUN_00c89b70 (lea at 0x223236): reads its first argument as an object
 * through FUN_00c8c290 with a reader of the frame (as leaf_0046f650.cpp's);
 * when it is a node of the type D_5939080 points to (or one derived from it)
 * with a component of the type D_57d4a68 points to, pushes the first such
 * component's flag at +0x9dc as a boolean and returns 1; else returns 0 (no
 * results). The C function's own name is unknown. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

/* derived names: the component of the type D_57d4a68 points to, as far as
 * this function reads it: a flag at +0x9dc */
struct Component00470000 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x950];
    bool unknown9dc; /* +0x9dc */
};

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

// NONMATCHING: byte-identical twin of FUN_0046f3d0 (leaf_0046f3d0.cpp, draft): 70/88 in a probe
// with func_00503fb0.cpp's isKindOf, same size; the return's 0 made once in the entry (`xor eax,
// eax` before `test r13, r13`) and kept through the type walk, where the base makes it in a block
// the null object and the walk's end share (0x47008d) and again before the drop (round 573D's
// class: "the return's zero made once")
int FUN_00470000(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Component00503fb0 *component =
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68);
        if (component) {
            pushBoolean(state, static_cast<Component00470000 *>(component)->unknown9dc);
            return 1;
        }
    }
    return 0;
}
