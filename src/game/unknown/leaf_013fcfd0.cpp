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

/* derived names: the state whose int at +0x88 asks for the fourth frame too */
struct State013fcfd0 { /* derived name */
    u8 unknown0[0x88];
    int unknown88; /* +0x88 */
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
