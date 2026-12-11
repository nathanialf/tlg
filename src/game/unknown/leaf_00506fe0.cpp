/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aac80.h"

/* FUN_00506fe0, slot 10 of the vtable at 0x16aac80 (the registered
 * "SmallAnimalNaviPoint"): a point whose bit 0 of +0x24 is set takes its
 * node's scale into its own sizes: each scale component that is not one is
 * put back to one, and by the navi type the radius (types 1 to 4), the half
 * height (type 4) or the three half sizes (types 5 and 7) take the factor,
 * none below 0.01; types 0, 2, 3, 4 and 6 lose their rotation. */
// NONMATCHING: 74/129, 652 bytes against 648 (rounds 1705E and 1708E, 8 compiles, single-unit). Found: the
// scale's lanes are loaded and stored as ints with the new lanes `cmovne` over the bits: the scale copied
// lane by lane into a local by an inline constructor (its float load and store pairs become int ones in
// the constructor alone, the unit's GVN then gives the float reads the int loads' bits), the local the
// unaligned Float4 (with Float4A the x and y loads are widened to one 64-bit load: align 16), and the
// three lanes compared and stored here (setScale's whole-vector store keeps a w store). The three lanes
// are read from the copy: read from the scale itself, z alone is forwarded from the copy's int load
// (InstCombine's six-instruction window), ranks below x and y, and Reassociate puts its test first; from
// the copy the three rank in order and the tests come out x, y, z as the base's. Left: (1) types 1 to 3:
// the base keeps the branch on dy between `d = dy != 0 ? dy : 0` and `dz == 0 ? d : dz` (0x507099 to
// 0x5070ae), the build folds both into blends; (2) type 4: the base makes `dz == 0` before the dy branch
// (`sete al`, 0x5071e1) and tests it after `d = dz`, then tests d again (0x5071f2): the z step has its
// own test of dz (written here), but the base's is the negation of the shared `dz != 0` compare joined
// to the dy branch by an `or` (a branch on a compare with other uses, folded late with its condition
// inverted), where the build compares dz again in the second block (4 bytes: its own zero).
void Object016aac80::slot10() /* derived name */
{
    if (!(unknown24 & 1))
        return;
    Float4 unit(scale);
    float x = unit.x;
    float y = unit.y;
    float z = unit.z;
    float dx = x - 1.0f;
    float dy = y - 1.0f;
    float dz = z - 1.0f;
    if (dx != 0.0f)
        unit.x = 1.0f;
    if (dy != 0.0f)
        unit.y = 1.0f;
    if (dz != 0.0f)
        unit.z = 1.0f;
    if (x != unit.x || y != unit.y || z != unit.z) {
        scale.x = unit.x;
        scale.y = unit.y;
        scale.z = unit.z;
        flags |= 1;
    }
    switch (naviType) {
    case 1:
    case 2:
    case 3: {
        float d = 0.0f;
        if (dx != 0.0f) {
            d = dx;
        } else {
            if (dy != 0.0f)
                d = dy;
            if (d == 0.0f && dz != 0.0f)
                d = dz;
        }
        if (d != 0.0f) {
            radius *= d + 1.0f;
            if (radius < 0.01f)
                radius = 0.01f;
        }
        break;
    }
    case 4: {
        float d = 0.0f;
        if (dx != 0.0f)
            d = dx;
        else if (dy == 0.0f && dz != 0.0f)
            d = dz;
        if (d != 0.0f) {
            radius *= d + 1.0f;
            if (radius < 0.01f)
                radius = 0.01f;
        } else if (dy != 0.0f) {
            halfHeight *= y;
            if (halfHeight < 0.01f)
                halfHeight = 0.01f;
        }
        break;
    }
    case 5:
    case 7:
        if (dx != 0.0f) {
            halfWidth *= x;
            if (halfWidth < 0.01f)
                halfWidth = 0.01f;
        }
        if (dy != 0.0f) {
            halfHeight *= y;
            if (halfHeight < 0.01f)
                halfHeight = 0.01f;
        }
        if (dz != 0.0f) {
            halfDepth *= z;
            if (halfDepth < 0.01f)
                halfDepth = 0.01f;
        }
        break;
    }
    switch (naviType) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
        setRotation(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        break;
    }
}
