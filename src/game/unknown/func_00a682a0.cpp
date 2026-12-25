/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01368c90.h"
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

/* derived names: what a section below hands on with the search for its contacts: two words of it are
 * read once, ahead of everything else (0x20c5aa, 0x20c5ae). Its class is not traced */
struct Object0020c5aa { /* derived name */
    u8 unknown0[0x10];
    const void *unknown10; /* +0x10 */
    u8 unknown18[0x30];
    const void *unknown48; /* +0x48 */
};

/* derived names: a section of a mesh that looks for the nearest place about it, on the heap
 * "mesh_section_nearest" (D_57c9f50). FUN_0133dc50 makes a job for each one entered at 0x57c9fa0; the
 * grid, the filters and what goes with them are Section013398d0's (leaf_013398d0.cpp) at other
 * places. The rest is not traced */
struct Section0020c570 : Counted00c14bc0 { /* derived name */
    u8 unknown10[0x20];
    Float4A position; /* +0x30: what a place's distance is taken from (0x20cafd) */
    float angle;      /* +0x40: an angle in degrees, negative for none (0x20cd42, 0x20cfd4) */
    int triangleMask; /* +0x44: tested with a triangle's own mask (0x20caed) */
    u8 unknown48[0x4];
    int mask; /* +0x4c: the search's */
    u8 unknown50[0x18];
    int filtered;                             /* +0x68: whether the two filters below are used */
    Array01343a80<Record01368c90> meshFilter; /* +0x70 */
    Array01343a80<Record0021e920> bodyFilter; /* +0x88 */
    const void *unknowna0;                    /* +0xa0: whether the cells are walked (0x20c90c) */
    const void *unknowna8;                    /* +0xa8 */
    const Object0020c5aa *unknownb0;          /* +0xb0 */
    u8 unknownb8[0x8];
    Matrix01343890 unknownc0;  /* +0xc0: goes to the search for contacts (0x20c9aa) */
    Matrix01343890 unknown100; /* +0x100: a direction is taken through it (0x20cdcb) */
    u8 unknown140[0x10];
    Object0021e350 grid;                    /* +0x150 */
    Array01343a80<Record01344560> contacts; /* +0x1b0 */
    u8 unknown1c8[0x8];
    int met;        /* +0x1d0: 1 with a place found (0x20d0cb), what follows filled with it */
    float distance; /* +0x1d4: from the position to the place (0x20d14a) */
    u8 unknown1d8[0x8];
    Float4A place;      /* +0x1e0: the nearest place (0x20d128) */
    Float4A unknown1f0; /* +0x1f0: its contact's +0x20 (0x20d140) */
    int triangle;       /* +0x200: its contact's triangle (0x20d15b) */
    u8 unknown204[0x1c];
    QuerySource013da830 hit;      /* +0x220: made from the triangle met (0x20d173) */
    const Object0021e410 *source; /* +0x290 */
    u8 unknown298[0x8];
    Box013398d0 box;                         /* +0x2a0 */
    Array01343a80<Object01343880 *> touched; /* +0x2c0: the bodies found in the box */
};

/* derived name: the task of the job for one section (vtable 0x16a77b0, stored by FUN_0133dc50 with the
 * section behind it, 0x133dd8d) */
class Object016a77b0 : public JobTask00d680b0 /* derived name */
{
  public:
    Section0020c570 *section; /* +0x10 */
};

/* the triangles met by the section's own shape, a record each (0xa67170 to 0xa67330 read: the first,
 * the third and the fourth argument are used as here; not written) */
void FUN_00a67170(Array01343a80<Record01344560> *contacts, const void *unknown1,
                  const Array01343a80<Record00220c10> *triangles, const Matrix01343890 *place,
                  const void *unknown4, const void *unknown5); /* derived name */

/* derived name: how far two points are from each other (0x20cb35 to 0x20cc25 twice side by side,
 * 0x20cce1 to 0x20cd32, 0x20d0b6 to 0x20d11c), by the class's own difference, which takes its right
 * side by value (tlg_game_curve00517a50.h): the far end's lanes are read x, y, z ahead of the
 * differences (0x20cb77, 0x20cb86, 0x20cb8d). That it is a function is inferred */
