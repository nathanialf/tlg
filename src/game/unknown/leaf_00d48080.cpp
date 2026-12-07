/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_propertytext00d48080.h"

/* the operation words (an array property's operations, FUN_013ab5f0's) */
extern const char D_15c03ca[4];
extern const char D_15b9aaa[7];
extern const char D_15b70e6[6];
extern const char D_15b70ec[6];
extern const char D_15b70f2[9];
extern const char D_15b70fb[9];

/* derived names: a copy of a text and its words, cut at its spaces, at
 * most 32: one object on the stack (the copy at rbp-0x538, the words
 * 0x400 after it, their count at 0x500, in memory: `mov dword ptr
 * [rbp-0x38], 0`), the words and the count cleared and the copy not */
struct Words00d48080 { /* derived name */

    /* the count as the engine's arrays give it, unsigned (`cmp eax, 2; jb`
     * at 0xd4821a), a word by an int index (`lea ecx, [rax-1]; movsxd`) */
    unsigned size() const
    {
        return count;
    }

    char *operator[](int index) const
    {
        return word[index];
    }

    char text[1024];
    char *word[32] = {};
    int count = 0;
};

/* derived names: makes the text read for a property: the text and the
 * property stored, then a copy of the text cut at its spaces; a last word
 * of a colon and a name is an operation alone (2, -2 or -3, the element
 * -1), a word of a colon and a name before a last word is an operation on
 * the element the last word numbers (0, 1 or -1); otherwise the operation
 * 0 on the element -1. Nothing more for no text or no word. FUN_00e73670
 * calls it */
// NONMATCHING: 3 compiles (round 1504D), 146 instructions for 161: from the operation words on the base's
// but registers (the guard's address reloaded into r12 in each arm there). Left: the cut. The base re-reads
// the word's first character after storing it (`mov al, [rbx]` after the store, then `test al, al; je` and
// `cmp ecx, 0x20` as two exits, `mov al, 0x20` carried to the head); here the scan starts one character on
// and its two tests are one `or al, 0x20`, and the run of spaces is laid out before the word
void FUN_00d48080(PropertyText00d48080 *made, const char *text, const Property00e78f90 *property)
{
    made->text = text;
    made->property = property;
    Words00d48080 words;
    if (!text)
        return;
    strcpy(words.text, text);
    char *p = words.text;
    while (*p) {
        if (*p == ' ') {
            *p++ = 0;
            continue;
        }
        words.word[words.count++] = p;
        while (*p && *p != ' ')
            ++p;
        if (words.count == 32)
            break;
    }
    *p = 0;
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
