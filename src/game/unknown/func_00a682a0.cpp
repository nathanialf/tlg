/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_array.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_contactnearest0020c570.h"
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
#include "tlg_game_physicsshape.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_rotation.h"
#include "tlg_game_section0020c570.h"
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

/* derived names: the 0xc0-byte element of the array FUN_00a734c0 extends.
 * Its constructor sets, in this order (the base's stores, all before the
 * first read of this unit's VECTOR_W): the bounds (1e9, 1e9, 1e9, 1) and
 * (-1e9, -1e9, -1e9, 1) at +0x90 and +0xa0, zero at +0x80 and from +0x20 to
 * +0x40, the colour 0xff00ff00 at +0x40, 1 at +0x44 and -1 at +0xb0; then
 * the four vectors at +0x0, +0x50, +0x10 and +0x60 to VECTOR_W, then -1 and
 * 0 at +0xb4 and +0xb8. The fields are not traced. */
struct Record00a734c0 { /* derived name */

    Record00a734c0()
    {
        unknown90 = Float4(1e9f, 1e9f, 1e9f, 1.0f);
        unknowna0 = Float4(-1e9f, -1e9f, -1e9f, 1.0f);
        unknown80 = _mm_setzero_ps();
        unknown20 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown30 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown40 = 0xff00ff00u;
        unknown44 = 1.0f;
        unknownb0 = -1.0f;
        setLanes(unknown0, VECTOR_W);
        setLanes(unknown50, VECTOR_W);
        setLanes(unknown10, VECTOR_W);
        setLanes(unknown60, VECTOR_W);
        unknownb4 = -1;
        unknownb8 = 0;
    }

    Vec4 unknown0;    /* +0x0 */
    Vec4 unknown10;   /* +0x10 */
    Float4 unknown20; /* +0x20 */
    Float4 unknown30; /* +0x30 */
    u32 unknown40;    /* +0x40: a colour */
    float unknown44;  /* +0x44 */
    u8 unknown48[8];
    Vec4 unknown50;   /* +0x50 */
    Vec4 unknown60;   /* +0x60 */
    Vec4 unknown70;   /* +0x70: not set */
    Vec4 unknown80;   /* +0x80 */
    Float4 unknown90; /* +0x90: a box's lowest point */
    Float4 unknowna0; /* +0xa0: its highest */
    float unknownb0;  /* +0xb0 */
    int unknownb4;    /* +0xb4 */
    int unknownb8;    /* +0xb8 */
};

/* FUN_00a734c0: default elements appended (the count raised by the number,
 * the block grown when it is too small, then each new element built) */
// NONMATCHING: 3 compiles (round 1004E), same size class: the stores of +0x40 (0xff00ff00) and +0x44 (1.0f) come out merged into one 64-bit store here (`movabs`), two dword stores in the base; the rest of the element's stores in the base's order. With the members set in the initialiser list (compile 2, 97/105, 437 bytes) the two stayed apart but the vector stores came out in offset order (0x20, 0x80, 0x90; the base 0x90, 0x80, 0x20).
template void Array05943280<Record00a734c0>::addDefault(unsigned);

/* FUN_0020c570 stands here because it reads this file's own copies of the vector constants (VECTOR_W
 * at 0x20ca1c, VECTOR_EPSILON at 0x20cddf, VECTOR_ONE at 0x20cdeb, VECTOR_Z at 0x20cf57), which the
 * initializer fills */
extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: the task of the job for one section (vtable 0x16a77b0, stored by FUN_0133dc50 with the
 * section behind it, 0x133dd8d) */
class Object016a77b0 : public JobTask00d680b0 /* derived name */
{
  public:
    Section0020c570 *section; /* +0x10 */
};

/* the triangles met by the section's own shape, a record each (0xa67170 to 0xa67330 read: the first,
 * the third and the fourth argument are used as here; not written) */
void FUN_00a67170(Array01343a80<Record01344560> *contacts, Array01343a80<u32> *found,
                  const Array01343a80<Record00220c10> *triangles, const Record0020c3c0 *place,
                  const void *unknown4, const void *unknown5); /* derived name */

