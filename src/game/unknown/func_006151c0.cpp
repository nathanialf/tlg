/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_name.h"
#include "tlg_game_object016abd90.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_direction.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9e98.h"
#include "tlg_game_object016ba2c8.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: FUN_006151c0 is this file's static initializer. Among its
 * objects are, after the vector constants of tlg_game_vector.h
 * (config/header_statics.base.txt), 4 names, the file's static Object016abd90
 * (its vtable stored; its empty destructor's registration is dropped in the
 * module), 1 list of names built from strings, each destroyed by the array
 * destructor the compiler writes for it (0x616bd0), then 6 more names, each
 * name registered with Name's destructor (0x1331800). */

extern const char D_14ccccc[10];
extern const char D_15895c1[9];
extern const char D_15895ca[8];
extern const char D_15895d2[26];
extern const char D_15895ec[26];
extern const char D_1596df4[5];
extern const char D_15be60a[5];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15895a8[5];
extern const char D_15895ad[7];
extern const char D_15895b4[4];
extern const char D_15895b8[9];
extern const char D_15b8a5c[8];

Name D_580e870(D_15cb5dd, false);
Name D_580e874(D_15cb5e6, false);
Name D_580e878(D_15c627c);
Name D_580e87c(D_15c62a5);
Object016abd90 D_580e6b0;
static Name D_580e6d0[] = {Name(D_15895a8), Name(D_15895ad), Name(D_15895b4),
                           Name(D_15895b8), Name(D_14ccccc), Name(D_15b8a5c)};
Name D_580e768(D_1596df4);
Name D_580e764(D_15be60a);
Name D_580e770(D_15895c1);
Name D_580e76c(D_15895ca);
Name D_580e6b8(D_15895d2, false);
Name D_580e6bc(D_15895ec, false);

/* derived name: a matrix's inverse by cofactors over the 2x2 minors of its last two and its first
 * two columns; where the determinant's size is not over 1e-5 the rows are the unit's own vector
 * constants. Not inverse() of tlg_game_transform00c587f0.h, whose signs stand otherwise.
 * INFERRED: the result is a local matrix whose rows both arms set in place and which is copied
 * out at the end: its sixteen lanes meet at 0x606def as floats, each four with the fourth lane
 * first (0x606d4f to 0x606de5 gathers the constants so). The products with the row's own first
 * element are made first and added last to the difference of the two others: in the first row's
 * cofactors (0x6069f2 to 0x606a1e, 0x606a96) and in the second row (0x606b8a to 0x606bae,
 * 0x606be2). In the third and the fourth row they are made in the order of the rows they come
 * from (0x606ca3 to 0x606cc9, 0x606d0a to 0x606d39). The minors of the first two columns are
 * made behind the test (0x606b02 to 0x606b7e) */
