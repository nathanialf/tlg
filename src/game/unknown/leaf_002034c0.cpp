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
 * (callers FUN_00c6c310, FUN_00c74fd0 and on) */
// NONMATCHING: single-unit 11/163, 625 bytes against 640 (round 1345B, three compiles), every
// block in the base's order: the found name copied out (not built in the result) and given up
// before the argument is copied, as the base (0x2036a4, 0x2036d5). Left: registers. The build
// keeps both arguments on the frame (rsi at -0x250, rdi at -0x258, 0x238 bytes against 0x228) and
// the name table's address in rcx across the thread flag's read (r15), where the base keeps the
// argument in r14, spills the result's address only and loads the table again in each block.
// A mini with func_00cbb000.cpp (round 1351B) changes nothing: 11/163 there too, so the thread
// flag's form is not the cause. Next: the first test's layout (`cmp rax, 5; jae` with the "SM_"
// compare placed after the "_gbuf" path in the base, `jb` and the compare in line here)
Name FUN_002034c0(const Name &name) /* derived name */
{
    const char *string = name.string();
    if (strncmp(string, D_155ed0c, 3) == 0) {
        String01342e50 path;
        path.format(D_15b3da8, string);
        return Name(path);
    }
    if (name.length() < 5 || strcmp(string + name.length() - 5, D_15b578e) != 0)
        return name;
    char word[16];
    strcpy(word, D_5938c40->unknownf70->string8);
    for (unsigned i = 0, n = strlen(word); i < n; ++i)
        word[i] = tolower(word[i]);
    Text01342f30 path;
    path.format(D_155ed10, word, string + 5);
    Name found(Name::intern(path.text));
    const Object016b9108 *object =
        static_cast<const Object016b9108 *>(D_17ac870[found.index].record18);
    if (object && isUsable(object))
        return found;
    found.release();
    return name;
}
