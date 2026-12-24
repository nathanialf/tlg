/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_direction.h"
#include "tlg_game_heading.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016a7a50.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a9838.h"
#include "tlg_game_object016ab0c8.h"
#include "tlg_game_object016b2b90.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern Name D_57d4164; /* the name of the condor's joint this function looks from */

/* derived names: the condor as this function reads it: its state at +0x48
 * and its position at +0x50 (0x41c91f, 0x41e77f). The position and the axis
 * are four floats of a float's alignment: both are copied with an unaligned
 * load (0x41ed04, 0x41ee98) */
struct Condor0041c7c0 : Object016b9108 { /* derived name */

    /* the joint, null without a model, without the joint or for an index past
     * the joints (0x41ecd7 to 0x41ece1, 0x41ed93 to 0x41eda1): looked up twice in
     * the state 7 (0x41e47f, 0x41ed08). The count is read ahead of the test
     * (0x41e4c8, 0x41ed52), as in Object016a8650::placeAhead() (0x331be6) */
    const Joint0148a5e0 *joint() const /* derived name */
    {
        const Model0148a5e0 *model = skeleton.model;
        if (!model)
            return 0;
        const s16 index = skeleton.jointIndex(D_57d4164);
        const int count = model->joints.size();
        if (index < 0 || index >= count)
            return 0;
        return model->joints.at(index);
    }

    /* where the condor looks from: its joint's place, its own without the joint.
     * Returned by value: the four floats are copied whole into the caller's slot
     * (0x41ed04, 0x41ed0b); that this is a function is inferred from that copy */
    Float4A lookPosition() const /* derived name */
    {
        const Joint0148a5e0 *joint = this->joint();
        return joint ? joint->position() : position;
    }

    Float4A lookDirection() const; /* derived name */

    /* where a search starts: 0.1 behind the condor along its axis, the same
     * sixteen instructions at both searches (0x41cd86, 0x41d0d2). The step back
     * is a value of its own: its x and z are made ahead of the position's x
     * (0x41cd94 to 0x41cd9e, 0x41d0e0 to 0x41d0ea), in the same order as where a
     * scaled axis is taken from a place kept in memory (0x1170f99) */
    Float4A searchStart() const /* derived name */
    {
        const float backX = axis70.x * 0.1f;
        const float backY = axis70.y * 0.1f;
        const float backZ = axis70.z * 0.1f;
        return Float4A(position.x - backX, position.y - backY, position.z - backZ, position.w);
    }

    u8 unknown24[0x24];
    int state; /* +0x48 */
    u8 unknown4c[0x4];
    Float4 position; /* +0x50 */
    u8 unknown60[0x10];
    Float4 axis70; /* +0x70 (0x41cd8a, 0x41ee98) */
    u8 unknown80[0x40];
    Skeleton0148a5e0 skeleton; /* +0xc0 (0x41e47f) */
    u8 unknownc8[0x50];
    Mesh00912740 *mesh; /* +0x118: the mesh searched (0x41cda3) */
};

/* derived names: the objects of a name (func_00640dc0.cpp's
 * GroupEntry0067ee80): here records of scene nodes */
struct GroupEntry0041c7c0 {                /* derived name */
    u32 hash;                              /* +0x0 */
    Name name;                             /* +0x4 */
    Array05943280<GameObjectExt *> *group; /* +0x8 */
    GroupEntry0041c7c0 *next;              /* +0x10 */
};

struct Groups0041c7c0 { /* derived name */
    u8 unknown0[0x28];
    NameTable<GroupEntry0041c7c0, 256> groups; /* +0x28 */
};

/* derived names: the lists of objects by type (leaf_00220f80.cpp) */
struct Lists0041c7c0 { /* derived name */
    u8 unknown0[0x870];
    Array05943280<Object016b9108 *> condors; /* +0x870 */
};

struct Game0041c7c0 { /* derived name */
    u8 unknown0[0x38];
    Lists0041c7c0 *lists; /* +0x38 */
    u8 unknown40[0x8];
    Groups0041c7c0 *groups; /* +0x48 */
};

