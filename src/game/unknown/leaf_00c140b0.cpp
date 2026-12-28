/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c14000.h"
#include "tlg_game_rotationproduct.h"

void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived names: an entry carried through another: the inner position turned
 * by the outer rotation and moved by the outer position, the rotations
 * multiplied, the scales multiplied lane by lane, the w of the position and
 * of the scale the outer one's; the first word 7, the second 0. Both entries
 * are copies (0xc14544 to 0xc145af, 0xc1414a to 0xc14308). Held in line by
 * both functions of this file (from 0xc145af and 0xc14314). */
static inline Entry00c14000 composed(Entry00c14000 outer, Entry00c14000 inner) /* derived name */
{
    const Transform00c14000 &a = outer.transform;
    const Transform00c14000 &b = inner.transform;
    Entry00c14000 result;
    Float4A turned;
    FUN_01343bb0(&turned, b.position, a.rotation.xyzw);
    result.transform.position = Float4A(a.position.x + turned.x, a.position.y + turned.y,
                                        a.position.z + turned.z, a.position.w);
    result.transform.rotation = product(a.rotation, b.rotation);
    result.transform.scale =
        Float4A(a.scale.x * b.scale.x, a.scale.y * b.scale.y, a.scale.z * b.scale.z, a.scale.w);
    result.unknown30 = 7;
    result.unknown34 = 0;
    return result;
}

/* NONMATCHING: 954 vs 981 bytes, 179 instructions in the base (d1113).
 * FUN_00c140b0: an entry of the first table made from the second's: its
 * placement carried through the opposite of its parent's (the parent's
 * brought up to date first), or the placement itself with no parent. */
void FUN_00c140b0(Object016b7e70 *object, unsigned index)
{
    const Entry00c14000 &placement = object->entries40[index];
    const unsigned parent = object->parents.at(index);
    if (parent != 0xffffffff) {
        /* a copy of the whole entry (0xc1414a to 0xc141c2) */
        const Entry00c14000 held(currentPlacement(object, parent));
        const Transform00c14000 &above = held.transform;
        const Quaternion back(-above.rotation.xyzw.x, -above.rotation.xyzw.y,
                              -above.rotation.xyzw.z, above.rotation.xyzw.w);
        Float4A turned;
        FUN_01343bb0(&turned, above.position, back.xyzw);
        Entry00c14000 opposite;
        opposite.transform.position = Float4A(-turned.x, -turned.y, -turned.z, turned.w);
        opposite.transform.rotation = back;
        opposite.transform.scale = Float4A(1.0f / above.scale.x, 1.0f / above.scale.y,
                                           1.0f / above.scale.z, above.scale.w);
        opposite.unknown30 = 7;
        opposite.unknown34 = 0;
        object->entries38[index] = composed(opposite, placement);
    } else {
        object->entries38[index] = placement;
    }
}

/* NONMATCHING: 612 vs 647 bytes, 135 instructions in the base (d1113). The base loads an
 * entry's scale as one 16-byte value (0xc14559, 0xc1458c) and takes its lanes from it
 * (0xc1461d on), the frame aligned to 32; here it is four words.
 * FUN_00c14490: an entry of the second table made from the first's (brought
 * up to date first): carried through its parent's placement, or as it is with
 * no parent. */
void FUN_00c14490(Object016b7e70 *object, unsigned index)
{
    if (object->marks[index] & 1) {
        FUN_00c140b0(object, index);
        object->marks[index] &= ~1;
    }
    const Entry00c14000 &local = object->entries38[index];
    const unsigned parent = object->parents.at(index);
    if (parent != 0xffffffff) {
        const Entry00c14000 &above = currentPlacement(object, parent);
        object->entries40[index] = composed(above, local);
    } else {
        object->entries40[index] = local;
    }
}
