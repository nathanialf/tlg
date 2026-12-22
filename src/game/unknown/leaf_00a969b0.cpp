/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00a967f0.cpp, leaf_00a969a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a967f0(void *, const Name &name);
void FUN_00a969a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2InstabilityEvaluator */
extern Type00503fb0 *D_5829b08; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5829b18 (guard 0x5829b10)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2InstabilityEvaluatorName() /* derived name */
{
    static Name D_5829b18("Ai2InstabilityEvaluator", false);
    return D_5829b18;
}

/* derived names: the registration of the class "Ai2InstabilityEvaluator" under "Object" (0xf0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "score" at +0x8c (kind 0x4, flags 0x1); "reset" at +0x90 (kind 0x0); "param_update_step" at +0x98
 * (kind 0x4); "param_pos_scale" at +0x9c (kind 0x4); "param_pos_chase" at +0xa0 (kind 0x4);
 * "param_decay" at +0xa4 (kind 0x4); "param_accel_blur" at +0xa8 (kind 0x4);
 * "param_appeartime_chase" at +0xac (kind 0x4); "param_hidden_score_multiplier" at +0xb0 (kind
 * 0x4); "param_hidden_minimum_move" at +0xb4 (kind 0x4); "param_hidden_move_score" at +0xb8 (kind
 * 0x4); "param_hidden_unstable_score" at +0xbc (kind 0x4); "param_hidden_step_limit" at +0xc0 (kind
 * 0x4); "param_move_threshold" at +0xc4 (kind 0x4); "param_movediff_mul" at +0xc8 (kind 0x4);
 * "param_movedifflv_max" at +0xcc (kind 0x4); "param_lv_vel_dec" at +0xd0 (kind 0x4);
 * "param_lv_vel_max" at +0xd4 (kind 0x4); "param_lv_vel_mul" at +0xd8 (kind 0x4); "param_level_mul"
 * at +0xdc (kind 0x4); "param_level_dec" at +0xe0 (kind 0x4); then the registry's entry (0xa98b3b)
 * */
void FUN_00a969b0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5829b08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x1, Name("score", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x0, 0x0, Name("reset", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_update_step", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_pos_scale", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_pos_chase", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_decay", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_accel_blur", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_appeartime_chase", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_hidden_score_multiplier", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_hidden_minimum_move", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_hidden_move_score", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_hidden_unstable_score", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_hidden_step_limit", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_move_threshold", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_movediff_mul", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_movedifflv_max", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_lv_vel_dec", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_lv_vel_max", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_lv_vel_mul", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_level_mul", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_level_dec", false), noTypeName(), 0xe0);
        fields.push(field);
        fields.lock.unlock();
        D_5829b08 = FUN_00cbb0e0(D_5945a38, ai2InstabilityEvaluatorName(), D_5949950[0].index, 0xf0,
                                 &fields, 0x100, FUN_00a967f0, FUN_00a969a0, 0, 0);
    }
    D_16dc090 = saved;
}
