/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a78c8.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016a79e8.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a7a50.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script call's argument, 16 bytes: a 32-bit type code at
 * +0x0 and its value at +0x8 (leaf_00296790.cpp's; type 2 a string) */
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

extern Type00503fb0 *D_57cada0; /* derived name: Object016a7a50's type */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: which of the two arrays at +0x870 and +0x888 of the game's
 * object holds the object (leaf_00296790.cpp's, inlined there too) */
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
 * three names as strings, unless that name is empty (leaf_00296790.cpp's) */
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

/* derived names: slot 7 of the vtable at 0x16a79e8 (slot 6 of the base
 * hands it each message of its queue): a message whose first name is the
 * one at +0x64 (enter) or +0x68 (leave), from the sensor of Object016a7a50's
 * type its second name names, when the argument is of the sensor's
 * charaType: on enter, the node its third name names, unless its name is
 * among the sensor's targets (+0x580), has the sensor's script function
 * called (the sensor's, the argument's and the node's names); on leave the
 * node's name is taken out of the targets. */
// NONMATCHING: a mini with func_00503fb0.cpp and func_00cbb000.cpp: 953 of 953 bytes, every block,
// compare and spill slot the base's; registers only: the base keeps the message in r15, the name at
// +0x64 in ebx, the sensor in r13 and reloads `this` into rbx after the thread flag's call; here
// the three callee-saved registers are permuted (message r13, name r15, sensor rbx).
void Object016a79e8::slot7(void *argument, Object016b9108 *item)
{
    if (!item)
        return;
    const Object016a7620 *message =
        static_cast<const Object016a7620 *>(static_cast<Counted00c14bc0 *>(item));
    if (!(message->first() == name64 || message->first() == name68))
        return;
    Object016a7a50 *sensor = findNamed<Object016a7a50>(message->second(), D_57cada0);
    if (!sensor)
        return;
    const Object016b9108 *object = static_cast<const Object016b9108 *>(argument);
    if (charaTypeOf(object) != sensor->charaType)
        return;
    if (message->first() == name64) {
        Object016b85e0 *node = findNamed<Object016b85e0>(message->third(), D_5939080);
        if (!node)
            return;
        for (unsigned i = 0; i < sensor->names580.size(); ++i)
            if (node->name == sensor->names580.at(i))
                return;
        callScript(sensor->name598, sensor->name, object->name, node->name);
    } else if (name68 == message->first()) {
        Object016b85e0 *node = findNamed<Object016b85e0>(message->third(), D_5939080);
        if (!node)
            return;
        for (unsigned i = 0; i < sensor->names580.size(); ++i) {
            if (sensor->names580.at(i) == node->name) {
                sensor->names580.removeAt(i);
                return;
            }
        }
    }
}
