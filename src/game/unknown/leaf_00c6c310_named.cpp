/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00c71690.h"
#include "tlg_game_object05945a38.h"

/* derived name: findNamedOf()'s look-up out of line, its answer in `object`.
 * Its body has no address in the executable: the link inlined it at the
 * eleven sites of the object files' reader and writer (FUN_00c6c310,
 * 0xc6c452, 0xc6c59c, 0xc6c6e9; FUN_00c6ee20, 0xc6ef4e, 0xc6f16f, 0xc6fece;
 * FUN_00c74fd0, 0xc75f7e, 0xc7622b; FUN_00c781c0, 0xc782c9, 0xc78532,
 * 0xc79036). At each the type is a branch and the object found is tested
 * against null once more behind it, as Member05938c40_38::find's is. The
 * type is the asker's own at run time (its +0x18: 0xc6c3d1, 0xc75f26,
 * 0xc78245), so no site knows the class of the answer: all eleven compare it
 * with the asker and add a property's offset, none reads a member of it */
void findObjectOf(const Name &name, const Type00503fb0 *type, void *&object)
{
    object = 0;
    if (type) {
        Object016b9108 *named = static_cast<Object016b9108 *>(D_17ac870[name.index].record18);
        if (named && ((named->flags16 & 4) || D_16dc098) && named->type == type)
            object = named;
    }
}

/* the reference is read again behind the lock's end where the link brings
 * this in line (0xc72495) */
Ref00503fb0<Object016b9108> objectNamed(const Name &name) /* derived name */
{
    D_5945a38->lock201028.lock();
    Ref00503fb0<Object016b9108> found(name);
    D_5945a38->lock201028.unlock();
    return found;
}
