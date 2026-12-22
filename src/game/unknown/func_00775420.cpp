/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object00774760.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: FUN_00775420 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1594c93[26];
extern const char D_1594cad[19];

Name D_5817a30(D_1594c93, false);
Name D_5817a34(D_1594cad, false);

/* FUN_00774370: the block at +0x24 and the fields from +0x78 cleared, the
 * four at +0xa0 set to this file's VECTOR_W, the two names given and the
 * floats after them set */
Object00774560::Object00774560(const Name &name) : Object016b9108(name), unknown24()
{
    unknown78 = 0;
    unknown7c = 0.0f;
    unknown80 = 0.0f;
    unknown84 = 0.0f;
    unknown88 = 0.0f;
    unknown8c = 0;
    unknown90 = 0;
    unknown94 = 0;
    unknowna0 = VECTOR_W;
    unknownb0 = VECTOR_W;
    unknownc0 = VECTOR_W;
    unknownd0 = VECTOR_W;
    namee0 = D_5817a30;
    namee4 = D_5817a34;
    unknowne8 = 90.0f;
    unknownec = 1.0f;
    unknownf0 = 1.0f;
    unknownf4 = 0;
    unknownf8 = 0.0f;
}

/* derived names: three points or rotations and two members of the queries'
 * class, seven of them made by Object016ac7c8's constructor (0x705354 and
 * on): FUN_00774db0 sets the three to this file's VECTOR_W and resets both
 * members after their constructors (FUN_013455b0, called) */
struct Record00774db0 { /* derived name */
    Record00774db0();   /* FUN_00774db0 */

    Float4 unknown0;         /* +0x0 */
    Float4 unknown10;        /* +0x10 */
    Float4 unknown20;        /* +0x20 */
    Member013455b0 member30; /* +0x30 */
    Member013455b0 membere0; /* +0xe0 */
};

Record00774db0::Record00774db0()
    : unknown0(lanes(VECTOR_W)), unknown10(lanes(VECTOR_W)), unknown20(lanes(VECTOR_W))
{
    member30.reset();
    membere0.reset();
}

/* derived names: slot 6 of the vtable at 0x16acd78 (FUN_00774760) and of
 * the one at 0x16aca58 (FUN_00765630), one body, each reading this file's
 * VECTOR_W: the object made ready to start again. The block at +0x24 is
 * cleared, the object at +0x70 handed to FUN_0136b6f0, the length at +0x80
 * taken from the argument's float at +0x8 or, when that is negative, from
 * +0x7c, and the fields after it reset, the rotation at +0xa0 to VECTOR_W
 * (copied whole as plain floats, then lane by lane). Class and method
 * unknown; the fields' meaning is not traced. */
void FUN_0136b6f0(Object0136b6f0 *object); /* derived name */

/* derived name: the object at +0x70 reset: 1.0 then a zero block, -1 in
 * two places, this file's VECTOR_W copied four times (as plain floats,
 * then lane by lane), the array at +0xb0 emptied with its block released
 * and the reference at +0x100 emptied */
void FUN_0136b6f0(Object0136b6f0 *object)
{
    object->unknown0 = 1.0f;
    memset(object->unknown4, 0, sizeof(object->unknown4));
    object->unknown34 = -1;
    object->unknown70 = -1;
    object->unknown74 = 0;
    object->unknown78 = 0;
    object->unknown80 = 0;
    object->unknown90 = VECTOR_W;
    object->unknowna0 = VECTOR_W;
    object->arrayb0.clear();
    object->unknownc8 = 0;
    object->unknownd0 = VECTOR_W;
    object->unknowne0 = 0;
    object->unknownf0 = VECTOR_W;
    object->ref100.clear();
}

void FUN_00774760(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    memset(&self->unknown24, 0, sizeof(self->unknown24));
    FUN_0136b6f0(self->unknown70);
    self->unknown78 = 0;
    float length = start->length;
    if (length < 0.0f)
        length = self->unknown7c;
    self->length = length;
    self->unknown84 = 0.0f;
    self->unknown88 = 0.0f;
    self->unknown8c = 1;
    self->unknown90 = 1;
    self->unknown94 = 0;
    self->unknownf4 = 1;
    self->unknownf8 = 0.0f;
    const Float4A unit(VECTOR_W);
    self->rotation = unit;
}

/* FUN_00765630: the same body */
void FUN_00765630(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    memset(&self->unknown24, 0, sizeof(self->unknown24));
    FUN_0136b6f0(self->unknown70);
    self->unknown78 = 0;
    float length = start->length;
    if (length < 0.0f)
        length = self->unknown7c;
    self->length = length;
    self->unknown84 = 0.0f;
    self->unknown88 = 0.0f;
    self->unknown8c = 1;
    self->unknown90 = 1;
    self->unknown94 = 0;
    self->unknownf4 = 1;
    self->unknownf8 = 0.0f;
    const Float4A unit(VECTOR_W);
    self->rotation = unit;
}

/* derived names: slot 7 of the vtable at 0x16acd78: the pose not read; the
 * body's rotation and point both set to this file's VECTOR_W, each a copy of it as plain
 * floats taken after the body is read, then stored lane by lane (the body
 * and the constant read again for the second) */