static inline float distanceBetween(const Float4A &a, const Float4A &b)
{
    const Float4A way = a - b;
    return sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
}

/* derived name: a direction through a matrix's first three rows, made level (y is 0: 0x20cedf) and
 * w 1 (0x20cec6) (0x20cdcb to 0x20ce2a). That it is a function is inferred */
static inline Float4A levelBy(const Matrix01343890 &matrix, const Vector01063ac0 &v)
{
    return Float4A(v.x * matrix.rows[0].x + v.y * matrix.rows[1].x + v.z * matrix.rows[2].x, 0.0f,
                   v.x * matrix.rows[0].z + v.y * matrix.rows[1].z + v.z * matrix.rows[2].z, 1.0f);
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
    FUN_00a67170(&section->contacts, 0, &section->grid.found(), &section->unknownc0, unknown10,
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
        /* the direction by value: its lanes are made ahead of the differences and of `along`, so each
         * product has the later-made value first: the difference (0x20cb41, 0x20cb46, 0x20cb4f) and
         * `along` (0x20ccb0, 0x20ccb5, 0x20ccba); inferred from the products' operand order */
        const Float4A direction = contact.unknown30;
        /* the position from the start, by the difference that takes its right side by value
         * (tlg_game_curve00517a50.h; leaf_00517a50.cpp:23, FUN_01405660): the start's lane is read
         * ahead of the position's (0x20caf7, 0x20cafd; 0x20cb04, 0x20cb0b; 0x20cb20, 0x20cb27), the
         * three differences stand together (0x20cb35 to 0x20cb3d) and the first distance takes them
         * again (0x20cbcc, 0x20cbd2, 0x20cbe4) */
        const Float4A offset = section->position - contact.unknown0;
        const float along =
            offset.x * direction.x + offset.y * direction.y + offset.z * direction.z;
        Float4A place;
        float distance;
        if (along < 0.0f || along > contact.unknownb0) {
            /* beyond an end: the nearer one, moved a little inwards (0x20cc2f, 0x20cc70) */
            const float first = distanceBetween(section->position, contact.unknown0);
            const float second = distanceBetween(section->position, contact.unknown10);
            if (first > second) {
                /* the end's point whole, its w's address ahead of the products (0x20cc3f), then the three
                 * members moved (0x20cc48 to 0x20cc68); the same at the start (0x20cc78 to 0x20cc9d) */
                place = contact.unknown10;
                place.x -= direction.x * 0.00001f;
                place.y -= direction.y * 0.00001f;
                place.z -= direction.z * 0.00001f;
                distance = second;
            } else {
                place = contact.unknown0;
                place.x += direction.x * 0.00001f;
                place.y += direction.y * 0.00001f;
                place.z += direction.z * 0.00001f;
                distance = first;
            }
        } else {
            place = Float4A(contact.unknown0.x + direction.x * along,
                            contact.unknown0.y + direction.y * along,
                            contact.unknown0.z + direction.z * along, contact.unknown0.w);
            distance = distanceBetween(section->position, place);
        }
        if (angle >= 0.0f) {
            /* only a place within the angle of the section's own ahead, both taken level */
            Vector01063ac0 toward(place.x - section->position.x, place.y - section->position.y,
                                  place.z - section->position.z, 1.0f);
            toward.normalize();
            if (toward.x != 0.0f || toward.y != 0.0f || toward.z != 0.0f) {
                const Float4A level = normalized(levelBy(section->unknown100, toward));
                if (level.x != 0.0f || level.y != 0.0f || level.z != 0.0f) {
                    if (fabsf(degreesBetween(level, VECTOR_Z.floats())) > angle)
                        continue;
                }
            }
        }
        /* INFERRED: the debug draw FUN_0021f350 has between its own two tests (leaf_0021f350.cpp), empty
         * here. Its trace is the order alone: the angle's test ends (0x20cfd4, 0x20cfdc) before the
         * distance is compared (0x20d02e); no argument is seen made. The loop's index is none of them: it is
         * a plain counter, asked for equality with the count (0x20d085). That the number is the triangle's, as
         * in FUN_0021f350, and that it is shown with +0xa8, as the grid's triangles are, is INFERRED too */
        debugDrawFound(distance, contact.unknownb4, section->unknowna8);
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
