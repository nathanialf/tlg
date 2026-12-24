/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_direction.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_unitdirection.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_581b510; /* derived name: the "GameObjectExt" component's type */

/* derived name: the epsilon whose square bounds a length worth normalizing
 * (0x2edbe6fe, tlg_game_vector.h's VECTOR_EPSILON_SQ_VALUE) */
static const float VOLUME_EPSILON = 1e-5f;

/* derived names: the bounds slot 43 clamps each axis's ratio to, referenced
 * by address (the clamp's `lea` of each lane: 0x15572e0, 0x15572e4,
 * 0x15572e8 and 0x15574d0, 0x15574d4, 0x15574d8) */
static const Float4Data D_15572e0 = {0.0f, 0.0f, 0.0f, 0.0f};
static const Float4Data D_15574d0 = {1.0f, 1.0f, 1.0f, 1.0f};

/* derived name: a vector's four lanes as a point, the vector taken by
 * reference, as Float4A's constructor from the game's vector takes it
 * (tlg_game_vector.h). Two sites, both in slot 43: the falloff's offset is
 * read as integer words (0x840247 to 0x840253 and 0x8403a3) and its sign
 * turned in them (`xor eax, 0x80000000`, 0x840268), which a copy made by a
 * function of its own gives: the words are moved there, not computed with */
static inline Float4A pointOf(const Vec4 &v)
{
    return Float4A(lane(v, 0), lane(v, 1), lane(v, 2), lane(v, 3));
}

/* derived names: the steps of slot 43's ratios, each on a whole point, as
 * operator+ (tlg_game_direction.h) is: every lane's absolute value is taken
 * before any has one subtracted (one register holds the mask, 0x840295 to
 * 0x8402c4, then the -1, 0x8402c8), every lane is less one before the first
 * is raised to the epsilon (0x8402e0 to 0x8402ec, then 0x8402f0 in the
 * register of the third offset), and the three are raised before the first
 * is divided (0x840308 to 0x840310, 0x840314 to 0x84031c). w is the left
 * operand's, as there (no byte shows it: the ratio's w is not read) */
static inline float atLeast(float value, float low)
{
    return value < low ? low : value;
}

static inline Float4A atLeast(const Float4A &v, float low)
{
    return Float4A(atLeast(v.x, low), atLeast(v.y, low), atLeast(v.z, low), v.w);
}

static inline Float4A absolute(const Float4A &v)
{
    return Float4A(fabsf(v.x), fabsf(v.y), fabsf(v.z), v.w);
}

static inline Float4A operator-(const Float4A &v, float s)
{
    return Float4A(v.x - s, v.y - s, v.z - s, v.w);
}

static inline Float4A operator/(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x / b.x, a.y / b.y, a.z / b.z, a.w);
}

/* derived names: slot 43 of the class at 0x16aed28, the falloff: 1 where
 * slot 44 places the point (in the volume's unit space) inside, 0 inside
 * the inner clip; else the point taken into the falloff's space (less the
 * offset at +0x530, over the half extents at +0x520: Shape 0 each axis
 * its own, Shape 3 z over x's, the round shapes all over x's) and 0 when
 * slot 44 puts it outside that too. Between the two, the boxes (Shape 0
 * and 3) give the product over the axes of one less the distance past the
 * unit face over the gap to the falloff's face (the offset taken on the
 * point's side, clamped to 0 and 1), the others one less the distance past
 * the unit sphere over the gap along x. INFERRED: that the falloff's scales
 * stand behind the offsets in each case (the divisions are the first operand
 * of each product, 0x84014f to 0x840157) */
