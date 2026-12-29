/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_direction.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8830.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_game_object016c7598.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"
#include "tlg_simd.h"

/* derived names: FUN_00351560 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cebd0(D_15ca420, false);
Name D_57cebd4(D_15cb5dd, false);
Name D_57cebd8(D_15cb5e6, false);

/* derived name: the graph's type (FUN_00344900 leaves it for the
 * constructor; leaf_0034e3d0.cpp) */
extern const Type00503fb0 *D_57ce900;

/* derived names: a script C function: for a graph (first argument, an
 * Object016a8830), one of its nodes (second) and a heading (third, made
 * flat and of unit length): of the node's edges, the one whose direction
 * away from the node (made of unit length, then flat) makes the least angle
 * in degrees with the heading; pushes a table { edge = it, edgeDir = that
 * direction, edgeLen = its length } and returns 1, else 0 */
// NONMATCHING: 34/339, 1715 bytes for 1735 (round 1870E, 2 compiles, in a mini with func_00503fb0.cpp; the
// rowed callees' units leaf_00c89360, leaf_00c8a940, leaf_00d91880, leaf_00db84e0, leaf_013aacc0 change
// nothing): the blocks and calls are the base's in order (the walks in line, the flat heading, the edge's
// far end chosen by two cmove, the divisor's lane selects and the vrcpps quotient, the clamp's branches,
// acosf in degrees, the table's three fields). Left: the base moves the far end's w and the unit
// direction's lanes as integers (`mov ebx, [rax+0x12c]; vmovd xmm6, ebx`, `mov r13d, [rcx]`, the four
// dword stores of the nearest direction at 0x34cd66..0x34cd81) and stores the heading's w back
// (`mov eax, [rbp-0xd4]` ... `mov [rbp-0xd4], eax`), where this build moves floats and drops the w
// store: i32 slices, the source copies those lanes bytewise (leaf_0051de70.cpp's open class); the
// graph's PathEdge block is read once before the loop in the base, here at each edge.
int FUN_0034c810(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57ce900))
        return 0;
    const Object016a8830 *graph = static_cast<Object016a8830 *>(object);
    Object016b9108 *nodeObject = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &nodeObject);
    if (!nodeObject || !nodeObject->isKindOf(D_57ce8f0))
        return 0;
    const Object016a8748 *node = static_cast<Object016a8748 *>(nodeObject);
    Float4A heading(0.0f, 0.0f, 0.0f, 0.0f);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &heading);
    const float headingSquared = heading.x * heading.x + heading.z * heading.z;
    const float headingScale =
        headingSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(headingSquared) : 0.0f;
    heading = Float4A(headingScale * heading.x, 0.0f, headingScale * heading.z, heading.w);
    float best = FLT_MAX;
    Object016aeab0 *nearest = 0;
    Float4A nearestDirection;
    float nearestLength = 0.0f;
    const Object016b85e0 *self = node;
    for (unsigned i = 0; i < node->edges.size(); ++i) {
        Object016aeab0 *edge = graph->edge(node->edges.at(i));
        const Object016b85e0 *far = edge->first();
        const Object016b85e0 *near = edge->second();
        if (far == self) {
            far = near;
            near = self;
        }
        const float dx = far->unknown120.x - near->unknown120.x;
        const float dy = far->unknown120.y - near->unknown120.y;
        const float dz = far->unknown120.z - near->unknown120.z;
        const float dw = far->unknown120.w;
        const float length = sqrtf(dx * dx + dy * dy + dz * dz);
        const Vector4 lengths(length, length, length, length);
        const Vec4 divisor = selectLess(lengths.v, VECTOR_EPSILON.v, VECTOR_ONE.v, lengths.v);
        const Vec4 quotient = _mm_div_ps(_mm_setr_ps(dx, dy, dz, dw), divisor);
        const Vec4 unit = selectLess(lengths.v, VECTOR_EPSILON.v, Vector4().v, quotient);
        const Float4A direction(lane(unit, 0), lane(unit, 1), lane(unit, 2), dw);
        const float flatSquared = direction.x * direction.x + direction.z * direction.z;
        const float flatScale =
            flatSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(flatSquared) : 0.0f;
        float cosine = flatScale * direction.x * heading.x + flatScale * direction.z * heading.z;
        if (cosine > 1.0f)
            cosine = 1.0f;
        else if (cosine < -1.0f)
            cosine = -1.0f;
        const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) *
                            (180.0f / 3.14159265f);
        if (angle < best) {
            best = angle;
            nearest = edge;
            nearestDirection = direction;
            nearestLength = length;
        }
    }
    if (!nearest)
        return 0;
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, "edge", 4);
    FUN_00c89360(state, nearest);
    setTable(state);
    FUN_013aacc0(state, "edgeDir", 7);
    FUN_00c8aa70(state, &nearestDirection);
    setTable(state);
    FUN_013aacc0(state, "edgeLen", 7);
    pushNumber(state, nearestLength);
    setTable(state);
    return 1;
}

/* derived names: a script C function: the place where a walk along a path
 * starts: of the path its first argument names (a "CondorCmnPath" of two nodes
 * or more), the node nearest to a point (second argument) and the way out of
 * it, along the edge that begins there; pushes a table { index = the node's
 * index, pos = its position, quat = the turn about y from the z axis to that
 * way, with the angle in degrees the third argument adds } and returns 1, else
 * returns 0 */
int FUN_0034e690(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state, 0);
    FUN_00c91140(&reader, &name);
    const Object016a8830 *path = findNamed<Object016a8830>(name, D_57ce900);
    if (!path || path->nodeCount() < 2)
        return 0;
    Float4A point(0.0f, 0.0f, 0.0f, 0.0f);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &point);
    float turn = 0.0f;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &turn);
    int nearest = 0;
    unsigned i = 0;
    float least = 0.0f;
    for (; i < path->nodeCount(); ++i) {
        const Float4A way = point - Float4A(path->node(i)->worldPosition());
        const float distance = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
        if (distance < least || i == 0) {
            least = distance;
            nearest = i;
        }
    }
    const Object016c7598 *node = static_cast<const Object016c7598 *>(path->node(nearest));
    if (!node)
        return 0;
    const Object016aea40 *next = 0;
    for (unsigned i = 0; i < node->edges.size(); ++i) {
        const Object016aeab0 *edge = path->edge(node->edges.at(i));
        if (edge && edge->first() == node) {
            next = edge->second();
            break;
        }
    }
    if (!next)
        return 0;
    const Float4 place = node->worldPosition();
    const Float4A position(place);
    const Float4A nextPosition = next->unknown120;
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, "index", 5);
    pushNumber(state, nearest);
    setTable(state);
    FUN_013aacc0(state, "pos", 3);
    FUN_00c8aa70(state, &position);
    setTable(state);
    const Float4A way = nextPosition - Float4A(place);
    const float squared = way.x * way.x + way.z * way.z;
    const float scale = squared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
    const float wayX = scale * way.x;
    const float wayZ = scale * way.z;
    const Float4A &front = VECTOR_Z.floats();
    const float cosine = front.x * wayX + front.z * wayZ;
    float angle =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * (180.0f / 3.14159265f) +
        turn;
    if (front.z * wayX - front.x * wayZ < 0.0f)
        angle = -angle;
    const Float4A rotation = Quaternion(0.0f, angle, 0.0f).xyzw;
    FUN_013aacc0(state, "quat", 4);
    FUN_00c8ab10(state, &rotation);
    setTable(state);
    return 1;
}
