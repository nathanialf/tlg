/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_propertytext00d48080.h"
#include "tlg_game_words00c90d90.h"

/* the operation words (an array property's operations, FUN_013ab5f0's) */
extern const char D_15c03ca[4];
extern const char D_15b9aaa[7];
extern const char D_15b70e6[6];
extern const char D_15b70ec[6];
extern const char D_15b70f2[9];
extern const char D_15b70fb[9];

/* derived names: makes the text read for a property: the text and the
 * property stored, then a copy of the text cut at its spaces; a last word
 * of a colon and a name is an operation alone (2, -2 or -3, the element
 * -1), a word of a colon and a name before a last word is an operation on
 * the element the last word numbers (0, 1 or -1); otherwise the operation
 * 0 on the element -1. Nothing more for no text or no word. FUN_00e73670
 * calls it */
void FUN_00d48080(PropertyText00d48080 *made, const char *text, const Property00e78f90 *property)
{
    made->text = text;
    made->property = property;
    Words00c90d90 words(text);
    if (words.size() == 0)
        return;
    char *last = words[words.size() - 1];
    int operation = 0;
    int element = -1;
    if (*last == ':') {
        ++last;
        if (strcmp(last, D_15c03ca) == 0)
            operation = 2;
        else if (strcmp(last, D_15b9aaa) == 0)
            operation = -2;
        else if (strcmp(last, D_15b70e6) == 0)
            operation = -3;
    } else if (words.size() >= 2) {
        char *name = words[words.size() - 2];
        if (*name == ':') {
            ++name;
            if (strcmp(name, D_15b70ec) == 0) {
                element = _Stoul(last, 0, 10);
                operation = 0;
            } else if (strcmp(name, D_15b70f2) == 0) {
                element = _Stoul(last, 0, 10);
                operation = 1;
            } else if (strcmp(name, D_15b70fb) == 0) {
                element = _Stoul(last, 0, 10);
                operation = -1;
            }
        }
    }
    made->operation = operation;
    made->element = element;
}
