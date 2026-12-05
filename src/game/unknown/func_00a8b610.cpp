/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object05945a38.h"

/* derived names: the types of the three objects the constructor makes (the
 * record read for each, `mov rsi, [0x582a7a0]`, `[0x57cad78]`,
 * `[0x5828c68]`, tlg_game_object016b2930.h) */
extern Type00503fb0 *D_582a7a0; /* derived name: "Ai2InterestSystem"'s */
extern Type00503fb0 *D_57cad78; /* derived name: the controller's */

/* derived name: what the constructor runs on the object once its heap is
 * set (not written) */
void FUN_00a8d7c0(Object016b2930 *self);

/* derived names: the constructor (FUN_00a8b610): the base built and the
 * members set, then a heap of the object's own made over a 1 MiB block of
 * the world's heap and named after the object, FUN_00a8d7c0 and slot 22
 * run, the references reset or made (the controller handed the object), the
 * debug fields cleared, the array at +0x450 emptied, the approach data made
 * and its two names set, and the four flags from +0x508 set */
inline void Object016b2930::setUp()
{
    table158 = 0;
    table160 = 0;
    void *block = D_57c9390->world38->heap8a8->slot4(0x100000, 0x20, 1);
    Object016b8bb0 *own = new Object016b8bb0(this->name.string());
    FUN_00c9e680(own, block, 0x100000);
    heap.set(own);
    FUN_00a8d7c0(this);
    slot22();
    navmesh.clear();
    interestSystem.set(FUN_00cbc5a0(D_5945a38, D_582a7a0, Name(), 0));
    bhvNode148.clear();
    bhvNode150.clear();
    reqUpdatePosture = 0;
    updateNavmeshValid = 0;
    controller.set(FUN_00cbc5a0(D_5945a38, D_57cad78, Name(), 0));
    controller.get()->slot8(this);
    unknown430 = 0;
    spaceCheckFilter = 0x4000000;
    partialSuspend = 0;
    unknown440 = 0;
    debugDisp = 0;
    unknown484 = 0;
    debugDispLineOffset = 0;
    values450.clear(0);
    overwriteAprroach = 0;
    approachData500.set(FUN_00cbc5a0(D_5945a38, D_5828c68, Name(), 0));
    approachData500.get()->name94 = Name("debug");
    approachData500.get()->name98 = Name("debug");
    debugAnimParallel = 1;
    debugCppPorting = 1;
    debugNewApproachGen = 1;
    isPS4Build = 1;
}

Object016b2930::Object016b2930(const Name &name)
    : Object016a9990(name), unknown444(0), unknown448(0)
{
    setUp();
}

/* derived name: what the destructor does before the members go: the
 * references emptied by exchange, the two tables deleted, the array at
 * +0x450 emptied and the heap let go. Inline, it is left a call in the unit
 * and inlined by the link, as setUp() is */
inline void Object016b2930::tearDown()
{
    navmesh.clear();
    approachData128.clear();
    reference130.clear();
    approachData500.clear();
    interestSystem.clear();
    bhvNode148.clear();
    bhvNode150.clear();
    bhvNodeInstanceSet.clear();
    delete table158;
    table158 = 0;
    delete table160;
    table160 = 0;
    values450.clear(0);
    heap.clear();
}

/* derived names: the complete destructor (FUN_00a8c1d0; FUN_00a8d600 is the
 * deleting one): tearDown(), then the members, last first, and
 * Object016a9990's destructor (`jmp 0x42ca10`). The destructor is the
 * class's key function, so this file emits the vtable. */
Object016b2930::~Object016b2930()
{
    tearDown();
}
