/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7d80.h"
#include "tlg_game_owner002d9ae0.h"

/* the group set up for a sample: the word at +0x24, then `count28` and
 * `count40` new values appended to the arrays. That it is a function is
 * inferred from its one caller's frame (FUN_002a8f50): the two loops'
 * references and names have a slot each (-0xb8 to -0xd0), all ahead of the
 * caller's own object (-0xd8) and float (-0xdc), as the locals of one
 * inlined function do, and the word is stored behind the last argument's
 * reading (0x2a90df) */
inline void Object016a7d80::initSample(unsigned parameter, unsigned count28, unsigned count40)
{
    sampleParameter = parameter;
    for (unsigned i = 0; i < count28; ++i)
        values28.push(Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_57cb368, Name(), 0)));
    for (unsigned i = 0; i < count40; ++i)
        values40.push(Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_57cb368, Name(), 0)));
}

/* derived name: the script C function "Ai2VolumeInitGridVolumeSample"
 * (FUN_002212a0's registration, lea at 0x223732): the first argument is a
 * group of values, the next three are numbers read through one float
 * (cleared once, 0x2a8ffe): the group keeps the first, and gets as many new
 * values in its array at +0x28 as the second says and in the one at +0x40
 * as the third says. Returns 1; 0 for no object or one of another type. The
 * numbers are unsigned (each converted through 64 bits: `vcvttss2si r14` at
 * 0x2a9053). The object is read out of its slot once, as the group
 * (0x2a8fb5): a second reading behind the kind test, of another pointer
 * type, left the release of each loop's empty name in, which the base does
 * not have. */
int FUN_002a8f50(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    Object016a7d80 *group = static_cast<Object016a7d80 *>(object);
    if (!group || !group->isKindOf(D_57cb370))
        return 0;
    float value = 0.0f;
    ArgumentReader00c8c290 first(state, 1);
    FUN_00c8d380(&first, &value);
    const unsigned parameter = (unsigned)value;
    ArgumentReader00c8c290 second(state, 2);
    FUN_00c8d380(&second, &value);
    const unsigned count28 = (unsigned)value;
    ArgumentReader00c8c290 third(state, 3);
    FUN_00c8d380(&third, &value);
    const unsigned count40 = (unsigned)value;
    group->initSample(parameter, count28, count40);
    return 1;
}
