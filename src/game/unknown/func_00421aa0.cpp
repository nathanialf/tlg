/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <new>

#include "tlg_types.h"
#include "tlg_game_creation.h"
#include "tlg_game_direction.h"
#include "tlg_game_object016a9838.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016cacb8.h"
#include "tlg_game_name.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_up0078e160.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00421aa0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt). Then, in declaration order, 32 names
 * from strings, each registered with Name's destructor (0x1331800), and 5
 * lists, each destroyed by the array destructor the compiler writes for it
 * (0x422b90, 0x422c90, 0x422d50, 0x422da0, 0x422e10). What reads them is not
 * traced. */

/* an entry of 8 bytes, the name first: the initializer stores the name
 * only, and the destructor releases the name only (the second word not
 * traced) */
struct Entry00421aa0 { /* derived name */

    template <size_t N> Entry00421aa0(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

extern const char D_156a10e[15];
extern const char D_156a15c[19];
extern const char D_156a16f[22];
extern const char D_156a185[16];
extern const char D_156a195[23];
extern const char D_156a1ac[18];
extern const char D_156a1be[17];
extern const char D_156a1cf[9];
extern const char D_156a1d8[15];
extern const char D_156a1e7[15];
extern const char D_156a1f6[19];
extern const char D_156a209[17];
extern const char D_156a21a[17];
extern const char D_156a22b[19];
extern const char D_156a23e[37];
extern const char D_156a263[44];
extern const char D_156a28f[16];
extern const char D_156a29f[39];
extern const char D_156a2c6[38];
extern const char D_156a2ec[13];
extern const char D_156a2f9[37];
extern const char D_156a31e[44];
extern const char D_156a34a[17];
extern const char D_156a35b[19];
extern const char D_156a36e[20];
extern const char D_156a382[11];
extern const char D_156a38d[12];
extern const char D_156a399[30];
extern const char D_156a3b7[34];
extern const char D_156a3d9[30];
extern const char D_156a3f7[34];
extern const char D_156a419[11];
extern const char D_156a424[11];
extern const char D_156a42f[11];
extern const char D_156a43a[11];
extern const char D_156a445[11];
extern const char D_156a450[11];
extern const char D_156a45b[11];
extern const char D_156a466[11];
extern const char D_156a471[11];
extern const char D_156a47c[11];
extern const char D_156a487[11];
extern const char D_156a492[11];
extern const char D_156a49d[11];
extern const char D_156a4a8[11];
extern const char D_156a4b3[11];
extern const char D_156a4be[11];
extern const char D_156a4c9[11];
extern const char D_156a4d4[11];
extern const char D_156a4df[11];
extern const char D_156a4ea[11];
extern const char D_156a4f5[11];
extern const char D_156a500[11];
extern const char D_156a50b[11];
extern const char D_156a516[11];
extern const char D_156a521[12];
extern const char D_156a52d[18];
extern const char D_156a53f[18];
extern const char D_156a551[16];
extern const char D_156a561[16];
extern const char D_156a571[15];
extern const char D_156a580[15];
extern const char D_156a58f[40];
extern const char D_1597f15[62];
extern const char D_159bc31[38];
extern const char D_15a6f3f[13];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15c8db4[7];
extern const char D_15ca420[7];
extern const char D_15cb254[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d3f44(D_15cb5dd, false);
Name D_57d3f58(D_15cb5e6, false);
Name D_57d3f5c(D_15c627c);
Name D_57d3f54(D_15c62a5);
Name D_57d4260(D_15ca420, false);
Name D_57d3f50(D_15a6f3f);

static Name D_57d4080[] = {Name(D_156a15c), Name(D_156a16f), Name(D_156a185), Name(D_156a195)};

static Entry00421aa0 D_57d4090[] = {D_156a1ac, D_156a10e, D_156a1be};

static Name D_57d4070[] = {Name(D_156a1cf)};

Name D_57d4264(D_156a1d8);
Name D_57d4268(D_156a1e7);
Name D_57d426c(D_156a1f6);
Name D_57d4270(D_156a209);
Name D_57d4274(D_156a21a);
Name D_57d3f48(D_156a22b);
Name D_57d3f4c(D_156a23e);
Name D_57d3f40(D_156a263);
Name D_57d3f64(D_156a28f);
Name D_57d3f68(D_156a29f);
Name D_57d3f60(D_156a2c6);
Name D_57d3f70(D_156a2ec);
Name D_57d3f74(D_156a2f9);
Name D_57d3f6c(D_156a31e);
Name D_57d4164(D_15cb254);
Name D_57d4168(D_156a34a);
Name D_57d4278(D_156a35b);
Name D_57d427c(D_156a36e);
Name D_57d415c(D_156a382);
Name D_57d4160(D_156a38d);
Name D_57d3f78(D_156a399);
Name D_57d3f80(D_156a3b7);
Name D_57d3f7c(D_156a3d9);
Name D_57d3f84(D_156a3f7);

static Name D_57d3f90[] = {Name(D_156a419), Name(D_156a424), Name(D_156a42f), Name(D_156a43a),
                           Name(D_156a445), Name(D_156a450), Name(D_156a45b), Name(D_156a466),
                           Name(D_156a471), Name(D_156a47c), Name(D_156a487), Name(D_156a492),
                           Name(D_156a49d), Name(D_156a4a8), Name(D_156a4b3), Name(D_156a4be),
                           Name(D_156a4c9), Name(D_156a4d4), Name(D_156a4df), Name(D_156a4ea),
                           Name(D_156a4f5), Name(D_156a500), Name(D_156a50b), Name(D_156a516),
                           Name(D_156a521), Name(D_156a52d), Name(D_156a53f), Name(D_156a551),
                           Name(D_156a561), Name(D_156a571), Name(D_156a580)};

static Entry00421aa0 D_57d4010[] = {D_15c8db4, D_1597f15};

Name D_57d40a4(D_156a58f, false);
Name D_57d406c(D_159bc31, false);

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z);         /* derived name */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: what is in front by three angles: the front of the rotation
 * they make, a local here (one slot of the frame at both sites, rbp-0x40,
 * which the lengths of normalizedOr share: 0x41682b, 0x416a17, 0x416b01) */
static inline Float4A frontOfAngles(const Float4A &angles)
{
    Float4A q;
    FUN_0020c3b0(&q, angles.x, angles.y, angles.z);
    return frontOf(q);
}

/* derived names: the direction looked in. By itself the front of the
 * rotation the angles make; from the place of +0x3a0 the way to the point of
 * +0x3c0 (this file's VECTOR_Z where the two are one), or without one what is
 * up for the place; else the front turned by the node of +0x30. The function
 * stands in this file as it reads its copies of VECTOR_Z, VECTOR_EPSILON and
 * VECTOR_ONE (0x57d3f30, 0x57d4020, 0x57d4030) */
void Object016a9838::FUN_00416810(Float4A &out, const Object016a9838 &instruction)
{
    /* the function's own, not the arm's: the two arms below store their last lane each for
     * itself (0x416ad3, 0x416c44), and where a local's life ends behind them the compiler makes
     * one store of the two */
    Float4A turned;
    out = frontOfAngles(instruction.anglesa0);
    if (instruction.unknown400) {
        /* kept over the call (r13, 0x4168fa to 0x416985); the arm below reads
         * +0x3a0 again (0x416bb6) */
        const Place016a9838 &place = *instruction.reference3a0.get();
        FUN_01343bb0(&turned, instruction.offset3b0, place.rotation.xyzw);
        if (instruction.unknown3f8)
            out = normalizedOr(instruction.position3c0 - (turned + place.position),
                               Float4A(VECTOR_Z));
        else
            out = rotationUp(instruction.reference3a0.get()->rotation.xyzw);
    } else if (instruction.reference30.get()) {
        FUN_01343bb0(&out, frontOfAngles(instruction.anglesa0),
                     instruction.reference30.get()->unknown140.xyzw);
    }
}

/* FUN_004200e0 (tlg_game_object016a9838.h): node2a0 put where +0xb0 says: a
 * little back from +0x130 along +0x140 where +0x154 is set, else at +0x110,
 * looked at from +0x100 (this file's VECTOR_Z, 0x57d3f30, where the two are
 * one). It stands in this file as it reads its copies of VECTOR_Z,
 * VECTOR_EPSILON and VECTOR_ONE, as FUN_00416810 does */
// NONMATCHING: 827 bytes for 818, 23 of 155 instructions equal in place (linked mini, round 2948D, r704). +0x108 is kept in a
// register from both arms here; the base reads it again behind them.
void Object016a9838::FUN_004200e0()
{
    if (unknown28c & 0x18)
        return;
    if (unknown154) {
        positionb0 = position130 - direction140 * std::min(distance150, 0.01f);
        directione0 = direction120;
    } else {
        positionb0 = position110;
        directione0 = normalizedOr(position110 - position100, Float4A(VECTOR_Z));
    }
    positionc0 = position100 + direction140 * 5.0f;
    positiond0 = position110;
    if (node2a0.get())
        FUN_00c57c10(node2a0.get(), &positionb0);
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x57d3a90]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57d3a90;

/* derived name: the creator of Object016cacb8, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x50 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. It
 * lives in this file: the constructor copies this file's VECTOR_W
 * (0x57d3f20, config/header_statics.base.txt), as FUN_00e63af0 does its
 * own in func_00e63c90.cpp. This unit creates the object,
 * so it emits the class's vtable and its two destructors (FUN_01350410 and
 * FUN_01350530, defined in the header). */
Object016b9108 *FUN_00421900(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cacb8));
    D_59458a4.lock();
    D_59458a8 = D_57d3a90;
    return new (memory) Object016cacb8(name);
}
