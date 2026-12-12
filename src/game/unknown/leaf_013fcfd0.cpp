/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pose0145a690.h"

/* derived names: a frame of a link's node, a position and a rotation */
struct Frame013fcfd0 {       /* derived name */
    Vector0145a690 position; /* +0x0 */
    Vector0145a690 rotation; /* +0x10 */
};

/* derived names: the frames of a link's node (FUN_013fcfd0 writes the first,
 * the fourth and the fifth) */
struct Node013fcfd0 { /* derived name */

    /* derived name: a frame takes another's position and rotation */
    void copyFrame(int to, int from)
    {
        frames[to].position = frames[from].position;
        frames[to].rotation = frames[from].rotation;
    }

    /* derived name: a frame takes a given position and rotation, one after
     * the other (FUN_013fd770's blend) */
    void setFrame(int to, const Frame013fcfd0 &frame)
    {
        frames[to].position = frame.position;
        frames[to].rotation = frame.rotation;
    }

    Frame013fcfd0 frames[5];
};

struct Link013fcfd0 {   /* derived name */
    Node013fcfd0 *node; /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: a link's vectors, one per frame */
struct VectorLink013fcfd0 {  /* derived name */
    Vector0145a690 *vectors; /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: the state whose int at +0x88 asks for the fourth frame too
 * and whose float at +0x8c is the blend FUN_013fd770 reads */
struct State013fcfd0 { /* derived name */
    u8 unknown0[0x88];
    int unknown88; /* +0x88 */
    float blend8c; /* +0x8c */
};

/* derived names: the poser of FUN_013fcfd0, 0x170 bytes (FUN_0107b510 makes
 * two, at +0x1140 and +0x12b0): FramePoser013fccf0's fields (the owner at
 * +0x8, each link's joint at +0x10, the links at +0x28) and a vector link
 * per pose at +0xa0 */
struct Object013fcfd0 { /* derived name */
    u8 unknown0[0x8];
    Owner0145a690 *owner; /* +0x8 */
    int *joints;          /* +0x10: the owner's joint of each link */
    u8 unknown18[0x10];
    Link013fcfd0 *links; /* +0x28 */
    u8 unknown30[0x70];
    VectorLink013fcfd0 *vectorLinks; /* +0xa0 */
    u8 unknowna8[0xb8];
    State013fcfd0 *state; /* +0x160 */
};

/* This file's limits (func_0108cf60.cpp's VECTOR_ZERO) */
extern Vector0145a690 D_5ad0f90;

/* derived name: each of the five links' node takes its joint's position and
 * rotation from the owner's pose (the rotation negated where its w is below
 * the file's limit) and its vector the joint's; the fifth frame and vector
 * are the first's, and the fourth too when the state asks for it */
void FUN_013fcfd0(Object013fcfd0 *self) /* derived name */
{
    for (int i = 0; i < 5; i++) {
        Node013fcfd0 *node = self->links[i].node;
        int joint = self->joints[i];
        Owner0145a690 *from = self->owner;
        node->frames[0].position = from->joint(joint)->position;
        node->frames[0].rotation = from->joint(joint)->rotation;
        node->frames[0].rotation = aboveLimit(node->frames[0].rotation, D_5ad0f90);
        self->vectorLinks[i].vectors[0] = self->owner->joint(self->joints[i])->vector;
        self->links[i].node->copyFrame(4, 0);
        self->vectorLinks[i].vectors[4] = self->vectorLinks[i].vectors[0];
    }
    if (self->state->unknown88 != 0) {
        for (int i = 0; i < 5; i++) {
            self->links[i].node->copyFrame(3, 0);
            self->vectorLinks[i].vectors[3] = self->vectorLinks[i].vectors[0];
        }
    }
}

/* derived name: the frame between two at a fraction, written into the
 * frame given (func_00f84b30.cpp defines it and tlg_game_frames013fb310.h
 * declares it for Frame016c1128, whose two vectors these are: this second
 * declaration goes when this unit's frames are that type, a merge of
 * Vector0145a690 and Frame016c1128's members) */
void FUN_00f861d0(Frame013fcfd0 &frame, const Frame013fcfd0 &from, const Frame013fcfd0 &to,
                  float fraction); /* derived name */

/* derived name: 0 below 0, 1 above 1, else the cubic 3t^2 - 2t^3 */
static inline float smoothStep(float t) /* derived name */
{
    if (t < 0.0f)
        return 0.0f;
    if (t > 1.0f)
        return 1.0f;
    return t * t * (t * -2.0f + 3.0f);
}

/* derived names: when the state's blend is above 0.00001, each of the five
 * links' node takes its second frame from the rig's fifth layer pose (the
 * rotation negated where its w is below the file's limit) and its vector
 * the joint's; its fifth frame and vector are then the blend of the fourth
 * and the second at a weight that rises from link to link, the last link
 * the first to move (each starts at 0.12 times the links after it) */
// NONMATCHING: 728 bytes as the base, 160 of 162 instructions single-unit (round 1546S, 3
// compiles): in the limit's choice the base negates the rotation (`vxorps xmm4, xmm4, [mask]`)
// before the first lane's `vucomiss xmm5, [0x5ad0f90]`, this build after it (FUN_013fcfd0, the
// same helper in a loop without a call, keeps the mask in a register and has the build's order)
// Round 1657E (machine dumps): the order is the base's (negation, then compare) from selection
// to the rewriter; the post-RA list scheduler lifts the compare, whose flags the block's branch
// reads (the live-out edge's height). Not a source order: the post-RA tie class.
// Round 1772F: FUN_00f861d0 takes the frame as a parameter (its own bytes: nothing handed back at
// 0xf8659f), so the frame between is a local here, and Frame016c1128's constructor (zero, VECTOR_W) now
// runs in the loop: 753 bytes for 728, 7 of 169 single-unit (was 728, 160 of 162 with the result by value). The base does not construct it (no store to
// the frame before the call, FUN_01431a70 at 0x1431aa2 to 0x1431ada): the type's default constructor
// writes nothing at these sites = the model question of tlg_game_frame.h, not this unit's.
void FUN_013fd770(Object013fcfd0 *self) /* derived name */
{
    float blend = self->state->blend8c;
    if (blend < 0.00001f)
        return;
    for (u32 i = 0; i < 5; i++) {
        float start = (4 - i) * 0.12f;
        float level = blend < start ? start : (blend < 1.0f ? blend : 1.0f);
        float weight = smoothStep((level - start) / (1.0f - start));
        Node013fcfd0 *node = self->links[i].node;
        int joint = self->joints[i];
        Owner0145a690 *from = self->owner;
        node->frames[1].position = from->rig->layerJoints(4)[joint].position;
        node->frames[1].rotation = from->rig->layerJoints(4)[joint].rotation;
        node->frames[1].rotation = aboveLimit(node->frames[1].rotation, D_5ad0f90);
        self->vectorLinks[i].vectors[1] = self->owner->rig->layerJoints(4)[self->joints[i]].vector;
        node = self->links[i].node;
        Frame013fcfd0 between;
        FUN_00f861d0(between, node->frames[3], node->frames[1], weight);
        node->setFrame(4, between);
        Vector0145a690 *vectors = self->vectorLinks[i].vectors;
        _mm_store_ps(&vectors[4].x,
                     _mm_add_ps(_mm_mul_ps(_mm_set1_ps(1.0f - weight), vectors[3].vector()),
                                _mm_mul_ps(_mm_set1_ps(weight), vectors[1].vector())));
    }
}
