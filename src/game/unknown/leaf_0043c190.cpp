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
Component00503fb0 *FUN_0043c190(Holder0043c190 *holder) /* derived name */
{
    Skeleton0148a5e0 skeleton = holder->skeleton;
    if (!skeleton.model)
        return 0;
    Joint0148a5e0 *joint = skeleton.joint(Name(D_15ca367, false));
    if (!joint)
        return 0;
    return joint->component(D_598a008);
}