float Object016aed28::slot43(const Float4A &point)
{
    const int where = slot44(point, 1);
    if (where == 1)
        return 1.0f;
    if (where == -1)
        return 0.0f;
    Float4A local;
    switch (unknown4f4) {
    case 0: {
        const Float4A d = offsetFrom(point);
        local = Float4A(d.x * (1.0f / lane(unknown520, 0)), d.y * (1.0f / lane(unknown520, 1)),
                        d.z * (1.0f / lane(unknown520, 2)), d.w);
        break;
    }
    case 3: {
        const Float4A d = offsetFrom(point);
        const float ix = 1.0f / lane(unknown520, 0);
        local = Float4A(d.x * ix, d.y * (1.0f / lane(unknown520, 1)), d.z * ix, d.w);
        break;
    }
    default: {
        const Float4A d = offsetFrom(point);
        const float inverse = 1.0f / lane(unknown520, 0);
        local = Float4A(d.x * inverse, d.y * inverse, d.z * inverse, d.w);
        break;
    }
    }
    if (!slot44(local, 0))
        return 0.0f;
    switch (unknown4f4) {
    case 0:
    case 3: {
        Float4A offset = pointOf(unknown530);
        if (point.x < 0.0f)
            offset.x = -offset.x;
        if (point.y < 0.0f)
            offset.y = -offset.y;
        if (point.z < 0.0f)
            offset.z = -offset.z;
        const Float4A ratio =
            (absolute(point) - 1.0f) / atLeast(offset + pointOf(unknown520) - 1.0f, VOLUME_EPSILON);
        const float &rx = clampTo(ratio.x, D_15572e0.x, D_15574d0.x);
        const float &ry = clampTo(ratio.y, D_15572e0.y, D_15574d0.y);
        const float &rz = clampTo(ratio.z, D_15572e0.z, D_15574d0.z);
        return (1.0f - rx) * (1.0f - ry) * (1.0f - rz);
    }
    default: {
        Float4A offset = pointOf(unknown530);
        if (point.x < 0.0f)
            offset.x = -offset.x;
        const float length = sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
        return 1.0f -
               (length - 1.0f) / atLeast(offset.x + lane(unknown520, 0) - 1.0f, VOLUME_EPSILON);
    }
    }
}

/* derived names: slot 45 of the class at 0x16aed28: nothing (0) while bit 0
 * of the flags at +0x4f8 is set or the transparency at +0x50c is not above
 * zero; else the point through the node's transform at +0xb0, over the fourth
 * component it gets (projected(): one division of 1.0 at 0x83ffd4, the three
 * lanes by it at 0x840018, 0x840039 and 0x84003d, w 1 at 0x84004b), tested by
 * slot 43 when bit 3 is set, else by slot 44 with 1 (1 when it answers 1, else
 * 0). Each arm returns its own product with the transparency: the two are one
 * at 0x84008b with the transparency its first operand, which one product
 * behind the arms does not give. INFERRED: that the point is made by the
 * function: its fourth column is summed as the other three are (0x83ffb4 to
 * 0x83ffc4) */
float Object016aed28::slot45(const Float4A &point)
{
    if (unknown4f8 & 1)
        return 0.0f;
    const float transparency = unknown50c;
    if (transparency <= 0.0f)
        return 0.0f;
    const Float4A local = projected(worldMatrix, point);
    if (unknown4f8 & 8)
        return transparency * slot43(local);
    return transparency * (slot44(local, 1) == 1 ? 1.0f : 0.0f);
}

/* derived names: slot 44 of the class at 0x16aed28: where the point (in the
 * volume's unit space) lies: 0 outside the unit box, the unit sphere (Shape
 * 1 and 2) or the unit cylinder about y (Shape 3); -1 inside the inner clip
 * (+0x508, only when `clip` is set); else 1, but for the round shapes with
 * an angle (+0x504, slot 19) under 180 only within the cone about z whose
 * cosine is +0x2c4 (Shape 1 and 3 measure the cosine in the xz plane,
 * Shape 2 in space, by the point's unitDirection(): z is loaded behind the
 * sum of the other two squares, 0x8405f5 to 0x840617, as at 0x2a4b95 to
 * 0x2a4bbb) */
