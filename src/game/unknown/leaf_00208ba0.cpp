/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <float.h>

#include "tlg_game_pointthrough.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00207b30.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7088.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_renderable008f3650.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_section0020c570.h"
#include "tlg_game_section013398d0.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_game_unitdirection.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* the heaps of the mesh sections (tlg_game_heaps057c9f40.h) are this file's own: its static
 * initialiser (FUN_00208600, 0x208600, not equal yet) makes the vectors' nineteen statics
 * (0x208640 to 0x208752: VECTOR_Y at 0x57c9f30, VECTOR_W at 0x57c9f10, VECTOR_X at 0x57ca040 and
 * VECTOR_Z at 0x57ca050 among them), clears these four and registers their destructor (0x1346b00,
 * read at 0x208627: 0x208635 and 0x20875a, 0x20876c, 0x208789, 0x2087a6), in this order. Four
 * arrays follow there (0x2087bc, 0x208812, 0x208865, 0x2088bb: 0x57c9f58, 0x57c9f70, 0x57c9f88,
 * 0x57c9fa0), each registered with 0x134f620: all four are defined here, in that order */
AtomicRef0045c470<Object016b8c00> D_57c9f40; /* derived name */
AtomicRef0045c470<Object016b8c00> D_57c9f20; /* derived name */
AtomicRef0045c470<Object016b8c00> D_57c9f48; /* derived name */
AtomicRef0045c470<Object016b8c00> D_57c9f50; /* derived name */

Array01343a80<Ref00503fb0<Object016b8bb0>> D_57c9f58;  /* derived name */
Array01343a80<Ref00503fb0<Section013398d0>> D_57c9f70; /* derived name */
Array01343a80<Ref00503fb0<Object00207b30>> D_57c9f88;  /* derived name */
Array01343a80<Ref00503fb0<Section0020c570>> D_57c9fa0; /* derived name */

/* the box of an area: a record's square and its thickness (leaf_00a67e40.cpp) */
void FUN_00a67e40(Box00a67e40 *box, const Record0020c3c0 *area); /* derived name */

/* derived name: the section made ready and entered in the list of its kind. Its contact is made of its
 * place, its rotation and its two sizes, and the contact's box is what its source is asked for; the
 * bodies the box touches are asked of the physics, but where the section says not to (+0x48). The
 * place found last is forgotten and what the section keeps is put on the heap of the sections that
 * look for the nearest place. Called with FUN_002075e0's work, for the other kind of section */
// NONMATCHING: 1,930 of 1,930 bytes, 388 of 413 instructions; registers alone: the copy of the section kept
// over the calls is in r13 (0x2080b4, 0x2083b0), in r15 in ours, and the bodies array, the released
// counter and the lock's two addresses take others with it (0x207fd9 to 0x208144, 0x2083bb to 0x20840d)
void FUN_00207e70(Section0020c570 *section)
{
    section->contact =
        Record0020c3c0(section->position, section->rotation, section->halfSize, section->thickness);
    /* the section's own box: its address is formed once, ahead of the call (0x207ee2) */
    Box013398d0 &bounds = section->box;
    Box00a67e40 box;
    FUN_00a67e40(&box, &section->contact);
    bounds.low = box.minimum;
    bounds.high = box.maximum;
    FUN_01343a80(section->source);
    section->source->boxes.push(bounds);
    if (section->source->boxes.size()) {
        section->source->elements = section->elements;
        FUN_00c20dc0(&D_57c9390->currentView()->holder31e30, section->source);
    }
    section->touched.removeAll();
    if (!section->unknown48) {
        const Object016c7088 command(bounds, section->mask, &section->touched);
        D_5938c40->queue->push(&command, 1);
    }
    /* no place found yet: each constant is read again for its own member, behind the stores ahead
     * of it (0x20818f, 0x2081bd, 0x2081f7, 0x20822d, 0x20825b, 0x208289, 0x2082d5); the range of the
     * hit is left alone */
    Nearest0020c570 &nearest = section->nearest;
    nearest.met = 0;
    nearest.distance = FLT_MAX;
    nearest.place = VECTOR_W;
    nearest.unknown20 = VECTOR_Y;
    nearest.triangle = -1;
    nearest.unknown34 = 0;
    nearest.unknown40 = VECTOR_W;
    nearest.hit.component = 0;
    nearest.hit.component8 = 0;
    nearest.hit.point = VECTOR_W;
    nearest.hit.unknown30 = VECTOR_W;
    nearest.hit.unknown40 = VECTOR_W;
    nearest.hit.unknown50 = -1;
    nearest.hit.unknown54 = 0.0f;
    nearest.hit.unknown58 = 0.0f;
    nearest.hit.unknown60 = VECTOR_W;
    section->grid.setHeap(D_57c9f50.get());
    section->contacts.setHeap(D_57c9f50.get());

    D_57c9fa0.lock.lock();
    D_57c9fa0.pushOwned(Ref00503fb0<Section0020c570>(section));
    D_57c9fa0.lock.unlock();
}

/* the triangles met by the section's own shape, a record each; not written. The second argument
 * is an array of 4-byte words made here beside the records' (0x208d90 to 0x208e49; the callee
 * reads its block, count, capacity and owner, 0xa67d5e to 0xa67df9) and the fourth is the task's
 * contact (0x208e71) or the copy made of it here (0x2097b0): the callee reads floats through it up
 * to +0x80 (0xa671e7 to 0xa672a3), past a matrix's 0x40 bytes, so it is the record.
 * func_00a682a0.cpp still declares the second as a pointer to anything and the fourth as a matrix
 * (its call at 0x20c9c4 hands over its section's +0xc0 and a null second): that unit's text is
 * not brought to this declaration yet */
