/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an object with a skeleton at +0xc0 (as leaf_002d4140.cpp's
 * holder); its one caller is FUN_00456ac0 */
struct Holder0043c190 { /* derived name */
    u8 unknown0[0xc0];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

extern const char D_15ca367[8]; /* derived name: the joint's name */
extern Type00503fb0 *D_598a008; /* derived name: the component's type */

/* derived names: the component of the type D_598a008 points to of the
 * joint the string at 0x15ca367 names in the holder's skeleton (the name
 * made, copied into the table, for the lookup), null when the skeleton has
 * no model, there is no such joint or it has no such component */
// NONMATCHING: mini (with func_00503fb0.cpp and joints.cpp) 341 bytes against 344, 62/104 (round
// 1113E): every block the base's; the component search keeps the reader count's address in a
// register (`lea r14, [r12+0x30]`, `lock dec [r14]`, a fourth saved register) where the base forms
// it again (`lock dec [r15+0x30]`): the joint is a Joint0148a5e0, so InstCombine rebases both
// addresses on its byte array at +0x24 (one `getelementptr ... i32 1, i64 12`, mini IR) and they
// merge. The base's joint is a scene node (the same +0x30 to +0x48 and name at +0x210): the lead is
// Joint0148a5e0 derived from Object016b85e0 (tlg_game_joints0148a5e0.h, its users re-checked).
Component00503fb0 *FUN_0043c190(Holder0043c190 *holder) /* derived name */
{
    Skeleton0148a5e0 skeleton = holder->skeleton;
    if (!skeleton.model)
        return 0;
    Joint0148a5e0 *joint = skeleton.joint(Name(D_15ca367, false));
    if (!joint)
        return 0;
    return static_cast<Object016b85e0 *>(static_cast<Object016b9108 *>(joint))
        ->component(D_598a008);
}
