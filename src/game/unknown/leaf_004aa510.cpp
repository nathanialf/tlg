/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_004aa510: the entries' clear() (FUN_004aaa20) is a call in the base, which has two callers of it (this and the constructor inlined in the creator FUN_004aa2e0); the build inlines it into both (mini with leaf_004aaa20.cpp, round 2040S), so the caller count is not the cause. */
/* NONMATCHING FUN_004aa2e0: the same: the base calls clear() on the new entries (0x4aa4d0); the build inlines it and folds it away (467 bytes for 541); every other store as the base's (mini, round 2040S). */
#include <new>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_entry004aaa20.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: the name the constructor copies to +0x34 (func_004aa8c0.cpp) */
extern Name D_57d7338;

/* derived names: the class whose vtable is at 0x16a9f90
 * (config/vtables.derived.base.txt, stored by the creator FUN_004aa2e0 and
 * by its destructor FUN_004aa510), derived from Object01343880 (EntityExt:
 * slots 5 to 8 of the vtable are its 0x58a0, 0x1343880, 0x1af750 twice).
 * Its type registers as "SpearTargetExt" (FUN_002370b0 at 0x29282f: 0x80
 * bytes, parent EntityExt); the field names are the registration's. The
 * destructor is the key function (FUN_004aa8a0 the deleting one). */
/* derived name: the class of the references at +0x38, one no other array
 * holds: their array's destructor is in line here (cookbook 6801) */
struct Element004aa510 : Object016b9108 {};

class Object016a9f90 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: EntityExt's constructor (inlined by the link),
     * the vptr, the name copied from the one at 0x57d7338, the two arrays
     * empty, lockPos (0, 0, 0, 1), targetIndex -1, then the entries emptied
     * by their array's clear() (a call, 0x4aa4d0) */
    Object016a9f90(const Name &name)
        : Object01343880(name), targetInfoName(D_57d7338), lockPos(0.0f, 0.0f, 0.0f, 1.0f),
          targetIndex(-1)
    {
        entries68.clear();
    }

    virtual ~Object016a9f90();

  private:
    Name targetInfoName;                                         /* +0x34 */
    Array05943280<Ref00503fb0<Element004aa510>> SpearTargetInfo; /* +0x38 */
    FieldVector lockPos;                                         /* +0x50 */
    int targetIndex;                                             /* +0x60 */
    Array05943280<Entry004aaa20> entries68;                      /* +0x68 */
};

/* derived name: FUN_004aa510: the references emptied with no room kept
 * (clear(0), in line) and the entries emptied by their array's clear()
 * (FUN_004aaa20, a call); then the members, last first, and the base */
Object016a9f90::~Object016a9f90()
{
    SpearTargetInfo.clear(0);
    entries68.clear();
}

/* derived name: the type of Object016a9f90 (SpearTargetExt) */
extern Type00503fb0 *D_57d7330;

/* derived name: the creator of Object016a9f90 (SpearTargetExt), of
 * FUN_002188b0's signature (the first argument is not used): the object's
 * 0x80 bytes are allocated, the creation lock taken, the type left for
 * Object016b9108's constructor (`mov [0x59458a8], rax` at 0x4aa3f1) and the
 * object constructed in place. FUN_002370b0 passes its address to the type
 * registry (lea at 0x292813). */
Object016b9108 *FUN_004aa2e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9f90));
    D_59458a4.lock();
    D_59458a8 = D_57d7330;
    return new (memory) Object016a9f90(name);
}
