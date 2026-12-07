/* src/include/tlg_game_object016ab1d8.h: the class whose vtable is at 0x16ab1d8
 * (game region; docs/TARGETS.md), the scene node FUN_00516350 resets. Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016AB1D8_H
#define TLG_GAME_OBJECT016AB1D8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object05945a38.h"

/* derived names: an element of the array at +0x238, 0x50 bytes: a block at
 * +0x30 released when the element is destroyed (0x516290's loop, `mov rax,
 * [rcx+rax+0x30]` over a stride of 0x50); the rest not traced */
struct Entry00515fc0 { /* derived name */
    u8 unknown0[0x30];
    OwnedBlock05943280 block30; /* +0x30 */
    u8 unknown38[0x18];
};

/* derived names: the class whose vtable is at 0x16ab1d8
 * (config/vtables.derived.base.txt, stored by FUN_00515850 FUN_00515fc0), 0x430 bytes
 * (`mov edi, 0x430` before operator new in its creator FUN_00511380), a
 * scene node: its constructor FUN_00515850 first calls Object016b85e0's
 * (0xc55320), makes the arrays (each one's heap index read from the thread)
 * and stores -1 at +0x420; it is written beside the destructor
 * (leaf_00516350.cpp). FUN_00516350 resets it: values
 * at +0x270, +0x278, +0x2a0, +0x348 and +0x34c cleared and the child at
 * +0x290, read before the lock is taken (`mov r14, [rbx+0x290]` before `call
 * 0xd8f040`), taken out through slot 6 (`call [rax+0x30]`). Its complete
 * destructor FUN_00515fc0 is the reset, then the members' destructors, last
 * first, and the base's as a tail call; FUN_00516440, slot 1, is the
 * deleting one. The destructor is the class's key function, so its file
 * (leaf_00516350.cpp, with the reset) emits the vtable. */
/* derived names: a point of the path's list (its head at +0x280, its tail
 * at +0x288): the neighbours on each side at +0x0 and +0x8 (the walk from
 * the tail goes by +0x8, FUN_0051f880), the length at +0x10, the point at
 * +0x20 (FUN_0051b980, FUN_003b0f80 and FUN_0051f6a0 read it there); the
 * rest not traced */
struct PathPoint0051b980 {        /* derived name */
    PathPoint0051b980 *next0;     /* +0x0 */
    PathPoint0051b980 *previous8; /* +0x8 */
    float length10;               /* +0x10 */
    /* +0x14: the step to the next point, added up along the list by
     * FUN_00ab8500 (vaddss [rbx+0x14]) */
    float step14;
    u8 unknown18[0x8];
    Float4 point; /* +0x20 */
};

static_assert(__builtin_offsetof(PathPoint0051b980, step14) == 0x14 &&
                  __builtin_offsetof(PathPoint0051b980, point) == 0x20,
              "PathPoint0051b980::step14");

/* derived name: the radius of the circle through the point and its two
 * neighbours (written to `radius`, FLT_MAX when they are in a line), in the
 * horizontal plane when `flat` is set; 0 when a neighbour is missing */
int FUN_0051f6a0(float *radius, const PathPoint0051b980 *point, int flat);

class Object016ab1d8 : public Object016b85e0 /* derived name */
{
  public:
    Object016ab1d8(const Name &name); /* FUN_00515850 */
    virtual ~Object016ab1d8();

