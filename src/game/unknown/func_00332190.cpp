/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a7978.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a8650.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_side00331ba0.h"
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
/* The direction is rotationSide's (rotation_side.cpp: a function of another
 * unit, in line here by the link, the flattening and the unit length inside
 * it: the base multiplies (unit * forwardX) * reach, a product made before
 * this unit's Reassociate saw the reach). The model and the joints' count
 * are read into locals: the count's load then stands with the two tests in
 * the block the lookup's paths join in (six instructions: the link's
 * JumpThreading sends the lookup's misses past it, and GVN puts the load on
 * the table's found path, `mov r9d, [r8 + 0x240]` at 0x331be6). */
void Object016a8650::placeAhead(const Object003319f0 *holder)
{
    const Model0148a5e0 *model = holder->skeleton.model;
    if (!model)
        return;
    const s16 index = holder->skeleton.jointIndex(D_57cdd08);
    const int count = model->joints.size();
    if (index < 0 || index >= count)
        return;
    const Joint0148a5e0 *joint = model->joints.at(index).get();
    if (!joint)
        return;
    float reach;
    switch (D_57c9390->unknown38->unknown8f8->stage) {
    case 0:
        reach = param_tailSrcZOffsetShort;
        break;
    case 1:
        reach = param_tailSrcZOffsetMiddle;
        break;
    case 2:
        reach = param_tailSrcZOffsetLong;
        break;
    default:
        reach = 0.0f;
        break;
    }
    const Float4A side = rotationSide(joint->unknown140.xyzw);
    const Float4 &position = joint->position();
    tailSrcPos = FieldVector(side.x * reach + position.x, position.y, side.z * reach + position.z,
                             position.w);
}

/* leaf_00aa9b10.cpp: the objects listed from a key */
void FUN_00aa9b10(Links00aabe40 *links, Array05943280<Object016b9108 *> *found, unsigned key,
                  int unknown, int all);

/* whether the holder is linked under D_57cdccc: in the modes that look for
 * it (+0x24 set with +0x2c at 1 or 2, or +0x24 clear with +0x30 or +0x34
 * set), whether its links list any object from that name (FUN_00aa9b10,
 * every one); otherwise not while the links' +0xe8 is set and the object
 * held at +0x770 has bit 0 of its +0x50 (read through the reference
 * unchecked: `test byte [0x50], 1` at 0x32f369 on the empty one), else
 * whether the links' object at +0x28 carries that name */
// NONMATCHING: 463 bytes for 502 in a mini with leaf_00ebf3f0, func_00c14bc0 and leaf_0139e0d0 (the
// heap index and the thread flag there through __tls_get_addr, not the base's fs:[0] form; round 2024S,
// 2 compiles, 2 minis). Equal in kind: the mode tests, the array's block, the count kept over the
// release (`mov ebx, [rbp-0x48]`), the reference raised, read and released before the name's test.
// Left: the base threads both tests through: the empty reference goes straight to its own copy of
// the flag's read (`test byte [0x50], 1` at 0x32f369) without the release, and every path ends in
// `ebx` 1 or 0 by branches (0x32f344, 0x32f3f7); this build tests the reference again before the
// release and ends in `test ebx, ebx; setne`. Lead: the result a branch at the source (a return per
// arm) in the shape that keeps the count live over the array's release.
int Object016a8650::FUN_0032f230(const Object003319f0 *holder) const
{
    unsigned found = 0;
    if (state ? mode2 == 1 || mode2 == 2 : reqFreeMode || reqBattleMode) {
        Array05943280<Object016b9108 *> objects;
        FUN_00aa9b10(holder->record, &objects, D_57cdccc.index, 0, 1);
        found = objects.size();
    } else if (!holder->heldOff()) {
        const Object00aabe40 *linked = holder->record->unknown28.get();
        if (linked && linked->type == D_57cdccc)
            found = 1;
    }
    return found != 0;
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
    if (isPlayingPulseAnim)
        holder->names.add(D_57cdd04);
    if (liftTailElapsedTime > 0.0f)
        holder->names.add(D_57cdcc4);
    FUN_002307d0(D_57c9390->unknown38->unknown8c8);
    FUN_00331db0(holder);
    holder->flags &= ~1;
    if (state == 2 && FUN_0032f230(holder)) {
        targetPosAtCancel = targetPos;
        aiPosAtCancel = holder->position;
    } else {
        targetPosAtCancel = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
        aiPosAtCancel = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    finishedElapsedTime = 0.0f;
    reset();
}
