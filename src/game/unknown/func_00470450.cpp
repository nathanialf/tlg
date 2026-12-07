/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_command003e4440.h"
#include "tlg_libc.h"

/* derived names: FUN_00470450 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 37 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_14b90ca[6];
extern const char D_156bcfc[11];
extern const char D_156bd07[14];
extern const char D_156bd15[18];
extern const char D_156bd27[13];
extern const char D_156bd34[10];
extern const char D_156bd3e[10];
extern const char D_156bd48[12];
extern const char D_156bd54[13];
extern const char D_156bd61[10];
extern const char D_156bd6b[11];
extern const char D_156bd76[18];
extern const char D_156bd88[19];
extern const char D_156bd9b[21];
extern const char D_156bdb0[33];
extern const char D_156bdd1[18];
extern const char D_156bde3[7];
extern const char D_156d8d6[20];
extern const char D_156e79a[20];
extern const char D_158acee[9];
extern const char D_15a61f5[5];
extern const char D_15a65db[13];
extern const char D_15a6751[12];
extern const char D_15a8334[8];
extern const char D_15a8d8d[7];
extern const char D_15abd36[8];
extern const char D_15abf74[29];
extern const char D_15ae08f[9];
extern const char D_15b9aaa[7];
extern const char D_15bd10e[5];
extern const char D_15be009[5];
extern const char D_15c287c[5];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d5950(D_15cb5dd, false);
Name D_57d5954(D_15cb5e6, false);
Name D_57d5958(D_15ca420, false);
Name D_57d57b0(D_15cb5dd, false);
Name D_57d57f0(D_15c287c, false);
Name D_57d57f4(D_15a61f5, false);
Name D_57d580c(D_156bcfc, false);
Name D_57d5808(D_15be009, false);
Name D_57d5804(D_15bd10e, false);
Name D_57d5800(D_156bd07, false);
Name D_57d57b4(D_15abd36, false);
Name D_57d57b8(D_158acee, false);
Name D_57d57e0(D_156bd15, false);
Name D_57d5788(D_14b90ca, false);
Name D_57d578c(D_15b9aaa, false);
Name D_57d5790(D_156bd27, false);
Name D_57d57e4(D_15ae08f, false);
Name D_57d57e8(D_156bd34, false);
Name D_57d57ec(D_156bd3e, false);
Name D_57d595c(D_156e79a, false);
Name D_57d57bc(D_156bd48, false);
Name D_57d57c0(D_156bd54, false);
Name D_57d57c4(D_156bd61, false);
Name D_57d57c8(D_156bd6b, false);
Name D_57d57cc(D_156bd76, false);
Name D_57d57d0(D_156bd88, false);
Name D_57d57d4(D_156bd9b, false);
Name D_57d57d8(D_156bdb0, false);
Name D_57d57dc(D_156bdd1, false);
Name D_57d57f8(D_156bde3, false);
Name D_57d57fc(D_15a8334, false);
Name D_57d5960(D_15abf74, false);
Name D_57d5834(D_15a65db, false);
Name D_57d5830(D_15a6751, false);
Name D_57d5838(D_15a8d8d, false);
Name D_57d583c(D_156d8d6, false);
Name D_57d5840;

/* derived names: the script C function FUN_0046cb30: reads its first two
 * arguments as nodes (objects of the type D_5939080 points to, as
 * leaf_0046b9f0.cpp's) and the third as a boolean. With the game's record
 * at +0x8 of the record at +0x900 (and its object at +0x28) and both
 * nodes, each character of the record's list at +0x18 whose position (its
 * part's, when it has one that is shown, else its own) lies on the side of
 * the line from the first node to the second that the boolean names, seen
 * from above, is handed to FUN_00ad7ec0 with that object and 3. Returns 0. */
/* the node: its position at +0x120 */
class Node0046cb30 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xfc];
    Float4Data position; /* +0x120 */
};

/* the part's shape: slot 5 whether it is attached, its owner at +0x30
 * (bit 0 of its +0x5c), a byte at +0x3c and its position at +0x40 */
class Owner0046cb30 /* derived name */
{
  public:
    u8 unknown0[0x5c];
    int unknown5c; /* +0x5c */
};

class Shape0046cb30 /* derived name */
{
  public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual bool attached(); /* derived name */

    /* whether the shape holds the part (func_00accf60.cpp's Part00accf60) */
    bool holds() /* derived name */
    {
        return attached() && owner && (unknown3c || (owner->unknown5c & 1));
    }

    u8 unknown8[0x28];
    Owner0046cb30 *owner; /* +0x30 */
    u8 unknown38[0x4];
    bool unknown3c; /* +0x3c */
    u8 unknown3d[0x3];
    Float4Data position; /* +0x40 */
};

/* the part: its position at +0x30, its shape at +0x50, flags at +0x58 and
 * +0x5c */
struct Part0046cb30 { /* derived name */

    /* bit 0 of the flags at +0x58; unless bit 3 of +0x5c is set, also
     * neither bit 8 of +0x58 nor bits 0 and 1 of +0x5c (func_00accf60.cpp's
     * Target00accf60) */
    bool ready() const /* derived name */
    {
        if (!(unknown5c & 8) && ((unknown58 & 0x100) || (unknown5c & 3)))
            return false;
        return unknown58 & 1;
    }

