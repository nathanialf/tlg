/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_block.h"
#include "tlg_game_log.h"
#include "tlg_game_mutex.h"
#include "tlg_hks.h"

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00ad11a0.cpp has them
 * (its ScriptFunctions05938c40; the name here is the caller's,
 * leaf_00c86230.cpp's): the word at +0x710c set while no script may be
 * run */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct Member05938c40_40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */
    u8 unknown28[0x70e4];
    int unknown710c; /* +0x710c */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

/* derived names: the file system the game reads through (+0x28 of the
 * game; tlg_game_object01388080.h's FileSystem05938c40, whose slot 2 is
 * not traced there): a whole file read into a block, its size returned
 * through the pointer, null when there is none */
class FileSystem00c89850 /* derived name */
{
  public:
    virtual void slot0();                                /* not traced */
    virtual void slot1();                                /* not traced */
    virtual char *readFile(const char *path, u32 *size); /* slot 2, derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    FileSystem00c89850 *fileSystem; /* +0x28 */
};

extern Object05938c40 *D_5938c40;

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived names: the loader of a buffer under the compiler's settings
 * (FUN_00dd4dd0) and Lua's lua_pcall (FUN_00d95600); their bodies not
 * written */
int FUN_00dd4dd0(lua_State *state, HksGlobal::HksCompilerSettings *settings, const char *buffer,
                 size_t size, const char *name);
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* hksi_luaL_loadbuffer (the name from its assertion message, vm-aux.cpp
 * line 851), inlined: a buffer compiled as a chunk of a name under the
 * state's compiler settings */
static inline int hksi_luaL_loadbuffer(lua_State *s, const char *buffer, size_t size,
                                       const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x126ab472, "s != NULL", "hksi_luaL_loadbuffer",
               "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 851);
        __builtin_trap();
    }
    return FUN_00dd4dd0(s, &s->global->compilerSettings, buffer, size, name);
}

/* FUN_00c89850: a script file run: unless scripts are held off, under the
 * registry's lock the file is read whole through the game's file system,
 * compiled as a chunk named by its path and called with no argument and no
 * result, its block released between the two; an error of either is popped
 * and logged as the script's ("\nLUAERR: %s\n", "Lua unknown error" when it
 * reads as no string). FUN_00ebf3f0 and FUN_00c831d0 are inlined and seen
 * by the link (the log's unused first argument is not passed). derived name */
// NONMATCHING: 449 bytes for 440 in a mini with leaf_00c831d0.cpp and leaf_00ebf3f0.cpp (round 926E, 1 compile):
// every instruction is the base's but for the registers. The base keeps the stack guard's address in r14 for
// the whole function, the registry in r13 and the file's block in rbx (after the thread's id); this build has
// the registry in r14 and the block in r13, and the guard's address is loaded in rbx at the entry and again
// before the unlock (its range split where the thread's id takes rbx). Lead: not derived (no allocator dump
// made); cookbook 17981.
void FUN_00c89850(Member05938c40_40 *member, const char *path)
{
    if (member->unknown710c != 0)
        return;
    MutexLock013847e0 lock(member->mutex);
    lua_State *s = member->state();
    u32 size;
    char *buffer = D_5938c40->fileSystem->readFile(path, &size);
    if (buffer) {
        const int error = hksi_luaL_loadbuffer(s, buffer, size, path);
        FUN_00ebf3f0(buffer);
        if (error != 0 || FUN_00d95600(s, 0, 0, 0) != 0) {
            HksObject *top = s->top - 1;
            const char *message = top < s->base ? 0 : FUN_00db6b20(s, top, 0);
            pop(s, 1);
            FUN_00c831d0(s, D_15b37e6, message ? message : D_15b37d4);
        }
    }
}