void FUN_00a67170(Array01343a80<Record01344560> *contacts, Array01343a80<u32> *found,
                  const Array01343a80<Record00220c10> *triangles, const Record0020c3c0 *place,
                  const void *unknown4, const void *unknown5); /* derived name */

/* derived name: the way from one point to another, the first one's last lane kept: the first one's
 * three lanes are read ahead of the differences (0x2090a3, 0x2090e2 and 0x2090eb ahead of 0x2090f4),
 * as FUN_0021d210's own does (0x21d233, 0x21d23d, 0x21d24b) */
static inline Float4A wayFrom(const Float4A &from, const Float4A &to)
{
    const float x = from.x;
    const float y = from.y;
    const float z = from.z;
    return Float4A(to.x - x, to.y - y, to.z - z, from.w);
}

/* derived name: the job of one record of a section's contacts: FUN_013398d0 below makes one for
 * each (0x133d1bc); no call reaches it and no table holds its address. */
// NONMATCHING: a draft written from the entry to 0x209abf (the worker's heap, the words of the
// task's +0x68 that the calls take, the two arrays, the contact's copy, the search for the task's
// triangle, its nearest point, the copy's point moved off it, the copy's second four rows made
// again as the inverse of its first four, the triangles met again, the blocks for two hundred
// records, two hundred words and two results) and the one call of nearestToContact()
// (func_00a682a0.cpp), which holds 0x209abf to 0x20c09b, and the task's end (0x20c0a0 to 0x20c261):
// every stretch is written. Unequal: ours reads the contact's thirteen floats once, ahead of the
// grid's cells, the base in every cell (0x20be21 to 0x20be60, 0x20bf1e to 0x20bf99); and
// registers and orders of its own in most stretches. What the two draws for a debug build
// (0x20bcb5 to 0x20bcf4, 0x20bd9a to 0x20c082) were is inferred.
void FUN_00208ba0(Object016a7790 *task) /* derived name */
{
    /* the calling worker's heap: the thread's number less one (0x208bd7 to 0x208be3, the index
     * sign-extended at 0x208bf2). The count of workers is asked for and not read (0x208be8) */
    const int worker = D_5989c08->slot10() - 1;
    D_5989c08->slot9();
    Owner05943280 *heap = D_57c9f58.at(worker).get();

    /* the words of the task's +0x68, where it is there and is for every record or for this one
     * (0x208c1b to 0x208c59); null otherwise (0x208bfa to 0x208c16). INFERRED: the order they are
     * declared in, from the order of the zeros (0x208c2f to 0x208c54) */
    const void *unknown48 = 0;
    const void *unknown18 = 0; /* 0x208c6e, kept at [rsp+0x150] (0x208cb9, 0x208cd3) */
    const void *unknown8 = 0;  /* 0x208c5e, kept at [rsp+0x1d8], read at 0x20bd9a */
    const void *unknown0 = 0;
    const void *unknown10 = 0;
    const void *unknown20 = 0; /* 0x208c72, kept at [rsp+0x158] (0x208cb1, 0x208ccb) */
    const Extra016a7790 *extra = task->unknown68;
    if (extra && (extra->unknown5c < 0 || static_cast<u32>(extra->unknown5c) == task->index)) {
        unknown0 = extra->unknown0;
        unknown8 = extra->unknown8;
        unknown10 = extra->unknown10;
        unknown18 = extra->unknown18;
        unknown20 = extra->unknown20;
        unknown48 = extra->unknown48;
    }

    /* room for a record and a word for each triangle found, on the worker's heap (0x208c7a to
     * 0x208d7d, 0x208d85 to 0x208e49) */
    Array01343a80<Record01344560> contacts(task->triangles->size(), heap);
    contacts.makeBlock();
    Array01343a80<u32> found(task->triangles->size(), heap);
    found.makeBlock();
    FUN_00a67170(&contacts, &found, task->triangles, task->contact, unknown10, unknown48);

    /* the contact, copied: the job changes its own (0x208e7e to 0x208fca: eight points by their
     * lanes and the vector in one move) */
    Record0020c3c0 contact = *task->contact;

    /* the triangle the section stands on, where no record is of it (0x208fd3 to 0x20901e): the
     * point of it nearest to the contact's (0x209024 to 0x209082), which is handed as a copy made
     * in the call ([rsp+0x270], no other thing's: 0x209050 to 0x20907b) */
    const int triangle = task->triangle;
    if (triangle >= 0 && contactOfTriangle(contacts, triangle) < 0) {
        const Record00220c10 &ground = task->triangles->at(triangle);
        Float4A nearest;
        FUN_0021da40(&nearest, &ground, Float4A(contact.frame.rows[3]), 0);

        /* the contact's point: the nearest one moved a thousandth toward the middle of the
         * triangle (0x209087 to 0x20918e; moved in place, its three lanes written back at 0x2092c5
         * to 0x2092d7), its w 1 (0x209197). The second corner and the third are added to the
         * first (0x2090ac to 0x2090cf), whose last lane is not read (0x209087 to 0x209094), and
         * the sum scaled by the float at 0x14d332c, 0.33333334: the third's reciprocal is the
         * compiler's, as the root's is beside it (the estimate refined with -0.5 and -3.0,
         * 0x209133 and 0x209143). The direction is unitDirection()'s: its constant off the square
         * is 1e-5f * 1e-5f (0xaedbe6fe at 0x14d3330, read at 0x209119), the scale 0 where the test
         * fails (0x209125). The offset stands first in y's sum (0x209178) */
        const Vector01063ac0 &corner = ground.corners[0];
        Float4A sum(corner.x, corner.y, corner.z, 1.0f);
        sum += ground.corners[1];
        sum += ground.corners[2];
        /* the middle whole, then the way to it: the thirds and the differences each three at a time
         * (0x2090d6 to 0x2090de, 0x2090f4 to 0x2090fd), as in FUN_0021d210 (0x21d3c8 to 0x21d40b) */
        const Float4A middle(sum.x / 3.0f, sum.y / 3.0f, sum.z / 3.0f, sum.w);
        const Float4A direction = unitDirection(wayFrom(nearest, middle));
        const float ox = direction.x * 0.001f;
        const float oy = direction.y * 0.001f;
        const float oz = direction.z * 0.001f;
        /* by FUN_0021da40's own helper, a call in this unit: the inverse's products hold the row's
         * lanes as loads when they are made vectors (the cofactors stand left of them in all eight
         * lanes, 0x209458 to 0x2094cc, as in FUN_01343ce0). The row takes three floats from their
         * registers (0x20917c to 0x20918e), then its w by itself (0x209197), as there (0x1343d59) */
        setPoint(nearest, ox + nearest.x, oy + nearest.y, oz + nearest.z);
        setPoint(contact.frame.rows[3], nearest.x, nearest.y, nearest.z);
        contact.frame.rows[3].w = 1.0f;

        /* the copy's second matrix made again from its first with the moved point: its inverse
         * (the sixteen floats read at 0x2091ab to 0x20934a, the fourth row from the registers
         * that hold the point; the size of the determinant tested at 0x209399; the rows stored
         * at 0x20972d to 0x209781) */
        contact.back = ::inverse(contact.frame);

        /* the triangles met again, by the copy: both arrays emptied, their blocks kept
         * (0x20978a, 0x209795), and the call (0x2097c3) */
        contacts.removeAll();
        found.removeAll();
        FUN_00a67170(&contacts, &found, task->triangles, &contact, unknown10, unknown48);
    }

    /* room for two hundred records on the worker's heap: the count 0 and the capacity 200 in one
     * store (0x2097d0, 0x2097e6), the heap's index or the thread's (0x2097ee to 0x20981b), the
     * lock free (0x209822), the block of 200 * 0xc0 bytes made (0x20982d to 0x2098a4). It stands
     * at [rsp+0x258] (0x2097da) and its first reader is FUN_00a698e0's call, by its address
     * (0x20a102) */
    Array01343a80<Record01344560> records(200, heap);
    records.makeBlock();

    /* and for two hundred words beside them (0x20988e to 0x2098e3; the block of 200 * 4 bytes,
     * aligned to 4, 0x2098ee to 0x209955), read first at 0x20a10a */
    Array01343a80<int> words(200, heap);
    words.makeBlock();

    /* and for two results (0x20993f to 0x2099fe: the count 0 and the capacity 2 in one store,
     * 0x20993f and 0x209960; the block of 2 * 0x1c bytes, aligned to 4, 0x2099af to 0x2099fb).
     * Inferred: that the element is the section's result. It is main's one record of 0x1c bytes
     * with an alignment of 4 that this job is handed (the task's +0x18 is an array of them and
     * the section keeps two for each contact, 0x133d0ff); the array stands at [rsp+0x228]
     * (0x209949) and its first reader is FUN_00a698e0's call, by its address (0x20a095) */
    Array01343a80<Record013398d0> results(2, heap);
    results.makeBlock();

    /* what stands behind the arrays (0x209abf to 0x20c09b) is one function of
     * func_00a682a0.cpp, taken in here by the link: its places name THAT unit's copies of the
     * vector constants (0x209b05 and 0x209b0d: 0x5828b40 and 0x5828b50; 0x209b25: 0x5828b50). What
     * it is handed by value is read here, ahead of its first call, in this order: the task's
     * +0x48 (0x209a09, kept at [rsp+0x140]), the triangles (0x209a0e, [rsp+0x1f0]), the mask
     * (0x209a13, [rsp+0x1e0]), the task's +0x44 (0x209a18, [rsp+0x210]) and the triangle, read
     * anew (0x209a1f, kept in r12d); then the task's +0x68 by its pointer, kept at [rsp+0x1c0]
     * (0x208bf5, 0x208ca9, 0x209a2a), which is tested behind them all (0x209a4a): the function
     * takes its words itself. The fourth and fifth 8-byte words of it and the sixth, kept at
     * [rsp+0x190] (0x208df5, 0x209a5f, 0x209a85), go on to FUN_00a6ad30 (0x20a504 to 0x20a525) */
    nearestToContact(&contacts, &found, &contact, heap, unknown0, records, &words, &results,
                     task->unknown48, task->triangles, task->groundMask, task->unknown44,
                     task->triangle, task->direction, unknown8, unknown18, unknown20, unknown48,
                     extra);

    /* what the job made goes to its section, under the lock that the section's jobs share (taken at
     * 0x20c0b5, given back at 0x20c261 through the pointer read once, 0x20c0a0 and 0x20c24b) */
    Lock059458a4 &lock = *task->unknown28;
    lock.lock();

    /* the records behind those of the jobs before it (0x20c17c to 0x20c1dd). The count and the
     * block are read once and kept over the calls (0x20c184, 0x20c1a1) */
    const u32 first = task->unknown10->size();
    const u32 recordCount = records.size();
    const Record01344560 *const recordBlock = &records.at(0);
    for (u32 i = 0; i < recordCount; ++i) {
        const int number = i; /* sign-extended, 0x20c1c4 */
        task->unknown10->add(recordBlock[number]);
    }

    /* the two results in their places, their +0x4 counted from the job's first record (0x20c1df to
     * 0x20c23f): the count and the block are read once here too (0x20c1df, 0x20c1ec) */
    const u32 resultCount = results.size();
    Record013398d0 *const resultBlock = &results.at(0);
    for (u32 i = 0; i < resultCount; ++i) {
        const int number = i; /* sign-extended, 0x20c200 */
        Record013398d0 &result = resultBlock[number];
        result.unknown4 += first;
        task->results->at(2 * task->index + i) = result;
    }
    lock.unlock();
}

