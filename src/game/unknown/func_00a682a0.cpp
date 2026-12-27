/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <float.h>
#include "tlg_game_array.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_axes_data.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_log.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_hit0021d210.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_name.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_directionto.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_section0020c570.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_00a682a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5828c60(D_15cb5dd, false);
Name D_5828c64(D_15cb5e6, false);

/* the contact's record as it is made (FUN_00a734c0, the element of the array it extends; in line
 * in FUN_00208ba0, 0x20ac71 to 0x20ad6d, where the record made so is then put in an array by
 * FUN_01344560, 0x20b3d5: one class). It sets, in this order (FUN_00a734c0's stores, all before
 * the first read of this unit's VECTOR_W): the box's lowest and highest point (1e9, 1e9, 1e9, 1)
 * and (-1e9, -1e9, -1e9, 1) at +0x90 and +0xa0, zero at +0x80 and from +0x20 to +0x40, the colour
 * 0xff00ff00 at +0x40, 1 at +0x44 and -1 at +0xb0; then the four points at +0x0, +0x50, +0x10 and
 * +0x60 to VECTOR_W, lane by lane, then -1 and 0 at +0xb4 and +0xb8. +0x70 is not set */
Record01344560::Record01344560()
{
    unknown90 = Float4A(1e9f, 1e9f, 1e9f, 1.0f);
    unknowna0 = Float4A(-1e9f, -1e9f, -1e9f, 1.0f);
    unknown80 = Float4A::zero();
    unknown30 = unknown20 = Float4A::zero();
    color.color = 0xff00ff00;
    color.scale = 1.0f;
    unknownb0 = -1.0f;
    for (int i = 0; i < 2; ++i) {
        ends[i] = Float4A(VECTOR_W);
        ownEnds[i] = Float4A(VECTOR_W);
    }
    unknownb4 = -1;
    unknownb8 = 0;
}

/* FUN_00a734c0: default elements appended (the count raised by the number,
 * the block grown when it is too small, then each new element built) */
template void Array05943280<Record01344560>::addDefault(unsigned);

/* FUN_0020c570 stands here because it reads this file's own copies of the vector constants (VECTOR_W
 * at 0x20ca1c, VECTOR_EPSILON at 0x20cddf, VECTOR_ONE at 0x20cdeb, VECTOR_Z at 0x20cf57), which the
 * initializer fills */
extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern const Float4Data FLOAT4_ZERO;  /* derived name: float4_points.cpp */

/* derived name: the task of the job for one section (vtable 0x16a77b0, stored by FUN_0133dc50 with the
 * section behind it, 0x133dd8d) */
class Object016a77b0 : public JobTask00d680b0 /* derived name */
{
  public:
    Section0020c570 *section; /* +0x10 */
};

/* derived name: a direction through a matrix's first three rows, made level (y is 0: 0x20cedf,
 * 0x209c4a) and w 1 (0x20cec6), then of unit length over the vector constants (0x20cdcb to
 * 0x20ce2a in FUN_0020c570; 0x209afb to 0x209cb5 in nearestToContact(), which the link took into
 * FUN_00208ba0: two sites, and no address of its own). Both sites are this unit's, so it is this
 * unit's own. That it is a function is inferred from the two sites */
static inline Float4A levelBy(const Matrix01343ce0 &matrix, const Float4A &v) /* derived name */
{
    return normalized(
        Float4A(v.x * matrix.rows[0].x + v.y * matrix.rows[1].x + v.z * matrix.rows[2].x, 0.0f,
                v.x * matrix.rows[0].z + v.y * matrix.rows[1].z + v.z * matrix.rows[2].z, 1.0f));
}

/* derived name: a direction turned by a matrix's first three rows, w 1 (0xa67aac to 0xa67b0d and
 * 0xa67b9d to 0xa67c2c, both in FUN_00a67170). That it is a function is inferred from the two
 * sites */
static inline Float4A turnedBy(const Matrix01343ce0 &matrix, const Float4A &v) /* derived name */
{
    return Float4A(v.x * matrix.rows[0].x + v.y * matrix.rows[1].x + v.z * matrix.rows[2].x,
                   v.x * matrix.rows[0].y + v.y * matrix.rows[1].y + v.z * matrix.rows[2].y,
                   v.x * matrix.rows[0].z + v.y * matrix.rows[1].z + v.z * matrix.rows[2].z, 1.0f);
}

/* derived name: where a contact's level plane cuts the triangles, a record for each it cuts: the two
 * places on the triangle's edges, the triangle's level normal and the way along the cut, each in the
 * world and in the contact's own frame. A record is kept where one of its places, or the nearest
 * place between them, is within the contact's first float (0xa67cae to 0xa67cc0, 0xa67219 to
 * 0xa672ab). For each triangle the record's index, or -1, goes to `found` where there is one
 * (0xa67d55 to 0xa67dfd). It reads this file's own copies of the vector constants (VECTOR_W at
 * 0xa67353, VECTOR_ONE at 0xa678cc, VECTOR_EPSILON at 0xa67959), so it stands here. The last two
 * arguments are not read: nothing takes r8 or r9 ahead of their first writes (0xa674dd, 0xa674b3) */
