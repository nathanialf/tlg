/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00a83630.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the objects the holders keep (`mov rsi,
 * [0x5828c78]`) */
extern Type00503fb0 *D_5828c78;

/* derived names: the objects Object016b2468 keeps in its references at +0x78
 * and +0x90 (FUN_00a7eaa0 hands the one of each at the same index to
 * FUN_00a82fc0): ints at +0x24 and +0x28, points at +0x30 and +0x50 and the
 * objects at +0x60 */
struct Holder00a82fc0 : Object016b9108 { /* derived name */
    int unknown24;                       /* +0x24 */
    int unknown28;                       /* +0x28 */
    Float4A unknown30;                   /* +0x30 */
    u8 unknown40[0x10];
    Float4A unknown50;                                   /* +0x50 */
    Array05943280<Ref00503fb0<Counted00a83630>> objects; /* +0x60 */
};

/* derived names: `target` made a copy of `source`: the ints and the points
 * copied; as many objects made (FUN_00cbc5a0 of the type at 0x5828c78 under
 * the empty name) as the source holds when the counts differ, the old ones
 * dropped; then each reset and given the source's object's values */
// NONMATCHING: 257/264 in a mini with leaf_00a83630.cpp, leaf_00cbc5a0.cpp (the empty name's release folds)
// and func_00c14bc0.cpp, 1126 bytes for 1126 (round 1440C, 3 compiles): the new object's release after the
// append reads the count through the address the raise formed (`cmp dword [r13], 0xdeadc0de`) where this
// build folds it (`[rbx+8]`), the nop after it one byte longer, and the reset's store to +0x90 is placed
// before the 32-byte store to +0x24 where the base has it after
void FUN_00a82fc0(const Holder00a82fc0 *source, Holder00a82fc0 *target) /* derived name */
{
    target->unknown24 = source->unknown24;
    target->unknown28 = source->unknown28;
    target->unknown30 = source->unknown30;
    target->unknown50 = source->unknown50;
    const unsigned count = source->objects.size();
    if (target->objects.size() != count) {
        target->objects.removeAll();
        for (unsigned i = 0; i < count; ++i) {
            Ref00503fb0<Counted00a83630> object(
                static_cast<Counted00a83630 *>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0)));
            FUN_00a83630(&target->objects, object);
        }
    }
    for (unsigned i = 0; i < count; ++i) {
        target->objects.at(i).get()->reset();
        target->objects.at(i).get()->unknown28 = source->objects.at(i).get()->unknown28;
        target->objects.at(i).get()->unknown2c = source->objects.at(i).get()->unknown2c;
        target->objects.at(i).get()->unknown30 = source->objects.at(i).get()->unknown30;
        target->objects.at(i).get()->unknown34 = source->objects.at(i).get()->unknown34;
        target->objects.at(i).get()->unknown38 = source->objects.at(i).get()->unknown38;
        target->objects.at(i).get()->unknown3c = source->objects.at(i).get()->unknown3c;
        target->objects.at(i).get()->unknown50 = source->objects.at(i).get()->unknown50;
        target->objects.at(i).get()->unknown60 = source->objects.at(i).get()->unknown60;
        target->objects.at(i).get()->unknown70 = source->objects.at(i).get()->unknown70;
        target->objects.at(i).get()->unknown80 = source->objects.at(i).get()->unknown80;
        target->objects.at(i).get()->unknown90 = source->objects.at(i).get()->unknown90;
        target->objects.at(i).get()->unknown94 = source->objects.at(i).get()->unknown94;
        target->objects.at(i).get()->unknown9c = source->objects.at(i).get()->unknown9c;
        target->objects.at(i).get()->unknown84 = source->objects.at(i).get()->unknown84;
        target->objects.at(i).get()->unknown88 = source->objects.at(i).get()->unknown88;
        target->objects.at(i).get()->unknowna0 = source->objects.at(i).get()->unknowna0;
    }
}
