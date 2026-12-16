/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ae258.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0080a960 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_581abe0(D_15cb5dd, false);
Name D_581abe4(D_15cb5e6, false);

/* derived name: the constructor of Object016ae258 (DemoCharaAnim), inlined in
 * its creator: the base's constructor out of line, the vptr, the fields
 * cleared, the array made empty, pos and rot from this file's VECTOR_W
 * (0x581a530: two qword loads, four dword stores each) */
inline Object016ae258::Object016ae258(const Name &name)
    : Object016b9108(name), assetType(0), transitionIn(0.0f), transitionOut(0.0f), flags(0),
      isPlayExtraTrack(0), pos(VECTOR_W), rot(VECTOR_W)
{
}

/* derived name: the creator of Object016ae258 (DemoCharaAnim), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0xb0 bytes are
 * allocated, the creation lock taken, the type left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0x805e91) and the object constructed in
 * place, its constructor inlined */
Object016b9108 *FUN_00805d90(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae258));
    D_59458a4.lock();
    D_59458a8 = D_581a3a0;
    return new (memory) Object016ae258(name);
}