/* a result for each triangle of the object that has an area: its corners and plane, its element, its
 * word's index and the mask the records make. The records are only read through (0x21e64c, 0x21e679).
 * The object is handed over as its base (seven callers, 0x20c8cd to 0x133a7d9); that it is of the class
 * above is inferred from what is read of it */
void Object0021e350::FUN_0021e410(const Counted00c14bc0 *object,
                                  const Array01343a80<Record01368c90> *records, const void *shown)
{
    debugDrawShown(shown);
    const Object0021e410 *source = static_cast<const Object0021e410 *>(object);
    if (source->triangles.size() == 0)
        return;
    unsigned next = results.size();
    results.addDefault(source->triangles.size());
    /* the result's place is counted beside the triangle's, for one that is left out too (0x21e8dd,
     * 0x21e8e0; the same two in FUN_0021e920, 0x21f0e0) */
    for (unsigned i = 0; i < source->triangles.size(); ++i, ++next) {
        const Triangle0021e410 &triangle = source->triangles.at(i);
        Counted00760920 *element = source->elements.at(triangle.element);
        Object016b85e0 *node = element->node;
        Object01343880 *attributes = node ? node->component(D_57ca3d0) : 0;

        /* its corners, lane by lane (the third's are four loads, 0x21e527 to 0x21e53c), and its
         * plane; a triangle without area is left out */
        const Float4Data &p = triangle.corners[0];
        const Float4Data &q = triangle.corners[1];
        const Float4Data &r = triangle.corners[2];
        const Vector01063ac0 a(p.x, p.y, p.z, p.w);
        const Vector01063ac0 b(q.x, q.y, q.z, q.w);
        const Vector01063ac0 c(r.x, r.y, r.z, r.w);
        const Vector01063ac0 plane =
            trianglePlane(Float4Data{a.x, a.y, a.z, a.w}, Float4Data{b.x, b.y, b.z, b.w},
                          Float4Data{c.x, c.y, c.z, c.w});
        if (plane.x == 0.0f && plane.y == 0.0f && plane.z == 0.0f)
            continue;

        Record00220c10 found(a, b, c, plane, element);
        found.mark.index = triangle.index;

        /* every bit without a record; else those the records set and none clears */
        u32 mask = 0xffffffff;
        if (records->size() != 0) {
            u32 set = 0;
            u32 cleared = 0;
            for (unsigned j = 0; j < records->size(); ++j) {
                const Record01368c90 &record = records->at(j);
                if (record.names8.size() != 0 && !(node && record.names8.contains(node->name210)))
                    continue;
                if (record.unknown20.size() == 0)
                    continue;
                if (attributes &&
                    record.unknown20.contains(
                        wordsOf(attributes)->value(record.attribute, triangle.index))) {
                    set |= record.setListed;
                    cleared |= record.clearedListed;
                    continue;
                }
                set |= record.setOther;
                cleared |= record.clearedOther;
            }
            mask = set & ~cleared;
        }
        found.mark.mask = mask;
        results.at(next) = found;
    }
}