// NONMATCHING: 3275 bytes for 3275, 644 of 656 instructions in the base's order: the contact's x is
// kept in a register over the walk there (0xa67401, 0xa67686) and read back from the frame here
void FUN_00a67170(Array01343a80<Record01344560> *contacts, Array01343a80<u32> *found,
                  const Array01343a80<Record00220c10> *triangles, const Record0020c3c0 *contact,
                  const void *, const void *) /* derived name */
{
    for (u32 i = 0; i < triangles->size(); ++i) {
        const Record00220c10 &triangle = triangles->at(i);
        Record01344560 record;
        /* the contact's place, then its up: row 3 is read ahead of row 1 (0xa673f7, 0xa673fc) */
        const Float4A middle(contact->frame.rows[3]);
        const Float4A up(contact->frame.rows[1]);
        /* the record's first two points, taken by their number (0xa676ee to 0xa67709), and whether
         * each is within reach (0xa67710, 0xa67793) */
        int isNear[2];
        u32 count = 0;
        for (u32 side = 0; side < 3; ++side) {
            const u32 next = (side + 1) % 3;
            const Vector01063ac0 &first = triangle.corners[side];
            const Vector01063ac0 &second = triangle.corners[next];
            /* both corners copied, then measured (0xa674af to 0xa674e6 ahead of 0xa674f5) */
            Float4A low(first.x, first.y, first.z, first.w);
            Float4A high(second.x, second.y, second.z, second.w);
            const Float4A toFirst(low.x - middle.x, low.y - middle.y, low.z - middle.z, 0.0f);
            const Float4A toSecond(high.x - middle.x, high.y - middle.y, high.z - middle.z, 0.0f);
            const float firstHeight = toFirst.x * up.x + toFirst.y * up.y + toFirst.z * up.z;
            const float secondHeight = toSecond.x * up.x + toSecond.y * up.y + toSecond.z * up.z;
            const float firstDistance =
                sqrtf(toFirst.x * toFirst.x + toFirst.y * toFirst.y + toFirst.z * toFirst.z);

            /* the two corners by their heights: the points themselves changed round where the
             * first is the higher (0xa67536 to 0xa6755f). The high one is asked first (0xa67566,
             * 0xa6756d) */
            float lowHeight = firstHeight;
            float highHeight = secondHeight;
            if (lowHeight > highHeight) {
                const Float4A higher = low;
                low = high;
                high = higher;
                highHeight = firstHeight;
                lowHeight = secondHeight;
            }

            if (highHeight != 0.0f && lowHeight == 0.0f) {
                /* the lower corner is in the plane. The distance asked is the side's first
                 * corner's, whichever is the lower one (0xa67731 to 0xa6774f: the first lanes of
                 * 0xa674f5, 0xa67505 and 0xa67515): it was measured ahead of the change */
                if (count < 2) {
                    isNear[count] = firstDistance <= contact->x;
                    record.ends[count] = low;
                }
                ++count;
            } else if (highHeight * lowHeight < 0.0f) {
                /* the side goes through the plane: both corners put on it, and the place between
                 * them by their heights (0xa675cb to 0xa67682) */
                if (count < 2) {
                    /* each corner's way back to the plane whole, then put to it (0xa675cb to
                     * 0xa675d5 ahead of 0xa675ea): along the up by the height negated, the up on
                     * the products' left */
                    const Float4A lowOff = up * -lowHeight;
                    Float4A lowFoot(low);
                    setPoint(lowFoot, low.x + lowOff.x, low.y + lowOff.y, low.z + lowOff.z);
                    const Float4A highOff = up * -highHeight;
                    Float4A highFoot;
                    setPoint(highFoot, high.x + highOff.x, high.y + highOff.y, high.z + highOff.z);
                    /* the low one's share of the two heights, the low size first (0xa67633, 0xa67638,
                     * 0xa6763d) */
                    const float lowSize = absolute(lowHeight);
                    const float highSize = absolute(highHeight);
                    const float part = lowSize / (lowSize + highSize);
                    const Float4A place(lerpPoint(lowFoot, highFoot, part));
                    /* the answer first, stored behind the place (0xa676d5 to 0xa67710) */
                    const int isPlaceNear = distanceBetween(place, middle) <= contact->x;
                    record.ends[count] = place;
                    isNear[count] = isPlaceNear;
                }
                ++count;
            }
        }

        int index = -1;
        if (count == 2) {
            /* both places in the contact's own frame, level (0xa678fe, 0xa67908) */
            record.ownEnds[0] = pointBy(contact->back, record.ends[0]);
            record.ownEnds[1] = pointBy(contact->back, record.ends[1]);
            record.ownEnds[0].y = 0.0f;
            record.ownEnds[1].y = 0.0f;

            /* the triangle's normal in the same frame, level like the two places (w 1, 0xa6794a),
             * then of unit length: its three lanes are put back behind the division (0xa67a5e,
             * 0xa67a6f, 0xa67a7e). x's square is added ahead of z's (0xa67971) */
            const Float4A plane(triangle.plane.x, triangle.plane.y, triangle.plane.z,
                                triangle.plane.w);
            record.unknown70 = turnedBy(contact->back, plane);
            record.unknown70.y = 0.0f;
            const Float4A level = normalized(record.unknown70);
            record.unknown70.x = level.x;
            record.unknown70.y = level.y;
            record.unknown70.z = level.z;
            record.unknown20 = turnedBy(contact->frame, record.unknown70);

            /* across the normal, turned toward the second place (0xa67b17 to 0xa67bbf). Its y is
             * the zero vector's, copied as a word: the turned y is chosen as one (0xa67b9b,
             * 0xa67bae, stored at 0xa67bb9) */
            Float4A along(FLOAT4_ZERO);
            along.x = -record.unknown70.z;
            along.z = record.unknown70.x;
            /* which side of the normal the way to the second place lies on, over the level alone:
             * z's product first, and no y is read ahead of the distance's (0xa67b17 to 0xa67b4f,
             * 0xa67c36) */
            const Float4A way = record.ownEnds[1] - record.ownEnds[0];
            if (way.z * record.unknown70.x - way.x * record.unknown70.z < 0.0f)
                along = Float4A(-along.x, -along.y, -along.z, along.w);
            record.unknown80 = along;
            /* the way along the cut in the world, held by its lanes to the reach test (read there
             * from registers and not from the record, 0xa67202 to 0xa6720c, 0xa6722e to 0xa67238) */
            const Float4A ahead = turnedBy(contact->frame, record.unknown80);
            record.unknown30 = ahead;

            record.unknownb0 = distanceBetween(record.ownEnds[0], record.ownEnds[1]);
            if (record.unknownb0 > 0.0f) {
                boxSecondSegment(record);
                record.unknownb4 = i;
                if (isNear[0] || isNear[1]) {
                    index = contacts->add(record);
                } else {
                    /* the contact's place, read again behind the calls (0xa671e7 to 0xa671f1) */
                    const Float4A place(contact->frame.rows[3]);
                    const Float4A offset = place - record.ends[0];
                    const float distance =
                        offset.x * ahead.x + offset.y * ahead.y + offset.z * ahead.z;
                    if (distance >= 0.0f && distance <= record.unknownb0 &&
                        distanceBetween(place, record.ends[0] + ahead * distance) <= contact->x)
                        index = contacts->add(record);
                }
            }
        }
        if (found)
            found->push(index);
    }
}

/* derived name: the record that joins one record's end to another's start (0xa6d8d0 to 0xa6d8f8), put
 * behind a path's records with -1 among its indices (0xa6de0f), where the two are apart (0xa6d983).
 * It goes along the level of the two records' middle normal, turned toward the start (0xa6db8d to
 * 0xa6dbbe); where that has no level the last record's own direction stands for it (0xa6db67,
 * 0xa6db71), and those two lanes are read whether or not they are used, so the records are references.
 * Its colour is the next one's, each of red, green and blue halved (0xa6dd3c to 0xa6dd6e). It reads
 * this file's own copies of the vector constants (0xa6da1e, 0xa6da34), so it stands here */
void FUN_00a6d870(Array01343a80<Record01344560> *records, Array01343a80<int> *indices,
                  const Record01344560 &next, const Record01344560 &last,
                  const Record0020c3c0 *contact) /* derived name */
{
    Record01344560 made;
    made.ownEnds[0] = last.ownEnds[1];
    made.ownEnds[1] = next.ownEnds[0];
    made.ends[0] = last.ends[1];
    made.ends[1] = next.ends[0];
    made.unknownb0 = distanceBetween(made.ownEnds[0], made.ownEnds[1]);
    if (made.unknownb0 == 0.0f)
        return;

    /* between the two normals, of unit length, then made level (0xa6d98d to 0xa6db12); the square of
     * 1e-5 is directionTo()'s (0x14d8798) */
    const Float4A middle = (last.unknown70 + next.unknown70) * 0.5f;
    const float lengthSquared = middle.x * middle.x + middle.y * middle.y + middle.z * middle.z;
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4A unit = middle * scale;
    Float4A normal = normalized(Float4A(unit.x, 0.0f, unit.z, unit.w));
    if (normal.x == 0.0f && normal.y == 0.0f && normal.z == 0.0f)
        normal = last.unknown80;

    /* across it, turned toward the second place, as FUN_00a67170 does (0xa6db5d to 0xa6dbca) */
    made.unknown80 = turnedToward(sideOf(normal), made.ownEnds[1] - made.ownEnds[0]);
    made.unknown30 = turnedBy(contact->frame, made.unknown80);
    made.unknown70 = Float4A(-made.unknown80.z, 0.0f, made.unknown80.x, 0.0f);
    made.unknown20 = turnedBy(contact->frame, made.unknown70);
    boxSecondSegment(made);

    const u8 red = next.color.channels[2] / 2;
    const u8 green = next.color.channels[1] / 2;
    const u8 blue = next.color.channels[0] / 2;
    made.color = Value0134a530(blue | green << 8 | red << 16 | next.color.channels[3] << 24, 1.0f);
    records->add(made);
    indices->push(-1);
}