extern Game0041c7c0 *D_57c9390;
extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */
extern Type00503fb0 *D_57cada0; /* derived name: Object016a7a50's type */
extern Name D_57d3f50;
extern const Name D_57cb0d8;
/* derived name: a node's forward axis; every reader that copies it splits its two
 * halves (0x41e858, and the constructor at 0x412bf3, 0x412c29 and 0x412e85) */
extern const Vector4 D_57d3f30;

int FUN_00cb8240(Type00503fb0 *type, Array05943280<Object016b9108 *> *objects);
void FUN_003e4090(Array05943280<Array01343a80<Vec4>> *arrays, const Array01343a80<Vec4> &points);
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q);

/* derived name: the first condor in the state 2, null for none (0x41c8c3 to
 * 0x41c92e, and again at 0x41c9d9 to 0x41ca3d) */
static inline Condor0041c7c0 *activeCondor()
{
    const Array05943280<Object016b9108 *> &condors = D_57c9390->lists->condors;
    for (unsigned i = 0; i < condors.size(); ++i) {
        Object016b9108 *object = condors.at(i);
        Condor0041c7c0 *condor =
            object->isKindOf(D_57cc6c8) ? static_cast<Condor0041c7c0 *>(object) : 0;
        if (condor->state == 2)
            return condor;
    }
    return 0;
}

/* derived name: where the condor looks, level and of unit length: the first
 * row of its joint's rotation, its own axis without the joint (0x41ed08 to
 * 0x41ee98). The base holds no copy of it: its link took it in line at its one
 * call. That it is a function is inferred: the axis is copied whole, its unread
 * y with it, and the lanes are taken out of that vector (0x41ee98 to 0x41eeb2) */
Float4A Condor0041c7c0::lookDirection() const
{
    const Joint0148a5e0 *joint = this->joint();
    if (!joint)
        return axis70;
    const Float4 &q = joint->rotation();
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float ww = q.w * q.w;
    const float inverse = 1.0f / (xx + yy + zz + ww);
    Heading003cc240 heading;
    heading.x = (xx - yy - zz + ww) * inverse;
    heading.z = 2.0f * (q.z * q.x - q.w * q.y) * inverse;
    heading.normalize();
    return Float4A(heading.x, 0.0f, heading.z, 1.0f);
}

/* derived name: whether a sensor among the node's children, one with no
 * "charaType", has the name among its "targets" (0x41ccba to 0x41cd55; the
 * same search at 0xa90e30 to 0xa90eb5 in FUN_00a90b30, over a "charaType" it
 * is given). The name found leaves both loops at once (0x41cd46, 0xa90ea6) */
static inline bool isTargetBelow(const Object016b85e0 *node, const Name &name)
{
    for (unsigned i = 0; i < node->children.size(); ++i) {
        Object016b85e0 *child = node->childAt(i);
        if (!child || !child->isKindOf(D_57cada0))
            continue;
        const Object016a7a50 *sensor = static_cast<Object016a7a50 *>(child);
        if (sensor->charaType != 0)
            continue;
        for (unsigned j = 0; j < sensor->names580.size(); ++j)
            if (name == sensor->names580.at(j))
                return true;
    }
    return false;
}

/* derived name: how far the last point of a search lies from the end asked
 * for (0x41ce18 to 0x41ce9d, 0x41d188 to 0x41d202) */
static inline float distanceLeft(const Object0134b370 &query)
{
    const Vec4 &last = query.points().at(query.points().size() - 1);
    const float x = query.unknown20.x - lane(last, 0);
    const float y = query.unknown20.y - lane(last, 1);
    const float z = query.unknown20.z - lane(last, 2);
    return sqrtf(x * x + y * y + z * z);
}

/* derived name: whether the segment meets something: its fraction at +0x30
 * between 0 and 1 and the object it holds with a value at +0x30 (0x41d749 to
 * 0x41d785, 0x41d89d to 0x41d8de; again at 0x41dba4 and 0x41dd11). That the
 * object is an Object01343880 is inferred from that place alone */
static inline bool isMet(const Member013455b0 &segment)
{
    if (segment.record20.unknown10 < 0.0f || segment.record20.unknown10 > 1.0f)
        return false;
    const Object01343880 *met =
        static_cast<const Object01343880 *>(segment.record20.unknown78.get());
    return met && met->unknown30 != 0;
}

