/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"

/* derived name: one element of a * b: row i of a carried through column j
 * of b */
#define MATRIX0082ABE0_ELEMENT(i, j)                                                               \
    product.rows[i][j] = a.rows[i][0] * b.rows[0][j] + a.rows[i][1] * b.rows[1][j] +               \
                         a.rows[i][2] * b.rows[2][j] + a.rows[i][3] * b.rows[3][j]

/* derived name: the product a * b, written out element by element (the
 * base's sixteen sums reach the vectoriser as one run of stores, taken two
 * rows to a 32-byte vector) */
static inline Matrix01343890 operator*(const Matrix01343890 &a, const Matrix01343890 &b)
{
    Matrix01343890 product;
    MATRIX0082ABE0_ELEMENT(0, 0);
    MATRIX0082ABE0_ELEMENT(0, 1);
    MATRIX0082ABE0_ELEMENT(0, 2);
    MATRIX0082ABE0_ELEMENT(0, 3);
    MATRIX0082ABE0_ELEMENT(1, 0);
    MATRIX0082ABE0_ELEMENT(1, 1);
    MATRIX0082ABE0_ELEMENT(1, 2);
    MATRIX0082ABE0_ELEMENT(1, 3);
    MATRIX0082ABE0_ELEMENT(2, 0);
    MATRIX0082ABE0_ELEMENT(2, 1);
    MATRIX0082ABE0_ELEMENT(2, 2);
    MATRIX0082ABE0_ELEMENT(2, 3);
    MATRIX0082ABE0_ELEMENT(3, 0);
    MATRIX0082ABE0_ELEMENT(3, 1);
    MATRIX0082ABE0_ELEMENT(3, 2);
    MATRIX0082ABE0_ELEMENT(3, 3);
    return product;
}

#undef MATRIX0082ABE0_ELEMENT

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived names: the offset applied to a node (the script C function
 * FUN_008d6df0, "ApplyOffsetLua", and the regions' FUN_0082f340 with each
 * object's offset name): a node of the type D_5939080 points to whose bit
 * 0x100 of the flags at +0x24 is clear takes the transform of the node the
 * name gives (of that type, usable by this thread): both are brought up to
 * date, then a node with no parent is set to its own transform carried
 * through the named node's, one with a parent to its own transform, the
 * flags 0x102 set first (FUN_00c587f0). Returns 1 for a node with no
 * parent that was not skipped (the regions then give it the region's
 * object as its parent), else 0.
 * NONMATCHING: 1328 bytes for 1592, 114/301, in a mini with func_00503fb0.cpp (the
 * type walks in line, as the base's): the flow, the calls and the locks are
 * the base's; (1) the stack guard's address: the base loads it again on the
 * named node's failed tests (`mov r13, [rip+...]` at 0x82ac95), the build
 * keeps it in r15 and spills the named node (frame 0x58 for 0x48); (2) the
 * product: two 32-byte trees as the base's, but the base builds the splat
 * of a[1][0] and the second tree's copy of b's first row lane by lane from
 * scalar loads (`vblendps; vinsertps; vinsertf128` chains) where the build
 * has `vbroadcastss` and the vector row, and the second tree's operands are
 * not swapped in the base (written b * a: neither tree swapped). */
int FUN_0082abe0(Object016b85e0 *node, const Name &name) /* derived name */
{
    if (!node || !node->isKindOf(D_5939080))
        return 0;
    if (!node->parent && !(node->unknown24 & 0x100)) {
        if (Object016b85e0 *offset = findNamed<Object016b85e0>(name, D_5939080)) {
            updateTransform(node);
            updateTransform(offset);
            Matrix01343890 transform = localTransform(node) * localTransform(offset);
            node->unknown24 |= 0x102;
            FUN_00c587f0(node, &transform, 0);
        }
        return 1;
    }
    if (!(node->unknown24 & 0x100)) {
        if (Object016b85e0 *offset = findNamed<Object016b85e0>(name, D_5939080)) {
            updateTransform(node);
            updateTransform(offset);
            Matrix01343890 transform = localTransform(node);
            node->unknown24 |= 0x102;
            FUN_00c587f0(node, &transform, 0);
        }
    }
    return 0;
}
