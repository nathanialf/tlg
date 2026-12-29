/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_holder0139d9f0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bd480.h"
#include "tlg_libc.h"

/* derived names: the visit FUN_00d38f30 hands FUN_00cb8790 for the objects
 * of the type the registry at 0x593ab20 holds (lea at 0xd39290), with the
 * step read from +0x19c of the record the pointer at 0x5938c40 holds: an
 * object with the flag 2 at +0x16 and a speed (+0x40, +0x44) that is not
 * zero moves its offset (+0x38, +0x3c) by the speed times the step, or
 * times the record's float at +0x194 when its flag 8 at +0x60 is set, each
 * kept in [0, 1) by its floor (`vroundss` mode 1, as math.floor's,
 * FUN_00de73b0); returns 1, the walk goes on. */
struct Scroll00d42170 : Object016b9108 /* derived name */
{
    u8 unknown24[0x14]; /* from the root class's end, +0x24 */
    float offsetU;      /* +0x38 */
    float offsetV;      /* +0x3c */
    float speedU;       /* +0x40 */
    float speedV;       /* +0x44 */
    u8 unknown48[0x18];
    int flags60; /* +0x60 */
};

/* derived name: a frame's time, the game object's `edt` (+0x194). Inferred:
 * that it is a function of another file. It has no copy of its own in the base:
 * of the functions that read the pointer at 0x5938c40 two make the field's
 * address and choose it against their parameter's, this one (0xd4218f to
 * 0xd4219d) and FUN_00d418a0 (0xd41910 to 0xd4191f), with the same
 * instructions. Behind the choice the base reads +0x44 again (0xd421ae), and
 * FUN_00d418a0 its +0x134 (0xd41927), which the file's own pass leaves only
 * where the choice is not yet one value */
float frameTime();

extern int D_59488e4; /* derived name: every definition's buffers are to be written (0xd39267) */

/* derived name: a definition that is in a batch entered in its table, and the object with its
 * constant buffers made again where the entering asks for it, made where there is none, and
 * filled. One function of two users: FUN_00d418a0 and FUN_00d41de0 hold the same text
 * (0xd41a96 to 0xd41db1, 0xd41e0c to 0xd42141) */
static inline void updateObject(Object016b8b70 *definition)
{
    if (!definition->connectedToBatch)
        return;
    const int all = D_59488e4;
    int changed = FUN_00c99f90(definition);
    Object016bd480 *object = static_cast<Object016bd480 *>(definition->getObject());
    definition->objectLock.lockWrite();
    if (changed && object) {
        definition->releaseObject();
        object = 0;
    }
    if (!object) {
        object = Object016bd480::make(definition);
        changed = 1;
    }
    if (changed | all)
        object->setChanged();
    object->FUN_00df9f50(definition);
    definition->objectLock.unlockWrite();
}

/* derived names: the visits FUN_00d38f30 hands FUN_00cb8790 for the objects of the type at
 * 0x593ab28 (MaterialDefinition), this one where the frame has a time (0xd392a6): the two
 * tile pans moved by uvScrollSpeed as FUN_00d42170 moves its offset, then snapped */
// NONMATCHING: 239/241 (1334 bytes): FUN_00c99f90's answer is spilled (0xd41abc) behind the load
// at 0xd41ab8 in the base, ahead of it here; nothing else differs
int FUN_00d418a0(Object016b8b70 *self, const float &step) /* derived name */
{
    if (self->flags16 & 2) {
        if (self->uvScrollSpeed.x != 0 || self->uvScrollSpeed.y != 0 ||
            self->uvScrollSpeed.z != 0 || self->uvScrollSpeed.w != 0) {
            float time = (self->materialFlags & 0x1000) ? frameTime() : step;
            /* the two pans' offsets are worked as one value of four floats, each step whole: the
             * products (0xd41927 to 0xd4193d) ahead of the sums (0xd41946 to 0xd41961), the floors
             * (0xd4196a to 0xd4197c) ahead of the differences (0xd41982 to 0xd4198e). Inferred
             * from that order */
            const Float4A distance(self->uvScrollSpeed.x * time, self->uvScrollSpeed.y * time,
                                   self->uvScrollSpeed.z * time, self->uvScrollSpeed.w * time);
            const Float4A moved(self->texTilePan.z + distance.x, self->texTilePan.w + distance.y,
                                self->detailTilePan.z + distance.z,
                                self->detailTilePan.w + distance.w);
            const Float4A whole(floorf(moved.x), floorf(moved.y), floorf(moved.z), floorf(moved.w));
            const Float4A part(moved.x - whole.x, moved.y - whole.y, moved.z - whole.z,
                               moved.w - whole.w);
            self->texTilePan.z = part.x;
            self->texTilePan.w = part.y;
            self->detailTilePan.z = part.z;
            self->detailTilePan.w = part.w;
        }
        self->snapTilePans();
        updateObject(self);
    }
    return 1;
}

/* derived name: the same visit where the frame has no time (0xd392b9): nothing moves */
// NONMATCHING: 169/171 (902 bytes): FUN_00c99f90's answer is spilled (0xd41e31) behind the load
// at 0xd41e2d in the base, ahead of it here; nothing else differs
// Round 3010F, in a mini, refuted: in updateObject(), the new object told by a value of its own
// (918 B, 62/171); the object asked before the answer (the code did not move).
int FUN_00d41de0(Object016b8b70 *self, const float &)
{
    if (self->flags16 & 2)
        updateObject(self);
    return 1;
}

int FUN_00d42170(Scroll00d42170 *self, const float &step) /* derived name */
{
    if (self->flags16 & 2) {
        if (self->speedU != 0 || self->speedV != 0) {
            float time = (self->flags60 & 8) ? frameTime() : step;
            float u = self->offsetU + self->speedU * time;
            float v = self->offsetV + self->speedV * time;
            u -= floorf(u);
            v -= floorf(v);
            self->offsetU = u;
            self->offsetV = v;
        }
    }
    return 1;
}