    u8 unknown0[0x30];
    Float4Data position; /* +0x30 */
    u8 unknown40[0x10];
    Shape0046cb30 *shape; /* +0x50 */
    int unknown58;        /* +0x58 */
    int unknown5c;        /* +0x5c */
};

struct Model0046cb30 { /* derived name */
    u8 unknown0[0x40];
    Part0046cb30 *part; /* +0x40 */
};

/* the character: its position at +0x50, its model at +0x350 and the object
 * at +0xd68 */
struct Character0046cb30 { /* derived name */
    u8 unknown0[0x50];
    Float4Data position; /* +0x50 */
    u8 unknown60[0x2f0];
    Model0046cb30 *model; /* +0x350 */
    u8 unknown358[0xa10];
    Object016b9108 *unknownd68; /* +0xd68 */
};

struct Game0046cb30 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *unknown28; /* +0x28 */
};

struct Record057c9390_38_900 { /* derived name */
    u8 unknown0[0x8];
    Game0046cb30 *game; /* +0x8 */
    u8 unknown10[0x8];
    Array05943280<Character0046cb30 *> characters; /* +0x18 */
};

struct Record057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Record057c9390_38_900 *unknown900; /* +0x900 */
};

struct Record057c9390 { /* derived name */
    u8 unknown0[0x38];
    Record057c9390_38 *unknown38; /* +0x38 */
};

extern Record057c9390 *D_57c9390;
extern Type00503fb0 *D_5939080; /* derived name: the node's type */

void FUN_00ad7ec0(const Object016b9108 *from, const Object016b9108 *to,
                  int value); /* derived name */

/* derived name: the object an argument of the frame holds (leaf_0046b9f0.cpp's) */
static inline Object016b9108 *objectArgument(lua_State *state, int argument)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, argument);
    FUN_00c8c290(&reader, &object);
    return object;
}

/* derived name: lane by lane, `a`'s where `value` is under the limit's lane,
 * else `b`'s */
static inline Vector4 selectBelow(float value, const Vector4 &limit, const Vector4 &a,
                                  const Vector4 &b)
{
    Vector4 result;
    for (int i = 0; i < 4; ++i)
        lane(result.v, i) = value < lane(limit.v, i) ? lane(a.v, i) : lane(b.v, i);
    return result;
}

/* derived name: the direction from one point to another in x, y and z (the
 * second point's w kept, divided too), over this file's constants: divided
 * lane by lane by the length, or by VECTOR_ONE's lane and then zero where
 * the length is under VECTOR_EPSILON's */
static inline Vec4 directionOf(const Float4Data &from, const Float4Data &to)
{
    const float x = to.x - from.x;
    const float y = to.y - from.y;
    const float z = to.z - from.z;
    const Vector4 difference(x, y, z, to.w);
    const float length = sqrtf(x * x + y * y + z * z);
    const Vector4 divisor =
        selectBelow(length, VECTOR_EPSILON, VECTOR_ONE, Vector4(length, length, length, length));
    Vector4 quotient;
    for (int i = 0; i < 4; ++i)
        lane(quotient.v, i) = lane(difference.v, i) / lane(divisor.v, i);
    return selectBelow(length, VECTOR_EPSILON, Vector4(), quotient).v;
}

// NONMATCHING: two classes (1512 bytes, base 1559): the base tests the game record, then the first
// node, then the second, before the target; this build merges the three tests into one condition
// and tests the record last (written in either order of the nodes); and the base subtracts the
// first node's x, y and z from the position in each arm (the part's, the character's own) with
// only the w read through a pointer after the join, where this build joins the position's
// pointer first. The direction itself (directionOf, selectBelow) is the base's. 120/352 in a mini
// with func_00503fb0.cpp; the casts through an inline helper (cookbook 16862) give the same
// (round 1587B, one compile, reverted).
int FUN_0046cb30(lua_State *state) /* derived name */
{
    Object016b9108 *first = objectArgument(state, 0);
    Node0046cb30 *from =
        first && first->isKindOf(D_5939080) ? static_cast<Node0046cb30 *>(first) : 0;
    Object016b9108 *second = objectArgument(state, 1);
    Node0046cb30 *to =
        second && second->isKindOf(D_5939080) ? static_cast<Node0046cb30 *>(second) : 0;
    const bool left = toBoolean(state, 3); /* derived name */
    Record057c9390_38_900 *record = D_57c9390->unknown38->unknown900;
    Game0046cb30 *game = record->game;
    if (!game || !from || !to)
        return 0;
    Object016b9108 *target = game->unknown28;
    if (!target)
        return 0;
    const Vec4 line = directionOf(from->position, to->position);
    const float lineX = lane(line, 0);
    const float lineZ = lane(line, 2);
    for (Character0046cb30 *character : record->characters) {
        const Float4Data *position = &character->position;
        if (Part0046cb30 *part = character->model->part) {
            if (part->shape->holds() || !part->ready())
                continue;
            position = part->unknown58 & 0x80 ? &part->position : &part->shape->position;
        }
        const Vec4 direction = directionOf(from->position, *position);
        if ((lineX * lane(direction, 2) - lineZ * lane(direction, 0) >= 0.0f) != left)
            FUN_00ad7ec0(character->unknownd68, target, 3);
    }
    return 0;
}
