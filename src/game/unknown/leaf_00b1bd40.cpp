/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae838.h"
#include "tlg_game_object016b02e0.h"
#include "tlg_game_target004ad600.h"
#include "tlg_libc.h"

/* derived name: the list a record's path names read in (not traced;
 * leaf_008e08e0.cpp) */
void FUN_008d8ed0(char *path, Object016b02e0::List *list);

/* the objects of the record "F:<name> | EGExt": the registration of
 * EntityGeneratorExt (0xb8 bytes, parent EntityExt, FUN_008c25c0 0x8cf7d4)
 * names the ints at +0x3c (signal) and +0x48 (gen_type); +0x30 is EntityExt's
 * and not registered */
struct EntityGeneratorExt : public Object016b9108 {
    u8 unknown24[0xc];
    int unknown30; /* +0x30 (derived name) */
    u8 unknown34[0x8];
    int signal; /* +0x3c */
    u8 unknown40[0x8];
    int gen_type; /* +0x48 */
};

/* FUN_00b1bd40: slot 8 of the vtable at 0x16b4e18: while the manager at
 * +0x80 of the object at 0x57c9390 is there, the generators of the record
 * "F:<name at +0x9c> | EGExt" read in, and while the list is walked its
 * first one (index 0 at each pass: `mov r13, [rax]`, 0xb1be17), when +0x30
 * is set and its type is 3, signalled */
// NONMATCHING: 17/161 single-unit (heap index and raise out of line), 54/161 672 bytes against 688 in a mini
// with leaf_0139e0d0.cpp, func_00c14bc0.cpp and func_00c15880.cpp (round 1812D, 2 compiles): every block
// is the base's to the entry's release, where the base tests the pointer for null again (0xb1be46 `test
// r13, r13`) and the build drops the test (LVI: the pointer is dereferenced in each block before it); the
// mini also reads both thread-locals through __tls_get_addr where the base uses fs:0 plus its GOT slot.
// Lead: an entry pointer the release tests that is not the dereferenced value in the IR
void Object016b4e18::slot8()
{
    if (!D_57c9390->breakables80)
        return;
    Object016b02e0::List list;
    char path[0x200];
    sprintf(path, "F:%s | EGExt", unknown9c.string());
    FUN_008d8ed0(path, &list);
    for (unsigned i = 0; i < list.size(); ++i) {
        Ref00503fb0<Object016b9108> entry = list.at(0);
        EntityGeneratorExt *generator = static_cast<EntityGeneratorExt *>(entry.get());
        if (generator->unknown30 && generator->gen_type == 3)
            generator->signal = 1;
    }
}
