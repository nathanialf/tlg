/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stdlib.h>

#include "tlg_libc.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: the record at +0x38 of the entry below: seven words (a
 * float first, flags at +0x18), three names, two ints after the second and
 * after the third; the same layout as leaf_00afcf70.cpp's Settings00afcf70,
 * which FUN_006147e0 passes on. A type of its own here: with one type for
 * both, its assignment has two callers in the module and stays out of line
 * (`call` at +0x108), where the base copies it in line in each */
struct Settings00616090 { /* derived name */
    float unknown0;       /* +0x0 */
    u32 unknown4[5];      /* +0x4 */
    u32 flags;            /* +0x18 */
    Name name1c;          /* +0x1c */
    Name name20;          /* +0x20 */
    int unknown24;        /* +0x24 */
    Name name28;          /* +0x28 */
    int unknown2c;        /* +0x2c */
    int unknown30;        /* +0x30 */
};

/* derived names: an entry FUN_006147e0 and FUN_007efe90 copy: a name, two
 * arrays of names (each with its lock word at +0x14, made free by the
 * constructor, `mov dword [rbx+0x1c], 0`), the settings record and two
 * words */
struct Entry00616090 { /* derived name */
    Entry00616090(const Name &name, const Array05943280<Name> *pairs,
                  const Settings00616090 &settings);
    void set(const Entry00616090 &other); /* derived name */

    Name name;                   /* +0x0 */
    Array01343a80<Name> names8;  /* +0x8: the first halves of the pairs */
    Array01343a80<Name> names20; /* +0x20: the second halves */
    Settings00616090 settings;   /* +0x38 */
    int unknown6c;               /* +0x6c */
    int unknown70;               /* +0x70 */
};

/* FUN_00616090: the entry made a copy of another (the implicit assignment:
 * the name, each array as its operator= copies it, the settings' words and
 * names one by one) */
void Entry00616090::set(const Entry00616090 &other)
{
    *this = other;
}

/* FUN_00615c90: the entry made from a name, a list of "first:second"
 * names and the settings: each name of the list copied into a block of
 * its string's length (no room for the terminator: malloc of the entry's
 * +0x14 alone), split at ':' and, when it has both halves, the halves
 * appended as names to the two arrays; the two words -1 */
// NONMATCHING: registers only, 1001 bytes for 1017 in a mini with leaf_0139e0d0.cpp (1 compile,
// round 1629B; the thread's heap is the general-dynamic form the gate relaxes): the base keeps the
// name table's address in r12 for the entry's copies and the list in r13 (saved at once), then forms
// the table again in the loop (`lea r15` at each name, `lea rdx` at each append); the build holds
// it in r15 throughout, the settings in r13 and the list in r12
Entry00616090::Entry00616090(const Name &name, const Array05943280<Name> *pairs,
                             const Settings00616090 &settings)
    : name(name), settings(settings), unknown6c(-1), unknown70(-1)
{
    if (!pairs)
        return;
    for (unsigned i = 0; i < pairs->size(); ++i) {
        char *text = static_cast<char *>(malloc(pairs->at(i).length()));
        strcpy(text, pairs->at(i).string());
        char *first = strtok(text, ":");
        char *second = strtok(0, ":");
        if (first && second) {
            names8.push(Name(Name::intern(first)));
            names20.push(Name(Name::intern(second)));
        }
        free(text);
    }
}
