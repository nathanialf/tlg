/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_direction.h"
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

/* derived names: the condor as this function reads it: its state at +0x48
 * and its position at +0x50 (0x41c91f, 0x41e77f) */
struct Condor0041c7c0 : Object016b9108 { /* derived name */
    u8 unknown24[0x24];
    int state;        /* +0x48 */
    Float4A position; /* +0x50 */
    u8 unknown60[0x10];
    Float4A axis70; /* +0x70 (0x41cd8a) */
    u8 unknown80[0x98];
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

/* derived name: the node of the record under the key D_57cb0d8 of the node
 * or of the nearest above it that has one, null for none. The node is tested
 * on every turn and its parent again behind the call (0x41cb80 and 0x41cba2,
 * 0x41e5eb and 0x41e629; the same at 0x2e3be0 in FUN_002e38f0 and in
 * FUN_004215c0) */
static inline Object016b85e0 *recordNode(Object016b85e0 *node)
{
    while (node) {
        if (GameObjectExt *record = FUN_002a45c0(node, &D_57cb0d8, 1))
            return record->node;
        if (!node->parent)
            break;
        node = node->parent;
    }
    return 0;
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
static inline bool isMet(const Record00415bb0 &segment)
{
    const float fraction = segment.unknown0[3].x;
    if (fraction < 0.0f || fraction > 1.0f)
        return false;
    const Object01343880 *met = static_cast<const Object01343880 *>(segment.held98.get());
    return met && met->unknown30 != 0;
}

/* derived name: a segment's line put in the list, with the point at its
 * fraction (0x41d73b to 0x41d885, 0x41dba4 to 0x41dcde) */
static inline void addLine(Array05943280<Record00422a30> &lines, const Record00415bb0 &segment)
{
    const Float4A &from = segment.unknown0[0];
    const Float4A &to = segment.unknown0[1];
    lines.push(Record00422a30(from, to, isMet(segment), (to - from) * segment.unknown0[3].x + from,
                              segment.unknown0[2]));
}

/* derived names: FUN_0041c7c0 works on the state at +0x638: 0, 1 and 9 list
 * the areas of a name the point can use, nearest state first, then go to 2 */
// NONMATCHING: a part. Written: the states 0, 1 and 9 (0x41c806, 0x41e4d4 to 0x41ecb8), 2 and 3
// (0x41c935), 4 and 5 (0x41d379) and 6 (0x41d41d, 0x41d5f2 to 0x41d92b). Not written: 7 (0x41d932),
// into which the base's 6 goes on (0x41d92b), and 8 (0x41d48b). Off in what is written: the array of
// the two ends keeps the null arm of its block's owner in the base (0x41cf35 to 0x41cf52; the open
// split of tlg_game_block.h); a line's last four floats are read as two halves (0x41d7be to
// 0x41d7cd); then registers and spills.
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
                        const float axisSquared =
                            axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
                        const float scale =
                            axisSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(axisSquared) : 0.0f;
                        const float cosine = -(x * inverse) * (axis.x * scale) -
                                             (y * inverse) * (axis.y * scale) -
                                             (z * inverse) * (axis.z * scale);
                        if (acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) *
                                57.29578f >
                            angle * 0.5f)
                            continue;
                    }
                    if (unknown734 != 0) {
                        Heading003cc240 heading;
                        heading.x = area->unknown120.x - point.x;
                        heading.z = area->unknown120.z - point.z;
                        const float length = heading.x * heading.x + heading.z * heading.z;
                        heading.normalize();
                        Heading003cc240 forward;
                        forward.x = node28->localMatrix.rows[0].x;
                        forward.z = node28->localMatrix.rows[0].z;
                        const float degrees = heading.degreesTo(forward);
                        if (degrees > width * 0.5f)
                            continue;
                        if (degrees > unknown6f0 * 0.5f && sqrtf(length) > unknown6f4)
                            continue;
                        names790.add(area->name);
                    } else {
                        names790.add(area->name);
                        const float radius = area->scale.x;
                        const Float4A line = FUN_00416810();
                        const float along = line.x * (area->unknown120.x - position60.x) +
                                            line.y * (area->unknown120.y - position60.y) +
                                            line.z * (area->unknown120.z - position60.z);
                        if (along < 0.0f)
                            continue;
                        const float dx = area->unknown120.x - along * line.x - position60.x;
                        const float dy = area->unknown120.y - along * line.y - position60.y;
                        const float dz = area->unknown120.z - along * line.z - position60.z;
                        if (sqrtf(dx * dx + dy * dy + dz * dz) > radius)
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
                bool reached = false;
                for (unsigned j = 0; j < count; ++j) {
                    Object016b9108 *object = edges.at(j);
                    const Object016ab0c8 *edge =
                        object->isKindOf(D_57dabf8) ? static_cast<Object016ab0c8 *>(object) : 0;
                    if (!edge->isOpen())
                        continue;
                    if (!edge->second() || !isTargetBelow(edge->second(), holder->name))
                        continue;
                    Object0134b370 query;
                    Object0134b370::search(condor->mesh, &query,
                                           condor->position - condor->axis70 * 0.1f,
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
                        reached = true;
                    }
                }
                if (!reached) {
                    Object0134b370 query;
                    Object0134b370::search(condor->mesh, &query,
                                           condor->position - condor->axis70 * 0.1f,
                                           holder->unknown120);
                    FUN_003e4090(&lists7a8, query.points());
                    if (const Object016aeab0 *edge =
                            static_cast<const Object016aeab0 *>(query.unknown100Value())) {
                        reached = edge->first() == holder->parent ||
                                  edge->second() == holder->parent ||
                                  (query.points().size() > 1 && distanceLeft(query) < unknown6f8);
                    }
                }
                if (reached)
                    names690.add(name);
            }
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
                const unsigned count = entries.at(i).count18;
                const Record00415bb0 *segments = entries.at(i).records;
                for (unsigned j = 0; j < count; ++j) {
                    const Record00415bb0 &segment = segments[j];
                    const Name &name = names690.at(segment.index);
                    if (!findNamed<Object016b2b90>(name, D_5829b28))
                        continue;
                    addLine(lines7e0, segment);
                    if (last == segment.index)
                        continue;
                    if (isMet(segment)) {
                        last = 0xffffffffu;
                        continue;
                    }
                    names6a8.add(name);
                    last = segment.index;
                }
            }
        } else {
            names6a8 = names690;
        }
        break;
    }
}
