/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_string01342e50.h"
#include "tlg_game_text01342f30.h"

extern const char D_155ed0c[4];  /* the material prefix */
extern const char D_15b3da8[18]; /* the materials' directory format */
extern const char D_15b578e[6];  /* the frame-buffer suffix */
extern const char D_155ed10[11]; /* the variant directory format */

/* derived names: the name a resource name is looked up under: a material
 * ("SM_" first) under the materials' directory; a name ending "_gbuf" under
 * the directory of the game object's word at +0xf70 (lower-cased), its first
 * five characters dropped, when that name names an object this thread may
 * use; any other name, or one whose new name names nothing, as it is
 * (callers FUN_00c6c310, FUN_00c74fd0 and on, through the pointer at
 * 0x593a588 that FUN_001bd010 sets, 0x1bd073). The second argument is not
 * read (edx is written at 0x2034f3 first); its callers pass 0 (0xc787ed,
 * 0xc78ad3) */
// NONMATCHING: 24/163 by position in a mini with func_00cbb000.cpp and func_00503fb0.cpp, 615 bytes of
// 640 (round 2208E, 2 compiles): the registers, the one return of the argument (0x203703, its index
// a phi of the entry's and the reload at 0x2036f9) and the thread flag's read under the object's bit
// (0x203688, threadMayUse()) are the base's. Left: the found name is built in the result here (its
// scope returns nothing else, so the front end elides the copy: `mov dword [r14], 0` on the other
// arm) where the base copies it out and drops it (0x2036a4 to 0x2036ce), and the "SM_" arm stands at
// the end here, before the "_gbuf" path in the base (0x203537)
Name FUN_002034c0(const Name &name, int unknown) /* derived name */
{
    const char *string = name.string();
    if (strncmp(string, D_155ed0c, 3) == 0) {
        String01342e50 path;
        path.format(D_15b3da8, string);
        return Name(path);
    }
    if (name.length() >= 5 && strcmp(string + name.length() - 5, D_15b578e) == 0) {
        char word[16];
        strcpy(word, D_5938c40->unknownf70->string8);
        for (unsigned i = 0, n = strlen(word); i < n; ++i)
            word[i] = tolower(word[i]);
        Text01342f30 path;
        path.format(D_155ed10, word, string + 5);
        Name found(Name::intern(path.text));
        const Object016b9108 *object =
            static_cast<const Object016b9108 *>(D_17ac870[found.index].record18);
        if (object && ((object->flags16 & 4) || threadMayUse()))
            return found;
    }
    return name;
}
