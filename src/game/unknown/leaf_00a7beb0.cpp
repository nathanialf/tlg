/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the request FUN_00912740 works on, as leaf_011b66e0.cpp
 * has it: a vtable and its kind at +0x8 */
class Request00912740 /* derived name */
{
  public:
    explicit Request00912740(int kind) : kind(kind) {}

    virtual ~Request00912740() {}

    int kind; /* +0x8 */
};

struct Target00912740; /* derived name */

void FUN_00912740(Target00912740 *target, Request00912740 *request); /* derived name */

/* derived names: a request cast down from a point by an offset, 0x90 bytes:
 * what it hit comes back in +0x44 (1 for a hit) and the point at +0x50 */
class DownRay00a7beb0 : public Request00912740 /* derived name */
{
  public:
    u8 unknownc[0x4];
    Float4A from;       /* +0x10 */
    Float4A offset;     /* +0x20 */
    float unknown30[4]; /* +0x30 */
    int unknown40;      /* +0x40 */
    int hit;            /* +0x44 */
    u8 unknown48[0x8];
    Float4A hitPoint; /* +0x50 */
    int unknown60;    /* +0x60 */
    u8 unknown64[0xc];
    int unknown70; /* +0x70 */
    u8 unknown74[0xc];
    int unknown80; /* +0x80 */
    u8 unknown84[0xc];
};

/* derived names: a request along a segment, 0xb0 bytes from +0x180: a hit
 * at +0x58 gives the fraction at +0x5c, else +0x70 and +0x90 together give
 * a whole one */
class SegmentRay00a7beb0 : public Request00912740 /* derived name */
{
  public:
    u8 unknownc[0x4];
    Float4A from;  /* +0x10 */
    Float4A to;    /* +0x20 */
    int unknown30; /* +0x30 */
    int unknown34; /* +0x34 */
    int unknown38; /* +0x38 */
    u8 unknown3c[0x14];
    int unknown50;    /* +0x50 */
    int unknown54;    /* +0x54 */
    int hit;          /* +0x58 */
    float fraction;   /* +0x5c */
    int unknown60[4]; /* +0x60 */
    int unknown70;    /* +0x70 */
    u8 unknown74[0x1c];
    int unknown90; /* +0x90 */
    u8 unknown94[0x1c];
};

/* derived names: a segment of the list the caller hands over, 0xb0 bytes */
struct Segment00a7beb0 { /* derived name */
    Float4A from;        /* +0x0 */
    Float4A to;          /* +0x10 */
    u8 unknown20[0x90];
};

/* derived names: the world the requests go to, at +0x118 */
struct World00a7beb0 { /* derived name */
    u8 unknown0[0x118];
    Target00912740 *target; /* +0x118 */
};

struct Object00a7beb0 { /* derived name */
    u8 unknown0[0x24];
    float weight;   /* +0x24 */
    unsigned count; /* +0x28 */
    u8 unknown2c[0x24];
    Float4A position; /* +0x50 */
    u8 unknown60[0x80];
    int grounded; /* +0xe0 */
    u8 unknowne4[0x4];
    int state; /* +0xe8 */
    u8 unknownec[0x4];
    DownRay00a7beb0 down;       /* +0xf0 */
    SegmentRay00a7beb0 segment; /* +0x180 */
};

/* derived name: in state 1, whether the object stands where a ray cast down
 * from its position lands (x and z the same), then each segment's weight:
 * the object's own, times what the segment request finds when the object
 * stands, written to weights[i] */
// NONMATCHING: 31/105, 541 bytes for 525: the null tests come out segments,
// weights, world here (in either source order: one or-chain) where the base
// tests world first; the hit point's and the position's addresses kept in
// registers for the compare (`lea rcx, [rbx+0x140]; lea rax, [rbx+0x50]`):
// with the hit point zeroed by set() (no memcpy) they fold as in the base
// (compile 3), but the position's copy then goes lane by lane
void FUN_00a7beb0(Object00a7beb0 *self, const Segment00a7beb0 *segments, float *weights,
                  const World00a7beb0 *world)
{
    if (!segments || !weights || !world || self->state != 1)
        return;
    self->grounded = 0;
    Target00912740 *target = world->target;
    if (target) {
        DownRay00a7beb0 &down = self->down;
        down.from = self->position;
        down.offset = Float4A(0.0f, 10.0f, 0.0f, 1.0f);
        down.unknown30[0] = 0.0f;
        down.unknown30[1] = 0.0f;
        down.unknown30[2] = 0.0f;
        down.unknown30[3] = 0.0f;
        down.unknown40 = 1;
        down.hit = 0;
        down.hitPoint = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        down.unknown80 = 0;
        down.unknown70 = 0;
        down.unknown60 = 0;
        FUN_00912740(target, &down);
        if (down.hit == 1 && down.hitPoint.x == self->position.x &&
            down.hitPoint.z == self->position.z)
            self->grounded = 1;
    }
    for (unsigned i = 0; i < self->count; ++i) {
        weights[i] = self->weight;
        if (self->grounded != 1)
            continue;
        SegmentRay00a7beb0 &segment = self->segment;
        segment.from = segments[i].from;
        segment.to = segments[i].to;
        segment.unknown30 = 0;
        segment.unknown34 = 0;
        segment.unknown38 = 0;
        segment.unknown50 = 0;
        segment.unknown54 = 0;
        segment.hit = 0;
        segment.fraction = 0.0f;
        segment.unknown60[0] = 0;
        segment.unknown60[1] = 0;
        segment.unknown60[2] = 0;
        segment.unknown60[3] = 0;
        segment.unknown70 = 0;
        segment.unknown90 = 0;
        FUN_00912740(target, &segment);
        float found;
        if (segment.hit)
            found = segment.fraction;
        else if (segment.unknown70 && segment.unknown90)
            found = 1.0f;
        else
            found = 0.0f;
        weights[i] *= found;
    }
    self->state = 1;
}
