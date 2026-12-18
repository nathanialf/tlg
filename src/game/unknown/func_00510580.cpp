/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aae40.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00510580 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 7 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1570b4e[10];
extern const char D_1570b58[11];
extern const char D_1570b63[26];
extern const char D_1570b7d[27];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57dabd0(D_15cb5dd, false);
Name D_57dabd4(D_15cb5e6, false);
Name D_57dabd8(D_15ca420, false);
Name D_57dabdc(D_1570b4e);
Name D_57dabe0(D_1570b58);
Name D_57dabe4(D_1570b63);
Name D_57dabe8(D_1570b7d);

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x57da740]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57da740;

/* derived name: the creator of Object016aae40, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x70 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. It
 * lives in this unit because the object's +0x50 is this unit's copy of
 * VECTOR_W (0x57da770). */
Object016b9108 *FUN_0050b7f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aae40));
    D_59458a4.lock();
    D_59458a8 = D_57da740;
    return new (memory) Object016aae40(name);
}
