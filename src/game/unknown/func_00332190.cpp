/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a7978.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a8650.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00332190 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 27 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15654c6[42];
extern const char D_15654f0[42];
extern const char D_156551a[47];
extern const char D_1565549[47];
extern const char D_1565578[43];
extern const char D_15655a3[39];
extern const char D_15655ca[38];
extern const char D_15655f0[47];
extern const char D_156561f[41];
extern const char D_1565648[50];
extern const char D_156567a[36];
extern const char D_156569e[35];
extern const char D_15656c1[37];
extern const char D_15656e6[39];
extern const char D_156570d[37];
extern const char D_1565732[16];
extern const char D_1565742[22];
extern const char D_1565758[29];
extern const char D_1565775[32];
extern const char D_1565795[16];
extern const char D_15657a5[17];
extern const char D_15657b6[30];
extern const char D_15657d4[29];
extern const char D_15ca420[7];
extern const char D_15cb0f3[13];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cde60(D_15cb5dd, false);
Name D_57cdccc(D_15cb5e6, false);
Name D_57cdcb4(D_15ca420, false);
Name D_57cdd20(D_15654c6);
Name D_57cdd24(D_15654f0);
Name D_57cdd28(D_156551a);
Name D_57cdd2c(D_1565549);
Name D_57cdd30(D_1565578);
Name D_57cdcc8(D_15655a3);
Name D_57cdcfc(D_15655ca);
Name D_57cdcb0(D_15655f0);
Name D_57cdd04(D_156561f);
Name D_57cdd00(D_1565648);
Name D_57cdcd0(D_156567a);
Name D_57cde64(D_156569e);
Name D_57cdcc4(D_15656c1);
Name D_57cdcf8(D_15656e6);
Name D_57cdcf4(D_156570d);
Name D_57cdc98(D_1565732);
Name D_57cdc9c(D_1565742);
Name D_57cdca0(D_1565758);
Name D_57cdca4(D_1565775);
Name D_57cdca8(D_1565795);
Name D_57cdcac(D_15657a5);
Name D_57cdd08(D_15cb0f3);
Name D_57cdd34(D_15657b6);
Name D_57cdd38(D_15657d4);

/* derived names: FUN_00331950 passes the member at +0xd8 of its second
 * argument to FUN_01344a20 with one of this file's names by the kind at +0x70
 * (an eight-case jump table, 0x1557df8): 1 D_57cdd20, 2 D_57cdd24, 3 and 5
 * D_57cdd28, 4 and 6 D_57cdd2c, 7 D_57cdd30, 8 the object's own name at +0x84
 * when it is not empty; any other kind does nothing. Class and method
 * unknown. */
struct Object00331950 /* derived name */
{
    u8 unknown0[0x70];
    int kind; /* +0x70 */ /* derived name */
    u8 unknown74[0x10];
    Name name; /* +0x84 */ /* derived name */
};

struct Target00331950 /* derived name */
{
    u8 unknown0[0xd8];
    Array05943280<Name> unknownd8; /* +0xd8: the names FUN_01344a20 appends to */
};

void FUN_00331950(const Object00331950 *self, Target00331950 *target) /* derived name */
{
    switch (self->kind) {
    case 1:
        target->unknownd8.add(D_57cdd20);
        break;
    case 2:
        target->unknownd8.add(D_57cdd24);
        break;
    case 3:
    case 5:
        target->unknownd8.add(D_57cdd28);
        break;
    case 4:
    case 6:
        target->unknownd8.add(D_57cdd2c);
        break;
    case 7:
        target->unknownd8.add(D_57cdd30);
        break;
    case 8:
        if (self->name.index != 0)
            target->unknownd8.add(self->name);
        break;
    }
}

/* derived names: the objects FUN_003319f0 and FUN_00331db0 look for among
 * the children of their holder: of the type D_57cb390 points to (or one
 * derived from it), told apart by the name at +0x210; the one found is
 * taken as of the type D_57cb398 points to. Its word at +0x288 holds a
 * mode in bits 1 and 2. */
class Volume003319f0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x50];
    int mode; /* +0x288 */ /* derived name */
};

extern Type00503fb0 *D_57cb390;       /* derived name */
extern Type00503fb0 *D_57cb398;       /* derived name */
extern const Type00503fb0 *D_57cb848; /* derived name: the type looked up */

/* derived name: the holder's first child of the type D_57cb390 points to
 * whose name is `name`, as of the type D_57cb398 points to (null when it is
 * not one, or when none is found) */
static Volume003319f0 *findVolume(Holder003319f0 *holder, const Name &name) /* derived name */
{
    for (unsigned i = 0; i < holder->children.size(); ++i) {
        Object016b85e0 *child = holder->children.at(i);
        if (child->isKindOf(D_57cb390) && name == child->name210)
            return child->isKindOf(D_57cb398) ? static_cast<Volume003319f0 *>(child) : 0;
    }
    return 0;
}

/* derived names: the two volumes named D_57cdd34 and D_57cdd38 set to mode
 * 2 (FUN_003319f0) or 4 (FUN_00331db0), after the key at 0x57cb848 is
 * looked up in the owner at +0x28 (its answer not used) */
void FUN_003319f0(Object003319f0 *self) /* derived name */
{
    FUN_00c57870(self->unknown28, D_57cb848, 0);
    Volume003319f0 *first = findVolume(self->holder, D_57cdd34);
    Volume003319f0 *second = findVolume(self->holder, D_57cdd38);
    if (first)
        first->mode = (first->mode & ~6) | 2;
    if (second)
        second->mode = (second->mode & ~6) | 2;
}

