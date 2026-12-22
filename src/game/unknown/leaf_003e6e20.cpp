/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
#include "tlg_game_mesh00912740.h"

/* derived names: the kind stored before the vptr of the request made (`mov
 * dword [rbp-0xc8], 5` then `mov [rbp-0xd0], rax` at 0x3e6f3e) */
static const int kKind5 = 5; /* derived name */

/* derived names: the request of kind 5, the vtable at 0x16c7478
 * (config/vtables.derived.base.txt), whose two slots are the shared empty
 * destructor and the shared deleting one: a point and a radius, a box of
 * (5, 5, 5, 1) (as Object0134b370's points at +0x50), a float zero from the
 * constructor (0x3a906a, 0x31bb84) that this file's function sets to 0.2 (as
 * FUN_003e4f00 does Object0134b370's at +0x70), and the answer: a distance,
 * the point hit and its normal, and whether one was found */
class Object016c7478 : public Request00912740 /* derived name */
{
  public:
    Object016c7478(const Float4A &point, float radius)
        : Request00912740(kKind5), point(point), radius(radius), unknown28(0),
          extent(5.0f, 5.0f, 5.0f, 1.0f), unknown40(0.0f), unknown44(0), distance(0),
          hitPos(0.0f, 0.0f, 0.0f, 0.0f), hitNormal(0.0f, 0.0f, 0.0f, 0.0f), found(0)
    {
    }

    virtual ~Object016c7478() {}

    Float4A point;   /* +0x10 */
    float radius;    /* +0x20 */
    void *unknown28; /* +0x28 */
    Float4A extent;  /* +0x30 */
    float unknown40; /* +0x40 */
    int unknown44;   /* +0x44 */
    u8 unknown48[0x18];
    float distance; /* +0x60 */
    u8 unknown64[0xc];
    Float4A hitPos;    /* +0x70 */
    Float4A hitNormal; /* +0x80 */
    int found;         /* +0x90 */
};

extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */

/* derived names: "Ai2GetNearestWall": on a navigation mesh (the first
 * argument), the nearest wall within the radius (the third) of the point
 * (the second): a table of its distance, the point hit and its normal,
 * and 1 returned; 0 when there is none nearer than the radius */
// NONMATCHING: 152/156 aligned, 761 bytes for 764, in a mini with every callee's unit (round 2218C, three
// compiles). One difference: the base forms the address of hitPos before the pushes (`lea r14, [rbp-0x60]`
// at 0x3e702e, `mov rsi, r14` at 0x3e708f), a value of the search's block; this build forms it at the call.
// hitNormal's is formed at its call in both. Lead: the 36-byte clear of +0x70 starts at the vector's own
// address in the base (shared with the later argument), here at its x lane's.
int FUN_003e6e20(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_581fe00)) {
        Mesh00912740 *navmesh = static_cast<Mesh00912740 *>(object);
        Float4A point;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8edb0(&second, &point);
        float radius;
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8d380(&third, &radius);
        Object016c7478 request(point, radius);
        request.unknown40 = 0.2f;
        FUN_00912740(navmesh, &request);
        if (request.found && radius > request.distance) {
            FUN_00d91880(state, 0, 0);
            pushString(state, "distance");
            pushNumber(state, request.distance);
            setTable(state);
            pushString(state, "hitPos");
            FUN_00c8aa70(state, &request.hitPos);
            setTable(state);
            pushString(state, "hitNormal");
            FUN_00c8aa70(state, &request.hitNormal);
            setTable(state);
            return 1;
        }
    }
    return 0;
}