/* leaf_00a6dff0.cpp. Its one call instruction here is 0x20bcb0, reached from two places, with nine
 * arguments. In registers: the job's three arrays by their
 * addresses (rdi, rsi, rdx: [rsp+0x258], [rsp+0x240], [rsp+0x228]), the index of a record of the
 * path (ecx), a place's address (r8: [rsp+0x560], 0x20ba8b, or [rsp+0x420], 0x20bc69) and the int
 * that FUN_00a6ce30 sets (r9d, 0x20ba6b, 0x20bc59). On the stack: the path's records (0x20ba9c,
 * 0x20bc95), the contact's copy (0x20ba97, 0x20bc90) and the task's +0x48 (4 bytes, 0x20ba93,
 * 0x20bc8c). Nothing is handed back (rax is not read behind it, 0x20bcb5) */
void FUN_00a6dff0(Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, int index, const Float4A *place,
                  int whole, Array01343a80<Record01344560> *path, const Record0020c3c0 *contact,
                  int unknown48); /* derived name */

/* derived name: the point of a record's second segment nearest to a point: its foot on the segment
 * with the start's w, or the nearer end whole. The record's fields are nearestOnSegment()'s
 * (tlg_game_record01344560.h), but no place along it is made, the ends' arm stands first
 * (0x20ae26 to 0x20ae39) and each arm writes the point itself (0x20aecd; 0x20aef5 to 0x20af10): it
 * is another function. Its two sites are nearestToContact()'s, 0x20ad8b and 0x20af17. That it is a
 * function is inferred from the two sites */
static inline void nearestOfSegment(const Record01344560 &record, const Float4A &point,
                                    Float4A &nearest) /* derived name */
{
    /* the lanes named, the direction's ahead of the start's (their addresses at 0x20add9 to
     * 0x20adfb): the start's w is not read here but in the foot's arm alone (0x20aee2, 0x20b032) */
    const float dirX = record.unknown80.x;
    const float dirY = record.unknown80.y;
    const float dirZ = record.unknown80.z;
    const float dx = point.x - record.ownEnds[0].x;
    const float dy = point.y - record.ownEnds[0].y;
    const float dz = point.z - record.ownEnds[0].z;
    const float along = dx * dirX + dy * dirY + dz * dirZ;
    if (along < 0.0f || along > record.unknownb0) {
        /* the end only where the start is farther (0x20aeab, 0x20aeaf) */
        if (sqrtf(dx * dx + dy * dy + dz * dz) > distanceBetween(point, record.ownEnds[1]))
            nearest = record.ownEnds[1];
        else
            nearest = record.ownEnds[0];
    } else {
        nearest = record.ownEnds[0] + record.unknown80 * along;
    }
}

/* One cell of a contact's grid shown, for a debug build: every cell, or the one of the number asked
 * for (0x20be00 to 0x20be08), a tenth wide: its corners and the first of them again (0x20be80 to
 * 0x20bf4f), less the contact's first float in x and z and through the contact's matrix (0x20bfb0
 * to 0x20c066), which are read ahead of the corners' walk (0x20be21 to 0x20be60, 0x20bf1e to
 * 0x20bf99). Nothing reads the points behind that. INFERRED: which draw took them. That it is a
 * function in line in nearestToContact() is read from its sums, the fourth row added first and x
 * last (0x20bff9 to 0x20c052) */
static void drawContactCell(const Record0020c3c0 *contact, const Cell0021f190 *held, u32 x, u32 z,
                            int cell, int shown) /* derived name */
{
    if (shown >= 0 && cell != shown)
        return;
    const float left = x * 0.1f;
    const float right = left + 0.1f;
    const float back = z * 0.1f;
    const float front = back + 0.1f;
    Float4A corners[5] = {
        Float4A(left, 0.0f, back, 1.0f),   Float4A(right, 0.0f, back, 1.0f),
        Float4A(right, 0.0f, front, 1.0f), Float4A(left, 0.0f, front, 1.0f),
        Float4A(left, 0.0f, back, 1.0f),
    };
    for (int k = 0; k < 5; ++k) {
        corners[k] = pointBy(contact->frame, Float4A(corners[k].x - contact->x, corners[k].y,
                                                     corners[k].z - contact->x, 1.0f));
    }
    /* INFERRED: shown behind the walk, not in it: the contact is read once ahead of the walk and the
     * fourth row added first (0x20bff9), which a call in the walk would not leave so */
    for (int k = 0; k < 5; ++k)
        debugDrawPoint(corners[k], k);
    /* INFERRED: what the cell holds is shown as well, where it holds something. x went to a place in
     * a table: its step is of 64 bits (0x20c06e) and its compare of 32 (0x20c071), where the row's
     * and the number's are of 32 (0x20c06c, 0x20c07d) */
    if (held)
        debugDrawObject(held);
}

/* The path made from the joined records (0x20ac34 to 0x20b4ff of FUN_00208ba0): each one that has a
 * triangle is put on its contact's own second segment and joined to the one before it, and the
 * first to the last where FUN_00a6ce30 set the int. nearestToContact() is its one caller and the
 * base holds no copy; the path's add() is a call there (0x20b3d5), as in FUN_00a72830, which is
 * handed its path too. The joined ones come as their array: a record's triangle is read again
 * behind the stores to the one made (0x20ac63, 0x20ad88, 0x20b2f9), while the array's count and
 * block are read once, ahead of the loop (0x20ac10, 0x20ac34) */
static void pathOfJoined(Array01343a80<Record01344560> *path, Array01343a80<int> *pathIndices,
                         const Array01343a80<Record01344560> *joined, int whole,
                         const Array01343a80<Record01344560> *contacts,
                         const Array01343a80<u32> *found,
                         const Record0020c3c0 *contact) /* derived name */
{
    const u32 joinedCount = joined->size();
    const Record01344560 *const joinedRecords = &joined->at(0);
    for (u32 i = 0; i < joinedCount; ++i) {
        /* the index as an int: sign-extended (0x20ac58) and kept so (0x20b4a8) */
        const int index = i;
        const Record01344560 &one = joinedRecords[index];
        if (one.unknownb4 < 0) /* no triangle (0x20ac63) */
            continue;

        /* a record made anew (0x20ac71 to 0x20ad6d): its second segment is that of the contact of
         * the same triangle, through the words found beside the contacts (0x20ad78 to 0x20ada8),
         * between the two places on it nearest to this one's ends (0x20ad8b to 0x20b068) */
        Record01344560 made;
        const Record01344560 &touched = contacts->at(found->at(one.unknownb4));
        nearestOfSegment(touched, one.ownEnds[0], made.ownEnds[0]);
        nearestOfSegment(touched, one.ownEnds[1], made.ownEnds[1]);

        /* its first segment is the second through the contact's matrix (0x20b06f to 0x20b286),
         * then its length (0x20b22f to 0x20b2a1) and what it keeps of the joined one (0x20b2aa to
         * 0x20b310) */
        made.ends[0] = pointBy(contact->frame, made.ownEnds[0]);
        made.ends[1] = pointBy(contact->frame, made.ownEnds[1]);
        made.unknownb0 = distanceBetween(made.ownEnds[1], made.ownEnds[0]);
        made.unknown70 = one.unknown70;
        made.unknown20 = one.unknown20;
        made.unknown80 = one.unknown80;
        made.unknown30 = one.unknown30;
        made.unknownb4 = one.unknownb4;

        boxSecondSegment(made); /* 0x20b2f1 to 0x20b37d */
        made.color = one.color; /* 0x20b388 */

        /* joined to the last one put in, where there is one (0x20b395 to 0x20b3ca), then put in
         * itself (0x20b3d5) with the index beside it (0x20b3da to 0x20b4a8) */
        if (path->size() != 0)
            FUN_00a6d870(path, pathIndices, made, path->at(path->size() - 1), contact);
        path->add(made);
        pathIndices->pushOwned(index);
    }

    /* and the first to the last (0x20b4ba to 0x20b4ff) */
    if (whole != 0 && path->size() != 0)
        FUN_00a6d870(path, pathIndices, path->at(0), path->at(path->size() - 1), contact);
}

