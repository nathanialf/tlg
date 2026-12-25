/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_rigidbodyext.h"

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
    u8 unknown1c8[0xc8];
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

/* derived name: the function of the jobs FUN_0133dc50 makes (0x133dd3e): the rigid bodies the section
 * touches, each once, the grid filled from the mesh and from them, then the contacts */
// NONMATCHING: the walk over the grid (0x20c90c to 0x20c988) and what follows the search for
// contacts (0x20c9d2 to 0x20d1a9) are not written; the second question of the kind holds its answer
// the other way round (0x20c698, 0x20c6a7)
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

    section->contacts.removeAll();
    FUN_00a67170(&section->contacts, 0, &section->grid.found(), &section->unknownc0, unknown10,
                 unknown48);
}
