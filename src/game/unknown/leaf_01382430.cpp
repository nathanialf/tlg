/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

#include "tlg_game_array.h"

/* derived names: a face of the shape, 0x60 bytes: three corners, a fourth
 * for a quad (+0x40 not zero), the third corner's w a value its box keeps.
 * The rest is not traced. */
struct Face01382430 { /* derived name */
    Float4A corner0;  /* +0x0 */
    Float4A corner1;  /* +0x10 */
    Float4A corner2;  /* +0x20 */
    Float4A corner3;  /* +0x30 */
    int quad;         /* +0x40 */
    u8 unknown44[0x1c];
};

/* derived names: a face's box, its lowest and highest corners */
struct Box01382430 { /* derived name */
    Float4A low;     /* +0x0 */
    Float4A high;    /* +0x10 */
};

/* derived names: the shape FUN_01382430 boxes: the faces at +0x8, a flag
 * at +0x3c set once the boxes at +0x60 are made (FUN_010d4760's context,
 * leaf_010d4760.cpp, and FUN_011ed8f0's target, leaf_011ed8f0.cpp, seen from
 * their callers) */
struct Shape01382430 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Face01382430> faces; /* +0x8 */
    u8 unknown20[0x1c];
    int boxed; /* +0x3c */
    u8 unknown40[0x20];
    Array05943280<Box01382430> boxes; /* +0x60 */
};

static inline float lower(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

static inline float higher(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* derived names: makes the shape's boxes once, one per face: the lowest and
 * the highest of its three corners, of the fourth too for a quad, each with
 * the third corner's w */
// NONMATCHING: 389 bytes against 390 (round 1198S, three compiles): every instruction the base's but the face's
// stepped pointer, which Loop Strength Reduction starts at the face + 0x38 here (the fourth corner's z at offset 0)
// and at + 0x40 in the base (the quad flag at offset 0): one byte and the displacements. Indexing both arrays in the
// loop reloads them at each pass.
void FUN_01382430(Shape01382430 *shape) /* derived name */
{
    if (shape->boxed)
        return;
    unsigned count = shape->faces.size();
    if (count) {
        shape->boxes.resize(count);
        Box01382430 *box = shape->boxes.begin();
        const Face01382430 *face = shape->faces.begin();
        for (; count; --count, ++box, ++face) {
            box->low.set(lower(lower(face->corner0.x, face->corner1.x), face->corner2.x),
                         lower(lower(face->corner0.y, face->corner1.y), face->corner2.y),
                         lower(lower(face->corner0.z, face->corner1.z), face->corner2.z),
                         face->corner2.w);
            box->high.set(higher(higher(face->corner0.x, face->corner1.x), face->corner2.x),
                          higher(higher(face->corner0.y, face->corner1.y), face->corner2.y),
                          higher(higher(face->corner0.z, face->corner1.z), face->corner2.z),
                          face->corner2.w);
            if (face->quad) {
                box->low.set(lower(box->low.x, face->corner3.x), lower(box->low.y, face->corner3.y),
                             lower(box->low.z, face->corner3.z), box->low.w);
                box->high.set(higher(box->high.x, face->corner3.x),
                              higher(box->high.y, face->corner3.y),
                              higher(box->high.z, face->corner3.z), box->high.w);
            }
        }
    }
    shape->boxed = 1;
}