    /* the fields below are typed from the constructor's stores
     * (FUN_00515850): the arrays' lock words cleared (+0x24c, +0x364,
     * +0x37c, +0x41c), 16-byte aligned stores at +0x390, +0x3c0 and +0x3e0 */
    Array01343a80<Entry00515fc0> entries238; /* +0x238 */
    float unknown250;                        /* +0x250: -1 */
    u8 padding254[0x4];
    void *unknown258; /* +0x258: read as a quadword (FUN_0051b980, 0x51c5b6) */
    void *unknown260; /* +0x260: and this (0x51c5ca) */
    int unknown268;   /* +0x268 */
    u8 padding26c[0x4];
    PathPoint0051b980
        *unknown270;  /* +0x270: the current point (FUN_0051b380 walks from it each way) */
    float unknown278; /* +0x278: taken off the length ahead (FUN_0051f880, vsubss) */
    u8 padding27c[0x4];
    PathPoint0051b980 *head280; /* +0x280 */
    PathPoint0051b980 *tail288; /* +0x288 */
    /* +0x290: the path's "DebugGeometry" (the type at 0x57c9b08), made by
     * the constructor, its bit 4 of +0x38 set */
    Ref00503fb0<Object016ba190> child290;
    int unknown298; /* +0x298: 1 */
    u8 padding29c[0x4];
    void *unknown2a0; /* +0x2a0 */
    u32 flags2a8;     /* +0x2a8: bit 0 tested (FUN_0051b980, 0x51bccb) */
    u32 flags2ac;     /* +0x2ac: bit 1 tested (0x51c688) */
    Float4 vector2b0; /* +0x2b0: 0 */
    Float4 vector2c0; /* +0x2c0: (0, 0, 1, 0) */
    /* +0x2d0 to +0x30f: copied from one path to another with aligned vector
     * moves (FUN_00ab7f20, `vmovaps` at 0xab81cc); FUN_003b0f80 and
     * FUN_00521d20 read the point with an unaligned one (0x3b102a, 0x521deb),
     * which these types do not give (their drafts' residual) */
    Float4A point2d0; /* +0x2d0: where the walk from the tail starts (FUN_003b0f80, FUN_00521d20) */
    Float4A vector2e0; /* +0x2e0: (-1, -0, -0, 0) */
    Float4A vector2f0; /* +0x2f0: 0 */
    Float4A vector300; /* +0x300: 0 */
    Float4A colour310; /* +0x310: (5, 5, 5, 1), read aligned (0x51bdc3) */
    Float4A colour320; /* +0x320: (5, 5, 5, 1), read aligned (0x51c586) */
    /* +0x330 to +0x33c: four floats, 6, 2, 0.2 and 1.5 from the constructor
     * (one 16-byte store of a float constant, 0x515a3b), each raised to at
     * least 0.01 by FUN_00521d20 (vmaxss) and added by FUN_0051b380 (vaddss) */
    float unknown330;            /* +0x330: raised by a step while it is walked (FUN_003b0f80) */
    float unknown334;            /* +0x334: FUN_0031de50 sets it with +0x330 from a holder */
    float unknown338;            /* +0x338: FUN_0031de50 copies it from the condor's part */
    float unknown33c;            /* +0x33c: FUN_0031de50 copies it from the holder's record */
    float unknown340;            /* +0x340: 0.2 */
    float unknown344;            /* +0x344: 0.5 */
    float length348;             /* +0x348: the length the path is kept to ahead (FUN_0051b380) */
    float length34c;             /* +0x34c: and behind */
    Array01343a80<int> array350; /* +0x350 */
    Array01343a80<int> array368; /* +0x368 */
    float unknown380;            /* +0x380: FUN_00517010 adds to it (vmovss) */
    float unknown384;            /* +0x384: and to this */
    u8 padding388[0x8];
    Float4A vector390; /* +0x390: 0 */
    float unknown3a0;  /* +0x3a0: 1.5; FUN_0031de50 copies it from the condor's part */
    float unknown3a4;  /* +0x3a4: 1 */
    int unknown3a8;    /* +0x3a8: 6 */
    float unknown3ac;  /* +0x3ac: 1 */
    float unknown3b0;  /* +0x3b0: 1 */
    int unknown3b4;    /* +0x3b4 */
    u8 padding3b8[0x8];
    Float4A vector3c0; /* +0x3c0: 0 */
    int unknown3d0;    /* +0x3d0 */
    u8 padding3d4[0xc];
    Float4A vector3e0;                        /* +0x3e0: (6, 0.1, 0.8, 0) */
    int unknown3f0;                           /* +0x3f0: 1 */
    int unknown3f4;                           /* +0x3f4 */
    float unknown3f8;                         /* +0x3f8: 0.05 */
    int unknown3fc;                           /* +0x3fc */
    Ref00503fb0<Object016b9108> reference400; /* +0x400: emptied by the constructor */
    Array01343a80<int> array408;              /* +0x408 */
    int unknown420;                           /* +0x420: -1 */
    u8 padding424[0xc];