/* derived name: what the job of one record of a section's contacts (FUN_00208ba0,
 * leaf_00208ba0.cpp) does behind its arrays, 0x209abf on. It stands in this unit because its body
 * reads this file's own copies of the vector constants (VECTOR_EPSILON at 0x209b05, VECTOR_ONE at
 * 0x209b0d and 0x209b25: 0x5828b40 and 0x5828b50), which the initializer fills; the link inlined
 * it in FUN_00208ba0, its one caller, and the base holds no copy (config/inlined.base.txt).
 * Written to its end (0x20c09b). What it is handed by
 * value the base reads ahead of 0x209abf, in this order: the task's +0x48 (0x209a09), its
 * triangles (0x209a0e), its mask (0x209a13), its +0x44 (0x209a18) and its triangle (0x209a1f);
 * the task's +0x68 by its pointer (0x209a2a), tested behind them (0x209a4a); the three arrays by
 * their addresses (0x20a102, 0x20a10a, 0x20a095). The words found beside the contacts
 * ([rsp+0x280]) are read at 0x20ad78, 0x20ada0 */
void nearestToContact(Array01343a80<Record01344560> *contacts, const Array01343a80<u32> *found,
                      const Record0020c3c0 *contact, Owner05943280 *heap, const void *unknown0,
                      Array01343a80<Record01344560> &records, Array01343a80<int> *words,
                      Array01343a80<Record013398d0> *results, int unknown48,
                      const Array01343a80<Record00220c10> *triangles, int groundMask,
                      float unknown44, int triangle, const Float4A &direction, const void *extra8,
                      const void *extra18, const void *extra20, const void *extra48,
                      const Extra016a7790 *extra) /* derived name */
{
    /* five words of the task's +0x68, whichever record it is for, in two arms on the one test of
     * its pointer (0x209a4a, 0x209a4d): where the task has one, loaded at 0x209a4f to 0x209a5c and
     * kept at 0x209a67 to 0x209a7c; where it has none, 0 for the last and -1 for the others
     * (0x209a8d to 0x209ab9). INFERRED: the order they are declared in, from the order of those
     * (+0x64, +0x60, +0x54, +0x50, +0x58) */
    int unknown58; /* kept in r15d for 0x20be00 */
    int unknown50;
    int unknown54;
    int unknown60;
    int unknown64;
    if (extra) {
        unknown50 = extra->unknown50;
        unknown54 = extra->unknown54;
        unknown58 = extra->unknown58;
        unknown60 = extra->unknown60;
        unknown64 = extra->unknown64;
    } else {
        unknown50 = -1;
        unknown54 = -1;
        unknown58 = -1;
        unknown60 = -1;
        unknown64 = 0;
    }

    /* one more than twenty for each unit of the contact's first float (0x209abf to 0x209af0: the
     * product made an unsigned number, 0x209aeb), with the contacts, the copy and the heap
     * (0x209af6). The answer (rax, stored at 0x209b15) goes to the calls behind (0x209f1c,
     * 0x20a0bf) with the count (r13d) */
    const u32 number = static_cast<u32>(contact->x * 20.0f) + 1;
    Cell0021f190 **const answer = FUN_00a68d00(number, contacts, contact, heap);

    /* the task's direction through the copy's second matrix, level and of unit length (0x209afb
     * to 0x209cb5) */
    const Float4A level = levelBy(contact->back, direction);

    /* the two ends: as far back along it as the contact's first float ([rsp+0x4c0], 0x209cb9 to
     * 0x209cec), then as far ahead ([rsp+0x4b0], 0x209cd7 to 0x209d12), w 1 each; no place yet,
     * the distance FLT_MAX ([rsp+0x4a8]) and the index -1 ([rsp+0x4ac]) */
    const Float4A behind(level.x * -contact->x, level.y * -contact->x, level.z * -contact->x, 1.0f);
    const Float4A ahead(level.x * contact->x, level.y * contact->x, level.z * contact->x, 1.0f);
    int index = -1;
    float distance = FLT_MAX;
    Float4A place;

    /* the record of the task's triangle among the contacts, where the task has one: the
     * triangle against -1 (0x209cb1, 0x209d1d), then the search (0x209d23 to 0x209d62) */
    const int record = triangle != -1 ? contactOfTriangle(*contacts, triangle) : -1;

    if (record >= 0) {
        /* where a record is of it: the place on that record's second segment nearest to this
         * unit's VECTOR_W (0x209d68 to 0x20a02f; 0x209d6e, 0x209d7c and 0x209d9c read 0x5828b30);
         * nearestOnSegment() is tlg_game_record01344560.h's. Its two answers are held here and
         * copied out behind it, as FUN_00a6cc50 does (0xa6ce05 to 0xa6ce1b): the base keeps the
         * place along the segment as a 32-bit integer to the join (0x209e7b, 0x209fc3, 0x209ff9)
         * and stores there, in this order, the place (0x209fff), the record as the index
         * (0x20a01d, [rsp+0x4ac]) and the place along where the distance stands (0x20a024,
         * [rsp+0x4a8]) */
        Float4A nearest;
        float along;
        nearestOnSegment(contacts->at(record), VECTOR_W.floats(), nearest, along);
        place = nearest;
        index = record;
        distance = along;
    } else if (level.x != 0.0f || level.y != 0.0f || level.z != 0.0f) {
        /* where none is and the level direction is not zero (0x209e99 to 0x209ead): the search
         * along the two ends, against the direction turned about with w 1 (0x209f24 to
         * 0x209f60), sixteen arguments (0x209f8d). The direction is made in the call: its place,
         * [rsp+0x480], is no other thing's, as a named one's would be */
        FUN_00a69120(&index, &distance, &place, behind, ahead,
                     Float4A(-level.x, -level.y, -level.z, 1.0f), 1, number, answer, 0, triangles,
                     contacts, contact, groundMask, unknown0, heap);
    }

    /* where a place is nearest (0x209fab, 0x209fad: the jump past the block goes to 0x20bd9a, the
     * grid's draw) */
    if (index >= 0) {
        /* the records' and the results' counts as they stand ahead of the call (0x20a04c, 0x20a08a):
         * the arrays are cut back to them below (0x20b7f2, 0x20b809), and FUN_00a6ad30 takes the
         * second (0x20a52a, 0x20a559) */
        const u32 recordsBefore = records.size();
        const u32 resultsBefore = results->size();

        /* the three arrays filled from the place found (0x20a036 to 0x20a11d, twenty-three
         * arguments): the task's +0x44 goes as whether it is not above zero (0x20a091, `setbe`
         * at 0x20a0ce) */
        FUN_00a698e0(&records, words, results, number, answer, 0, index, distance, &place, level.x,
                     level.z, triangles, contacts, contact, groundMask, !(unknown44 > 0.0f),
                     unknown48, 0, unknown0, unknown50, unknown54, unknown60, heap);

        /* where the task's +0x44 is above zero (0x20a122 to 0x20a133; else on to 0x20bd9a):
         * seven arrays made empty on the heap, in the base's order of making ([rsp+0x400] at
         * 0x20a1fb, 0x3e0 at 0x20a276, 0x3c0 at 0x20a2c2, 0x3a0 at 0x20a30e, 0x380 at 0x20a35a,
         * 0x360 at 0x20a3a6, 0x340 at 0x20a3f2), and a count of zero (0x20a4a7), all for
         * FUN_00a6ad30 to fill (0x20a5bf). Ahead of them two ints (-1 at [rsp+0x43c], 0 at
         * 0x438: FUN_00a6ce30 takes their addresses, 0x20abdc and 0x20abe4) and the place's
         * copy ([rsp+0x420], lane by lane, 0x20a1dd to 0x20a22c), read first at 0x20a62b. Ahead
         * of those the two arrays that the loop below fills ([rsp+0x460], 0x20a145; 0x440,
         * 0x20a194; read at 0x20b395 and 0x20b3da). That the ints and the copy are three locals
         * and not one record is inferred from the frame (the 8 bytes at 0x430 are not written) */
        if (unknown44 > 0.0f) {
            Array01343a80<Record01344560> pathRecords(heap);
            Array01343a80<int> pathIndices(heap);
            int nearLast = -1;
            int nearWhole = 0;
            Float4A nearPlace(place);
            /* a block: its end gives the seven arrays back (0x20b624 to 0x20b7ed, the last made
             * first) ahead of the next statement (0x20b7f2), while the two above live on to
             * 0x20bd0e and 0x20bd58; no branch of the base goes from its start past its end */
            {
                Array01343a80<Record01344560> firstRecords(heap);
                Array01343a80<Record01344560> secondRecords(heap);
                Array01343a80<Record01344560> thirdRecords(heap);
                Array01343a80<int> firstInts(heap);
                Array01343a80<int> secondInts(heap);
                Array01343a80<int> thirdInts(heap);
                Array01343a80<int> fourthInts(heap);
                int count = 0;
                FUN_00a6ad30(&firstRecords, &firstInts, &secondRecords, &secondInts, &thirdRecords,
                             &thirdInts, distance, unknown44, &fourthInts, &count, &records, words,
                             results, number, answer, resultsBefore, &place, triangles, contacts,
                             contact, groundMask, extra18, extra20, extra48, unknown50, unknown54,
                             unknown60, unknown64, heap);

                /* the first of the records filled whose word in the fourth array, found through
             * the second array's, is not negative and not under the sixth array's first word,
             * else the last of them (0x20a5c4 to 0x20a61e), and the place's copy put on that
             * record's second segment (0x20a62b to 0x20a7ea) with the place along it kept
             * ([rsp+0x210]): nearestOfOrder() is tlg_game_record01344560.h's. Inferred: that
             * the fourth and sixth arrays hold ints (the signed tests at 0x20a60d and
             * 0x20a613) */
                int first = -1;
                float along;
                nearestOfOrder(&along, &nearPlace, &first, &firstRecords.at(0), firstRecords.size(),
                               &firstInts.at(0), &secondInts.at(0), thirdInts.at(0));
                if (first >= 0) {
                    /* FUN_00a68d00 again over the records filled (0x20a7f1) */
                    Cell0021f190 **const nearAnswer =
                        FUN_00a68d00(number, &firstRecords, contact, heap);

                    /* room for two hundred records, two hundred words and two results on the heap
                 * (0x20a7f6 to 0x20a8dc, the block of 200 * 0xc0 bytes; 0x20a8c6 to 0x20a9a7,
                 * 200 * 4; 0x20a991 to 0x20aa93, 2 * 0x1c), as the job's own three */
                    Array01343a80<Record01344560> nearRecords(200, heap);
                    nearRecords.makeBlock();
                    Array01343a80<int> nearWords(200, heap);
                    nearWords.makeBlock();
                    Array01343a80<Record013398d0> nearResults(2, heap);
                    nearResults.makeBlock();

                    /* the three filled from the place on the segment (0x20aa6a to 0x20ab70), the
                 * same twenty-three arguments: the index found (0x20ab54), the place along for
                 * the distance (0x20aa7f), the copy for the place (0x20ab3f), the record's
                 * +0x70 turned about for the level direction (0x20aab9 to 0x20aae6), the
                 * records filled for the contacts (0x20ab2a), no flag and 0 and 1 for the two
                 * ints (0x20ab68, 0x20ab60, 0x20ab58), and the fifth 8-byte word of the task's
                 * +0x68 only where its fourth 4-byte word is 10 and the word is there
                 * (0x20aa72, 0x20aab2, 0x20aab6, 0x20aad4) */
                    FUN_00a698e0(&nearRecords, &nearWords, &nearResults, number, nearAnswer, 0,
                                 first, along, &nearPlace, -firstRecords.at(first).unknown70.x,
                                 -firstRecords.at(first).unknown70.z, triangles, &firstRecords,
                                 contact, groundMask, 0, 0, 1,
                                 extra20 && unknown64 == 10 ? extra20 : 0, unknown50, unknown54,
                                 unknown60, heap);

                    /* an empty array on the heap (0x20ab78 to 0x20abc4) for FUN_00a6ce30 to fill
                 * from the three, with the two ints (0x20ac0b) */
                    Array01343a80<Record01344560> joined(heap);
                    FUN_00a6ce30(&joined, &nearWhole, &nearLast, &nearRecords, &nearWords,
                                 &nearResults, 0, heap);

                    pathOfJoined(&pathRecords, &pathIndices, &joined, nearWhole, contacts, found,
                                 contact);

                    /* the second grid given back (0x20b504 to 0x20b517) */
                    FUN_00a6de40(nearAnswer, number, heap);
                }
            }

            /* what the calls above put behind the job's own is taken off again (0x20b7f2 to
             * 0x20b829): the words are as many as the records */
            if (records.size() > recordsBefore)
                records.removeLast(records.size() - recordsBefore);
            if (words->size() > recordsBefore)
                words->removeLast(words->size() - recordsBefore);
            if (results->size() > resultsBefore)
                results->removeLast(results->size() - resultsBefore);

            /* the count is read once and kept over the calls (ebx, 0x20b830, 0x20bb05) */
            const u32 pathCount = pathRecords.size();
            if (pathCount != 0) {
                /* a grid of the path's own records (0x20b83f to 0x20b85d) */
                Cell0021f190 **const pathAnswer = FUN_00a68d00(number, &pathRecords, contact, heap);

                /* the search from the place on the path towards the first place found, and as far
                 * past it as the contact's first float (0x20b862 to 0x20ba54), as the first search
                 * above. The place's lanes are read once, ahead of the call, and used again behind
                 * it (0x20bac4 to 0x20bad6): a copy, as the call takes the place's address */
                int hit = -1; /* set ahead of the direction (0x20b899) */
                float hitDistance;
                Float4A hitPlace;
                const Float4A start(nearPlace);
                const Float4A toward = directionTo(start, place);
                /* what the search is shown with, chosen ahead of the target (0x20b93e to 0x20b98b,
                 * the target's products from 0x20b96b) */
                const void *const shown = extra20 && unknown64 == 12 ? extra20 : 0;
                /* the target and the direction turned about are made in the call ([rsp+0x2c0] and
                 * [rsp+0x2b0], no other thing's) */
                FUN_00a69120(&hit, &hitDistance, &hitPlace, nearPlace, place + toward * contact->x,
                             Float4A(-toward.x, -toward.y, -toward.z, toward.w), 0, number,
                             pathAnswer, 0, triangles, &pathRecords, contact, groundMask, shown,
                             heap);
                if (hit >= 0) {
                    FUN_00a6dff0(&records, words, results, hit, &hitPlace, nearWhole, &pathRecords,
                                 contact, unknown48);
                } else {
                    /* where it meets none: the first record of the path whose index is not negative
                     * and not under the int FUN_00a6ce30 set, else the last (0x20baad to 0x20bb0c),
                     * and the place put on that record's second segment (0x20bb12 to 0x20bc9c).
                     * The int and the records' block are read ahead of the walk (0x20baad, 0x20bab4) */
                    const int last = nearLast;
                    const Record01344560 *const pathBlock = &pathRecords.at(0);
                    int step = -1;
                    for (u32 i = 0; i < pathCount; ++i) {
                        step = i;
                        const int joinedIndex = pathIndices.at(step);
                        if (joinedIndex >= 0 && joinedIndex >= last)
                            break;
                    }
                    if (step >= 0) {
                        Float4A nearest;
                        float stepAlong;
                        nearestOnSegment(pathBlock[step], start, nearest, stepAlong);
                        nearPlace = nearest;
                        FUN_00a6dff0(&records, words, results, step, &nearPlace, nearWhole,
                                     &pathRecords, contact, unknown48);
                    }
                }

                /* one of the records shown, for a debug build (0x20bcb5 to 0x20bcf4): the count
                 * asked, then the index's sign (0x20bcd1, 0x20bcd5), and an empty count left
                 * (0x20bcf0). INFERRED: which draw it was and what of the record it took */
                if (extra18 && unknown64 == 14 && records.size() != 0) {
                    for (u32 i = 0; i < records.size(); ++i) {
                        if (unknown54 < 0)
                            break;
                        if ((int)i == unknown54)
                            debugDrawPoint(records.at(i).ownEnds[0], i);
                    }
                }

                /* the third grid given back (0x20bcf6 to 0x20bd09) */
                FUN_00a6de40(pathAnswer, number, heap);
            }
        }
    }

    /* the first grid's cells shown, for a debug build: each cell, or the one the +0x58 word names
     * (0x20bd9a to 0x20c082) */
    if (extra8) {
        int row = 0; /* the row's first cell (0x20bdb2), a row on at its foot (0x20c07a) */
        for (u32 z = 0; z < number; ++z) {
            int cell = row; /* 0x20bdca, 0x20c06c */
            for (u32 x = 0; x < number; ++x) {
                drawContactCell(contact, answer[z * number + x], x, z, cell++, unknown58);
            }
            row += number;
        }
    }

    /* the first grid given back (0x20c088 to 0x20c09b) */
    FUN_00a6de40(answer, number, heap);
}

