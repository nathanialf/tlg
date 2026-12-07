/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived name: the buffer reader (leaf_00dde6d0.cpp) */
const char *FUN_00dde6d0(lua_State *s, void *ud, size_t *size);

/* hksi_hksL_loadbuffer (the name from its assertion messages, vm-aux.cpp
 * lines 812 and 816): a buffer compiled as a chunk under the compiler's
 * settings, read through the buffer reader (FUN_00dde6d0); the call timed.
 * A chunk name that is not the buffer itself and fits is written as the
 * chunk's source: "@" before it unless it starts with "=" or "@", a "./"
 * dropped and every other run of dots kept. derived names below. */
// NONMATCHING: 739 bytes for 747, 63/167 single-unit (round 1597E, 4 compiles). Left: the copy loop's bound.
// The base tests the character for 0 first and then the index (`cmp ebx, 0x103; je`, the post-increment IV,
// 32-bit equality), the loop entered at the index test from the "="/"@" path. Here the two tests are one
// `and` from the first InstCombine; Reassociate (rank: the load's compare above the phi's) puts the index
// first, and the rotated latch tests it before loading the next character; register allocation follows
// (this in r15, the base r13). `i + 2 < sizeof(chunkname)` keeps the two branches apart in the base's order
// but as a 64-bit `jb` (dumps: e1597/dd4dd0_passes.txt). Lead: an index test that stays its own block
// through every SimplifyCFG (two bonus instructions) and compares the 32-bit index for equality.
int FUN_00dd4dd0(lua_State *s, HksGlobal::HksCompilerSettings *settings, const char *buff,
                 size_t size, const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x12633472, "s != NULL", "hksi_hksL_loadbuffer",
               "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 812);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (!(buff != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbc0bd04, "buff != NULL", "hksi_hksL_loadbuffer",
               "Parameter 'buff' must not be NULL", HKS_VM_AUX_FILE, 816);
        __builtin_trap();
    }
    HksBuffer buffer;
    buffer.string = buff;
    buffer.size = size;
    char chunkname[260];       /* derived name */
    const char *source = name; /* derived name */
    if (name != buff && strlen(name) < sizeof(chunkname) - 1) {
        char *out = chunkname;
        if (name[0] != '=' && name[0] != '@')
            *out++ = '@';
        unsigned dots = 0;
        for (unsigned i = 0; name[i] != 0 && i != sizeof(chunkname) - 2; ++i) {
            if (name[i] == '.') {
                ++dots;
            } else if (dots == 1 && (name[i] == '/' || name[i] == '\\')) {
                dots = 0;
            } else {
                for (; dots != 0; --dots)
                    *out++ = '.';
                *out++ = name[i];
            }
        }
        *out = 0;
        source = chunkname;
    }
    return FUN_00dcdf60(s, settings, FUN_00dde6d0, &buffer, source);
}
