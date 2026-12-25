/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_libc.h"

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

/* derived name: the record of a triangle among the contacts, negative where none is of it. It
 * stands in line at 0x208fe1 to 0x20901e and again, on other registers, at 0x209d23 to 0x209d62
 * (the count tested, an int index sign-extended, the record's +0xb4 compared, an unsigned compare
 * with the count, and the index's sign tested behind the hit), so it has no address of its own.
 * Inferred to be a function: the sign test behind a hit is what an index handed back as an int
 * leaves; the second site is its warrant */
static int contactOfTriangle(const Array01343a80<Record01344560> &contacts,
                             int triangle) /* derived name */
{
    for (int i = 0; static_cast<unsigned>(i) < contacts.size(); ++i)
        if (contacts.at(i).unknownb4 == triangle)
            return i;
    return -1;
}

/* derived name: the job of one record of a section's contacts: leaf_013398d0.cpp makes one for
 * each (0x133d1bc); no call reaches it and no table holds its address. */
// NONMATCHING: a draft written from the entry to 0x2097c8 (the worker's heap, the two words of
// the task's +0x68 that the calls take, the two arrays, the contact's copy, the search for the
// task's triangle, its nearest point, the copy's point moved off it, the copy's second four rows
// made again as the inverse of its first four, the triangles met again); 0x2097c8 to 0x20c3af is
// not written and the four other words of +0x68 are not read yet. Left in what is written: the
// inverse's arm for a matrix with no inverse (0x2096c7 to 0x209725) takes the four rows from
// this unit's VECTOR_X, VECTOR_Y, VECTOR_Z and VECTOR_W (0x57ca040, 0x57c9f30, 0x57ca050,
// 0x57c9f10) where inverse() of tlg_game_transform00c587f0.h has four constant rows, and the
// record's eight points are not typed as the two matrices the base reads them as.
void FUN_00208ba0(Object016a7790 *task) /* derived name */
{
    /* the calling worker's heap: the thread's number less one (0x208bd7 to 0x208be3, the index
     * sign-extended at 0x208bf2). The count of workers is asked for and not read (0x208be8) */
    const int worker = D_5989c08->slot10() - 1;
    D_5989c08->slot9();
    const Owner05943280 *heap = D_57c9f58.at(worker).get();

    /* the words of the task's +0x68, where it is there and is for every record or for this one
     * (0x208c1b to 0x208c59); null otherwise (0x208bfa to 0x208c16) */
    const void *unknown10 = 0;
    const void *unknown48 = 0;
    const Extra016a7790 *extra = task->unknown68;
    if (extra && (extra->unknown5c < 0 || static_cast<u32>(extra->unknown5c) == task->index)) {
        unknown10 = extra->unknown10;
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
     * point of it nearest to the contact's (0x209024 to 0x209082) */
    const int triangle = task->triangle;
    if (triangle >= 0 && contactOfTriangle(contacts, triangle) < 0) {
        const Record00220c10 &ground = task->triangles->at(triangle);
        Float4A nearest;
        const Float4A point = contact.unknown30;
        FUN_0021da40(&nearest, &ground, &point, 0);

        /* the contact's point: the nearest one moved a thousandth toward the middle of the
         * triangle (0x209087 to 0x20918e), its w 1 (0x209197). The three corners are summed lane
         * by lane and scaled by the float at 0x14d332c, 0.33333334: the third's reciprocal is the
         * compiler's, as the root's is beside it (the estimate refined with -0.5 and -3.0,
         * 0x209133 and 0x209143). The length's test takes 1e-10 off the square (0x209119) and the
         * inverse root is 0 where it fails (0x209125) */
        const float middleX =
            (ground.corners[0].x + ground.corners[1].x + ground.corners[2].x) / 3.0f;
        const float middleY =
            (ground.corners[0].y + ground.corners[1].y + ground.corners[2].y) / 3.0f;
        const float middleZ =
            (ground.corners[0].z + ground.corners[1].z + ground.corners[2].z) / 3.0f;
        const float dx = middleX - nearest.x;
        const float dy = middleY - nearest.y;
        const float dz = middleZ - nearest.z;
        const float squared = dx * dx + dy * dy + dz * dz;
        const float inverse = squared - 1e-10f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
        contact.unknown30 =
            Float4A(nearest.x + dx * 0.001f * inverse, nearest.y + dy * 0.001f * inverse,
                    nearest.z + dz * 0.001f * inverse, 1.0f);

        /* the copy's second four rows made again from its first four with the moved point: their
         * inverse as a matrix's (the sixteen floats read at 0x2091ab to 0x20934a, the fourth row
         * from the registers that hold the point; the size of the determinant tested at 0x209399;
         * the rows stored at 0x20972d to 0x209781) */
        const Matrix01343890 back = ::inverse(Matrix01343890(
            contact.unknown0.x, contact.unknown0.y, contact.unknown0.z, contact.unknown0.w,
            contact.unknown10.x, contact.unknown10.y, contact.unknown10.z, contact.unknown10.w,
            contact.unknown20.x, contact.unknown20.y, contact.unknown20.z, contact.unknown20.w,
            contact.unknown30.x, contact.unknown30.y, contact.unknown30.z, contact.unknown30.w));
        contact.unknown40 = back.rows[0];
        contact.unknown50 = back.rows[1];
        contact.unknown60 = back.rows[2];
        contact.unknown70 = back.rows[3];

        /* the triangles met again, by the copy: both arrays emptied, their blocks kept
         * (0x20978a, 0x209795), and the call (0x2097c3) */
        contacts.removeAll();
        found.removeAll();
        FUN_00a67170(&contacts, &found, task->triangles, &contact, unknown10, unknown48);
    }
}