/* not written. Declared from its one call here (0x209af6): a count in edi (made unsigned from a
 * float, 0x209aeb, 0x209af0), the contacts' array by its address in rsi (0x209ad8), the contact's
 * copy by its address in rdx (0x209ad0, 0x209ae0) and the worker's heap in rcx (0x209ac8). It
 * hands back a pointer: rax is stored as 8 bytes at 0x209b15 and read at 0x209f1c, 0x20a0bf and
 * 0x20c088. Inferred: what the pointer is of, and whether the two addresses are of constants (its
 * body is not read) */
void *FUN_00a68d00(u32 number, Array01343a80<Record01344560> *contacts, const Record0020c3c0 *place,
                   const Owner05943280 *heap); /* derived name */

/* not written. Declared from its one call here (0x209f8d), sixteen arguments: the addresses of an
 * index, a distance and a place that it fills (rdi, rsi, rdx: [rsp+0x4ac], [rsp+0x4a8],
 * [rsp+0x490]), of two ends and a direction (rcx, r8, r9: [rsp+0x4c0], [rsp+0x4b0],
 * [rsp+0x480]), then on the stack 1 (4 bytes), the count, FUN_00a68d00's answer, 0 (8 bytes), the
 * task's triangles, the contacts, the contact's copy, the task's +0x40 (4 bytes), the first word
 * of the task's +0x68 and the heap. Its answer in rax is not read (0x209f92). Inferred: which
 * pointer is to a constant and what the 1 and the 0 are (its body is not read) */
void FUN_00a69120(int *index, float *distance, Float4A *place, const Float4A *first,
                  const Float4A *second, const Float4A *direction, int unknown6, u32 number,
                  void *unknown8, const void *unknown9,
                  const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, const void *unknown14,
                  const Owner05943280 *heap); /* derived name */

/* derived name: what the job of one record of a section's contacts (FUN_00208ba0,
 * leaf_00208ba0.cpp) does behind its arrays, 0x209abf on. It stands in this unit because its body
 * reads this file's own copies of the vector constants (VECTOR_EPSILON at 0x209b05, VECTOR_ONE at
 * 0x209b0d and 0x209b25: 0x5828b40 and 0x5828b50), which the initializer fills; the link inlined
 * it in FUN_00208ba0, its one caller, and the base holds no copy (config/inlined.base.txt).
 * Written to 0x20a02f: 0x20a036 on is not written, so the index, the distance and the place have
 * no reader yet */
void nearestToContact(Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                      const Owner05943280 *heap, const void *unknown0,
                      const Array01343a80<Record00220c10> *triangles, int groundMask, int triangle,
                      const Float4A &direction) /* derived name */
{
    /* one more than twenty for each unit of the contact's first float (0x209abf to 0x209af0: the
     * product made an unsigned number, 0x209aeb), with the contacts, the copy and the heap
     * (0x209af6). The answer (rax, stored at 0x209b15) goes to the calls behind (0x209f1c,
     * 0x20a0bf) with the count (r13d) */
    const u32 number = static_cast<u32>(contact->x * 20.0f) + 1;
    void *const answer = FUN_00a68d00(number, contacts, contact, heap);

    /* the task's direction through the copy's second matrix, level and of unit length (0x209afb
     * to 0x209cb5) */
    const Float4A level = levelBy(contact->back, direction);

    /* the two ends: as far along it as the contact's first float and as far back, w 1 each
     * (0x209c79 to 0x209d12: [rsp+0x4b0] and [rsp+0x4c0]); no place yet, the distance FLT_MAX
     * ([rsp+0x4a8]) and the index -1 ([rsp+0x4ac]) */
    const Float4A ahead(level.x * contact->x, level.y * contact->x, level.z * contact->x, 1.0f);
    const Float4A behind(level.x * -contact->x, level.y * -contact->x, level.z * -contact->x, 1.0f);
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
         * 0x209f60), sixteen arguments (0x209f8d) */
        const Float4A away(-level.x, -level.y, -level.z, 1.0f);
        FUN_00a69120(&index, &distance, &place, &behind, &ahead, &away, 1, number, answer, 0,
                     triangles, contacts, contact, groundMask, unknown0, heap);
    }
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
                /* levelBy() is tlg_game_contactnearest0020c570.h's, which takes the lanes as the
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