void FUN_013439c0(Float4A *out, const Float4A *a, const Float4A *b); /* derived name */

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived name: the rotation of three angles in degrees, as leaf_003e8300.cpp has it: a value, whose
 * slot is its own and stands behind the products' it goes into (+0x200, 0x133cf6b). The base has the
 * three floats of a record, the call and the product also at 0x2b751a, 0x41c52d and 0x41f22e */
static inline Float4A rotationOf(const Float4Data &angles)
{
    Float4A rotation;
    FUN_0020c3b0(&rotation, angles.x, angles.y, angles.z);
    return rotation;
}

class Object013a6a50; /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern Type00503fb0 *D_59465f8;       /* derived name: PhysicsExt's type */

/* derived name: a rotation made unit length, or this file's VECTOR_W when it is too short to scale
 * (0x1339a1e to 0x1339ae3), as func_00f909f0.cpp has it: the lanes of either arm are moved as four
 * 32-bit values and stored once behind the join (0x1339ae3 to 0x1339af8) */
static inline Float4A normalized(const Float4A &q)
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
    }
    return Float4A(VECTOR_W);
}

/* a result for each triangle of what the body draws that has an area, as FUN_0021e410 makes them
 * from its own source (leaf_0021e410.cpp): the statements are its own where the instructions are
 * (0x133a949 to 0x133ad43 beside 0x21e4f0 to 0x21e8e6); the triangle's element is the object's
 * lookup (0x133a88b) */
inline void Object0021e350::addDrawn(const Object016c70d0 *source,
                                     const Array01343a80<Record01368c90> *records, const void *)
{
    if (source->triangles.size() == 0)
        return;
    unsigned next = results.size();
    results.addDefault(source->triangles.size());
    for (unsigned i = 0; i < source->triangles.size(); ++i, ++next) {
        const Triangle016c70d0 &triangle = source->triangles.at(i);
        Object01343880 *element =
            static_cast<Object01343880 *>(source->reference(triangle.reference));
        Object016b85e0 *node = element->node;
        Object01343880 *attributes = node ? node->component(D_57ca3d0) : 0;

        const Float4Data &p = triangle.corners[0];
        const Float4Data &q = triangle.corners[1];
        const Float4Data &r = triangle.corners[2];
        const Vector01063ac0 a(p.x, p.y, p.z, p.w);
        const Vector01063ac0 b(q.x, q.y, q.z, q.w);
        const Vector01063ac0 c(r.x, r.y, r.z, r.w);
        const Vector01063ac0 plane =
            trianglePlane(Float4Data{a.x, a.y, a.z, a.w}, Float4Data{b.x, b.y, b.z, b.w},
                          Float4Data{c.x, c.y, c.z, c.w});
        if (plane.x == 0.0f && plane.y == 0.0f && plane.z == 0.0f)
            continue;

        Record00220c10 found(a, b, c, plane, element);
        found.mark.index = triangle.index;

        /* every bit without a record; else those the records set and none clears */
        u32 mask = 0xffffffff;
        if (records->size() != 0) {
            u32 set = 0;
            u32 cleared = 0;
            for (unsigned j = 0; j < records->size(); ++j) {
                const Record01368c90 &record = records->at(j);
                if (record.names8.size() != 0 && !(node && record.names8.contains(node->name210)))
                    continue;
                if (record.unknown20.size() == 0)
                    continue;
                if (attributes &&
                    record.unknown20.contains(
                        wordsOf(attributes)->value(record.attribute, triangle.index))) {
                    set |= record.setListed;
                    cleared |= record.clearedListed;
                    continue;
                }
                set |= record.setOther;
                cleared |= record.clearedOther;
            }
            mask = set & ~cleared;
        }
        found.mark.mask = mask;
        results.at(next) = found;
    }
}