void FUN_00331db0(Object003319f0 *self) /* derived name */
{
    FUN_00c57870(self->unknown28, D_57cb848, 0);
    Volume003319f0 *first = findVolume(self->holder, D_57cdd34);
    Volume003319f0 *second = findVolume(self->holder, D_57cdd38);
    if (first)
        first->mode = (first->mode & ~6) | 4;
    if (second)
        second->mode = (second->mode & ~6) | 4;
}

/* derived names: the stage of the object at +0x8f8 of D_57c9390's member
 * at +0x38, and the object at +0x8c8 FUN_0032f430 hands to FUN_002307d0 */

struct Grown00331ba0 { /* derived name */
    u8 unknown0[0x24];
    int stage; /* +0x24 */
};

struct Member00331ba0 { /* derived name */
    u8 unknown0[0x8c8];
    Object016a7978 *unknown8c8; /* +0x8c8 */
    u8 unknown8d0[0x28];
    Grown00331ba0 *unknown8f8; /* +0x8f8 */
};

struct Game00331ba0 { /* derived name */
    u8 unknown0[0x38];
    Member00331ba0 *unknown38; /* +0x38 */
};

extern Game00331ba0 *D_57c9390;

/* derived names: the point ahead of the joint D_57cdd08 names: the joint's
 * forward axis (its rotation's x axis) flattened to the ground and made a
 * unit vector, times the reach of the stage, added to the joint's position
 * at +0xa0; nothing without the joint */
// NONMATCHING: 15/111 in the module, 502 bytes against 521 (round 667B). (1) The joints' count for the bound test:
// the base loads it once in the table's found path (`mov r9d, [r8+0x240]` before the index's `movzx`) and compares
// the register (GVN's PRE of the load the linear search already holds), the build compares the memory again. (2)
// The products: the base multiplies (unit * forwardX) * reach with the stage's switch before the rotation's math;
// this order gives (forwardX * reach) * unit (Reassociate ranks the reach's phi lowest), the math written first
// gives the base's products but puts the switch after it.
// Round 1687E (read, no compile): Reassociate builds ((lowest * next) * highest); the base's (unit * forwardX) * reach
// with the reach's phi made BEFORE the math is not one reassociated product: unit * forwardX was already a value when
// the unit's Reassociate ran (a normalized direction returned by a function that is a call at the unit stage and
// in line after the link, as rotationFront is for the z axis: tlg_game_front0042da30.h). Here the direction is the
// rotation's X axis flattened (x*x - y*y - z*z + w*w and 2 * (z*x - w*y), over the squared length). Next: scan the
// base for a second site of this body (e1687/scan_zaxis.py's method); two sites allow the out-of-line form.
void Object016a8650::placeAhead(const Object003319f0 *holder)
{
    if (!holder->skeleton.model)
        return;
    const s16 index = holder->skeleton.jointIndex(D_57cdd08);
    if (index < 0 || index >= (int)holder->skeleton.model->joints.size())
        return;
    const Joint0148a5e0 *joint = holder->skeleton.model->joints.at(index);
    if (!joint)
        return;
    float reach;
    switch (D_57c9390->unknown38->unknown8f8->stage) {
    case 0:
        reach = reach2778[0];
        break;
    case 1:
        reach = reach2778[1];
        break;
    case 2:
        reach = reach2778[2];
        break;
    default:
        reach = 0.0f;
        break;
    }
    const float x = joint->rotation().x;
    const float y = joint->rotation().y;
    const float z = joint->rotation().z;
    const float w = joint->rotation().w;
    const float scale = 1.0f / (x * x + y * y + z * z + w * w);
    const float forwardX = (x * x - y * y - z * z + w * w) * scale;
    const float forwardZ = 2.0f * (z * x - w * y) * scale;
    const float lengthSquared = forwardX * forwardX + forwardZ * forwardZ;
    const float unit =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 &position = joint->position();
    unknownA0.set(position.x + unit * forwardX * reach, position.y,
                  position.z + unit * forwardZ * reach, position.w);
}

void FUN_002307d0(Object016a7978 *self); /* derived name */

/* derived names: the holder let go: its names gain D_57cdd04 when +0x4c is
 * set and D_57cdcc4 when +0x60 is above zero, the world's object at +0x8c8
 * is handed to FUN_002307d0, the holder's two volumes set to mode 4
 * (FUN_00331db0) and bit 0 of its +0x43c cleared; with +0x24 at 2 and the
 * holder linked (FUN_0032f230) the point at +0x26f0 and the holder's position are kept at
 * +0x2720 and +0x2730, else both zero; then +0x40 cleared and the object
 * reset (a jump to FUN_0032f0b0) */
void Object016a8650::release(Object003319f0 *holder)
{
    if (unknown4c)
        holder->names.add(D_57cdd04);
    if (unknown60 > 0.0f)
        holder->names.add(D_57cdcc4);
    FUN_002307d0(D_57c9390->unknown38->unknown8c8);
    FUN_00331db0(holder);
    holder->flags &= ~1;
    if (unknown24 == 2 && FUN_0032f230(holder)) {
        unknown2720 = unknown26f0;
        unknown2730 = holder->position;
    } else {
        unknown2720.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown2730.set(0.0f, 0.0f, 0.0f, 0.0f);
    }
    unknown40 = 0.0f;
    reset();
}
