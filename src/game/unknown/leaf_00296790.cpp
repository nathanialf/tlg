/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a78c8.h"
#include "tlg_game_object016a79e8.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a7a50.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: a script call's argument, 16 bytes: a 32-bit type code at
 * +0x0 and its value at +0x8 (leaf_0082f550.cpp's; type 2 a string) */
struct ScriptArgument00a2efa0 {
    void set(int type_, const char *string) /* derived name */
    {
        type = type_;
        value.string = string;
    }

    int type;
    u8 unknown4[4];

    union {
        const char *string;
    } value;
};

/* calls the script function its name gives with count arguments, its int
 * result through the last pointer; nonzero on success (FUN_00b10da0). */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

/* the table of Object016a7a50's type (leaf_00296e40.cpp) */
extern Type00503fb0 *D_57cada0; /* derived name */

/* derived name: which of the two arrays at +0x870 and +0x888 of the game's
 * object holds the object: 0 for the first, 1 for the second, 0 for
 * neither (the first searched first; `movsxd rbx, eax; cmp [rdi+rbx*8],
 * r12`: an unsigned counter through at(int), `jb`) */
static int charaTypeOf(const Object016b9108 *object)
{
    Object016a78c8 *game = D_57c9390->game();
    for (unsigned i = 0; i < game->pointers870.size(); ++i)
        if (game->pointers870.at(i) == object)
            return 0;
    for (unsigned i = 0; i < game->pointers888.size(); ++i)
        if (game->pointers888.at(i) == object)
            return 1;
    return 0;
}

/* derived name: the script function `function` names called with the
 * three names as strings, unless that name is empty (the arguments made
 * first; their array and the result beside each other under the frame's
 * guard, before the caller's locals) */
static void callScript(const Name &function, const Name &first, const Name &second,
                       const Name &third)
{
    ScriptArgument00a2efa0 arguments[3];
    arguments[0].set(2, D_17ac870[first.index].string0);
    arguments[1].set(2, D_17ac870[second.index].string0);
    arguments[2].set(2, D_17ac870[third.index].string0);
    const char *name = D_17ac870[function.index].string0;
    if (name && *name) {
        int result = 0;
        FUN_00a2efa0(name, 3, arguments, &result);
    }
}

/* derived names: slot 10 of the vtable at 0x16a79e8: for every sensor of
 * Object016a7a50's type, every object its slot 14 gives: when the argument
 * is of the sensor's charaType (+0x59c), the script function the sensor's
 * name at +0x598 names is called with the names of the sensor, the argument
 * and the object (three strings), unless that name is empty. `this` is not
 * read. */
// NONMATCHING: FUN_00296790 module-only (a mini with leaf_0139e0d0.cpp, leaf_00cb8240.cpp and leaf_00ebf3f0.cpp:
// 738 of 738 bytes, every block and stack slot the base's): registers only. The base keeps the argument in r12 and
// rematerialises D_17ac870's address in the call's block (`lea rcx` before the four name reads) with a frame of 0x98,
// 16 bytes more than this build's 0x88 (a spill slot left unused); this build hoists the address into r12 and keeps
// the argument in rbx: one value more is live across the inner loop in the base. Next: which (the sensor's
// charaType read, or the count of the inner array).
void Object016a79e8::slot10(Object016b9108 *argument)
{
    Array01343a80<Object016b9108 *> sensors;
    const unsigned count = FUN_00cb8240(D_57cada0, &sensors);
    for (unsigned i = 0; i < count; ++i) {
        Object016a7a50 *sensor = static_cast<Object016a7a50 *>(sensors.at(i));
        Array01343a80<Object016b9108 *> objects;
        if (sensor->slot14(&objects) && objects.size()) {
            const unsigned number = objects.size();
            for (unsigned j = 0; j < number; ++j) {
                Object016b9108 *object = objects.at(j);
                if (charaTypeOf(argument) != sensor->charaType)
                    continue;
                callScript(sensor->name598, sensor->name, argument->name, object->name);
            }
        }
    }
}