/* derived names: a triangle and its plane */
struct Facet013398d0 { /* derived name */

    explicit Facet013398d0(const Float4Data *from)
    {
        const Float4Data &p = from[0];
        const Float4Data &q = from[1];
        const Float4Data &r = from[2];
        /* each lane read once, for the plane and for the copy (0x133b71d to 0x133b73a, 0x133b81a to
         * 0x133b832), as addDrawn() reads them (0x133a949) */
        const Vector01063ac0 a(p.x, p.y, p.z, p.w);
        const Vector01063ac0 b(q.x, q.y, q.z, q.w);
        const Vector01063ac0 c(r.x, r.y, r.z, r.w);
        const Vector01063ac0 made =
            trianglePlane(Float4Data{a.x, a.y, a.z, a.w}, Float4Data{b.x, b.y, b.z, b.w},
                          Float4Data{c.x, c.y, c.z, c.w});
        corners[0] = a;
        corners[1] = b;
        corners[2] = c;
        plane = made;
    }

    /* derived name: whether it has no area, so no normal (0x133b90c to 0x133b91e, 0x133b93c to
     * 0x133b94c) */
    bool isFlat() const
    {
        return plane.x == 0.0f && plane.y == 0.0f && plane.z == 0.0f;
    }

    /* the types of a result's first 0x40 bytes (Record00220c10) */
    Vector01063ac0 corners[3]; /* +0x0 */
    Vector01063ac0 plane;      /* +0x30 */
};

/* derived names: a triangle of the body now and as it was in the frame before, 0x80 bytes
 * (0x133bbee), aligned to 16 (0x133ba72) */
struct Pair013398d0 { /* derived name */

    explicit Pair013398d0(const Triangle016c70d0 &triangle)
        : now(triangle.corners), before(triangle.before)
    {
    }

    Facet013398d0 now;    /* +0x0 */
    Facet013398d0 before; /* +0x40 */
};

/* derived name: the axes a triangle carries: across its first edge, its normal, the edge made of
 * length one, and its middle with the first corner's last lane. In line at 0x133bcd7 to 0x133bfaf
 * and at 0x133c116 to 0x133c2ff, the second without the last lane, which its reader does not take */
static inline Matrix01343890 axesOf(const Facet013398d0 &facet)
{
    const Vector01063ac0 &p = facet.corners[0];
    const Vector01063ac0 &q = facet.corners[1];
    const Vector01063ac0 &r = facet.corners[2];
    /* read by its lanes, as a corner is in the facet itself, ahead of the length and its test
     * (0x133bcf2 to 0x133bd01; 0x133c13a, 0x133c172, 0x133c17e) */
    const Vector01063ac0 n(facet.plane.x, facet.plane.y, facet.plane.z, facet.plane.w);
    Vector01063ac0 e(q.x - p.x, q.y - p.y, q.z - p.z, 0.0f);
    e.normalize();
    return Matrix01343890(n.y * e.z - n.z * e.y, n.z * e.x - n.x * e.z, n.x * e.y - n.y * e.x, 0.0f,
                          n.x, n.y, n.z, 0.0f, e.x, e.y, e.z, 0.0f, (p.x + q.x + r.x) / 3.0f,
                          (p.y + q.y + r.y) / 3.0f, (p.z + q.z + r.z) / 3.0f, p.w);
}

/* derived name: the way the section faces: its own direction, or the opposite of what is up where
 * it has none. In line at 0x133c6b4 to 0x133c745 and at 0x133ccc7 to 0x133cd93; that it is a
 * function is inferred: the copied lanes are integers where the tests read floats (0x133c730) */
static inline Float4A directionOf(const Section013398d0 &section, const Float4A &up)
{
    if (section.direction.x == 0.0f && section.direction.y == 0.0f && section.direction.z == 0.0f)
        return Float4A(-up.x, -up.y, -up.z, up.w);
    /* copied as four plain floats: three loads of 4 bytes (0x133c730, 0x133c737, 0x133c73e), where an
     * aligned vector copied by its lanes has one of 8 for the last two */
    return Float4A(static_cast<const Float4Data &>(section.direction));
}

/* derived name: a job for one contact: the values are read ahead of the job's making (0x133d183 to
 * 0x133d1a6, the call at 0x133d1bc), as startSlot6() of leaf_00ce5af0.cpp has them */
static inline void
startContact(const JobDescriptor00d680b0 &descriptor, Array01343a80<Record01344560> *unknown10,
             Array01343a80<Record013398d0> *results, u32 index, Lock059458a4 *unknown28,
             const Array01343a80<Record00220c10> *triangles, Record0020c3c0 *contact,
             int groundMask, float unknown44, int unknown48, const Float4A &direction, int triangle,
             const Extra016a7790 *unknown68)
{
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object016a7790 *task = new (job->space())
        Object016a7790(unknown10, results, index, unknown28, triangles, contact, groundMask,
                       unknown44, unknown48, direction, triangle, unknown68);
    job->attach(task);
    job->release();
}