static inline void inverseOf(Matrix01343890 *out, const Matrix01343890 &matrix)
{
    const Float4A *m = matrix.rows;
    Matrix01343890 result;
    const float zw01 = m[0][2] * m[1][3] - m[1][2] * m[0][3];
    const float zw02 = m[0][2] * m[2][3] - m[2][2] * m[0][3];
    const float zw03 = m[0][2] * m[3][3] - m[3][2] * m[0][3];
    const float zw12 = m[1][2] * m[2][3] - m[2][2] * m[1][3];
    const float zw13 = m[1][2] * m[3][3] - m[3][2] * m[1][3];
    const float zw23 = m[2][2] * m[3][3] - m[3][2] * m[2][3];
    const float cofactor0 = m[1][1] * zw23 - m[2][1] * zw13 + m[3][1] * zw12;
    const float cofactor1 = m[0][1] * zw23 + (m[3][1] * zw02 - m[2][1] * zw03);
    const float cofactor2 = m[0][1] * zw13 + (m[3][1] * zw01 - m[1][1] * zw03);
    const float cofactor3 = m[0][1] * zw12 + (m[2][1] * zw01 - m[1][1] * zw02);
    const float determinant =
        m[0][0] * cofactor0 - m[1][0] * cofactor1 + m[2][0] * cofactor2 - m[3][0] * cofactor3;
    if (fabsf(determinant) > 1e-5f) {
        const float xy01 = m[0][0] * m[1][1] - m[0][1] * m[1][0];
        const float xy02 = m[0][0] * m[2][1] - m[0][1] * m[2][0];
        const float xy03 = m[0][0] * m[3][1] - m[0][1] * m[3][0];
        const float xy12 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
        const float xy13 = m[1][0] * m[3][1] - m[1][1] * m[3][0];
        const float xy23 = m[2][0] * m[3][1] - m[2][1] * m[3][0];
        const float scale = 1.0f / determinant;
        const float negated = -scale;
        result.rows[0].set(cofactor0 * scale, cofactor1 * negated, cofactor2 * scale,
                           cofactor3 * negated);
        result.rows[1].set((m[1][0] * zw23 + (m[3][0] * zw12 - m[2][0] * zw13)) * negated,
                           (m[0][0] * zw23 + (m[3][0] * zw02 - m[2][0] * zw03)) * scale,
                           (m[0][0] * zw13 + (m[3][0] * zw01 - m[1][0] * zw03)) * negated,
                           (m[0][0] * zw12 + (m[2][0] * zw01 - m[1][0] * zw02)) * scale);
        result.rows[2].set((m[1][3] * xy23 - m[2][3] * xy13 + m[3][3] * xy12) * scale,
                           (m[0][3] * xy23 - m[2][3] * xy03 + m[3][3] * xy02) * negated,
                           (m[0][3] * xy13 - m[1][3] * xy03 + m[3][3] * xy01) * scale,
                           (m[0][3] * xy12 - m[1][3] * xy02 + m[2][3] * xy01) * negated);
        result.rows[3].set((m[1][2] * xy23 - m[2][2] * xy13 + m[3][2] * xy12) * negated,
                           (m[0][2] * xy23 - m[2][2] * xy03 + m[3][2] * xy02) * scale,
                           (m[0][2] * xy13 - m[1][2] * xy03 + m[3][2] * xy01) * negated,
                           (m[0][2] * xy12 - m[1][2] * xy02 + m[2][2] * xy01) * scale);
    } else {
        result.rows[0] = VECTOR_X.floats();
        result.rows[1] = VECTOR_Y.floats();
        result.rows[2] = VECTOR_Z.floats();
        result.rows[3] = VECTOR_W.floats();
    }
    *out = result;
}

void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: FUN_006067a0: the point of the world under a place of the main view at a depth: the
 * camera's position and its forward way by the depth give the depth on the screen, and the place
 * on the screen, from -1 to 1 with y upward, goes back through the inverse of the camera's
 * matrix. The view's size is read ahead of the call (0x606822, 0x606826) and made floats behind
 * it. INFERRED: the depth is the third lane of projected(), whose first two are made nowhere
 * (0x6068dc to 0x60693e): the matrix is read in its order, the fourth column first (0x606848),
 * then the first, the second and the third, and the compiler sorts the inverse's sums by it: the
 * fourth row's have the last product outermost (0x606d3d, 0x606d41), the second's and the
 * third's the first one (0x606be2, 0x606cd1). NONMATCHING: the order of the loads behind the
 * call (0x606848) and the registers that follow it. */
void FUN_006067a0(Float4A &point, int x, int y, float depth)
{
    const Object016b9e98 *camera =
        static_cast<const Object016b9e98 *>(D_5938c40->world->Camera.get());
    const Object016ba2c8 *viewport =
        static_cast<const Object016ba2c8 *>(D_5938c40->viewports[0].get());
    const u32 width = viewport->width;
    const u32 height = viewport->height;

    const Float4A front = VECTOR_Z.floats() * depth;
    Float4A turned;
    FUN_01343bb0(&turned, Float4A(-front.x, -front.y, -front.z, front.w), camera->rotation.xyzw);
    const Float4A place = turned + camera->position;
    const float screenZ = projected(camera->matrix280, place).z;
    const float screenX = (static_cast<float>(x) / static_cast<float>(width) - 0.5f) * 2.0f;
    const float screenY = (static_cast<float>(y) / static_cast<float>(height) - 0.5f) * -2.0f;
    Matrix01343890 inverse;
    inverseOf(&inverse, camera->matrix280);
    point = projected(inverse, Float4A(screenX, screenY, screenZ, 1.0f));
}

/* derived names: the node a state machine drives: a scene node whose
 * object at +0x500 has a flag at +0xe4 */
struct Flags00612db0 { /* derived name */
    u8 unknown0[0xe4];
    int unknowne4; /* +0xe4: set to 1 when the node's name changes with its state */
};

struct Node00612db0 : Object016b85e0 { /* derived name */
    u8 unknown238[0x2c8];
    Flags00612db0 *flags500; /* +0x500 */
};

/* derived names: one state of the machine: slot 10 enters it, slot 11
 * leaves it, each with the node */