void FUN_00a6cc50(float *offset, Float4A *point, int *index, const Record01344560 *records,
                  u32 count, const int *order, const int *levels, int limit,
                  const void *shown); /* derived name: leaf_00a6cc50.cpp */

/* derived name: a path made of joined records moved along their +0x70 by a distance, each put through
 * the contact's matrix, boxed and joined to the one before it (0xa728c0 to 0xa72d4c); then the
 * results: the record of that path met from its first one (0xa72ded to 0xa7325e), what FUN_00a710f0
 * makes from it, and the point put on them (0xa73490). The words at [rbp+0x68] and [rbp+0x80] are read
 * nowhere. The path and the results are references: the base keeps the two walks over them
 * (0xa72db0, 0xa73440), as FUN_00a680d0 does over its own. None of the six arrays is asked for null.
 * Inferred: what its two draws for a debug build were (0xa72d99 to 0xa72db4, 0xa73427 to 0xa73444) */
void FUN_00a72830(Array01343a80<Record01344560> &records, Array01343a80<int> *indices,
                  Array01343a80<Record01344560> &path, Array01343a80<int> *pathIndices,
                  const int *whole, float *offset, float distance, Float4A *point, int *index,
                  const Array01343a80<Record01344560> *joined, int limit, u32 number,
                  const Array01343a80<Record00220c10> *triangles, const Record0020c3c0 *contact,
                  int groundMask, int unknown50, const void *unknown58, const void *unknown60,
                  const void *unknown68, const void *unknown70, const void *unknown78,
                  const void *unknown80, int unknown88, int unknown90,
                  Owner05943280 *heap) /* derived name */
{
    path.removeAll();
    pathIndices->removeAll();
    const int closed = *whole; /* read once, ahead of the loop (0xa7289b) */
    for (int i = 0; i < (int)joined->size(); ++i) {
        const Record01344560 &one = joined->at(i);
        Record01344560 made;
        const Float4A moved = one.unknown70 * distance; /* made once for both ends (0xa7299a) */
        made.ownEnds[0] = one.ownEnds[0] + moved;
        made.ownEnds[1] = one.ownEnds[1] + moved;
        made.ends[0] = pointBy(contact->frame, made.ownEnds[0]);
        made.ends[1] = pointBy(contact->frame, made.ownEnds[1]);
        made.unknownb0 = one.unknownb0;
        made.unknown70 = one.unknown70;
        made.unknown20 = one.unknown20;
        made.unknown80 = one.unknown80;
        made.unknown30 = one.unknown30;
        made.unknownb4 = one.unknownb4;
        boxSecondSegment(made);
        if (path.size() != 0)
            FUN_00a6d870(&path, pathIndices, made, path.at(path.size() - 1), contact);
        path.add(made);
        pathIndices->push(i); /* grown with no question of the header's tag (0xa72cca) */
    }
    /* the first joined to the last (0xa72d56 to 0xa72d87) */
    if (closed != 0 && path.size() != 0)
        FUN_00a6d870(&path, pathIndices, path.at(0), path.at(path.size() - 1), contact);

    /* one of the path's records shown, for a debug build (0xa72d99 to 0xa72db4): the count asked,
     * then the index's sign (0xa72da1, 0xa72da5), as FUN_00a680d0 does for its links */
    if (unknown58 && path.size() != 0) {
        for (u32 i = 0; i < path.size(); ++i) {
            if (unknown88 < 0)
                break;
            if ((int)i == unknown88)
                debugDrawPoint(path.at(i).ownEnds[0], i);
        }
    }

    records.removeAll();
    if (path.size() == 0)
        return;

    /* the path's own grid, and the search from its first record's start (0xa72dda to 0xa73041) */
    Cell0021f190 **const answer = FUN_00a68d00(number, &path, contact, heap);
    Record01344560 nearest(path.at(0));
    int hit = -1;
    float hitDistance;
    Float4A hitPlace;
    /* the first end is made in the call: its slot lies behind the three answers' (0xa7302a) */
    FUN_00a69120(&hit, &hitDistance, &hitPlace, nearest.ownEnds[0] + nearest.unknown70 * distance,
                 nearest.ownEnds[0], nearest.unknown70, 0, number, answer, 0, triangles, &path,
                 contact, groundMask, unknown70, heap);
    int met; /* the answer read once (0xa73046), the first record where nothing is met (0xa73271) */
    float along;
    if (hit >= 0) {
        met = hit;
        nearest = path.at(met);
        nearest.ownEnds[0] = hitPlace;
        along = hitDistance;
        nearest.ends[0] = pointBy(contact->frame, nearest.ownEnds[0]);
        boxSecondSegment(nearest);
    } else {
        met = 0;
        along = -0.5f;
    }
    nearest.unknownb8 = unknown50;

    /* the first of the results, its index kept for the call behind it (0xa732a0, 0xa733e7) */
    const int added = records.add(nearest);
    indices->removeAll();
    indices->push(met);
    float length = nearest.unknownb0;
    int resultsClosed = 0;                           /* not read behind the call */
    const Value0134a530 colour(0xff00ff00, 1.0f);    /* one word of 8 (0xa73305) */
    const Value0134a530 endColour(0xff006400, 1.0f); /* the same (0xa73318) */
    const Float4A down(0.0f, -1.0f, 0.0f, 1.0f);
    FUN_00a710f0(&records, indices, &length, &resultsClosed, number, answer, along, 0, added, met,
                 0, colour, endColour, down, triangles, &path, contact, groundMask, unknown50, 0, 0,
                 unknown70, unknown88, unknown90, heap);

    /* one of the results shown, for a debug build (0xa73427 to 0xa73444), asked in the same order
     * (0xa73432, 0xa73436) */
    if (unknown60 && records.size() != 0) {
        for (u32 i = 0; i < records.size(); ++i) {
            if (unknown88 < 0)
                break;
            if ((int)i == unknown88)
                debugDrawPoint(records.at(i).ownEnds[0], i);
        }
    }
    FUN_00a6de40(answer, number, heap);
    FUN_00a6cc50(offset, point, index, &records.at(0), records.size(), &indices->at(0),
                 &pathIndices->at(0), limit, unknown78);
}