/* derived name: slot 5 of Object016c66e8 (its table's word at 0x16c6720): each section entered
 * (D_57c9f70, tlg_game_section013398d0.h) is moved to its body and gathers the triangles about it.
 * The task itself is not read */
// NONMATCHING: 15,120 bytes for the base's 15,022. What the walk at 0x133b3ca draws a cell is
// inferred. Left, by address: the section's register (r10, saved round each call, in the base:
// 0x133a4fa, 0x133b45b, 0x133c566; rsi or r13 in ours), the up vector's order (0x1339e6f
// to 0x1339ebd), the registers and spill slots of the products from 0x133bdaf to 0x133c37a
// (the middle's sums at 0x133bf0c stand in the base's order) and the third walk's select
// (0x133c67c to 0x133c685)
void FUN_013398d0(Object013a6a50 *) /* derived name */
{
    D_57c9f70.lock.lock();
    for (u32 i = 0; i < D_57c9f70.size(); ++i) {
        Section013398d0 *section = D_57c9f70.at(i).get();
        section->body->FUN_00216780();
        Object00214e10 *body = section->body;

        /* where the section is held, or moved with what the body stands on, or the body alone */
        const Quaternion carried(
            normalized(body->unknown280)); /* copied by its lanes behind the join, 0x1339ae3 */
        const Float4A position = body->frame10.position;
        /* what the body stands on: drawn, or of the physics, and which of its triangles */
        const Result013685a0 &ground = body->records130[1];
        const Object016b9108 *object = ground.object;
        const Float4A carriedOffset = body->unknown290; /* read ahead of the casts, 0x1339b22 */
        /* the drawn object as the renderable it is: its own type's hit is taken straight (0x1339b76
         * to 0x1339ba0), only the parents' walk goes through the choice (0x1339ba7 to 0x1339bb2) */
        const Renderable008f3650 *drawn = 0;
        if (object) {
            if (object->type == D_5948180)
                drawn = static_cast<const Renderable008f3650 *>(object);
            else
                drawn = derivesFrom(object->type, D_5948180)
                            ? static_cast<const Renderable008f3650 *>(object)
                            : 0;
        }
        const Object016b9108 *physics = object && object->isKindOf(D_59465f8) ? object : 0;
        /* read as four plain floats: four loads of 4 bytes (0x1339c05, 0x1339c26, 0x1339c35,
         * 0x1339c44), where an aligned vector copied by its lanes is two of 8 (0x133cb89) */
        Float4A up(static_cast<const Float4Data &>(ground.unknown40));
        const int groundTriangle = ground.pair60.unknown0;
        /* made ahead of both tests (0x1339c1a) and handed on behind them (0x1339dc5) */
        const Float4A &bodyRotation = body->frame10.rotation; /* derived name */
        int atHeld = 0;
        Float4A turn(unitRotation());
        Float4A offset;
        if (section->held && section->unknown120) {
            atHeld = 1;
            Float4A product;
            FUN_013439c0(&product, &turn, &section->heldRotation);
            turn = product;
            offset = section->heldPosition;
        } else if (section->following) {
            Float4A product;
            FUN_013439c0(&product, &turn, &carried.xyzw);
            turn = product;
            offset = carriedOffset;
        } else {
            offset.set(0.0f, 0.0f, 0.0f, 0.0f);
        }
        Float4A rotation;
        FUN_013439c0(&rotation, &bodyRotation, &turn);
        section->place.rotation = rotation;
        section->place.position.set(offset.x + position.x, offset.y + position.y,
                                    offset.z + position.z, position.w);
        if (atHeld)
            up = upOf(bodyRotation);

        /* the place is read once, ahead of the box: its lanes stay in registers over the box's stores
         * (xmm9 to xmm11, 0x1339f2f to 0x1339f62) */
        const Float4A center = section->place.position;
        const float reach = fabsf(std::max(section->unknown18, section->unknown1c));
        Box013398d0 box; /* of the empty one the last lanes are left (0x1339f0e, 0x1339f19) */
        box.low.x = center.x - reach;
        box.low.y = center.y - reach;
        box.low.z = center.z - reach;
        box.high.x = center.x + reach;
        box.high.y = center.y + reach;
        box.high.z = center.z + reach;
        HeapArray0029ce80<Object01343880 *> bodies(D_57c9f20.get());
        /* the rigid bodies the physics find in the box, each once, on the heap "mesh_section_before";
         * when the section names nodes, those of these nodes alone. The query and the list of the
         * named ones end HERE, mid-function: the list's block is given back at 0x133a59e and the
         * query's at 0x133a5eb, in the reverse of their declaration, ahead of the next statement
         * (0x133a63b). No branch of the base at the query's making (0x1339f8c to 0x133a0e4) goes past
         * them, so no `if` or loop is their scope: the block is the developers' own */
        {
            BoxQuery013398d0 query;
            /* the two corners one behind the other, 16 bytes each (0x133a0e4 to 0x133a107), as
             * makeCells() takes them */
            query.box.low = box.low;
            query.box.high = box.high;
            query.mask = section->mask;
            query.found.setHeap(D_57c9f20.get());

            CommandQueue05938c40 *queue = D_5938c40->queue;
            queue->lockRead();
            queue->query(&query);
            queue->unlockRead();

            const u32 number = query.found.size();
            for (u32 j = 0; j < number; ++j) {
                Object01343880 *component = query.found.at(j);
                const int type =
                    static_cast<const VolumeExt *>(component)->PhysicsShape.get()->shapeType;
                if (type != 5 && type != 6)
                    continue;
                if (!component->isKindOf(D_5946a58))
                    continue;
                bodies.addUniqueOwned(component);
            }

            /* the list is a local beside the bodies (the assign in line from 0x133a4d3) */
            if (section->names.size() != 0) {
                HeapArray0029ce80<Object01343880 *> named(D_57c9f20.get());
                for (u32 j = 0; j < bodies.size(); ++j) {
                    Object01343880 *component = bodies.at(j);
                    const Object016b85e0 *node = component->node;
                    if (node && section->names.contains(node->name210))
                        named.pushOwned(component);
                }
                bodies.assignOwned(named);
            }
        }

        if (section->unknowncc) {
            section->grid.clear();
            HeapArray0029ce80<Record01368c90> noMeshFilter(D_57c9f20.get());
            HeapArray0029ce80<Record0021e920> noBodyFilter(D_57c9f20.get());
            if (section->source->boxes.size())
                section->grid.FUN_0021e410(section->source,
                                           section->filtered ? &section->meshFilter : &noMeshFilter,
                                           section->unknownf8);
            else
                section->grid.addDrawn(section->body->held120.get(),
                                       section->filtered ? &section->meshFilter : &noMeshFilter,
                                       section->unknownf8);
            section->grid.FUN_0021e920(&bodies, section->mask,
                                       section->filtered ? &section->bodyFilter : &noBodyFilter,
                                       &box, section->unknownf8);
            section->grid.makeCells(box);
            section->grid.drawCells(section->unknownf0);
        }
        Float4A point;
        /* read whole into a vector register by one unaligned load, straight from the section
         * (0x133b65b), where the vector's own copy is an aligned one (0x133bc8f) */
        _mm_store_ps(&point.x, static_cast<const Float4Data &>(section->place.position).vector());
        int carriedAlong = 0; /* 0x133b663, 0x133c3cf */

        if (section->unknownc8) {
            Array01343a80<Pair013398d0> pairs;
            const Object016c70d0 *source = section->body->held120.get();
            for (u32 j = 0; j < source->triangles.size(); ++j) {
                const Pair013398d0 pair(source->triangles.at(j));
                if (pair.now.isFlat())
                    continue;
                if (pair.before.isFlat())
                    continue;
                /* copied by lanes, the third corner's in four stores (0x133bbfc to 0x133bc1a), as
                 * addDrawn() assigns a result, not by the vector's copy constructor, one move each */
                *pairs.appendOwned() = pair;
            }

            /* the body's place taken along by each triangle that moved: from the axes it had to
             * those it has. Where the way from there to the point meets the triangle, the point is
             * put (the same vector is handed over as the way's end and for the answer, 0x133c287,
             * 0x133c34d) */
            const void *shown = section->unknown108;
            Float4A met;
            met = point; /* whole, 0x133bc8f and 0x133bca6 */
            int any = 0;
            for (u32 j = 0; j < pairs.size(); ++j) {
                const Pair013398d0 &pair = pairs.at(j);
                const Matrix01343890 before = axesOf(pair.before);
                const Matrix01343890 back = inverse(before);
                /* seen from the triangle as it was (0x133c14b to 0x133c1f7), ahead of the axes it has
                 * now (their length is tested at 0x133c22d) */
                const Float4A local = pointThrough(back, position);
                const Matrix01343890 now = axesOf(pair.now);
                const Float4A from = pointThrough(now, local);
                const int found =
                    FUN_0021e060(&pair.now.corners[0], &pair.now.corners[1], &pair.now.corners[2],
                                 &pair.now.plane, &from, &met, &met, 1);
                /* the test of +0x108 stands inside the answer's: the base's outer select is on the
                 * answer (0x133c3a0), its inner on +0x108 (0x133c39b). The one is in a register a
                 * second time for the inner arm's way (0x133c390 beside 0x133c38b) and both reach
                 * one register with one reader (0x133c3ba): one variable, set once. That a drawing
                 * stood in the inner arm, empty in this build, is inferred */
                if (found) {
                    any = 1;
                    if (shown)
                        debugDrawVector(met);
                }
            }
            if (any) {
                carriedAlong = any;
                point = met;
                up = upOf(body->frame10.rotation);
            }
            pairs.clearOwned();
        }

        /* whether the section follows what it stands on is read once for both tests below: the base
         * tests one register at 0x133c57c and again at 0x133c6a7, with no load of the section's +0xc0
         * between the two */
        const int following = section->following;
        /* the triangle the section stood on, then the one it stands on now */
        int stood = -1;
        /* both flags are ints to the end: joined by an `or` (0x133c573), the first tested again as
         * four bytes (0x133cbd5) */
        if (atHeld == 0 && carriedAlong == 0 && following) {
            /* the last of several: the walk goes on behind a match (0x133c5fc), and a triangle of
             * the drawn object under another number is still held against the physics object
             * (0x133c5e2, 0x133c5e8) */
            const Array01343a80<Record00220c10> &found = section->grid.found();
            for (u32 j = 0; j < found.size(); ++j) {
                const Record00220c10 &record = found.at(j);
                if (drawn && drawn == record.unknown40 && groundTriangle == record.mark.index)
                    stood = j;
                else if (physics && physics == record.unknown48 &&
                         groundTriangle == record.mark.index)
                    stood = j;
            }
        }
        int triangle = stood;
        const Float4A &placed = section->place.rotation; /* one address for all, 0x133c6a0 */
        if (following) {
            /* the turn from this file's VECTOR_Y to the way the section faces, seen from its place.
             * The same statements stand behind the search (0x133ccc0 to 0x133cf0e). The axis is
             * copied ahead of the call (0x133c7af, 0x133cde3) */
            const Float4A direction = directionOf(*section, up);
            Quaternion facing(VECTOR_W);
            if (section->turned) {
                const Float4A axis(VECTOR_Y);
                const Float4A &rotation = section->place.rotation;
                /* the way seen from the place is handed back by value: a slot of its own that
                 * nothing shares (+0x310, 0x133c798), ahead of its two arguments' */
                facing =
                    Object0020d4b0(
                        axis,
                        turnedPoint(Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                                    Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w)))
                        .rotation;
            }

            /* each result's slot stands ahead of its arguments' (+0x2e0, +0x2d0, +0x2c0 at 0x133c8ae
             * to 0x133c8f7; +0x2b0, +0x2a0, +0x290 at 0x133c90d to 0x133c95d) */
            Float4A start = turnedPoint(Float4A(0.0f, section->unknown18, 0.0f, 1.0f),
                                        product(placed, facing.xyzw));
            const Float4A end = turnedPoint(Float4A(0.0f, -section->unknown18, 0.0f, 1.0f),
                                            product(placed, facing.xyzw));

            /* up to what is over the point, then down from there */
            /* the point as it is ahead of both: read once (0x133c97a, 0x133c991, 0x133c99a, 0x133c9ed)
             * and used behind the first as well (0x133caa8 to 0x133cab0, 0x133cad6 to 0x133cb56),
             * though the first is handed the point's address (0x133c9b7) */
            const Float4A at = point; /* derived name */
            const Float4A top(at.x + start.x, at.y + start.y, at.z + start.z, at.w);
            /* one answer for the first search and the last: +0x3a0, written by the call at 0x133ca38 and
             * read to 0x133caa1, written again by the call at 0x133cc2f and read to 0x133cc61. The
             * second search has its own, +0x440 (0x133cb62, read to 0x133cb99) */
            Hit0021f8b0 hit;
            section->grid.FUN_0021f8b0(&hit, &point, &top, -1);
            if (hit.distance < FLT_MAX)
                start.set(hit.point.x - at.x, hit.point.y - at.y, hit.point.z - at.z, hit.point.w);
            const Float4A from(at.x + start.x, at.y + start.y, at.z + start.z, at.w);
            const Float4A to(at.x + end.x, at.y + end.y, at.z + end.z, at.w);
            Hit0021f8b0 under;
            section->grid.FUN_0021f8b0(&under, &from, &to, section->groundMask);
            if (under.distance < FLT_MAX) {
                point = under.point;
                up = under.normal;
                triangle = under.triangle;
            }
            if (under.distance >= FLT_MAX && atHeld) { /* 0x133cbd5 */
                section->grid.FUN_0021f350(&hit, &placed, &point, FLT_MAX, FLT_MAX, FLT_MAX,
                                           section->groundMask, 0);
                if (hit.distance < FLT_MAX) {
                    point = hit.point;
                    up = hit.normal;
                    triangle = hit.triangle;
                }
            }
        }
        if (stood != triangle)
            section->triangleChanged = 1;
        section->triangle = triangle;

        /* a record for each of its points, turned to where the section faces now */
        const Float4A direction = directionOf(*section, up);
        Quaternion faced(VECTOR_W);
        if (section->turned) {
            const Float4A axis(VECTOR_Y);
            const Float4A &rotation = section->place.rotation;
            faced = Object0020d4b0(
                        axis,
                        turnedPoint(Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                                    Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w)))
                        .rotation;
        }
        section->contacts.removeAll(); /* the block kept, 0x133cf11 */
        for (u32 j = 0; j < section->angles.size(); ++j) {
            /* the product, its first factor and the angles' rotation: three values, each in a slot
             * of its own in that order (+0x220, +0x210, +0x200; 0x133cf90, 0x133cf48, 0x133cf6b) */
            const Record0020c3c0 contact(
                point, product(product(placed, faced.xyzw), rotationOf(section->angles.at(j))),
                section->unknown18, 0.0f);
            /* two pushes, one for all points and one for the one asked for: each has its arguments
             * made (0x133cfdc to 0x133cfe4, 0x133cff0 to 0x133cff8), the call alone is shared */
            if (section->only < 0)
                section->contacts.push(contact);
            else if (section->only == static_cast<int>(j))
                section->contacts.push(contact);
        }

        /* a job for each record, with the way the section faces and the triangle it stands on */
        section->unknown230.removeAll();
        section->results.setSizeOwned(2 * section->contacts.size());
        JobDescriptor00d680b0 descriptor(FUN_00208ba0);
        descriptor.flags = 0x50;
        for (u32 j = 0; j < section->contacts.size(); ++j)
            startContact(descriptor, &section->unknown230, &section->results, j,
                         &section->unknown290, &section->grid.found(), &section->contacts.at(j),
                         section->groundMask, section->unknown44, section->unknown48, direction,
                         triangle, section->unknown110);
    }
    D_57c9f70.lock.unlock();
}

/* derived name: the record of a turned shape at a point: the two floats and the style behind
 * them, a default-made one stored whole (0x1343d1c to 0x1343d2c, ahead of the call), the
 * rotation's matrix with the point as its fourth row (FUN_01343890 into a matrix of the frame,
 * 0x1343d39; copied to the record, 0x1343d3e to 0x1343d55; the fourth row's w made 1, 0x1343d59)
 * and its inverse (0x1343d60 to 0x13442a0). In this unit: it reads the four statics FUN_00208ba0
 * reads (0x57ca040, 0x57c9f30, 0x57ca050, 0x57c9f10) */
Record0020c3c0::Record0020c3c0(const Float4A &position, const Float4A &rotation, float x_, float y_)
    : x(x_), y(y_)
{
    Matrix01343890 made;
    FUN_01343890(&made, rotation, position);
    frame = made;
    frame.rows[3].w = 1.0f;
    back = inverse(frame);
}