/* derived name: a segment's line put in the list, with the point at its
 * fraction, its w the start's (0x41d73b to 0x41d885, 0x41dba4 to 0x41dcde) */
static inline void addLine(Array05943280<Record00422a30> &lines, const Member013455b0 &segment)
{
    const Float4A &from = segment.rotation0;
    const Float4A &to = segment.rotation10;
    lines.push(
        Record00422a30(from, to, isMet(segment),
                       Float4A((to.x - from.x) * segment.record20.unknown10 + from.x,
                               (to.y - from.y) * segment.record20.unknown10 + from.y,
                               (to.z - from.z) * segment.record20.unknown10 + from.z, from.w),
                       Float4(segment.record20.unknown0)));
}

/* derived name: the work of the states 2 and 3: the next names of names678
 * looked at, those the condor can reach added to names690. That it is a
 * function is inferred: the state is stored apart on the two ways behind it
 * (0x41d369, 0x41d9f3), as behind the call of the state 4 */
inline void Object016a9838::selectNext()
{
    if (unknown6c0 == 0)
        lists7a8.removeAll();
    const Condor0041c7c0 *condor = activeCondor();
    const unsigned end = unknown6c0 + names678.size() / unknown720 + 1;
    for (unsigned i = unknown6c0; i < names678.size() && i < end; ++i) {
        ++unknown6c0;
        const Name &name = names678.at(i);
        Object016b2b90 *area = findNamed<Object016b2b90>(name, D_5829b28);
        if (!area)
            continue;
        const Object016b85e0 *holder = recordNode(area);
        if (!holder)
            continue;
        if (area->flagsValue() & 0x38) {
            names690.add(name);
            continue;
        }
        Array01343a80<Object016b9108 *> edges;
        const unsigned count = FUN_00cb8240(D_57dabf8, &edges);
        int reached = 0;
        for (unsigned j = 0; j < count; ++j) {
            Object016b9108 *object = edges.at(j);
            const Object016ab0c8 *edge =
                object->isKindOf(D_57dabf8) ? static_cast<Object016ab0c8 *>(object) : 0;
            if (!edge->isOpen())
                continue;
            if (!edge->second() || !isTargetBelow(edge->second(), holder->name))
                continue;
            Object0134b370 query;
            Object0134b370::search(condor->mesh, &query, condor->searchStart(),
                                   edge->first()->unknown120);
            FUN_003e4090(&lists7a8, query.points());
            if (query.points().size() < 2)
                continue;
            if (distanceLeft(query) < unknown6f8) {
                Array01343a80<Vec4> ends;
                ends.resize(2);
                ends[0] = edge->first()->unknown120.vector();
                ends[1] = edge->second()->unknown120.vector();
                FUN_003e4090(&lists7a8, ends);
                reached = 1;
            }
        }
        if (!reached) {
            Object0134b370 query;
            Object0134b370::search(condor->mesh, &query, condor->searchStart(), holder->unknown120);
            FUN_003e4090(&lists7a8, query.points());
            if (const Object016aeab0 *edge =
                    static_cast<const Object016aeab0 *>(query.unknown100Value())) {
                if (edge->first() == holder->parent || edge->second() == holder->parent ||
                    (query.points().size() > 1 && distanceLeft(query) < unknown6f8))
                    reached = 1;
            }
        }
        if (reached)
            names690.add(name);
    }
}

/* derived name: the names between where the condor looks from and its level
 * direction put in names6a8: whether it is done. That it is a function is
 * inferred: the slot of `from` is another object's elsewhere (-0x150: 0x41ed0b,
 * 0x41d21c), and the state is stored apart on the two ways behind the call
 * (0x41ef3f, 0x41ef4f), where no local ends */
inline int Object016a9838::searchFrom(const Condor0041c7c0 &condor)
{
    const Float4A from = condor.lookPosition();
    const Float4A look = condor.lookDirection();
    return FUN_00420420(from, levelDirection(look), names6a8);
}

