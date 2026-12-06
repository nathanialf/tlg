/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_record00228980.h"

/* derived names: an object with the skeleton of a model at +0xc0 (as
 * leaf_002d4140.cpp's holder); its one caller is FUN_003073c0 */
class Holder00332910 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x9c];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

struct Game00332910 { /* derived name */
    u8 unknown0[0x38];
    Record00228980 *unknown38; /* +0x38 */
};

extern Game00332910 *D_57c9390;

/* derived names: the joint of the holder's model named by the name at
 * +0x28 of the record at +0x8f8 of the game's record (a copy of the name
 * for the lookup), null without the model, the joint or an index inside
 * the model's joints. The skeleton is copied first: its model is read once
 * (`mov rbx, [rdi+0xc0]`) and kept across the name's raise and release */
// NONMATCHING: mini (with joints.cpp) 261 bytes against 259, 57/72: the bucket's index in ecx where
// the base has eax, and the null result's `xor eax, eax` after the index's widening where the base
// has it before the index's sign test (0x3329ec): registers and scheduling only. Lead: one exit
// with the result a variable set to the joint inside the range test.
Joint0148a5e0 *FUN_00332910(Holder00332910 *holder) /* derived name */
{
    const Skeleton0148a5e0 skeleton = holder->skeleton;
    if (!skeleton.model)
        return 0;
    const int index = skeleton.jointIndex(Name(D_57c9390->unknown38->unknown8f8->name28));
    if (index < 0 || index >= (int)skeleton.model->joints.size())
        return 0;
    return skeleton.model->joints.at(index);
}