void Object00774560::slot7(Pose0077bac0 *)
{
    unknown68->rotation = VECTOR_W;
    unknown68->position = VECTOR_W;
}

/* derived names: the overrides of slot 6 in the classes over 0x16acd78 that
 * read this file's VECTOR_W: each starts with the base's body (FUN_00774760,
 * inlined), then sets its own fields */
/* derived name: not traced; the tail of Object016ac990's slot 6 */
void FUN_007633f0(Object00774760 *self, const Start00774760 *start);

/* FUN_007640a0: slot 6 of the vtable at 0x16ac990 */
void FUN_007640a0(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknown4 = 1;
    self->unknown24.unknown8 = 1;
    self->unknown24.unknown2c = 1;
    self->unknown68->unknownc00->setUnknown60(0);
    self->unknown68->unknown22c8 = 0;
    FUN_007633f0(self, start);
}

/* derived names: Object016acf08's own int at +0x120 */
struct Object00777fb0 : public Object00774760 { /* derived name */
    u8 unknownfc[0x24];
    int unknown120; /* +0x120 */
};

/* FUN_00777fb0: slot 6 of the vtable at 0x16acf08 */
void FUN_00777fb0(Object00777fb0 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    if (self->unknown120)
        self->unknown24.unknown2c = 1;
}

/* FUN_00778f70: slot 6 of the vtable at 0x16ad098 */
void FUN_00778f70(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknownc = 1;
    self->unknown68->unknownc00->setUnknown60(0);
    self->unknown68->unknownc00->setUnknown64(self->unknown68->unknownb0c);
}

/* FUN_007792e0: slot 6 of the vtable at 0x16ad160 */
void FUN_007792e0(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknown0 = 1;
    self->unknown24.unknownc = 1;
    self->unknown68->unknownc00->setUnknown60(0);
    self->unknown68->unknownc00->setUnknown64(self->unknown68->unknownb0c);
}

/* derived names: Object016ad868's own int at +0x100 and point at +0x110 */
struct Object00799ae0 : public Object00774760 { /* derived name */
    u8 unknownfc[0x4];
    int unknown100; /* +0x100 */
    u8 unknown104[0xc];
    Float4A unknown110; /* +0x110 */
};

/* FUN_00799ae0: slot 6 of the vtable at 0x16ad868: the point at +0x110
 * the body's at +0x2120 when its int at +0x678 is 2, else the argument's at
 * +0xe0 */
void FUN_00799ae0(Object00799ae0 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknownc = 1;
    self->unknown24.unknown2c = 1;
    self->unknown24.requested = 1;
    const int value = self->unknown68->unknownb08;
    self->unknown68->unknownc00->setUnknown60(value);
    self->unknown68->unknownc00->setUnknown64(self->unknown68->unknownb0c);
    self->unknown100 = 0;
    if (self->unknown68->unknown678 == 2)
        self->unknown110 = self->unknown68->unknown2120;
    else
        self->unknown110 = start->unknowne0;
}

/* derived names: the movers' type (leaf_007a88e0.cpp); a mover's velocity
 * at +0x130 */
extern const Type00503fb0 *D_5946a58; /* derived name */

struct Mover0079cbe0 : Object01343880 { /* derived name */
    u8 unknown34[0xfc];
    Float4A velocity; /* +0x130 */
};

/* derived names: Object016ad9f8's own fields its slot 6 sets: a scale at
 * +0x100, a velocity at +0x110, the length again at +0x144 and the four
 * ints after it, the fixed scale at +0x160 (below zero: the argument's
 * object's two) */
struct Object0079cbe0 : public Object00774760 { /* derived name */
    u8 unknownfc[0x4];
    Float4A scale100;   /* +0x100 */
    Float4A unknown110; /* +0x110 */
    u8 unknown120[0x24];
    float unknown144; /* +0x144 */
    int unknown148;   /* +0x148 */
    int unknown14c;   /* +0x14c */
    int unknown150;   /* +0x150 */
    int unknown154;   /* +0x154 */
    u8 unknown158[0x8];
    float unknown160; /* +0x160 */
};

/* FUN_0079cbe0: slot 6 of the vtable at 0x16ad9f8: after the body's reset
 * and flags, the scale from the fixed one at +0x160 or, below zero, the
 * argument's object's two (1 without one), none below zero; the velocity
 * the argument's at +0x100, or, in the body's modes 42 to 45 with its kind
 * 2, 3 or 24, the argument's node's mover's scaled */
