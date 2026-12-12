/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a component with a skeleton at +0xc0 (as
 * leaf_002d4140.cpp's holder) */
struct Holder0048dec0 : Component00503fb0 { /* derived name */
    u8 unknown34[0x8c];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

/* derived names: the component of the type D_5946a58 points to, as far as
 * this function writes it: an int at +0x58, bit 0 of the flags at +0x20
 * set when it is changed (as tlg_game_rig00ca30a0.h's part) */
class Part0048dec0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x34];
    int state58; /* +0x58 */
};

extern Type00503fb0 *D_59453d0; /* derived name: the children's type */
extern Type00503fb0 *D_5946a58; /* derived name: the part's type */

/* derived names: for each child of the component's node, each joint of its
 * skeleton's model: each child of the joint that is of the type D_59453d0
 * points to (or one derived from it) has the int of its component of the
 * type D_5946a58 points to set to `state`, its flag bit 0 set (the counts
 * read once each, the outer one's index not used) */
void FUN_0048dec0(Holder0048dec0 *self, int state) /* derived name */
{
    const unsigned count = self->node->children.size();
    for (unsigned i = 0; i < count; ++i) {
        Model0148a5e0 *model = self->skeleton.model;
        const int jointCount = model->joints.size();
        for (int j = 0; j < jointCount; ++j) {
            Joint0148a5e0 *joint = model->joints.at(j);
            const unsigned childCount = joint->children.size();
            for (unsigned k = 0; k < childCount; ++k) {
                Object016b85e0 *child = joint->child(k).get();
                if (child && child->isKindOf(D_59453d0)) {
                    Part0048dec0 *part = static_cast<Part0048dec0 *>(
                        static_cast<Object016b9108 *>(child->component(D_5946a58)));
                    if (part) {
                        part->state58 = state;
                        part->flags |= 1;
                    }
                }
            }
        }
    }
}
