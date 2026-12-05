/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a95d8.h"

inline void Object016a95d8::check(const Array01343a80<Name> &names, const Name &name,
                                  State003f4010 *state, int index, int allowed, float value,
                                  const Limit003f4010 *limit, IdHolder00abbfd0 *holder,
                                  Object003319f0 *object)
{
    if (!FUN_00abbfd0(holder, names.begin(), names.size(), 1)) {
        state->held[index] = 0;
        return;
    }
    if (!state->held[index]) {
        if (!allowed || !(value < limit->limit))
            return;
        state->held[index] = 1;
    }
    object->names.add(name);
}

// NONMATCHING: 121/123 single-file, 564 bytes as the base (round 803E): the argument's object
// (+0x8, r14) is loaded before its state (+0x20, r12) where the base loads the state first;
// the order of the two reads in the source (both above the holder's test, or the state below
// it) does not move them.
int Object016a95d8::slot7(void *argument)
{
    const Argument003f4010 *context = static_cast<Argument003f4010 *>(argument);
    IdHolder00abbfd0 *holder = context->holder;
    Object003319f0 *object = context->object;
    State003f4010 *state = context->state;
    const Limit003f4010 *limit = context->limit;
    if (!holder)
        return 1;
    const float value1 = holder->values[1];
    const float value3 = holder->values[3];
    const float value0 = holder->values[0];
    const float value2 = holder->values[2];
    const int flags = holder->flags;
    check(names28, name88, state, 0, flags & 2, value1, limit, holder, object);
    check(names40, name8c, state, 1, flags & 8, value3, limit, holder, object);
    check(names58, name90, state, 2, flags & 1, value0, limit, holder, object);
    check(names70, name94, state, 3, flags & 4, value2, limit, holder, object);
    return 1;
}
