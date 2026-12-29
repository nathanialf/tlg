/* src/include/tlg_game_path00b0bbf0.h: a point of the paths the owners of
 * leaf_00b0bbc0.cpp's force walk, and the direction FUN_007a5d90 gives near
 * one (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PATH00B0BBF0_H
#define TLG_GAME_PATH00B0BBF0_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what a point is on: a counted object and a value that goes
 * with it, kept as a pair by the point's holders (tlg_game_pair00777d30.h:
 * FUN_00776990 and Object016ad2f0's slot 6 copy both, 0x77af7a to 0x77af99) */
struct Support00776990 { /* derived name */

    /* the object compared first (0x77b55b, 0x7995cb) */
    bool is(u64 otherValue, const Object016b9108 *otherObject) const /* derived name */
    {
        return object.get() == otherObject && value == otherValue;
    }

    Ref00503fb0<Object016b9108> object; /* +0x0 */
    u64 value;                          /* +0x8 */
};

/* derived names: a point of a path, 0x90 bytes (`lea rax, [rax+rax*8]; shl
 * rax, 4`): its position, the direction of the path there at +0x20, the side
 * a holder stands off to at +0x30 (FUN_0077b4f0), the normal of the plane a
 * place between its two ends is looked for on at +0x40 (FUN_007560c0), and at
 * +0x50 to +0x64 its flags, the length to the next point and the links to the
 * next and previous points, each with a flag saying it is there */
struct PathPoint00b0bbf0 { /* derived name */
    /* +0x0; both ends are copied whole by an aligned move in FUN_0078ef00 (0x78fec4), and through
     * unaligned() by their other readers (0x78f3dc) */
    Float4A position;
    Float4A end;       /* +0x10: where the way from it ends (FUN_00759270) */
    Float4A direction; /* +0x20: copied whole by an aligned move (0x756447) */
    Float4 side;       /* +0x30 */
    Float4 normal;     /* +0x40: x, y and z read one by one (0x75612d to 0x756139) */
    u32 flags;         /* +0x50 */
    float length;      /* +0x54 */
    int hasNext;       /* +0x58 */
    int hasPrevious;   /* +0x5c */
    int next;          /* +0x60 */
    int previous;      /* +0x64 */
    /* +0x68, +0x6c: whether the next and the previous one are walked forward from here (0x7a53f5,
     * 0x7a53c1, 0x7a542b) */
    int nextForward;
    int previousForward;
    /* +0x70: what a component is searched for from (FUN_00755ac0); its rotation in the world is
     * kept with a walker's answers (0x75922a, 0x75922e) */
    Object016b85e0 *node;
    Support00776990 support; /* +0x78 */
    u8 unknown88[0x8];
};

/* derived name: the index of the point whose support is `object` and `value`, or
 * -1 (0x77b52b to 0x77b57a, 0x799598 to 0x7995ed: both values read before the
 * search, the object compared first) */
inline int indexOfPoint(const Array05943280<PathPoint00b0bbf0> &points, u64 value,
                        const Object016b9108 *object)
{
    for (unsigned i = 0; i < points.size(); ++i)
        if (points.at(i).support.is(value, object))
            return i;
    return -1;
}

/* derived name: into out[0..3], the path's direction at a distance along
 * the point at index, turned towards the next point's (forward) or the
 * previous one's within reach of either end; the neighbour must carry one of
 * the mask's flags when a mask is given. rax is not set at the return (an out
 * pointer, not a value returned through the hidden pointer), the store
 * through it is unaligned while the caller's vector is 16-aligned. */
void FUN_007a5d90(float *out, const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                  float reach, float distance); /* derived name */

/* derived name: the same for the side a holder stands off to, by value (leaf_007a5f70.cpp) */
Float4 FUN_007a5f70(const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                    float reach, float distance);

/* derived name: into *out, the rotation of the point's frame that faces the
 * direction (the point's object at +0x70 searched for a component). rax is not
 * set at the return (0x755d3a to 0x755d4a), as FUN_007a5d90's is not. */
void FUN_00755ac0(Float4A *out, const PathPoint00b0bbf0 &point, const Float4A &direction);

#endif