    /* derived name: a point taken out of the list (as Object005154c0::remove) */
    void removePoint(PathPoint0051b980 *point)
    {
        if (point->previous8)
            point->previous8->next0 = point->next0;
        else
            head280 = point->next0;
        if (point->next0)
            point->next0->previous8 = point->previous8;
        else
            tail288 = point->previous8;
    }
};

static_assert(__builtin_offsetof(Object016ab1d8, point2d0) == 0x2d0, "the start's offset");
static_assert(__builtin_offsetof(Object016ab1d8, unknown330) == 0x330, "the four vectors' size");

/* derived names: the path's walk along its points from the current one
 * (FUN_0051b980: the point moved along, 1 from the tail, the point's index
 * and the direction, returns the length walked, 0 at the end), the turn
 * (FUN_00517010) and the step towards another path (FUN_00521d20, as below
 * with the walk from that path's +0x270) */
float FUN_0051b980(Object016ab1d8 *path, Float4 *point, int fromTail, int *index, Float4 *direction,
                   int flag);
int FUN_00517010(Object016ab1d8 *path, float distance, int flag);
int FUN_00521d20(Object016ab1d8 *path, Object016ab1d8 *other, int *index, float distance);

/* derived name: the path walked along its points from the tail by
 * `distance` (as FUN_00521d20 walks it); 0 when the points end first */
inline int walkFromTail(Object016ab1d8 *path, float distance)
{
    int index = 0;
    Float4 direction(0.0f, 0.0f, 0.0f, 0.0f);
    Float4 at(path->point2d0.x, path->point2d0.y, path->point2d0.z, path->point2d0.w);
    while (distance > 0.0f) {
        const float walked = FUN_0051b980(path, &at, 1, &index, &direction, 0);
        distance -= walked;
        if (walked == 0.0f)
            return 0;
    }
    return 1;
}

void FUN_00516350(Object016ab1d8 *part); /* derived name: the reset */
void FUN_0051b380(Object016ab1d8 *path); /* derived name: the cut to its lengths */

extern Type00503fb0 *D_57dad78; /* derived name: the path's type */

/* derived name: a path made under a name (FUN_00cbc5a0, mode 1): the type is
 * read after the name is made (`mov rsi, [rip]` at 0x109dd40 and 0x31dce3,
 * behind the interning) */
inline Object016ab1d8 *makePath(Object05945a38 *objects, const Name &name)
{
    return static_cast<Object016ab1d8 *>(FUN_00cbc5a0(objects, D_57dad78, name, 1));
}

/* the append to an array of references to them is compiled once, in its own
 * unit (FUN_002a8510), and called by FUN_002f9ed0, FUN_0031db80 and
 * FUN_00338370: FUN_0031db80 appends an empty reference and still calls it
 * (0x31dc4f) */
extern template void
Array05943280<Ref00503fb0<Object016ab1d8>>::push(const Ref00503fb0<Object016ab1d8> &);

/* derived name: the path's curvature from its current point along `first`
 * to `second` (forward when `second` is not negative, back along the points
 * otherwise): the least and the mean radius of the points FUN_0051f6a0
 * answers for, 1 when there was one (leaf_00ab2e00.cpp; "Ai2EvalPathCurv",
 * leaf_00ab87b0.cpp) */
int FUN_00ab2e00(Object016ab1d8 *path, float first, float second, float *minRadius,
                 float *averageRadius);

#endif