void FUN_0079cbe0(Object0079cbe0 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown144 = self->length;
    self->unknown148 = 0;
    self->unknown14c = 0;
    self->unknown150 = 0;
    self->unknown154 = 0;
    self->unknown24.unknown0 = 1;
    self->unknown24.unknownc = 1;
    self->unknown24.unknown28 = 1;
    self->unknown24.unknown2c = 1;
    const int value = self->unknown68->unknownb08;
    self->unknown68->unknownc00->setUnknown60(value);
    self->unknown68->unknownc00->setUnknown64(self->unknown68->unknownb0c);
    float high = 1.0f;
    float low = 1.0f;
    if (const Mode00785d40 *mode = start->unknown58) {
        low = mode->unknown140;
        high = mode->unknown144;
    }
    const float fixed = self->unknown160;
    if (!(fixed < 0.0f)) {
        low = fixed;
        high = fixed;
    }
    low = low > 0.0f ? low : 0.0f;
    high = high > 0.0f ? high : 0.0f;
    self->scale100 = Float4A(low, high, low, 1.0f);
    self->unknown110 = start->unknown100;
    const int mode = self->unknown68->unknown1c18;
    const int kind = self->unknown68->unknown678;
    if (mode >= 42 && mode <= 45 && (kind == 2 || kind == 3 || kind == 24) && start->node30) {
        if (const Mover0079cbe0 *mover =
                static_cast<const Mover0079cbe0 *>(start->node30->component(D_5946a58))) {
            self->unknown110 =
                Float4A(self->scale100.x * mover->velocity.x, self->scale100.y * mover->velocity.y,
                        self->scale100.z * mover->velocity.z, mover->velocity.w);
        }
    }
}

/* FUN_007a09d0: slot 6 of the vtable at 0x16adc50 */
void FUN_007a09d0(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknown0 = 1;
    self->unknown24.unknown4 = 1;
    self->unknown24.unknown8 = 1;
    self->unknown24.unknownc = 1;
    self->unknown24.unknown14 = 1;
    const int value = self->unknown68->unknownb08;
    self->unknown68->unknownc00->setUnknown60(value);
    self->unknown68->unknownc00->setUnknown64(self->unknown68->unknownb0c);
}

/* Slot 21: slot 20 given a copy of this file's VECTOR_W (as plain floats,
 * lane by lane) and the offset (0, lift, 0, 1), the lift the source's
 * +0x94 when below zero plus its +0x104, times the body's scale */
// NONMATCHING: the schedule of the constant's second half only: the base
// loads VECTOR_W+8 into rsi early (0x774b8c, among the offset's arithmetic)
// and forms the temporary's address last; the build forms the address early
// and loads both halves after the vtable's slot (37/43, same size)
int Object00774560::slot21(const Source00774b50 *source, const Vector0077bac0 &point, int flag)
{
    const float below = 0.0f < source->unknown94 ? 0.0f : source->unknown94;
    const Float4A offset(0.0f, (below + source->unknown104) * unknown68->unknownd0, 0.0f, 1.0f);
    return slot20(Float4A(VECTOR_W), point, offset, 1, flag);
}

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp); the
 * rotation that turns one direction into another, written into a rotation
 * as func_00751590.cpp's and leaf_00e7fe30.cpp's (the copy taken of it is a
 * lane copy of a 16-byte aligned value: two qword loads, four dword stores
 * at 0x774d51); a rotation's axis and angle in degrees (leaf_0134bb20.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
void FUN_00208b90(Float4A *rotation, float ax, float ay, float az, float bx, float by,
                  float bz);                                /* derived name */
float FUN_0134bb20(const Float4A &rotation, Float4A &axis); /* derived name */

/* derived names: the angle of the object at +0x70 kept toward a member of
 * the pose's group named as +0xe4: set when the member is first found, from
 * the rotation between this file's VECTOR_Y and VECTOR_Y turned back by the
 * pose's rotation after the body's (the product's conjugate, w kept), then
 * lowered by the pose's step times +0xe8 to no less than zero */
// NONMATCHING: 91/103 single-unit, 428 bytes as the base's (round 1194C, 3 compiles): the rotation's slot and
// its copy's are swapped (the base fills -0x80 and copies it to -0x70; func_00751590.cpp's 0x7518ce has the same
// open residual), and the step's product is made in xmm0 in the base (the angle read into xmm1)
void Object00774560::trackMember(const Pose0077bac0 *pose)
{
    int found = 0;
    if (const Group00790150 *group = pose->group) {
        for (unsigned i = 0; i < group->members.size(); ++i) {
            if (group->members.at(i)->name == namee4) {
                found = 1;
                break;
            }
        }
    }
    if (found) {
        if (unknown24.unknown0) {
            const float angle = unknown70->unknowne0 - unknowne8 * pose->unknown4;
            unknown70->unknowne0 = angle < 0.0f ? 0.0f : angle;
        } else {
            Float4A product;
            FUN_013439c0(&product, &pose->rotationd0, &unknown68->rotation);
            Float4A turned;
            FUN_01343bb0(&turned, Float4A(VECTOR_Y),
                         Float4A(-product.x, -product.y, -product.z, product.w));
            const Vector4 &up = VECTOR_Y;
            Float4A between;
            FUN_00208b90(&between, lane(up.v, 0), lane(up.v, 1), lane(up.v, 2), turned.x, turned.y,
                         turned.z);
            const Float4A rotation(between);
            Float4A axis;
            unknown70->unknowne0 = FUN_0134bb20(rotation, axis);
        }
    }
    unknown24.unknown0 = found;
}