class State00612db0 /* derived name */
{
  public:
    virtual void slot0();                   /* derived name; not traced */
    virtual void slot1();                   /* derived name; not traced */
    virtual void slot2();                   /* derived name; not traced */
    virtual void slot3();                   /* derived name; not traced */
    virtual void slot4();                   /* derived name; not traced */
    virtual void slot5();                   /* derived name; not traced */
    virtual void slot6();                   /* derived name; not traced */
    virtual void slot7();                   /* derived name; not traced */
    virtual void slot8();                   /* derived name; not traced */
    virtual void slot9();                   /* derived name; not traced */
    virtual void enter(Node00612db0 *node); /* derived name: slot 10 */
    virtual void leave(Node00612db0 *node); /* derived name: slot 11 */
};

/* derived names: the machine (FUN_0060ada0's and FUN_0060dae0's object):
 * its node at +0x98, a second node at +0xa0, the state and the one before
 * it, the states from +0x1a0 */
struct Machine00612db0 { /* derived name */
    u8 unknown0[0x98];
    Node00612db0 *node;    /* +0x98 */
    Object016b85e0 *other; /* +0xa0 */
    u8 unknowna8[0xe4];
    unsigned current;  /* +0x18c */
    unsigned previous; /* +0x190 */
    u8 unknown194[0xc];
    State00612db0 *states[6]; /* +0x1a0 */
};

/* derived name: FUN_00612db0: the machine changed to a state: the state it
 * leaves is told, the world's focus set (to the second node in state 5,
 * else to the node, which then takes the state's name from this file's
 * list and has its flag set), the states moved on and the new one
 * entered */
void FUN_00612db0(Machine00612db0 *machine, unsigned state)
{
    if (State00612db0 *leaving = machine->states[machine->current])
        leaving->leave(machine->node);
    World05938c40 *world = D_5938c40->world.get();
    if (state == 5) {
        world->setFocus(machine->other);
    } else {
        world->setFocus(machine->node);
        machine->node->name210 = D_580e6d0[state];
        machine->node->flags500->unknowne4 = 1;
    }
    machine->previous = machine->current;
    machine->current = state;
    if (State00612db0 *entering = machine->states[state])
        entering->enter(machine->node);
}

void FUN_00616e70(Float4A *q, const Float4A *r); /* derived name; leaf_00616e70.cpp */

/* derived names: the rotation that turns z towards what lies from one point
 * to another: about this file's VECTOR_Y by the heading over the ground
 * (VECTOR_W, no turn, with nothing over the ground), then about VECTOR_X by
 * the slope. Each half angle's cosine and sine are taken from the angle's
 * cosine. The points come as six floats (its callers' at 0x486dd0 and
 * 0x61094c) */
// NONMATCHING: 813 bytes for 880, 54 of 197 instructions equal in place (linked mini, round 2948D, r704). The axis's four
// products by the sine are scalar in the base (0x615a60 to 0x615a9d, 0x615c16 to 0x615c34), vectors here.
void FUN_00615920(Float4A *rotation, float toX, float toY, float toZ, float fromX, float fromY,
                  float fromZ)
{
    const float x = toX - fromX;
    const float y = toY - fromY;
    const float z = toZ - fromZ;
    const float ground = sqrtf(x * x + z * z);
    if (fabsf(ground) > 1e-10f) {
        const float share = (z / ground + 1.0f) * 0.5f;
        const float sine = sqrtf(std::max(1.0f - share, 0.0f));
        float cosine = sqrtf(std::max(share, 0.0f));
        if (x < 0.0f)
            cosine = -cosine;
        const Float4A &axis = VECTOR_Y.floats();
        *rotation = select(Float4A(axis.x * sine, axis.y * sine, axis.z * sine, axis.w * sine),
                           Float4A(cosine, cosine, cosine, cosine), VECTOR_MASK_W);
    } else {
        *rotation = Float4A(VECTOR_W);
    }
    const float length = sqrtf(x * x + z * z + y * y);
    if (fabsf(length) > 1e-10f) {
        const float share = (ground / length + 1.0f) * 0.5f;
        float cosine = sqrtf(std::max(share, 0.0f));
        const float sine = -sqrtf(std::max(1.0f - share, 0.0f));
        if (y < 0.0f)
            cosine = -cosine;
        const Float4A &axis = VECTOR_X.floats();
        const Float4A slope =
            select(Float4A(axis.x * sine, axis.y * sine, axis.z * sine, axis.w * sine),
                   Float4A(cosine, cosine, cosine, cosine), VECTOR_MASK_W);
        FUN_00616e70(rotation, &slope);
    }
}