/* derived name: how far a point lies from the line through `start` along
 * `line`, -1 for one behind the start: the same instructions at both sites
 * (0x41dd91 to 0x41de69, 0x41eb7b to 0x41ec6c). The start is given by value:
 * its x is read ahead of the point's at both (0x41dd91, 0x41eb7b). The offset
 * from it is taken ahead of the line's lanes: the point's z is read before the
 * line's z (0x41ddaa and 0x41ddd7, 0x41ebb0 and 0x41ebd3) */
static inline float distanceToLine(const Float4A &line, Float4A start, const Float4A &point)
{
    const float x = point.x - start.x;
    const float y = point.y - start.y;
    const float z = point.z - start.z;
    const float along = x * line.x + y * line.y + z * line.z;
    if (along < 0.0f)
        return -1.0f;
    const float dx = point.x - along * line.x - start.x;
    const float dy = point.y - along * line.y - start.y;
    const float dz = point.z - along * line.z - start.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* derived names: FUN_0041c7c0 works on the state at +0x638: 0, 1 and 9 list
 * the areas of a name the point can use, nearest state first, then go to 2 */
// NONMATCHING: the whole text is written. Off: the end of the search object behind the second search
// (0x41d17f to 0x41d2ef), the address of an area kept in a register (0x41dd5e), the test of the
// record's name behind its stores (0x41e343); then registers and spills.
void Object016a9838::FUN_0041c7c0(const Float4A &point)
{
    switch (unknown638) {
    case 0:
    case 1:
    case 9: {
        clear();
        names790.removeAll();
        const GroupEntry0041c7c0 *entry = D_57c9390->groups->groups.find(D_57d3f50.index);
        if (entry && entry->group) {
            const Array05943280<GameObjectExt *> &records = *entry->group;
            if (const Condor0041c7c0 *condor = activeCondor()) {
                const float width = unknown734 == 2 ? unknown6ec : unknown6e4;
                unknown7c0 = width < unknown6f0 ? width : unknown6f0;
                unknown7c4 = width;
                for (unsigned i = 0; i < records.size(); ++i) {
                    const GameObjectExt *record = records.at(i);
                    if ((record->flags5c & 1) || !record->unknown30)
                        continue;
                    if (!record->node || !record->node->isKindOf(D_5829b28))
                        continue;
                    Object016b2b90 *area = static_cast<Object016b2b90 *>(record->node);
                    if (!(area->unknown24 & 1) || (area->flagsValue() & 1))
                        continue;
                    const Object016b85e0 *holder = recordNode(area);
                    if (!holder)
                        continue;
                    switch (unknown734) {
                    case 2:
                        if (!(area->flagsValue() & 0x24))
                            continue;
                        break;
                    case 3:
                        if (!(area->flagsValue() & 4))
                            continue;
                        break;
                    case 4:
                        if (!(area->flagsValue() & 8))
                            continue;
                        break;
                    case 5:
                        if (!(area->flagsValue() & 0x10))
                            continue;
                        break;
                    case 6:
                        if (!(area->flagsValue() & 0x40))
                            continue;
                        break;
                    }
                    const float x = area->unknown120.x - point.x;
                    const float y = area->unknown120.y - point.y;
                    const float z = area->unknown120.z - point.z;
                    const float squared = x * x + y * y + z * z;
                    const float distance = sqrtf(squared);
                    if (distance > unknownf0)
                        continue;
                    if ((area->flagsValue() & 2) && distance < area->scale.x)
                        continue;
                    if (area->satisfyingDistance() > 0.0f) {
                        const float dx = holder->unknown120.x - condor->position.x;
                        const float dy = holder->unknown120.y - condor->position.y;
                        const float dz = holder->unknown120.z - condor->position.z;
                        if (sqrtf(dx * dx + dy * dy + dz * dz) < area->satisfyingDistance())
                            continue;
                    }
                    const float inverse = squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / distance : 0.0f;
                    const float value = area->angleValue();
                    const float angle = value < 0.0f ? -value : value;
                    if (angle != 0.0f && angle < 360.0f) {
                        Float4A axis;
                        FUN_01343bb0(&axis, Float4A(D_57d3f30), area->unknown140.xyzw);
                        /* the lanes of the axis are read once (0x41e8a1 to 0x41e8b1) and used
                         * in its square (0x41e8b9) and in the cosine (0x41e917, 0x41e91b,
                         * 0x41e947) */
                        const float axisX = axis.x;
                        const float axisY = axis.y;
                        const float axisZ = axis.z;
                        const float axisSquared = axisX * axisX + axisY * axisY + axisZ * axisZ;
                        const float scale =
                            axisSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(axisSquared) : 0.0f;
                        const float cosine = -(x * inverse) * (axisX * scale) -
                                             (y * inverse) * (axisY * scale) -
                                             (z * inverse) * (axisZ * scale);
                        if (acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) *
                                57.29578f >
                            angle * 0.5f)
                            continue;
                    }
                    if (unknown734 != 0) {
                        /* the scale stands on x and z apart (0x41ea29, 0x41ea2d): the two
                         * functions of heading.cpp, in line by the link */
                        Float4 heading(area->unknown120.x - point.x, 0.0f,
                                       area->unknown120.z - point.z, 0.0f);
                        const float squaredXZ = lengthSquaredXZ(heading);
                        normalizeXZ(heading);
                        const Float4 forward(node28->localMatrix.rows[0].x, 0.0f,
                                             node28->localMatrix.rows[0].z, 0.0f);
                        const float degrees = degreesBetweenXYZ(forward, heading);
                        if (degrees > width * 0.5f)
                            continue;
                        if (degrees > unknown6f0 * 0.5f && sqrtf(squaredXZ) > unknown6f4)
                            continue;
                        names790.add(area->name);
                    } else {
                        names790.add(area->name);
                        const float radius = area->scale.x;
                        const Float4A line = FUN_00416810();
                        const float offLine = distanceToLine(line, position60, area->unknown120);
                        if (offLine < 0.0f || offLine > radius)
                            continue;
                    }
                    names678.add(area->name);
                }
            }
        }
        unknown638 = 2;
        break;
    }
    case 2:
    case 3:
        if (unknown734 == 2 || unknown734 == 3 || unknown734 == 6) {
            selectNext();
            if (unknown6c0 == names678.size()) {
                unknown6c0 = 0;
                unknown638 = 4;
            } else {
                unknown638 = 3;
            }
        } else {
            names690 = names678;
            unknown638 = 4;
        }
        break;
    case 4:
    case 5:
        if (FUN_00420420(position640, position650, names690))
            unknown638 = 6;
        else
            unknown638 = 5;
        break;
    case 6:
        if (flags294 & 0x40) {
            u64 last = 0xffffffffu;
            for (unsigned i = 0; i < entries.size(); ++i) {
                const unsigned count = entries.at(i).count;
                const Member013455b0 *segments = entries.at(i).entries;
                for (unsigned j = 0; j < count; ++j) {
                    const Member013455b0 &segment = segments[j];
                    const Name &name = names690.at(reinterpret_cast<u64>(segment.unknowna0));
                    if (!findNamed<Object016b2b90>(name, D_5829b28))
                        continue;
                    addLine(lines7e0, segment);
                    /* read once: compared, then kept over the calls to be the last
                     * (0x41d88a, 0x41d88d, 0x41d8ef) */
                    const u64 index = reinterpret_cast<u64>(segment.unknowna0);
                    if (last == index)
                        continue;
                    if (isMet(segment)) {
                        last = 0xffffffffu;
                        continue;
                    }
                    names6a8.add(name);
                    last = index;
                }
            }
        } else {
            names6a8 = names690;
        }
        /* and on: the base's 6 runs into the 7 (0x41d92b) */
    case 7: {
        const Condor0041c7c0 *condor = activeCondor();
        if (condor && (flags294 & 0x40)) {
            if (searchFrom(*condor))
                unknown638 = 8;
            else
                unknown638 = 7;
        } else {
            unknown638 = 8;
        }
        break;
    }
    case 8: {
        name670 = Name();
        records7c8.removeAll();
        if (const Condor0041c7c0 *condor = activeCondor()) {
            const Float4A position = condor->position;
            float best = 0.0f;
            u64 last = 0xffffffffu;
            for (unsigned i = 0; i < entries.size(); ++i) {
                const unsigned count = entries.at(i).count;
                const Member013455b0 *segments = entries.at(i).entries;
                for (unsigned j = 0; j < count; ++j) {
                    const Member013455b0 &segment = segments[j];
                    const Object016b2b90 *area = findNamed<Object016b2b90>(
                        names6a8.at(reinterpret_cast<u64>(segment.unknowna0)), D_5829b28);
                    if (!area)
                        continue;
                    addLine(lines7e0, segment);
                    /* as in the state 6 (0x41dcf8, 0x41dcfb, 0x41e423) */
                    const u64 index = reinterpret_cast<u64>(segment.unknowna0);
                    if (last == index)
                        continue;
                    if (isMet(segment)) {
                        last = 0xffffffffu;
                        continue;
                    }
                    const Float4A &target = area->unknown120;
                    float score;
                    /* the state is tested for 0 (0x41dd65), then for 2 (0x41de9f): the arm of the
                     * others is the first, as in the states 0, 1 and 9 */
                    if (unknown734 != 0) {
                        const float width = unknown734 == 2 ? unknown6ec : unknown6e4;
                        const float inner = unknown6fc < width ? unknown6fc : width - 0.1f;
                        /* the axis the point looks along, taken once: its node is read here
                         * (0x41deb9), ahead of the offset, and its two lanes behind the
                         * scale (0x41dfb9, 0x41dfbe) */
                        const Float4A &axis = node28->localMatrix.rows[0];
                        /* the three in the order x, y, z: the square of y is added to that of x,
                         * that of z behind them (0x41df14, 0x41df1c) */
                        Float4 heading(target.x - point.x, target.y - point.y, target.z - point.z,
                                       0.0f);
                        const float distance = sqrtf(heading.x * heading.x + heading.y * heading.y +
                                                     heading.z * heading.z);
                        const float nearness = (1.0f - distance / unknownf0) * unknown704;
                        /* as in the states 0, 1 and 9 (0x41dfb1, 0x41dfb5) */
                        normalizeXZ(heading);
                        const Float4 forward(axis.x, 0.0f, axis.z, 0.0f);
                        const float angle = degreesBetweenXYZ(forward, heading);
                        float turned = 1.0f;
                        if (angle >= inner * 0.5f)
                            turned = powf((inner * 0.5f - angle) / ((width - inner) * 0.5f) + 1.0f,
                                          unknown700);
                        const float facing = turned * unknown708;
                        const float rise = target.y - position.y;
                        const float run = target.z - position.z;
                        const float squared = rise * rise + run * run;
                        const float slope =
                            (squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f) * rise;
                        const float sum = facing + nearness; /* ahead of the weight, 0x41e10b */
                        /* taken once for the three pairs of weights: each of the three branches keeps
                         * the arm of +0x714 or +0x70c first (0x41e12d, 0x41e15e, 0x41e17e); that the
                         * one value stood in a local is INFERRED from the first of them */
                        const bool rising = slope >= 0.0f; /* derived name */
                        float weight = 0.5f;
                        /* the arm of 3 and 6 is the first: it follows the compares
                         * (0x41e125), that of 2 stands behind it (0x41e13a) */
                        if (unknown734 == 6 || unknown734 == 3) {
                            if (rising)
                                weight = unknown714;
                            else
                                weight = unknown718;
                        } else if (unknown734 == 2) {
                            if (-unknown71c > unknown6e8) {
                                if (rising)
                                    weight = unknown714;
                                else
                                    weight = unknown718;
                            } else {
                                if (rising)
                                    weight = unknown70c;
                                else
                                    weight = unknown710;
                            }
                        }
                        score = weight * sum;
                        records7c8.pushOwned(Named00415d50(area->name, distance, nearness, angle,
                                                           facing, weight, score));
                    } else {
                        const Float4A line = FUN_00416810();
                        const float distance = distanceToLine(line, position60, target);
                        score = 1.0f - distance / unknownf0;
                    }
                    if (score > best) {
                        position660 = target;
                        name670 = area->name;
                        unknown28c |= 4;
                        best = score;
                    }
                    last = index;
                }
            }
        }
        unknown638 = 9;
        break;
    }
    }
}
