/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's io_flush: the default output file (slot 2 of the
 * library's environment) flushed, every stream without one (the C
 * library's fflush of null: the base's two arms, `mov rdi, [rax]` and `xor
 * edi, edi`, tail-merged into one call); nothing returned */
int FUN_00de80e0(lua_State *s)
{
    HksIoFile *file = getIoFile(s, 2);
    if (file)
        fflush(file->file);
    else
        fflush(0);
    return 0;
}
