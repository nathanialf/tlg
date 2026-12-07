/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived names: the camera parameters by name at +0xb8 of the camera, as
 * FUN_00642070 enters them: the name, its index as the hash and a
 * reference to the parameters' object, taken by value. Not traced. */
struct Params0063ce90 { /* derived name */
    u8 unknown0[0x8];
};

void FUN_00642070(Params0063ce90 *params, const Name &name, unsigned hash,
                  Ref00503fb0<Object016b9108> object); /* derived name */

/* derived names: the game camera FUN_0063b710 and FUN_0063fe70 drive (as
 * leaf_0063d130.cpp's): the object at +0x88 its parameters are copied
 * from, and the parameters it overwrites at +0xb8 */
struct Camera0063ce90 { /* derived name */
    u8 unknown0[0x88];
    Object016b9108 *defaults88; /* +0x88 */
    u8 unknown90[0x28];
    Params0063ce90 overwrites; /* +0xb8 */
};

/* derived names: a script call's argument, 16 bytes: a 32-bit type code at
 * +0x0 and its value at +0x8 (leaf_00301db0.cpp's; type 3 an int, 1 an
 * object, 2 a string) */
struct ScriptArgument00a2efa0 {
    void set(int type_, int number) /* derived name */
    {
        type = type_;
        value.number = number;
    }

    void set(int type_, void *pointer) /* derived name */
    {
        type = type_;
        value.pointer = pointer;
    }

    void set(int type_, const char *string) /* derived name */
    {
        type = type_;
        value.string = string;
    }

    int type;
    u8 unknown4[4];

    union {
        int number;
        void *pointer;
        const char *string;
    } value;
};

/* calls the script function its name gives with count arguments, its int
 * result through the last pointer; nonzero on success (FUN_00b10da0). */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

/* derived name: a copy of the camera's default parameters (none when their
 * type may not be copied) named "gamecamera_param_<name>" and handed to the
 * script function "GameCamera.OverwriteParam" with 1, the copy and the
 * name; when the script says yes, the copy is entered under the name and
 * returned, else null */
// NONMATCHING: single-unit 40/147, 650 bytes against 660 (round 1351B, one compile), every block
// in the base's order. Left: after FUN_00642070 the base releases the reference from the copy's
// register (`mov qword [rbp-0x1088], 0; cmp dword [rbx+8], 0xdeadc0de`): the callee only reads its
// by-value reference, inferred from its body (0x642070, 606 bytes, not written); here the
// temporary is read back, and the registers follow (the copy spilled at -0x1090 in the base)
Object016b9108 *FUN_0063ce90(Camera0063ce90 *camera, const Name &name) /* derived name */
{
    Object016b9108 *defaults = camera->defaults88;
    if (!defaults || (defaults->type->flags & 2))
        return 0;
    Object016b9108 *copy =
        FUN_00cb8ac0(defaults->type, 1, defaults, __sync_add_and_fetch(&D_5945a14, 1));
    if (!copy)
        return 0;
    String01331840 text;
    FUN_01331840(&text, "gamecamera_param_%s", name.string());
    FUN_00cbc2d0(D_5945a38, copy, Name(text));
    ScriptArgument00a2efa0 arguments[3];
    arguments[0].set(3, 1);
    arguments[1].set(1, copy);
    arguments[2].set(2, name.string());
    int result = 0;
    FUN_00a2efa0("GameCamera.OverwriteParam", 3, arguments, &result);
    if (!result)
        return 0;
    FUN_00642070(&camera->overwrites, name, name.index, Ref00503fb0<Object016b9108>(copy));
    return copy;
}
