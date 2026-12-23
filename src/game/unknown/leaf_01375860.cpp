/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object0092cba0.h"
#include "tlg_game_object013752a0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_ranges013989c0.h"

extern Type00503fb0 *D_5820840; /* derived name: the type of the node made for the copies */
extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */
void FUN_00c58450(Object016b85e0 *node, const Float4A &unknown140, const Float4A &unknown120);
void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */
/* derived name: the pool at +0x20 asked for `count` entries; returns an int */
int FUN_00952920(Object016ccc70 *pool, unsigned count, int unknown);

/* derived names: slot 3 of the vtable at 0x16cc478 and, through the thunk
 * 0x13747e0 (this - 0x38), the base at +0x38's first slot: the context kept
 * and the base's state cleared; the node's flags set; when the array at
 * +0x2e8 holds anything, the scale drawn, the copies at +0x390 let go and,
 * when one of the modes asks for them, ten copies made of two nodes (five
 * of each, under the object's node with its transform), then the pool asked
 * for the drawn count and the queue filled with its indexes */
// NONMATCHING: in a mini with leaf_01395970/00cbc5a0/0137ab90, 250/457, 2110 bytes for 2142; every frame slot
// is the base's. Left: (1) the queue's count read unfolded at both clears (`mov rax, [+0x70]; test`), as
// FUN_01375590's note; (2) +0x360 read before +0x260 (the context's pointer loaded before the value in the IR gives
// the base's bytes: the source evaluates the pointer first); (3) each copy and its null in r15, the old slot value in
// rbx (swapped here; the 32 bytes short are mostly r15's prefixes); (4) the first max's 1.0 is the rate block's
// register: there the rate's PHI takes that constant directly and MachineCSE refuses the max's copy (its heuristic 3)
// NONMATCHING (the thunk FUN_013747e0, _ZThn56_N14Object016cc4785slot0EP15Context01375860): equal in the module; target check: its `jmp`
// reaches this body, which has no row and only the name FUN_01375860 in config/functions.base.txt,
// so the thunk waits for the body's row.
int Object016cc478::slot0(Context01375860 *context)
{
    this->context = context;
    Object016c7d80::slot0(context);
    if (unknown1c < 0.0f)
        this->context->unknownfc = 1;
    Node01375860 *owner = node;
    if (!owner->unknown330) {
        const int enabled = waterHitCheck == 1;
        owner->unknown330 = enabled;
        if (enabled)
            owner->unknown334 = enabled;
    }
    if (unknown384)
        node->unknown334 = 1;
    unknown400 = waitTime;
    this->context->unknown1c = depthTes;
    if (array2e8.size() == 0)
        return 0;

    unknown34c = node->unknown260->unknown64 == 1;
    unknownc = std::min(std::max(count48, 1), 32);
    scale8 = randomIn013989c0(unknown10, unknown14);
    float scale = scale8;
    int fixed = 0;
    if (unknown44 > 0.0f && unknown3c > 0.0f) {
        fixed = 1;
        scale = unknown44;
    }
    unknown388 = 0;
    for (unsigned i = 0; i < array390.size(); ++i) {
        if (Object0092cba0 *copy = array390.at(i))
            FUN_00c57220(copy);
    }

    if ((unknown64 == 1 || unknown68 == 1 || unknown6c == 1) &&
        (Object0137bcf0::unknown80.get() || Object0137bcf0::unknown88.get())) {
        array390.removeAll();
        array390.setSize(10);

        Name name0;
        Object0092cba0 *made =
            static_cast<Object0092cba0 *>(FUN_00cbc5a0(D_5945a38, D_5820840, name0, 0));
        if (made && Object0137bcf0::unknown80.get()) {
            FUN_0092cba0(made, static_cast<Value0092cba0 *>(Object0137bcf0::unknown80.get()));
            for (unsigned i = 0; i < 5; ++i) {
                Object016b9108 *object = 0;
                if (!(made->type->flags & 2))
                    object = FUN_00cb8ac0(made->type, 1, made, __sync_add_and_fetch(&D_5945a14, 1));
                Object0092cba0 *copy = static_cast<Object0092cba0 *>(object);
                copy->unknown24 |= 0x800;
                copy->flags16 |= 1;
                FUN_00c58450(copy, made->unknown140.xyzw, made->unknown120);
                copy->flags277 |= 0x40;
                copy->flags280 |= 1;
                copy->unknown3a0 = 1;
                copy->unknown430 = unknown60;
                copy->transform3f0 = node->transform3b0;
                copy->slot13();
                FUN_00c55dd0(copy, node, 0);
                array390[i].set(copy);
            }
            FUN_00c57220(made);
            unknown388 = 1;
        }

        Name name1;
        made = static_cast<Object0092cba0 *>(FUN_00cbc5a0(D_5945a38, D_5820840, name1, 0));
        if (made && Object0137bcf0::unknown88.get()) {
            FUN_0092cba0(made, static_cast<Value0092cba0 *>(Object0137bcf0::unknown88.get()));
            for (unsigned i = 0; i < 5; ++i) {
                Object016b9108 *object = 0;
                if (!(made->type->flags & 2))
                    object = FUN_00cb8ac0(made->type, 1, made, __sync_add_and_fetch(&D_5945a14, 1));
                Object0092cba0 *copy = static_cast<Object0092cba0 *>(object);
                copy->unknown24 |= 0x800;
                copy->flags16 |= 1;
                FUN_00c58450(copy, made->unknown140.xyzw, made->unknown120);
                copy->flags277 |= 0x40;
                copy->flags280 |= 1;
                copy->unknown3a0 = 1;
                copy->unknown430 = unknown60;
                copy->transform3f0 = node->transform3b0;
                copy->slot13();
                FUN_00c55dd0(copy, node, 0);
                array390[5 + i].set(copy);
            }
            FUN_00c57220(made);
            unknown388 = 1;
        }
    }

    Object016ccc70 *pool = static_cast<Object016ccc70 *>(unknown20.get());
    float rate = 1.0f;
    if (!unknown340) {
        if (unknown348) {
            rate = 10.0f;
        } else {
            rate = std::max(unknown30, 1.0f) + unknown34;
            if (unknown344)
                rate = rate > 1.0f ? rate : 1.0f;
            else
                rate = unknown1c > 0.0f ? unknown1c : rate;
        }
    }
    const float drawn = (fixed ? 1.0f : rate) * scale;
    unsigned count = 0;
    if (drawn >= 1.0f)
        count = std::min(1000u, static_cast<unsigned>(ceilf(drawn)));
    const int result = FUN_00952920(pool, count, array2e8.size());

    const int entries = static_cast<Object016ccc70 *>(unknown20.get())->unknownc;
    queue50.clear();
    for (int i = 0; i < entries; ++i)
        queue50.FUN_0137ab90(i);
    if (node->unknown330)
        this->context->unknownf8 = 1;
    return result;
}
