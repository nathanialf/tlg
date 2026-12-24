/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_node.h"
#include "tlg_game_vector.h"

/* derived names: a counted object (its +0x10 a pointer, 0x207608) with three
 * locked arrays from +0x100, their capacities at +0x10c, +0x124 and +0x13c;
 * their elements and the rest are not traced */
struct Object00207b30 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0xf4];
    HeapArray0029ce80<void *> array100; /* +0x100 */
    HeapArray0029ce80<void *> array118; /* +0x118 */
    HeapArray0029ce80<void *> array130; /* +0x130 */
};

/* the objects entered (the block at 0x57c9f88, the count and the capacity at
 * 0x57c9f90, the lock at 0x57c9f9c): the file's own array, as D_57c9f58 of
 * leaf_0020d3d0.cpp is (D17) */
static Array01343a80<Ref00503fb0<Object00207b30>> D_57c9f88;

/* derived name: the object's arrays put on the heap at 0x57c9f48 while they
 * have no block, then the object entered in the file's array under its lock */
void FUN_00207b30(Object00207b30 *object)
{
    object->array100.setHeap(D_57c9f48.get());
    object->array118.setHeap(D_57c9f48.get());
    object->array130.setHeap(D_57c9f48.get());
    D_57c9f88.lock.lock();
    D_57c9f88.pushOwned(Ref00503fb0<Object00207b30>(object));
    D_57c9f88.lock.unlock();
}

/* derived names: the rotation that turns one direction to another by the
 * shorter arc: the cross product of the two in x, y and z, their dot product
 * and the product of their lengths in w, made unit. Where the two point
 * opposite ways (w at most 1e-5) it is half a turn about an axis across the
 * first: from VECTOR_X, or from VECTOR_Y where the first lies along x.
 * Reached through FUN_00208b90 only (0x208b90, a bare jump, with 311 call
 * sites behind it). It keeps no address: the object is written, never handed
 * on. NOINLINE (D106): its one site is a jump in the base, no caller holds
 * its body, and one local use would be inlined there (D117); FUN_0020d740
 * behind FUN_0020c3b0 is the same pair. In this file by its constants: the
 * initialiser at 0x208600 stores the array above and the four vectors read
 * here (0x57ca040, 0x57c9f30, 0x57ca000, 0x57c9f10). */
// NONMATCHING: every instruction in its place, three products with their operands the other way
// round (0x20d54b az * by, 0x20d553 az * bx, 0x20d55b ay * bx). All nine products of the two
// directions fit the order ax, bx, ay, by, az, bz: the lanes read in the dot product's order from
// two vectors taken by reference, which the link then hands on as six floats. FUN_00208b90 and
// this are then the two forms of one constructor; its callers here still pass six floats.
NOINLINE void FUN_0020d4b0(Object0020d4b0 *self, float ax, float ay, float az, float bx, float by,
                           float bz) /* derived name */
{
    Float4A &rotation = self->rotation.xyzw;
    const float w = ax * bx + ay * by + az * bz +
                    sqrtf((ax * ax + ay * ay + az * az) * (bx * bx + by * by + bz * bz));
    if (w > 1e-5f) {
        rotation.set(ay * bz - az * by, az * bx - ax * bz, ax * by - ay * bx, w);
    } else {
        const Float4A &side = VECTOR_X.floats(); /* derived name */
        float x = side.y * az - side.z * ay;
        float y = side.z * ax - side.x * az;
        float z = side.x * ay - side.y * ax;
        if (x * x + y * y + z * z < 1e-5f) {
            const Float4A &up = VECTOR_Y.floats(); /* derived name */
            x = up.y * az - up.z * ay;
            y = up.z * ax - up.x * az;
            z = up.x * ay - up.y * ax;
        }
        rotation.set(x, y, z, 0.0f);
    }
    /* made unit, VECTOR_W where its length is under VECTOR_EPSILON's lane, as normalizeRotation()
     * does (tlg_game_fade013d2490.h), but over the four floats: the two arms hand their lanes on
     * in registers (0x20d64a to 0x20d66a) and the unit rotation is stored a lane at a time
     * (0x20d6b3 to 0x20d6c2), where that one reads the rotation as one vector. The lanes are
     * copied once, ahead of the inverse, and used by the length and by the four products
     * (0x20d6a3 to 0x20d6af: the inverse is their first operand; inferred from the order the
     * compiler gives two operands, the later made first) */
    const Float4A q(rotation); /* derived name */
    const float length2 = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    const float length = sqrtf(length2);
    bool shorter[4]; /* derived name */
    for (int i = 0; i < 4; ++i)
        shorter[i] = length < lane(VECTOR_EPSILON.v, i);
    const float inverse = 1.0f / sqrtf(length2);
    const Float4A unit(q.x * inverse, q.y * inverse, q.z * inverse, q.w * inverse);
    rotation = select(unit, VECTOR_W.floats(), shorter);
}
