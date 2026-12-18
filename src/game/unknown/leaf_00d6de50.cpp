/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00d6eeb0.h"

Object00d6eeb0::Object00d6eeb0(const Name &name)
    : Object016ba268(name), data(0), unknown48(0), unknown4c(0), format(0), unknown60(1)
{
    size = 0;
    unknown4c = 1;
    format = 0x57;
    bytesPerPixel = 4;
    levelCount = 1;
    levels = &D_57ac878;
    flag0 = 0;
    flag1 = 0;
    flag2 = 0;
    flag3 = 0;
    flag4 = 0;
    fileData = 0;
    fileSize = 0;
    width = 0;
    height = 0;
}

/* derived name: the creator of Object00d6eeb0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00d6de50(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00d6eeb0));
    D_59458a4.lock();
    D_59458a8 = D_5989e80;
    return new (memory) Object00d6eeb0(name);
}
