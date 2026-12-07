/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_simd.h"

/* derived names: the request FUN_00912740 works on, told apart by its kind
 * (as leaf_011b66e0.cpp's) */
class Request00912740 /* derived name */
{
  public:
    explicit Request00912740(int kind) : kind(kind) {}

    virtual ~Request00912740() {}

    int kind; /* +0x8 */
};

/* derived names: the request FUN_002d4a60 is handed (made by its caller,
 * FUN_002ca480): the two ends of a line, and the answer, whether it holds
 * one (1) and the value */
class Query002d4a60 : public Request00912740 /* derived name */
{
  public:
    u8 unknownc[0x4];
    Vec4 from; /* +0x10 */
    Vec4 to;   /* +0x20 */
    int found; /* +0x30 */
    int value; /* +0x34 */
};

extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */

void FUN_00912740(Object016b9108 *navmesh, Request00912740 *request); /* derived name */

/* derived names: on the navigation mesh named "condor_nm" (a name made once,
 * the function's own), when there is one and this thread may use it, held
 * by a counted reference: the query from one point to the other handed to
 * the mesh, its answer cleared first; the value it found goes to `result`
 * when it found one. Called three times by FUN_002ca480. */
// NONMATCHING: a mini with func_00503fb0.cpp (kindOf in line): 525 bytes' code but the base's
// second null test of the mesh after the type walk's loop finds it (`test rdi, rdi; je` at
// 0x2d4b82, not on the walk's first compare) and the object moved through rcx around the
// release (`mov rcx, rbx` at 0x2d4be2); the build knows it non-null there. The thread flag's
// fs:[0] reads and __dso_handle's lea are the module's (the mini has no definition of them).
void FUN_002d4a60(const Vec4 &from, const Vec4 &to, int *result,
                  Query002d4a60 *query) /* derived name */
{
    static const Name D_57cb9c8("condor_nm", false);
    Ref00503fb0<Object016b9108> navmesh(findNamed<Object016b9108>(D_57cb9c8, D_581fe00));
    if (navmesh.get()) {
        query->from = from;
        query->to = to;
        query->found = 0;
        query->value = 0;
        FUN_00912740(navmesh.get(), query);
        if (query->found == 1)
            *result = query->value;
    }
}
