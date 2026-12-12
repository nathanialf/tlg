/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include <xmmintrin.h>

/* derived names: a curve as the script's "CurveCommand" sees it: the
 * command given to it at +0x64 and its name at +0x6c */
struct Curve00e65e50 { /* derived name */
    u8 unknown0[0x64];
    int command; /* +0x64 */
    u8 unknown68[0x4];
    Name name; /* +0x6c */
};

/* derived names: the object at +0xb8 of the engine as "CurveCommand" sees
 * it: its curves at +0x98 */
struct Curves00e65e50 { /* derived name */
    u8 unknown0[0x98];
    Array05943280<Curve00e65e50 *> curves; /* +0x98 */

    /* a command given to every curve of a name, the curve eight ahead
     * prefetched */
    void command(const Name &name, int command) /* derived name */
    {
        const unsigned count = curves.size();
        for (unsigned i = 0; i < count; ++i) {
            if (i + 8 < count)
                _mm_prefetch(reinterpret_cast<const char *>(curves.at(i + 8)), _MM_HINT_NTA);
            Curve00e65e50 *curve = curves.at(i);
            if (curve->name == name)
                curve->command = command;
        }
    }
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb8];
    Curves00e65e50 *curves; /* +0xb8 */
};

extern Object05938c40 *D_5938c40;

extern const char D_15c2935[6]; /* "Start" */
extern const char D_15c287c[5]; /* "Stop" */
extern const char D_15c2977[6]; /* "Pause" */
extern const char D_15c109e[7]; /* "Resume" */
extern const char D_15c0035[8]; /* "EndLoop" */

/* the script C function "CurveCommand" (the name FUN_00c83870's
 * registration gives it, lea at 0xc84b90): with two arguments, the curves
 * of the first's name are given the command the second's string names:
 * "Start" 1, "Stop" 5, "Pause" 2, "Resume" 3, "EndLoop" 4. The command's
 * hash is read once (0xe65eae), its string at each comparison. Returns 0
 * (no results). */
int FUN_00e65e50(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 2) {
        HashedString name;
        FUN_00e81bd0(&name, state, 1);
        HashedString command;
        FUN_00e81bd0(&command, state, 2);
        const u32 hash = command.hash;
        if (hash == 0x886fd6c0 || strcmp(command.string, D_15c2935) == 0)
            D_5938c40->curves->command(Name(name), 1);
        if (hash == 0xa513cf5a || strcmp(command.string, D_15c287c) == 0)
            D_5938c40->curves->command(Name(name), 5);
        if (hash == 0x264cb84d || strcmp(command.string, D_15c2977) == 0)
            D_5938c40->curves->command(Name(name), 2);
        if (hash == 0xbaaef202 || strcmp(command.string, D_15c109e) == 0)
            D_5938c40->curves->command(Name(name), 3);
        if (hash == 0x00774e73 || strcmp(command.string, D_15c0035) == 0)
            D_5938c40->curves->command(Name(name), 4);
    }
    return 0;
}