/* derived name: the angle in degrees between two directions of unit length, the cosine held to
 * -1 to 1 (0x20cf57 to 0x20cfc4). That it is a function is inferred */
static inline float degreesBetween(const Float4A &a, const Float4A &b)
{
    const float cosine = a.x * b.x + a.y * b.y + a.z * b.z;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
}

/* derived name: the function of the jobs FUN_0133dc50 makes (0x133dd3e): the rigid bodies the section
 * touches, each once, the grid filled from the mesh and from them, then the contacts and the place
 * on one of them that is nearest to the section */
// NONMATCHING: what the walk over the grid (0x20c90c to 0x20c988) draws is inferred; the second question of
// the kind holds its answer the other way round (0x20c698, 0x20c6a7)
void FUN_0020c570(Object016a77b0 *task) /* derived name */
{
    Section0020c570 *section = task->section;
    /* both read once, ahead of the search, and kept over it (0x20c5cb, 0x20c98a) */
    const void *unknown10 = section->unknownb0 ? section->unknownb0->unknown10 : 0;
    const void *unknown48 = section->unknownb0 ? section->unknownb0->unknown48 : 0;

    HeapArray0029ce80<Object01343880 *> bodies(D_57c9f50.get());
    const u32 number = section->touched.size();
    for (u32 i = 0; i < number; ++i) {
        Object01343880 *component = section->touched.at(i);
        const int type = static_cast<const VolumeExt *>(component)->PhysicsShape.get()->shapeType;
        if (type != 5 && type != 6)
            continue;
        if (!component->isKindOf(D_5946a58))
            continue;
        /* its kind is asked again, and null put in where it is another (0x20c690 to 0x20c6a8) */
        bodies.addUnique(component->isKindOf(D_5946a58) ? component : 0);
    }

    section->grid.clear();
    HeapArray0029ce80<Record01368c90> noMeshFilter(D_57c9f50.get());
    HeapArray0029ce80<Record0021e920> noBodyFilter(D_57c9f50.get());
    section->grid.FUN_0021e410(section->source,
                               section->filtered ? &section->meshFilter : &noMeshFilter,
                               section->unknowna8);
    section->grid.FUN_0021e920(&bodies, section->mask,
                               section->filtered ? &section->bodyFilter : &noBodyFilter,
                               &section->box, section->unknowna8);
    section->grid.drawCells(section->unknowna0);

    section->contacts.removeAll();
    FUN_00a67170(&section->contacts, 0, &section->grid.found(), &section->contact, unknown10,
                 unknown48);

    const u32 contactCount = section->contacts.size();
    if (contactCount == 0) /* asked ahead of all that follows (0x20c9d7) */
        return;
    /* both read once (0x20c9df, 0x20c9e4), where the position is read again for each contact */
    const int triangleMask = section->triangleMask;
    const float angle = section->angle;
    float nearest = FLT_MAX;
    Float4A nearestPlace(VECTOR_W); /* 0x5828b30, filled with (0, 0, 0, 1) at 0xa6831d */
    int index = -1;
    for (u32 i = 0; i < contactCount; ++i) {
        const Record01344560 &contact = section->contacts.at(i);
        const Record00220c10 *triangle =
            contact.unknownb4 >= 0 ? &section->grid.found().at(contact.unknownb4) : 0;
        if (triangle && !(triangle->mark.mask & triangleMask))
            continue;
        /* the nearest place on the contact's segment and how far it is, both through references
         * (tlg_game_contactnearest0020c570.h) */
        Float4A place;
        float distance;
        nearestOnContact(contact, section->position, place, distance);
        if (angle >= 0.0f) {
            /* only a place within the angle of the section's own ahead, both taken level */
            Vector01063ac0 toward(place.x - section->position.x, place.y - section->position.y,
                                  place.z - section->position.z, 1.0f);
            toward.normalize();
            if (toward.x != 0.0f || toward.y != 0.0f || toward.z != 0.0f) {
                /* levelBy() (this unit's own, above) takes the lanes as the
                 * record's own vector class: this unit's direction is of the other one */
                const Float4A level =
                    levelBy(section->contact.back, Float4A(toward.x, toward.y, toward.z, toward.w));
                if (level.x != 0.0f || level.y != 0.0f || level.z != 0.0f) {
                    if (fabsf(degreesBetween(level, VECTOR_Z.floats())) > angle)
                        continue;
                }
            }
        }
        if (nearest > distance) {
            index = i;
            nearestPlace = place;
            nearest = distance;
        }
    }

    if (index >= 0) {
        /* worked out ahead of what is stored (0x20d097 to 0x20d11c), itself stored last (0x20d14a) */
        const float distance = distanceBetween(nearestPlace, section->position);
        section->met = 1;
        section->place = nearestPlace;
        const Record01344560 &contact = section->contacts.at(index);
        section->unknown1f0 = contact.unknown20;
        section->distance = distance;
        section->triangle = contact.unknownb4;
        const Record00220c10 &found = section->grid.found().at(contact.unknownb4);
        FUN_0021d210(found.corners, &section->hit, found.unknown40,
                     static_cast<Object016b9108 *>(found.unknown48), found.unknown50,
                     found.mark.index, &nearestPlace);
    }
}

