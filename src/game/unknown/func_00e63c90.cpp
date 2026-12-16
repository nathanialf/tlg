/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object013c9e50.h"
#include "tlg_game_object016d2de0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00e63c90 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then three arrays of counted references
 * (tlg_game_object013c9e50.h), each with its owner index from the calling
 * thread's heap and registered with its destructor (0x13c9e50), in this
 * order. What reads them is not traced. */
Object013c9e50 D_5a8cc48;
Object013c9e50 D_5a8cc60;
Object013c9e50 D_5a8cc78;

/* derived name: the creator of Object016d2de0 ("ForceEmitter"; the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place,
 * its constructor in line (the root's 0xcb6310 called). It lives in this
 * file: the constructor copies this file's VECTOR_W (0x5a8cc90,
 * config/header_statics.base.txt). */
Object016b9108 *FUN_00e63af0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2de0));
    D_59458a4.lock();
    D_59458a8 = D_5a8cc40;
    return new (memory) Object016d2de0(name);
}
