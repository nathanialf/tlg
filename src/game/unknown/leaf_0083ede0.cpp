/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_unitdirection.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_581b510; /* derived name: the "GameObjectExt" component's type */

/* derived name: the larger of a value and a bound */
static inline float atLeast(float value, float low)
{
    return value < low ? low : value;
}

/* derived name: the first three lanes of a vector set from three numbers.
 * Two sites, both in slot 10: the three are all read before the first is
 * stored (0x83f012 to 0x83f044, 0x83f19f to 0x83f1e1), where the settings
 * around them are each stored before the next is read */
static inline void setLanes(Vec4 &v, const Float3Data &numbers)
{
    lane(v, 0) = numbers.x;
    lane(v, 1) = numbers.y;
    lane(v, 2) = numbers.z;
}

/* derived name: whether two transforms differ in any of their floats
 * (0x83f1ef to 0x83f369) */
static inline bool operator!=(const Matrix01343890 &a, const Matrix01343890 &b)
{
    for (int i = 0; i < 4; ++i)
        if (a.rows[i].x != b.rows[i].x || a.rows[i].y != b.rows[i].y ||
            a.rows[i].z != b.rows[i].z || a.rows[i].w != b.rows[i].w)
            return true;
    return false;
}

/* derived name: the cosine of the angle between two directions, each brought
 * to length one first (0x83f49b to 0x83f57b). In line in slot 10; that it is
 * a function of its own is inferred from the one condition it stands in */
static inline float cosineBetween(const Float4A &a, const Float4A &b)
{
    const Float4A from = unitDirection(a);
    const Float4A to = unitDirection(b);
    return from.x * to.x + from.y * to.y + from.z * to.z;
}

/* derived names: the volume's settings brought into their bounds and what
 * follows from them worked out: the cosines, the scale's lanes the shape has
 * in common, the falloff's offset kept within the scale less one. In line in
 * slot 10 (0x83eee1 to 0x83f1e1). A function of its own by the frame: the
 * first four bounds stand in the slots of the lock's wait (rbp-0xa0, -0x80,
 * -0x34 and -0x38; 0x83f801, 0x83f848 to 0x83f857), as only the variables of
 * two functions taken in line share theirs. The offset's six bounds are all
 * stored before the first is compared (0x83f137 to 0x83f15c), each answer
 * is chosen by address and the three are read behind the choices (0x83f19f,
 * 0x83f1bd, 0x83f1cf), as slot 43 binds its three by reference; that they
 * pass through a triple of numbers is inferred. The bounds are two vectors
 * of four floats, the second the first the other way: their lanes stand at
 * rbp-0x50, -0x54, -0x58 and -0x60, -0x64, -0x68, aligned to 16, 4 and 8 as
 * the lanes of a 16-aligned object are, the words at -0x4c and -0x5c never
 * named; FUN_00761f10's bounds stand so (limitedIn(), func_00762e20.cpp) */
void Object016aed28::boundSettings()
{
    unknown508 = clampTo(unknown508, 0.0f, 1.0f);
    unknown50c = clampTo(unknown50c, 0.0f, 1.0f);
    unknown504 = clampTo(unknown504, 0.0f, 180.0f);
    unknown510 = clampTo(unknown510, 0.0f, 360.0f);
    const Float3Data scale = {atLeast(lane(unknown520, 0), 1.0f),
                              atLeast(lane(unknown520, 1), 1.0f),
                              atLeast(lane(unknown520, 2), 1.0f)};
    setLanes(unknown520, scale);
    unknown2c4 = cosf(unknown504 * 0.0174532925f);
    unknown2c8 = unknown510 < 360.0f ? cosf(unknown510 * 0.5f * 0.0174532925f) : -1.0f;
    switch (unknown4f4) {
    case 1:
        lane(unknown520, 1) = lane(unknown520, 0);
        lane(unknown520, 2) = lane(unknown520, 0);
        break;
    case 3:
        lane(unknown520, 2) = lane(unknown520, 0);
        break;
    }
    const Float4A most(lane(unknown520, 0) - 1.0f, lane(unknown520, 1) - 1.0f,
                       lane(unknown520, 2) - 1.0f, lane(unknown520, 3));
    const Float4A least(-most.x, -most.y, -most.z, most.w);
    const float &offsetX = clampTo(lane(unknown530, 0), least.x, most.x);
    const float &offsetY = clampTo(lane(unknown530, 1), least.y, most.y);
    const float &offsetZ = clampTo(lane(unknown530, 2), least.z, most.z);
    const Float3Data offset = {offsetX, offsetY, offsetZ};
    setLanes(unknown530, offset);
}