int Object016aed28::slot44(const Float4A &point, int clip)
{
    const float ax = fabsf(point.x);
    const float ay = fabsf(point.y);
    const float az = fabsf(point.z);
    if (ax > 1.0f || ay > 1.0f || az > 1.0f)
        return 0;
    const float inner = clip ? unknown508 : 0.0f;
    switch (unknown4f4) {
    case 0:
        if (inner > ax && clip && inner > ay)
            return inner <= az ? 1 : -1;
        return 1;
    case 1: {
        const float lengthSquared = point.x * point.x + point.y * point.y + point.z * point.z;
        if (lengthSquared > 1.0f)
            return 0;
        if (inner * inner > lengthSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        const float x = point.x;
        const float z = point.z;
        const float flatSquared = x * x + z * z;
        const float unit =
            flatSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f ? 1.0f / sqrtf(flatSquared) : 0.0f;
        return unit * z >= unknown2c4;
    }
    case 2: {
        const float lengthSquared = point.x * point.x + point.y * point.y + point.z * point.z;
        if (lengthSquared > 1.0f)
            return 0;
        if (inner * inner > lengthSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        return unitDirection(point).z >= unknown2c4;
    }
    case 3: {
        const float x = point.x;
        const float z = point.z;
        const float flatSquared = x * x + z * z;
        if (flatSquared > 1.0f)
            return 0;
        if (inner * inner > flatSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        const float unit =
            flatSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f ? 1.0f / sqrtf(flatSquared) : 0.0f;
        return unit * z >= unknown2c4;
    }
    }
    return 0;
}

/* derived names: slot 13 of the class at 0x16aed28: with the count at +0x558
 * set, under the table's lock, the value of the first entry above zero whose
 * name's GameObjectExt stands on the node (0x84092a to 0x8409e6; the node at
 * +0x28 compared, 0x8409ef; the walk goes on over the entries behind it,
 * their names kept in turn, 0x840913), written to `volume` when it is not
 * null (0x840a40); whether it is above zero, compared before the lock is
 * given back (0x840a56, 0x840a66) */
// NONMATCHING: 900 bytes of 901, 212 instructions of 215, 165 aligned (round 2486C, p2486c). The tests at 0x84090a to
// 0x840924 are the base's. Left: the value is an integer word in the base (r15d: 0x840855, 0x840875, 0x84090a,
// 0x8409fb, 0x840a45, 0x840a48), a float here; the walk is one loop there (0x840880 to 0x840a13), two nested here.
int Object016aed28::slot13(Object016b85e0 *node, float *volume)
{
    if (!unknown558)
        return 0;
    lock.lock();
    float value = 0.0f;
    NameTable<Entry016aed28, 64>::Iterator each(table);
    for (Name name; Entry016aed28 *entry = each.next();) {
        name = entry->name;
        /* read once, ahead of both tests: the second is made on a value of an
         * earlier block (`vucomiss xmm0, xmm1`, 0x840920; a value read in the
         * test's own block stands on the right), kept over the look-up (rbp-0x9c,
         * 0x840953, 0x8409b7) and taken at 0x8409fb */
        const float entryValue = entry->value;
        if (value > 0.0f || entryValue <= 0.0f)
            continue;
        GameObjectExt *object = findNamed<GameObjectExt>(name, D_581b510);
        if (object && object->node == node)
            value = entryValue;
    }
    if (volume)
        *volume = value;
    const bool given = value > 0.0f;
    lock.unlock();
    return given;
}

/* derived names: slot 14 of the class at 0x16aed28: with the count at +0x558
 * set, under the table's lock, the node of the GameObjectExt each entry with
 * a value above zero names appended to the array (the entry's name kept over
 * the walk, as slot 47 keeps it); whether the array holds any, its count read
 * before the lock is given back (0x840dea, 0x840dfd). The look-up is slot 47's, the type
 * handed to it read before the name's object (0x840cc0, 0x840ccb), and its
 * answer is used unchecked: no null test stands in it (0x840cc7 to 0x840cec) */
// NONMATCHING: 900 bytes for 899, 209 of 213 instructions aligned (round 2476C, p2476d). One thing is left: the
// base tests the array's count in memory (`cmp dword [r8+8], 0`, 0x840dea), here it is loaded, then tested. LLVM
// refuses that fold while a chained node behind the load is not selected (SelectionDAGISel.cpp, WalkChainUsers):
// here the unlock's copy of 1 into eax. No byte of the base shows a statement between the two.
int Object016aed28::slot14(Array05943280<Object016b9108 *> *objects)
{
    if (!unknown558)
        return 0;
    lock.lock();
    NameTable<Entry016aed28, 64>::Iterator each(table);
    for (Name name; Entry016aed28 *entry = each.next();) {
        name = entry->name;
        if (entry->value <= 0.0f)
            continue;
        GameObjectExt *object = findNamedInLine<GameObjectExt>(name, D_581b510);
        if (object->node)
            objects->push(object->node);
    }
    const bool given = objects->size() != 0;
    lock.unlock();
    return given;
}