/* The way along the contacts followed both ways from a place on one of them, a result for each: the
 * contact's own record is made twice, from the place to each of its ends, the two in the order the
 * level direction gives (0xa69f1d to 0xa69f47); one with no length is made again from the contact
 * met beside the place (0xa6a320 to 0xa6a673). Each goes to the records and FUN_00a710f0 follows on
 * from it. A way that closes is put in again and again till it is as long as the contact's first
 * float or has 200 records (0xa6a989 to 0xa6aafc). Where a way that closed has no record this does
 * not end (0xa6ad20). It stands in this file: the record's constructor was in line, its lanes still
 * apart, when the unit was compiled (the second box in three stores, four lanes and one, 0xa69a9c
 * to 0xa69ab6), and VECTOR_W is this file's copy (0xa69988) */
// NONMATCHING: 5192 bytes for 5192, 922 of 959 instructions equal with their registers and 949 with them masked: the
// place of the sixth argument's store (0xa69932), two registers of the first walk (0xa6996a, 0xa69bca) and the lanes
// taken with them (0xa69cd6 to 0xa69d9e)
void FUN_00a698e0(Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 number, void *unknown4,
                  const Array01343a80<int> *unknown5, int index, float distance, Float4A *place,
                  float levelX, float levelZ, const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, int unknown15, int unknown48, int unknown17,
                  const void *unknown18, int unknown50, int unknown54, int unknown60,
                  const Owner05943280 *heap) /* derived name */
{
    const Record01344560 &from = contacts->at(index);
    const Float4A point = pointBy(contact->frame, *place);
    /* the record's two ends in the world and in the contact's frame, taken by the way's number */
    const Vector013685a0 *const ends = from.ends;
    const Vector013685a0 *const ownEnds = from.ownEnds;
    Record01344560 made[2];
    /* for each way: the contact it is on, which of its ends is behind, and the place along it */
    int ids[2];
    int sides[2];
    float alongs[2];
    for (u32 i = 0; i < 2; ++i) {
        Record01344560 &one = made[i];
        one.ends[0] = point;
        one.ends[1] = ends[i];
        one.ownEnds[0] = *place;
        one.ownEnds[1] = ownEnds[i];
        one.unknown70 = from.unknown70;
        one.unknown20 = from.unknown20;
        one.unknown80 = i != 0 ? Float4A(from.unknown80) : -from.unknown80;
        one.unknown30 = i != 0 ? Float4A(from.unknown30) : -from.unknown30;
        one.unknownb0 = distanceBetween(one.ownEnds[0], one.ownEnds[1]);
        boxSecondSegment(one);
        one.unknownb4 = from.unknownb4;
        /* made ahead of the ids' place (the walk's counters, 0xa69eec ahead of 0xa69ef0) */
        const int behind = 1 - i;
        ids[i] = index;
        sides[i] = behind;
        alongs[i] = distance;
    }
    if (levelZ * from.unknown80.x - levelX * from.unknown80.z < 0.0f) {
        std::swap(made[0], made[1]);
        std::swap(ids[0], ids[1]);
        std::swap(sides[0], sides[1]);
        std::swap(alongs[0], alongs[1]);
    }

    for (u32 i = 0; i < 2; ++i) {
        Record01344560 &one = made[i];
        if (one.unknownb0 == 0.0f) {
            Found00a6f1b0 found;
            found.index = -1;
            /* up or down, as below (0xa6a346 to 0xa6a3a8) */
            const Float4A direction(0.0f, i == 0 ? -1.0f : 1.0f, 0.0f, 1.0f);
            FUN_00a6f1b0(&found, ids[i], sides[i], alongs[i], number, unknown4, unknown5, 0,
                         direction, triangles, contacts, contact, groundMask, 0, 0, heap);
            if (found.index >= 0) {
                const Record01344560 &next = contacts->at(found.index);
                one.ends[0] = found.places[1];
                one.ends[1] = next.ends[found.side];
                one.ownEnds[0] = found.ownPlaces[1];
                one.ownEnds[1] = next.ownEnds[found.side];
                one.unknown70 = next.unknown70;
                one.unknown20 = next.unknown20;
                one.unknown80 = towards(next.unknown80, found.side != 0);
                one.unknown30 = towards(next.unknown30, found.side != 0);
                one.unknownb0 = found.length;
                boxSecondSegment(one);
                one.unknownb4 = next.unknownb4;
                ids[i] = found.index;
                sides[i] = (found.side + 1) % 2;
                alongs[i] = found.ratios[1];
            }
        }
    }

    const bool drawnOut = unknown15 && unknown48;
    for (u32 i = 0; i < 2; ++i) {
        const Value0134a530 colour(i == 0 ? 0xff00ffff : 0xffffff00, 1.0f);
        const Value0134a530 darkColour(i == 0 ? 0xff008b8b : 0xff808000, 1.0f);
        made[i].color = from.unknownb4 >= 0 ? colour : darkColour;
        const u32 first = records->add(made[i]);
        words->push(ids[i]);
        float length = made[i].unknownb0;
        int closed = 0;
        /* up or down: the y lane (0xa6a847, 0xa6a8bf, 0xa6a8c9) */
        const Float4A direction(0.0f, i == 0 ? -1.0f : 1.0f, 0.0f, 1.0f);
        FUN_00a710f0(records, words, &length, &closed, number, unknown4, alongs[i], unknown5, first,
                     ids[i], sides[i], colour, darkColour, direction, triangles, contacts, contact,
                     groundMask, 0, unknown15, unknown17,
                     unknown50 < 0 || i == static_cast<u32>(unknown50) ? unknown18 : 0, unknown54,
                     unknown60, heap);

        if (unknown15 && closed && length < contact->x) {
            const u32 last = records->size() - 1;
            bool full = false;
            while (!full) {
                for (u32 j = first; j <= last; ++j) {
                    if (length >= contact->x || records->size() - first >= 200) {
                        full = true;
                        break;
                    }
                    /* the record is read once more behind its copy's making, in the block it stood
                     * in before that (0xa6a9fc, 0xa6aae0) */
                    const Record01344560 &one = records->at(j);
                    const int id = words->at(j);
                    records->add(one);
                    words->push(id);
                    length += one.unknownb0;
                }
            }
        }

        Record013398d0 result;
        result.unknown0 = 1;
        result.unknown4 = first;
        /* the length as it was followed: read as a word ahead of the drawing out (0xa6ab10, 0xa6acd4) */
        result.unknownc = length;
        /* the last record drawn out to the contact's length (0xa6ab33 to 0xa6abe1) */
        if (drawnOut) {
            /* taken ahead of the contact's length (0xa6ab37, 0xa6ab3a) */
            Record01344560 &last = records->at(records->size() - 1);
            /* read once and kept as the new length (0xa6ab3d, 0xa6abe1) */
            const float whole = contact->x;
            const float rest = whole - length;
            last.ends[1] = last.ends[1] + last.unknown30 * rest;
            last.ownEnds[1] = last.ownEnds[1] + last.unknown80 * rest;
            last.unknownb0 += rest;
            length = whole;
        }

        result.unknown8 = records->size() - first;
        result.unknown10 = length;
        result.unknown14 = result.unknown8 == 200; /* 0xa6abff to 0xa6ac09 */
        result.unknown18 = closed;
        results->push(result);
    }
}

void reportMisses00a69120(const void *log, bool isNoneMet, const Array01343a80<int> &near,
                          const Array01343a80<Record01344560> *contacts, const Float4A &first,
                          const Float4A &second) /* derived name */
{
    if (!isNoneMet)
        return;
    for (u32 i = 0; i < near.size(); ++i) {
        const Record01344560 &record = contacts->at(near.at(i));
        Float4A places[2];
        float ratios[2];
        if (!FUN_00a68460(places, ratios, first, second, record.ownEnds[0], record.ownEnds[1]))
            FUN_00c831d0(log, "intersect ratio = r(%f) s(%f)\n", ratios[0], ratios[1]);
    }
}