/* derived names: slot 10 of the class at 0x16aed28, the volume's step.
 * Nothing without a hit left while bit 0 of the flags at +0x4f8 is set; slot
 * 47 with 0 in its place while bit 0 of +0x24 is clear. A filter that is not
 * the one judged with is taken, slot 47 called. With the root's flag 0x10
 * (a setting changed) the settings are brought into their bounds and the
 * cosines and the falloff worked out from them. Then every object of the
 * filter's type (the game's objects by type) is judged: its value is slot
 * 45's at its node, 0 when it is flagged, not set at +0x30, of another type
 * or, with an entity angle, not turned as the volume is; an object that has
 * not changed in a volume that has not is counted as it stands. A value
 * above zero is kept in the table under the object's own name (new: slot 46
 * with 0, after the countdown when bit 5 asks for it; 0 kept for one below 1
 * while bit 4 is set), one no more above zero is cleared (slot 46 with 1).
 * Last, under the lock, the entries whose object is gone or of another type
 * are taken out. The hits are kept at +0x558 */
// NONMATCHING: 4,357 bytes of 4,357, 901 instructions of 901, 893 aligned with registers masked (round 2498C, p2498b).
// Left: the cosine alone (0x83f47f to 0x83f583): the node's three lanes read together ahead of their squares, the last
// sum taken x, z, y, the first scale the left factor of its product (0x83f577).
void Object016aed28::slot10(float)
{
    if (!unknown558 && (unknown4f8 & 1))
        return;
    if (!(unknown24 & 1)) {
        slot47(0);
        return;
    }
    if (!(name2cc == name540)) {
        name2cc = name540;
        slot47(0);
    }
    int changed = 0;
    if (flags & 0x10) {
        boundSettings();
        flags &= ~0x10;
        changed = 1;
    }
    if (judgedMatrix != localMatrix) {
        judgedMatrix = localMatrix;
        changed = 1;
    }
    if (!unknown554)
        unknown4f8 |= 1;
    int hits = 0;
    if (Array01343a80<Ref00503fb0<Object016b9108>> *found =
            D_57c9390->gameObjects()->types.find(*slot15())) {
        const unsigned count = found->size();
        for (unsigned i = 0; i < count; ++i) {
            GameObjectExt *object = static_cast<GameObjectExt *>(found->at(i).get());
            int judged = 1;
            float value = 0.0f;
            if (!(object->flags5c & 1) && object->unknown30 && object->name == *slot15()) {
                if (object->unknown3c || changed) {
                    const Object016b85e0 *node = object->node;
                    if ((unknown2c8 <= -1.0f ||
                         cosineBetween(localMatrix.rows[2], node->localMatrix.rows[2]) >=
                             unknown2c8) &&
                        node)
                        value = slot45(node->unknown120);
                } else {
                    judged = 0;
                }
            }
            const Name &name = object->Object016b9108::name;
            const unsigned hash = name.index;
            float *kept = table.findValueByHash(hash);
            if (judged) {
                if (value > 0.0f) {
                    if (!kept || *kept == 0.0f) {
                        if (value < 1.0f && (unknown4f8 & 0x10)) {
                            value = 0.0f;
                        } else if ((unknown4f8 & 0x20) && unknown554 >= 0) {
                            if (unknown554 > 0 && --unknown554 == 0)
                                slot46(0, object);
                        } else {
                            slot46(0, object);
                            if (unknown554 > 0)
                                --unknown554;
                        }
                    }
                    if (kept) {
                        *kept = value;
                    } else {
                        lock.lock();
                        table.setByHash(name, hash, value);
                        lock.unlock();
                    }
                    if (value > 0.0f)
                        ++hits;
                } else if (kept && *kept > 0.0f) {
                    slot46(1, object);
                    *kept = 0.0f;
                }
            } else if (kept && *kept > 0.0f) {
                ++hits;
            }
        }
        lock.lock();
        NameTable<Entry016aed28, 64>::Iterator each(table);
        for (Name name; Entry016aed28 *entry = each.next();) {
            name = entry->name;
            if (entry->value == 0.0f)
                continue;
            GameObjectExt *object = findNamed<GameObjectExt>(name, D_581b510);
            if (!object) {
                table.removeByHash(name.index);
            } else if (!(object->name == name540)) {
                slot46(1, object);
                table.removeByHash(name.index);
            }
        }
        lock.unlock();
    }
    unknown558 = hits;
}
