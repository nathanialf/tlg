/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names throughout: the values of a joint FUN_00d70870 copies into a
 * block of four-float rows (its callers FUN_00d826c0 and FUN_00d866e0). */
struct Segment00d70870 {
    Float4A unknown0[3]; /* +0x0 */
    u8 pad30[0x8];
    float start[3]; /* +0x38 */
    float length;   /* +0x44 */
    float weight;   /* +0x48 */
    u8 pad4c[0x4];
    float axis[3]; /* +0x50 */
    u8 pad5c[0x4];
    float normal[3]; /* +0x60 */
    u8 pad6c[0x4];
    float twist;     /* +0x70 */
    float limitA;    /* +0x74 */
    float limitB;    /* +0x78 */
    float limit;     /* +0x7c */
    float stiffness; /* +0x80 */
};

struct Joint00d70870 {
    Float4A unknown0[2]; /* +0x0 */
    u8 pad20[0x8];
    Segment00d70870 **segments; /* +0x28: two */
    u8 pad30[0x10];
    float spin;      /* +0x40 */
    float offset[3]; /* +0x44 */
    float axis[3];   /* +0x50 */
    float origin[3]; /* +0x5c */
    float up[3];     /* +0x68 */
};

struct Owner00d70870 {
    u8 pad0[0x48];
    u32 scale; /* +0x48 */
};

struct Row00d70870 {
    float x;
    float y;
    float z;
    float w;

    void set(float x_, float y_, float z_, float w_)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }

    void set(const float *v, float w_)
    {
        x = v[0];
        y = v[1];
        z = v[2];
        w = w_;
    }
};

struct SegmentRows00d70870 {
    Row00d70870 axis;
    Row00d70870 normal;
    Row00d70870 start;
    Row00d70870 values;

    void set(const Segment00d70870 *s, float a, float b)
    {
        axis.set(s->axis, a);
        normal.set(s->normal, s->twist);
        start.set(s->start, 0.0f);
        values.set(s->weight, s->stiffness, b, s->length);
    }
};

struct Block00d70870 {
    Float4A unknown0[3];             /* +0x0 */
    SegmentRows00d70870 segments[2]; /* +0x30 */
    Row00d70870 axis;                /* +0xb0 */
    Row00d70870 up;                  /* +0xc0 */
    Row00d70870 offset;              /* +0xd0 */
    Row00d70870 origin;              /* +0xe0 */
    u32 scale;                       /* +0xf0 */
    u32 unknownf4;                   /* +0xf4 */
    u32 unknownf8;                   /* +0xf8 */
    u32 kind;                        /* +0xfc */
};

// NONMATCHING: the base copies the y and z of the segments' axis and normal and of the joint's axis as one 8-byte move (`mov r10, [rax+0x54]; mov [rdi+0x34], r10`: their loads share a chain after the x's store, DAGCombiner.cpp:11085), this build copies them a float at a time
void FUN_00d70870(Block00d70870 *block, const Joint00d70870 *joint, const Owner00d70870 *owner,
                  bool separate) /* derived name */
{
    u32 scale = 0;
    if (joint) {
        if (separate) {
            if (const Segment00d70870 *s = joint->segments[0])
                block->segments[0].set(s, s->limitB, s->limitA);
            if (const Segment00d70870 *s = joint->segments[1])
                block->segments[1].set(s, s->limitB, s->limitA);
        } else {
            if (const Segment00d70870 *s = joint->segments[0])
                block->segments[0].set(s, s->limit, s->limit);
            if (const Segment00d70870 *s = joint->segments[1])
                block->segments[1].set(s, s->limit, s->limit);
        }
        block->axis.set(joint->axis, joint->spin);
        block->up.set(joint->up, 0.0f);
        block->offset.set(joint->offset, 0.0f);
        block->origin.set(joint->origin, 0.0f);
        scale = owner->scale;
    }
    block->scale = scale;
    block->unknownf4 = 0;
    block->unknownf8 = 0;
    block->kind = 2;
}
