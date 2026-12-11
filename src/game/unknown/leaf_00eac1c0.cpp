/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ca040.h"
#include "tlg_game_result00eac420.h"

/* derived name: a vertex under the leaf's transform: x times the first
 * column and the translation, then y's and z's columns added in turn
 * (0xeac324 to 0xeac34a, three times) */
static inline Vec4 leafVertex(const hkTransform &t, const Vec4 &v)
{
    const Vec4 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const Vec4 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const Vec4 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x, t.rotation.col0), t.translation),
                                 _mm_mul_ps(y, t.rotation.col1)),
                      _mm_mul_ps(z, t.rotation.col2));
}

/* derived name: the triangle a query's leaf stands for. Nothing but the
 * cleared result without a leaf or with a leaf that holds no shape. The
 * leaf's convex shape (a quad's triangle built in place when the leaf's
 * flag 0x10 is set); when the leaf's shape is the game's mesh (type 6): the
 * key shifted up by the query shape's key bits when that is of type 7 and
 * down to the mesh's own bits, the record of that triangle in the mesh's
 * source copied to `triangleOut` (its +0xc and +0x10 only where the word at
 * +0x6 is not negative, then +0x8 and the word), the mesh and the key
 * stored and the convex shape's three vertices put in the world. The user
 * data is the convex shape's, else the leaf shape's, else the query
 * shape's. Callers FUN_00ea3310 and FUN_00eac420. */
// NONMATCHING: 111/147 single-unit, 597 bytes for 597 (rounds 1706E and 1709E, 4 compiles): every block,
// branch and memory operand is the base's, and since 1709E the clear of the head (one aligned store).
// Left, the three vertices' block: the base has the vertex and its lanes in xmm0 to xmm2 and the
// transform's columns in xmm3 (first), xmm4, xmm5 and xmm6 (the translation); here the columns take xmm0
// to xmm3 and the lanes xmm4 to xmm6. With the transform read through the leaf at each vertex the columns
// are read three times from memory (67/147, 585 bytes): the stores to the result may alias the leaf.
// Diagnostic (1709E, taken back; e1709/log/leaf_00eac1c0.cpp.diag_restrict): that form with the result
// declared `Result00eac420 *__restrict out` (Havok's HK_RESTRICT) is 135/147 at 597 bytes: the columns
// read once after the first vertex's lanes, the base's registers and order throughout; the twelve left
// are the operands of the four commutative operations of each vertex (`vmulps xmm1, xmm3, xmm1` for
// `vmulps xmm1, xmm1, xmm3`: Reassociate puts the higher rank first, and the lanes rank with the first
// column's load here, below the others). Not written: a qualifier on the say of one diagnostic; a ruling.
void FUN_00eac1c0(Result00eac420 *out, int *triangleOut, const hknpShape *shape,
                  const hknpShapeSlot22Output *leaf, u32 key) /* derived name */
{
    out->head = Head00eac420();
    out->unknown10 = -1;
    if (!leaf || leaf->value <= 0)
        return;
    InplaceTriangle00078160 triangle(0.01f);
    const hknpConvexShape *convex =
        leaf->flags & 0x10
            ? leaf->FUN_00040c10(0, reinterpret_cast<hknpTriangleShape *>(triangle.buffer))
            : static_cast<const hknpConvexShape *>(leaf->shape);
    if (leaf->leafShape && leaf->leafShape->unknownVirtual5() == 6) {
        const Object016ca040 *mesh = static_cast<const Object016ca040 *>(leaf->leafShape);
        if (shape->unknownVirtual5() == 7)
            key <<= shape->numShapeKeyBits;
        key >>= 32 - mesh->numShapeKeyBits;
        if (const MeshRecord00eac1c0 *record = mesh->source()->recordAt(key)) {
            if (record->unknown6 >= 0) {
                triangleOut[0] = record->unknownc;
                triangleOut[1] = record->unknown10;
            }
            triangleOut[2] = record->unknown8;
            triangleOut[3] = record->unknown6;
        }
        out->head.unknown0 = hkUlong(mesh);
        out->unknown10 = key;
        const Vec4 *vertices = convex->vertices.beginBytes();
        const hkTransform transform = leaf->transform;
        out->unknown20 = leafVertex(transform, vertices[0]);
        out->unknown30 = leafVertex(transform, vertices[1]);
        out->unknown40 = leafVertex(transform, vertices[2]);
    }
    u64 userData = convex->userData;
    if (!userData) {
        userData = leaf->leafShape ? leaf->leafShape->userData : 0;
        if (shape && !userData)
            userData = shape->userData;
    }
    out->head.unknown8 = userData;
}
